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
    int curt = -1;
    clock_t c0 = clock();
    for (d = 1; d <= dmax; d++) {
        t = d < T ? d : T;
        if (t != curt) { build_table(t); curt = t; }
        btmod = 1; btLD = 1; for (int i = 0; i < t; i++) { btmod *= (uint64_t)b; btLD *= b; }
        uint64_t n0 = nodes, l0 = lookups;
        if (t == d) {
            /* whole number is the suffix: F = V = 0, need D == 0 */
            for (size_t u = 0; u < nu; u++)
                for (size_t a = uoff[u]; a < uoff[u+1]; a++) if (tab[a].D == 0) report(tab[a].P, 0, 0);
        } else {
            dfs(0, 0, 0, 0, 0);
        }
        printf("DONE b=%d d=%d t=%d nodes=%llu lookups=%llu cpu=%.2f\n", b, d, t,
               (unsigned long long)(nodes - n0), (unsigned long long)(lookups - l0),
               (double)(clock() - c0) / CLOCKS_PER_SEC);
        fflush(stdout);
    }
    printf("END b=%d dmax=%d nodes=%llu lookups=%llu hits=%llu cpu=%.2f\n", b, dmax,
           (unsigned long long)nodes, (unsigned long long)lookups, (unsigned long long)hits,
           (double)(clock() - c0) / CLOCKS_PER_SEC);
    return 0;
}
