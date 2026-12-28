/* Independent exhaustive search for baseless numbers in base b (written by Claude, not derived from
   Codex's code). EXACT integer arithmetic only (fixed-width multi-limb naturals, abort on overflow).

   Math (each step re-derived; the inequalities are also proved in Lean, Bound.lean):
   - No zero digits (Lemmas.digits_pos).
   - Write n = a s (leading digit a, tail s of length m, digit product P). Then b^m < b*P
     (Bound.tail_product). Any sub-multiset of the tail also satisfies it: dropping x < b keeps
     b^(m-1) < b*P/x. So the tail multisets can be enumerated with every partial multiset eligible.
   - Prefix with value v and fold f, remaining multiset with product P and length m >= 1, B = b^m:
     R := v*B - f*P must satisfy 0 < R < (b-1)*P (Bound.prefix_window); at m = 0, n is baseless iff R = 0.
   - Appending digit x (taken from the remaining multiset): R' = R - x*(P - b^(m-1)).
     Derivation: v' = v*b + x, f' = (f+x)*x, P' = P/x, B' = B/b, so
     v'B' - f'P' = vB + x*B' - (f+x)*P = R - x*(P - B').
   Tails are enumerated in ASCENDING digit order (multisets), then all orderings are walked with the
   window test. Every hit is printed and re-verified in Python by the driver. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <pthread.h>
#include <stdatomic.h>
#include <time.h>

#define L 16                       /* 1024-bit naturals */
typedef struct { uint64_t w[L]; } N;
typedef unsigned __int128 u128;

static int b, c, NT;
static N pw[400];                  /* b^m */
static int MAXM;

static void die(const char *s) { fprintf(stderr, "FATAL %s\n", s); exit(3); }
static inline void n_set(N *r, uint64_t v) { memset(r, 0, sizeof *r); r->w[0] = v; }
/* All ops act on the low n limbs. Every value used at "level m" is < b^(m+2) < 2^(64*(nl[m]-1)),
   so it fits; n_mul dies if a carry leaves the n limbs. Values are created in zeroed structs. */
static int nl[400];
static inline void n_mul(N *r, const N *a, uint64_t k, int n) {
    u128 carry = 0;
    for (int i = 0; i < n; i++) { u128 t = (u128)a->w[i] * k + carry; r->w[i] = (uint64_t)t; carry = t >> 64; }
    if (carry) die("overflow");
}
static inline int n_cmp(const N *a, const N *z, int n) {
    for (int i = n - 1; i >= 0; i--) if (a->w[i] != z->w[i]) return a->w[i] < z->w[i] ? -1 : 1;
    return 0;
}
static inline void n_sub(N *r, const N *a, const N *z, int n) {   /* requires a >= z */
    uint64_t br = 0;
    for (int i = 0; i < n; i++) {
        u128 t = (u128)a->w[i] - (u128)z->w[i] - br;
        r->w[i] = (uint64_t)t; br = (uint64_t)(t >> 64) ? 1 : 0;
    }
    if (br) die("negative");
}
static inline uint64_t n_div(N *r, const N *a, uint64_t k, int n) {
    u128 rem = 0;
    for (int i = n - 1; i >= 0; i--) { u128 cur = (rem << 64) | a->w[i]; r->w[i] = (uint64_t)(cur / k); rem = cur % k; }
    return (uint64_t)rem;
}
#define Z(v) N v; memset(&v, 0, sizeof v)
#include <math.h>
/* value of the low n limbs as a double (relative error < 2^-52) */
static inline double n_to_d(const N *a, int n) {
    int i = n - 1;
    while (i > 0 && !a->w[i]) i--;
    double hi = (double)a->w[i];
    double lo = i > 0 ? (double)a->w[i - 1] : 0.0;
    return ldexp(hi, 64 * i) + ldexp(lo, 64 * (i - 1));
}

typedef struct {
    int cnt[70]; int path[400];
    unsigned long long tails, walks, hits;
} TS;
static pthread_mutex_t mu = PTHREAD_MUTEX_INITIALIZER;

static void emit(TS *t, int len) {
    pthread_mutex_lock(&mu);
    printf("HIT"); for (int i = 0; i < len; i++) printf(" %d", t->path[i]); printf("\n"); fflush(stdout);
    pthread_mutex_unlock(&mu);
    t->hits++;
}

