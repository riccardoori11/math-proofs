/* Exhaustive search for baseless numbers in base b (OEIS A334916).
 *
 * f_b(a) = sum_i a_i^2 prod_{j>i} a_j  (Horner: v=0; for x in digits: v=(v+x)*x)
 * value  = sum_i a_i b^{d-i}
 *
 * Digits are 1..b-1 (zero digits provably impossible, see RESULT.md).
 *
 * Method, for each digit count d = 1..dmax:
 *   - suffix tables: every suffix s of length t (t = min(d, T)) is stored with
 *     P(s) = prod of digits, D(s) = f(s) - value(s)   (exact int64).
 *     For a prefix with exact f-state F and value V (k = d - t digits),
 *       f(a) = F*P(s) + f(s),  value(a) = V*b^t + value(s),
 *     so a is baseless iff  V*b^t - F*P(s) = D(s).
 *     Since |D| <= Dspan, P(s) lies in [(V b^t - Dmax)/F, (V b^t - Dmin)/F];
 *     candidate P's are found by binary search (conservative float range),
 *     then T = V*b^t - F*P is computed mod 2^64 and looked up among D values
 *     with that P.  Any hit is printed and verified exactly by the driver.
 *     (No false negatives: a true solution has T = D exactly, hence equal mod 2^64.)
 *   - prefix DFS (digits 1..b-1, NO break) with two-sided interval pruning:
 *     f and value are nondecreasing in every digit (polynomials with
 *     nonnegative coefficients), so over completions with m digits in [1,b-1]
 *       f in [F + m, F (b-1)^m + sum_{j=2}^{m+1} (b-1)^j]
 *       value in [V b^m + (b^m-1)/(b-1), (V+1) b^m - 1].
 *     Prune iff the intervals are disjoint by a relative margin EPS that
 *     dominates the floating-point error (all terms positive, <= ~(4d+10)
 *     roundings of 2^-64 each), so pruning is provably conservative.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <time.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/wait.h>

typedef long double LD;
#define EPS 1e-15L
#define MAXD 2000

static int b, d, t;
static LD Bm[MAXD], Cm[MAXD], Gmax[MAXD], Wmin[MAXD];
static int dig[MAXD];
static uint64_t nodes, lookups, hits;
static uint64_t btmod;          /* b^t mod 2^64 */
static LD btLD;

/* suffix table for length t */
typedef struct { uint64_t P; int64_t D; } ent;
static ent *tab; static size_t ntab;
static uint64_t *uP; static size_t *uoff; static size_t nu;  /* distinct P and offsets */
static int64_t Dmin, Dmax;

/* S[m] = sorted distinct products of exactly m digits in [1,b-1] (m <= M0) */
#define MAXM 40
typedef unsigned __int128 u128;
static u128 *S[MAXM]; static size_t Sn[MAXM]; static int M0 = 0;
static int cmpu(const void *x, const void *y) { u128 a = *(const u128*)x, c = *(const u128*)y; return a < c ? -1 : a > c; }
static void build_S(size_t budget) {
    S[0] = malloc(sizeof(u128)); S[0][0] = 1; Sn[0] = 1;
    size_t tot = 0; LD maxp = 1;
    for (int m = 1; m < MAXM; m++) {
        maxp *= (b - 1);
        if (maxp > 1.6e38L) break;
        /* k-way merge of the sorted lists a*S[m-1], a = 1..b-1, with dedupe */
        size_t n = Sn[m-1] * (size_t)(b - 1);
        u128 *A = malloc(n * sizeof(u128)); size_t u = 0;
        int K = b - 1; size_t pos[64]; u128 hv[64]; int hp[64], hs = 0;
        u128 *P = S[m-1]; size_t Pn = Sn[m-1];
        for (int a = 1; a <= K; a++) { pos[a] = 0; }
        /* binary min-heap of (value, list id) */
        #define HV(i) hv[i]
        for (int a = 1; a <= K; a++) {
            int i = hs++; hv[i] = P[0] * (u128)a; hp[i] = a;
            while (i > 0) { int p = (i - 1) / 2; if (hv[p] <= hv[i]) break;
                u128 tv = hv[p]; hv[p] = hv[i]; hv[i] = tv; int ti = hp[p]; hp[p] = hp[i]; hp[i] = ti; i = p; }
        }
        while (hs > 0) {
            u128 v = hv[0]; int a = hp[0];
            if (u == 0 || A[u-1] != v) A[u++] = v;
            if (++pos[a] < Pn) { hv[0] = P[pos[a]] * (u128)a; }
            else { hs--; hv[0] = hv[hs]; hp[0] = hp[hs]; }
            int i = 0;
            for (;;) { int l = 2*i+1, r = l+1, mn = i;
                if (l < hs && hv[l] < hv[mn]) mn = l; if (r < hs && hv[r] < hv[mn]) mn = r;
                if (mn == i) break;
                u128 tv = hv[mn]; hv[mn] = hv[i]; hv[i] = tv; int ti = hp[mn]; hp[mn] = hp[i]; hp[i] = ti; i = mn; }
        }
        S[m] = realloc(A, u * sizeof(u128)); Sn[m] = u; tot += u; M0 = m;
        if (tot > budget) break;
    }
}
/* is there an element of S[m] in [lo,hi] ? */
static int S_hit(int m, LD lo, LD hi) {
    if (hi < 1) return 0;
    u128 *A = S[m]; size_t n = Sn[m];
    /* (LD)A[i] has relative rounding error <= 2^-64, absorbed by the caller's 8*EPS widening */
    if (lo > (LD)A[n-1]) return 0;
    u128 L0 = lo < 1 ? 1 : (u128)lo;
    size_t L = 0, R = n;
    while (L < R) { size_t M = (L + R) / 2; if (A[M] < L0) L = M + 1; else R = M; }
    return L < n && (LD)A[L] <= hi;
}
static uint64_t sprunes;
static int JX = 0, CAP = 32;
/* m = M0 + j (1 <= j <= JX): Pi = x*y with x in S[j] (first j of the remaining digits), y in S[M0].
   Returns 0 only if provably no such product lies in [lo,hi]; gives up (returns 1) after CAP x's. */