/* p = digits placed so far (path[0..p-1]); m = remaining count; R, P as in the header. */
static void walk(TS *t, int p, int m, const N *R, const N *P) {
    t->walks++;
    const int n = nl[m];
    Z(D);
    if (n_cmp(P, &pw[m - 1], n) <= 0) die("eligibility violated");
    n_sub(&D, P, &pw[m - 1], n);
    /* Floating prefilter: with r = R/P, beta = b^(m-1)/P, R' = P*(r - x*(1-beta)) and the window
       R' < c*P/x reads x*(r - x*(1-beta)) < c. Doubles carry relative error < 1e-15 here; a branch is
       skipped only when it fails by a margin of 1e-9*(r+x+1), otherwise it is decided exactly below. */
    const double dP = n_to_d(P, n), r = n_to_d(R, n) / dP, beta = n_to_d(&pw[m - 1], n) / dP;
    for (int x = 1; x <= c; x++) {
        if (!t->cnt[x]) continue;
        if (m > 1) {
            const double tt = r - x * (1 - beta), E = 1e-9 * (r + x + 1);
            if (tt < -E) continue;                       /* clearly R' < 0 */
            if (x * tt > c + x * E) continue;            /* clearly R' > c*P' */
        }
        Z(xD); n_mul(&xD, &D, x, n);
        int s = n_cmp(R, &xD, n);
        if (m == 1) {                        /* last digit: need R' = 0 */
            if (s == 0) { t->path[p] = x; emit(t, p + 1); }
            continue;
        }
        if (s <= 0) continue;                /* R' <= 0 */
        Z(R2); Z(P2); Z(cP2);
        n_sub(&R2, R, &xD, n);
        if (n_div(&P2, P, x, n)) die("product not divisible");
        n_mul(&cP2, &P2, c, n);
        if (n_cmp(&R2, &cP2, n) >= 0) continue; /* R' >= c*P' */
        t->path[p] = x; t->cnt[x]--;
        walk(t, p + 1, m - 1, &R2, &P2);
        t->cnt[x]++;
    }
}

/* Process the tail multiset t->cnt (length m >= 1, product P): try every leading digit a. */
#define MARGIN 1e-9   /* relative; rho's rounding error is < 400 * 2^-53 < 5e-14 */
static void process(TS *t, int m, const N *P, double rho) {
    t->tails++;
    const int n = nl[m];
    for (int a = 1; a <= c; a++) {
        /* exact condition: a^2 P < a b^m < (a^2 + c) P  <=>  a < rho < a + c/a. Skip only if clearly false. */
        if (rho * (1 + MARGIN) <= a || rho * (1 - MARGIN) >= a + (double)c / a) continue;
        Z(aB); Z(a2P); Z(R); Z(cP);
        n_mul(&cP, P, c, n);
        n_mul(&aB, &pw[m], a, n);
        n_mul(&a2P, P, (uint64_t)a * a, n);
        if (n_cmp(&aB, &a2P, n) <= 0) continue;          /* need R0 > 0 */
        n_sub(&R, &aB, &a2P, n);
        if (n_cmp(&R, &cP, n) >= 0) continue;            /* need R0 < c*P */
        t->path[0] = a;
        walk(t, 1, m, &R, P);
    }
}

/* Ascending multiset enumeration. Node = eligible multiset of length m with smallest-allowed next digit mind. */
static void node(TS *t, int mind, int m, const N *P, double rho) {
    if (m >= 1) process(t, m, P, rho);
    if (m + 2 >= MAXM) die("tail longer than power table");
    for (int x = c; x >= mind; x--) {
        /* child eligible iff P*x > b^m  <=>  x > rho; smaller x then fail too */
        if (x <= rho * (1 - MARGIN)) break;
        Z(Px); n_mul(&Px, P, x, nl[m + 1]);
        if (x < rho * (1 + MARGIN) && n_cmp(&Px, &pw[m], nl[m + 1]) <= 0) break;   /* exact on borderline */
        t->cnt[x]++;
        node(t, x, m + 1, &Px, rho * b / x);
        t->cnt[x]--;
    }
}