static int S_hit2(int j, LD lo, LD hi) {
    if (hi < 1) return 0;
    u128 *X = S[j]; size_t n = Sn[j];
    LD ymax = (LD)S[M0][Sn[M0]-1] * (1 + 8 * EPS);
    /* largest index with X <= hi */
    size_t L = 0, R = n;
    while (L < R) { size_t M = (L + R) / 2; if ((LD)X[M] <= hi) L = M + 1; else R = M; }
    int it = 0;
    for (size_t i = L; i-- > 0; ) {
        LD x = (LD)X[i];
        if (x * ymax < lo) break;          /* smaller x cannot reach lo */
        if (++it > CAP) return 1;
        LD l2 = lo / x, h2 = hi / x;
        l2 = l2 * (1 - 8 * EPS) - 2; h2 = h2 * (1 + 8 * EPS) + 2;
        if (S_hit(M0, l2, h2)) return 1;
    }
    return 0;
}

static int cmpent(const void *x, const void *y) {
    const ent *a = x, *c = y;
    if (a->P != c->P) return a->P < c->P ? -1 : 1;
    if (a->D != c->D) return a->D < c->D ? -1 : 1;
    return 0;
}

static void build_table(int len) {
    size_t n = 1; for (int i = 0; i < len; i++) n *= (size_t)(b - 1);
    free(tab); free(uP); free(uoff);
    tab = malloc(n * sizeof(ent)); ntab = n;
    int s[64];
    for (int i = 0; i < len; i++) s[i] = 1;
    Dmin = INT64_MAX; Dmax = INT64_MIN;
    for (size_t idx = 0; idx < n; idx++) {
        __int128 g = 0, w = 0, P = 1;
        for (int i = 0; i < len; i++) { g = (g + s[i]) * s[i]; w = w * b + s[i]; P *= s[i]; }
        __int128 D = g - w;
        if (D > INT64_MAX/4 || D < INT64_MIN/4 || P > (__int128)(UINT64_MAX/4)) { fprintf(stderr, "table overflow\n"); exit(2); }
        tab[idx].P = (uint64_t)P; tab[idx].D = (int64_t)D;
        if ((int64_t)D < Dmin) Dmin = (int64_t)D;
        if ((int64_t)D > Dmax) Dmax = (int64_t)D;
        for (int i = len - 1; i >= 0; i--) { if (++s[i] < b) break; s[i] = 1; }
    }
    qsort(tab, n, sizeof(ent), cmpent);
    uP = malloc((n + 1) * sizeof(uint64_t)); uoff = malloc((n + 1) * sizeof(size_t)); nu = 0;
    for (size_t i = 0; i < n; i++) if (i == 0 || tab[i].P != tab[i-1].P) { uP[nu] = tab[i].P; uoff[nu] = i; nu++; }
    uoff[nu] = n;
}

/* recover suffix digits for a hit: brute force over suffixes with given P and D */
static void report(uint64_t P, int64_t D, int k) {
    int s[64]; for (int i = 0; i < t; i++) s[i] = 1;
    size_t n = ntab;
    for (size_t idx = 0; idx < n; idx++) {
        __int128 g = 0, w = 0, PP = 1;
        for (int i = 0; i < t; i++) { g = (g + s[i]) * s[i]; w = w * b + s[i]; PP *= s[i]; }
        if ((uint64_t)PP == P && (int64_t)(g - w) == D) {
            printf("CAND b=%d d=%d digits=", b, d);
            for (int i = 0; i < k; i++) printf("%d,", dig[i]);
            for (int i = 0; i < t; i++) printf("%d%s", s[i], i < t - 1 ? "," : "");
            printf("\n"); fflush(stdout); hits++;
        }
        for (int i = t - 1; i >= 0; i--) { if (++s[i] < b) break; s[i] = 1; }
    }
}

static void leaf(LD F, LD V, uint64_t Fm, uint64_t Vm, int k) {
    lookups++;
    /* P in [(V b^t - Dmax)/F, (V b^t - Dmin)/F], widened conservatively */
    LD num_lo = V * btLD * (1 - EPS) - (LD)Dmax;
    LD num_hi = V * btLD * (1 + EPS) - (LD)Dmin;
    LD lo = num_lo / (F * (1 + EPS)); lo = lo * (1 - EPS) - 2;
    LD hi = num_hi / (F * (1 - EPS)); hi = hi * (1 + EPS) + 2;
    if (hi < 1) return;
    if (lo > (LD)uP[nu - 1]) return;
    uint64_t plo = lo < 1 ? 1 : (uint64_t)lo;
    /* binary search first uP >= plo */
    size_t L = 0, R = nu;
    while (L < R) { size_t M = (L + R) / 2; if (uP[M] < plo) L = M + 1; else R = M; }
    uint64_t VB = Vm * btmod;
    for (size_t u = L; u < nu && (LD)uP[u] <= hi; u++) {
        uint64_t P = uP[u];
        int64_t T = (int64_t)(VB - Fm * P);
        if (T < Dmin || T > Dmax) continue;
        size_t a = uoff[u], c = uoff[u + 1];
        while (a < c) { size_t M = (a + c) / 2; if (tab[M].D < T) a = M + 1; else c = M; }
        if (a < uoff[u + 1] && tab[a].D == T) report(P, T, k);
    }
}

static void dfs(int k, LD F, LD V, uint64_t Fm, uint64_t Vm) {
    nodes++;
    int kk = d - t;
    if (k == kk) { leaf(F, V, Fm, Vm, k); return; }
    int m = d - k - 1;               /* digits remaining after the child digit */
    for (int a = 1; a < b; a++) {
        LD F2 = (F + a) * a, V2 = V * b + a;
        /* lower prune: max f < min value */
        LD fmax = F2 * Cm[m] + Gmax[m];
        LD vmin = V2 * Bm[m] + Wmin[m];
        if (fmax * (1 + EPS) < vmin * (1 - EPS)) continue;
        /* upper prune: min f > max value */
        LD fmin = F2 + m;
        LD vmax = (V2 + 1) * Bm[m] - 1;
        if (fmin * (1 - EPS) > vmax * (1 + EPS)) continue;
        if (m > t && m <= M0) {
            /* product Pi of the m remaining digits: f = F2*Pi + g with Pi <= g <= Pi*(m+b-2),
               value = V2*b^m + w with Wmin(m) <= w <= b^m - 1 */
            LD lo = (V2 * Bm[m] + Wmin[m]) / (F2 + (m + b - 2));
            LD hi = ((V2 + 1) * Bm[m]) / (F2 + 1);
            lo = lo * (1 - 8 * EPS) - 2; hi = hi * (1 + 8 * EPS) + 2;
            if (!S_hit(m, lo, hi)) { sprunes++; continue; }
        } else if (m > M0 && m <= M0 + JX && m - M0 <= M0) {
            LD lo = (V2 * Bm[m] + Wmin[m]) / (F2 + (m + b - 2));
            LD hi = ((V2 + 1) * Bm[m]) / (F2 + 1);
            lo = lo * (1 - 8 * EPS) - 2; hi = hi * (1 + 8 * EPS) + 2;
            if (!S_hit2(m - M0, lo, hi)) { sprunes++; continue; }
        }
        dig[k] = a;
        dfs(k + 1, F2, V2, (Fm + a) * a, Vm * b + a);
    }
}