/* Work units: depth-3 ascending prefixes (x1 <= x2 <= x3). Shallower multisets are done by thread 0 first. */
typedef struct { int d[3]; } Unit;
static Unit *units; static int nunits; static atomic_int next_unit;
static TS ts[64];

static void *worker(void *arg) {
    TS *t = arg;
    for (;;) {
        int k = atomic_fetch_add(&next_unit, 1);
        if (k >= nunits) break;
        memset(t->cnt, 0, sizeof t->cnt);
        N P; n_set(&P, 1); double rho = 1;
        for (int j = 0; j < 3; j++) { Z(Q); n_mul(&Q, &P, units[k].d[j], L); P = Q; t->cnt[units[k].d[j]]++;
                                      rho = rho * b / units[k].d[j]; }
        node(t, units[k].d[2], 3, &P, rho);
    }
    return NULL;
}

int main(int argc, char **argv) {
    if (argc < 2) { fprintf(stderr, "usage: indep b [threads]\n"); return 2; }
    b = atoi(argv[1]); c = b - 1; NT = argc > 2 ? atoi(argv[2]) : 1;
    if (b < 3 || b > 64 || NT < 1 || NT > 64) return 2;
    n_set(&pw[0], 1);
    for (MAXM = 1; MAXM < 399; MAXM++) {
        n_mul(&pw[MAXM], &pw[MAXM - 1], b, L);
        if (pw[MAXM].w[L - 3]) break;                   /* stop well before overflow */
    }
    /* nl[m]: limbs for values < b^(m+2), plus one spare limb */
    for (int m = 0; m < MAXM; m++) {
        int top = m + 2 < MAXM ? m + 2 : MAXM; int k = L;
        while (k > 1 && !pw[top].w[k - 1]) k--;
        nl[m] = k + 1 > L ? L : k + 1;
    }
    /* Shallow part (tails of length 1, 2) and the list of depth-3 units, all exact. */
    TS *t0 = &ts[0];
    units = malloc(sizeof(Unit) * 70 * 70 * 70);
    N one; n_set(&one, 1);
    for (int x1 = c; x1 >= 1; x1--) {
        Z(P1); n_mul(&P1, &one, x1, L);
        if (n_cmp(&P1, &pw[0], L) <= 0) break;
        t0->cnt[x1]++; process(t0, 1, &P1, (double)b / x1);
        for (int x2 = c; x2 >= x1; x2--) {
            Z(P2); n_mul(&P2, &P1, x2, L);
            if (n_cmp(&P2, &pw[1], L) <= 0) break;
            t0->cnt[x2]++; process(t0, 2, &P2, (double)b * b / x1 / x2);
            for (int x3 = c; x3 >= x2; x3--) {
                Z(P3); n_mul(&P3, &P2, x3, L);
                if (n_cmp(&P3, &pw[2], L) <= 0) break;
                units[nunits++] = (Unit){{x1, x2, x3}};
            }
            t0->cnt[x2]--;
        }
        t0->cnt[x1]--;
    }
    unsigned long long shallow_tails = t0->tails;
    struct timespec s0, s1; clock_gettime(CLOCK_MONOTONIC, &s0);
    pthread_t th[64];
    for (int i = 0; i < NT; i++) {
        if (i > 0) memset(&ts[i], 0, sizeof ts[i]);
        pthread_attr_t at; pthread_attr_init(&at); pthread_attr_setstacksize(&at, 64 << 20);
        pthread_create(&th[i], &at, worker, &ts[i]);
    }
    unsigned long long tails = 0, walks = 0, hits = 0;
    for (int i = 0; i < NT; i++) { pthread_join(th[i], NULL); tails += ts[i].tails; walks += ts[i].walks; hits += ts[i].hits; }
    (void)shallow_tails;
    clock_gettime(CLOCK_MONOTONIC, &s1);
    printf("DONE b=%d tails=%llu walks=%llu hits=%llu units=%d threads=%d wall=%.1fs\n", b, tails, walks, hits,
           nunits, NT, (s1.tv_sec - s0.tv_sec) + 1e-9 * (s1.tv_nsec - s0.tv_nsec));
    return 0;
}