int main(int argc, char **argv) {
    if (argc < 4) { fprintf(stderr, "usage: bl b dmax T\n"); return 1; }
    b = atoi(argv[1]); int dmax = atoi(argv[2]); int T = atoi(argv[3]);
    Bm[0] = 1; Cm[0] = 1; Gmax[0] = 0; Wmin[0] = 0;
    for (int m = 1; m < MAXD; m++) {
        Bm[m] = Bm[m-1] * b; Cm[m] = Cm[m-1] * (b - 1);
        Gmax[m] = (Gmax[m-1] + (b - 1)) * (b - 1);   /* f of m digits (b-1) */
        Wmin[m] = Wmin[m-1] * b + 1;                  /* value of m ones */
    }
    size_t budget = argc > 4 ? (size_t)atoll(argv[4]) : 4000000;
    if (argc > 5) JX = atoi(argv[5]);
    if (JX > 999) JX = 999;
    if (argc > 6) CAP = atoi(argv[6]);
    build_S(budget);
    printf("M0=%d build=%.2f\n", M0, (double)clock()/CLOCKS_PER_SEC);
    /* PARALLEL: parent does d < T sequentially, builds table(T) once, then forks NW workers
       that pull d values from a shared atomic counter. Tables are shared copy-on-write (read-only). */
    int NW = getenv("NW") ? atoi(getenv("NW")) : 4;
    int curt = -1;
    clock_t c0 = clock();
    for (d = 1; d <= dmax && d < T; d++) {
        t = d;
        if (t != curt) { build_table(t); curt = t; }
        btmod = 1; btLD = 1; for (int i = 0; i < t; i++) { btmod *= (uint64_t)b; btLD *= b; }
        for (size_t u = 0; u < nu; u++)
            for (size_t a = uoff[u]; a < uoff[u+1]; a++) if (tab[a].D == 0) report(tab[a].P, 0, 0);
        printf("DONE b=%d d=%d t=%d nodes=0 lookups=0 cpu=0\n", b, d, t); fflush(stdout);
    }
    if (dmax >= T) {
        t = T; build_table(t);
        btmod = 1; btLD = 1; for (int i = 0; i < t; i++) { btmod *= (uint64_t)b; btLD *= b; }
        /* shared: [0] next d, then per-worker nodes/lookups/hits/sprunes/done */
        volatile uint64_t *sh = mmap(NULL, 4096, PROT_READ|PROT_WRITE, MAP_SHARED|MAP_ANONYMOUS, -1, 0);
        if (sh == MAP_FAILED) { perror("mmap"); return 3; }
        sh[0] = (uint64_t)T;
        fflush(stdout);
        for (int w = 0; w < NW; w++) {
            pid_t pid = fork();
            if (pid < 0) { perror("fork"); return 3; }
            if (pid == 0) {
                nodes = lookups = hits = sprunes = 0;
                uint64_t cnt = 0;
                for (;;) {
                    uint64_t dd = __atomic_fetch_add(&sh[0], 1, __ATOMIC_SEQ_CST);
                    if (dd > (uint64_t)dmax) break;
                    d = (int)dd;
                    uint64_t n0 = nodes, l0 = lookups;
                    clock_t cs = clock();
                    dfs(0, 0, 0, 0, 0);
                    printf("DONE b=%d d=%d t=%d nodes=%llu lookups=%llu cpu=%.2f w=%d\n", b, d, t,
                           (unsigned long long)(nodes - n0), (unsigned long long)(lookups - l0),
                           (double)(clock() - cs) / CLOCKS_PER_SEC, w);
                    fflush(stdout); cnt++;
                }
                sh[8 + 5*w] = nodes; sh[9 + 5*w] = lookups; sh[10 + 5*w] = hits;
                sh[11 + 5*w] = sprunes; sh[12 + 5*w] = cnt;
                fflush(stdout); _exit(0);
            }
        }
        int bad = 0, st;
        for (int w = 0; w < NW; w++) { if (wait(&st) < 0 || !WIFEXITED(st) || WEXITSTATUS(st) != 0) bad = 1; }
        if (bad) { fprintf(stderr, "worker failed\n"); return 4; }
        uint64_t tot = 0;
        for (int w = 0; w < NW; w++) { nodes += sh[8+5*w]; lookups += sh[9+5*w]; hits += sh[10+5*w]; sprunes += sh[11+5*w]; tot += sh[12+5*w]; }
        if (tot != (uint64_t)(dmax - T + 1)) { fprintf(stderr, "lengths done %llu != %d\n", (unsigned long long)tot, dmax - T + 1); return 5; }
    }
    printf("END b=%d dmax=%d nodes=%llu lookups=%llu hits=%llu sprunes=%llu cpu=%.2f\n", b, dmax,
           (unsigned long long)nodes, (unsigned long long)lookups, (unsigned long long)hits, (unsigned long long)sprunes,
           (double)(clock() - c0) / CLOCKS_PER_SEC);
    return 0;
}
