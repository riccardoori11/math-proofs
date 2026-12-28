/* bsearch.c -- search for p^2 | a(n) in OEIS A403965 (and, for validation, A403966).
 *
 * a(n) = n# * S_n,  S_n = sum_{k<n} k# B_k  (B_1 = -1/2 for A403965, +1/2 for A403966).
 * For a prime p and n < p, n# is a unit mod p, so p^2 | a(n)  <=>  S_n == 0 (mod p^2).
 * A403966: S'_n = S_n + 1 (n >= 2), so test S_n == -1 (mod p^2).
 *
 * Per prime p (m = p^2), all B_{2j} with 2j <= p-3 are obtained from ONE power-series
 * inversion mod m of length L = (p-1)/2 in y = t^2:
 *     (sinh t / t)^2 = sum_j 2^{2j+1} t^{2j} / (2j+2)!,
 *     t^2 / sinh^2 t = sum_j (1-2j) b_j t^{2j},   t coth t = sum_j b_j t^{2j},
 *     b_j = 4^j B_{2j} / (2j)!.
 * Multiplication: 3-prime NTT (31-bit primes, Montgomery), CRT to Z/m.
 * Valid while kmax*m^2 < q1 q2 q3 (~7.7e27), kmax = largest power of 2 below L; p < ~4.9e5 (checked).
 *
 * usage: bsearch P0 P1 [stride offset]      search primes P0<=p<=P1 (p >= 5),
 *                                           only primes with index%stride==offset
 *        bsearch -dump p NMAX               print n, a(n) mod p^2 for n<=min(NMAX,p-1)
 *        bsearch -bern p K1 K2 ...          print B_k mod p^2 for the listed even k
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <time.h>

typedef uint32_t u32; typedef uint64_t u64; typedef unsigned __int128 u128;

/* ---------- NTT primes, Montgomery arithmetic ---------- */
#define NQ 3
static const u32 QS[NQ] = {2013265921u, 1811939329u, 2113929217u};
static const u32 GS[NQ] = {31u, 13u, 5u};   /* primitive roots */
#define LOGMAX 20
#define MAXN (1u << LOGMAX)

typedef struct { u32 q, qinv_neg, r2; u32 *tw, *itw; } mod_t;
static mod_t MQ[NQ];

static inline u32 mred(u64 t, const mod_t *M) {
    u32 mm = (u32)t * M->qinv_neg;
    u64 u = (t + (u64)mm * M->q) >> 32;
    return (u32)(u >= M->q ? u - M->q : u);
}
static inline u32 mmul(u32 a, u32 b, const mod_t *M) { return mred((u64)a * b, M); }
static u32 powmod32(u32 a, u64 e, u32 q) { u64 r = 1, b = a; while (e) { if (e & 1) r = r * b % q; b = b * b % q; e >>= 1; } return (u32)r; }

static void init_mod(mod_t *M, u32 q, u32 g) {
    M->q = q;
    u32 inv = 1; for (int i = 0; i < 5; i++) inv *= 2 - q * inv;  /* q^{-1} mod 2^32 */
    M->qinv_neg = (u32)(0u - inv);
    u64 R = ((u64)1 << 32) % q; M->r2 = (u32)(R * R % q);
    M->tw = malloc(sizeof(u32) * MAXN); M->itw = malloc(sizeof(u32) * MAXN);
    for (u32 h = 1; h < MAXN; h <<= 1) {   /* tw[h+j] = w_{2h}^j in Montgomery form */
        u32 w = powmod32(g, (q - 1) / (2 * h), q), iw = powmod32(w, q - 2, q);
        u64 x = 1, ix = 1;
        for (u32 j = 0; j < h; j++) {
            M->tw[h + j] = (u32)((x << 32) % q); M->itw[h + j] = (u32)((ix << 32) % q);
            x = x * w % q; ix = ix * iw % q;
        }
    }
}
static void ntt_fwd(u32 *a, u32 n, const mod_t *M) {   /* DIF, natural -> bitrev */
    u32 q = M->q;
    for (u32 h = n >> 1; h >= 1; h >>= 1) {
        const u32 *w = M->tw + h;
        for (u32 s = 0; s < n; s += 2 * h)
            for (u32 j = 0; j < h; j++) {
                u32 u = a[s + j], v = a[s + j + h];
                u32 x = u + v; if (x >= q) x -= q;
                u32 y = u + q - v; if (y >= q) y -= q;
                a[s + j] = x; a[s + j + h] = mmul(y, w[j], M);
            }
    }
}
static void ntt_inv(u32 *a, u32 n, const mod_t *M) {   /* DIT, bitrev -> natural, unscaled */
    u32 q = M->q;
    for (u32 h = 1; h < n; h <<= 1) {
        const u32 *w = M->itw + h;
        for (u32 s = 0; s < n; s += 2 * h)
            for (u32 j = 0; j < h; j++) {
                u32 u = a[s + j], v = mmul(a[s + j + h], w[j], M);
                u32 x = u + v; if (x >= q) x -= q;
                u32 y = u + q - v; if (y >= q) y -= q;
                a[s + j] = x; a[s + j + h] = y;
            }
    }
}

/* ---------- arithmetic mod m = p^2 ---------- */
static inline u64 mulm(u64 a, u64 b, u64 m) { return (u64)((u128)a * b % m); }
static u64 invm(u64 a, u64 m) {   /* a unit mod m */
    int64_t t = 0, nt = 1; int64_t r = (int64_t)m, nr = (int64_t)(a % m);
    while (nr) { int64_t qq = r / nr, tmp; tmp = t - qq * nt; t = nt; nt = tmp; tmp = r - qq * nr; r = nr; nr = tmp; }
    if (r != 1) { fprintf(stderr, "invm: not a unit\n"); exit(1); }
    return (u64)(t < 0 ? t + (int64_t)m : t);
}

/* CRT constants for current m */
static u64 crt_q1m, crt_q12m; static u32 crt_i12, crt_i13, crt_i23;
static void crt_setup(u64 m) {
    u64 q1 = QS[0], q2 = QS[1], q3 = QS[2];
    crt_q1m = q1 % m; crt_q12m = (u64)((u128)q1 * q2 % m);
    crt_i12 = powmod32((u32)(q1 % q2), q2 - 2, (u32)q2);
    crt_i13 = powmod32((u32)(q1 % q3), q3 - 2, (u32)q3);
    crt_i23 = powmod32((u32)(q2 % q3), q3 - 2, (u32)q3);
}
static inline u64 crt(u32 r1, u32 r2, u32 r3, u64 m) {
    u64 q2 = QS[1], q3 = QS[2];
    u64 t2 = (u64)((r2 + q2 - (r1 % q2)) % q2) * crt_i12 % q2;
    u64 x3 = (r3 + q3 - (r1 % q3)) % q3 * crt_i13 % q3;          /* (r3-r1)/q1 */
    u64 t3 = (x3 + q3 - t2 % q3) % q3 * crt_i23 % q3;             /* ((r3-r1)/q1 - t2)/q2 */
    u128 x = (u128)r1 + (u128)crt_q1m * t2 + (u128)crt_q12m * t3;
    return (u64)(x % m);
}

/* ---------- series inversion mod m ---------- */
static u32 *Gt[NQ], *T2[NQ];
static u64 *E;

/* g[0..L) = A^{-1} mod (y^L, m); A[0] must be 1 */
static void series_inv(const u64 *A, u64 *g, u32 L, u64 m) {
    g[0] = 1; u32 k = 1;
    while (k < L) {
        u32 n2 = 2 * k;
        for (int i = 0; i < NQ; i++) {
            const mod_t *M = &MQ[i]; u32 q = M->q;
            u32 *G = Gt[i];
            for (u32 j = 0; j < k; j++) G[j] = (u32)(g[j] % q);
            memset(G + k, 0, sizeof(u32) * k);
            ntt_fwd(G, n2, M);
            u32 *T = T2[i];
            for (u32 j = 0; j < n2; j++) T[j] = (j < L) ? (u32)(A[j] % q) : 0;
            ntt_fwd(T, n2, M);
            for (u32 j = 0; j < n2; j++) T[j] = mmul(T[j], G[j], M);
            ntt_inv(T, n2, M);
            u32 sc = mmul(powmod32(n2, q - 2, q), M->r2, M); /* n^{-1} * R (normal) -> compensates 1/R */
            sc = mmul(sc, M->r2, M);
            for (u32 j = k; j < n2; j++) T[j] = mmul(T[j], sc, M);
        }
        /* e[k..2k): high half of A*g (cyclic wrap only touches [0,k)) */
        for (u32 j = 0; j < k; j++) E[j] = crt(T2[0][k + j], T2[1][k + j], T2[2][k + j], m);
        for (int i = 0; i < NQ; i++) {
            const mod_t *M = &MQ[i]; u32 q = M->q;
            u32 *T = T2[i];
            for (u32 j = 0; j < k; j++) T[j] = (u32)(E[j] % q);
            memset(T + k, 0, sizeof(u32) * k);
            ntt_fwd(T, n2, M);
            for (u32 j = 0; j < n2; j++) T[j] = mmul(T[j], Gt[i][j], M);
            ntt_inv(T, n2, M);
            u32 sc = mmul(powmod32(n2, q - 2, q), M->r2, M); sc = mmul(sc, M->r2, M);
            for (u32 j = 0; j < k; j++) T[j] = mmul(T[j], sc, M);
        }
        u32 lim = (n2 < L) ? n2 : L;
        for (u32 j = k; j < lim; j++) {
            u64 h = crt(T2[0][j - k], T2[1][j - k], T2[2][j - k], m);
            g[j] = h ? m - h : 0;
        }
        k = n2;
    }
}

/* ---------- per-prime Bernoulli numbers ---------- */
static u64 *fact, *ifact, *Aser, *Cser, *B;   /* B[k] for k <= p-2 (odd k>=3: 0) */
static unsigned char *isp;

/* fills B[0..p-2] mod m; B[1] = -1/2 */
static void bern_mod_p2(u32 p) {
    u64 m = (u64)p * p;
    crt_setup(m);
    u32 L = (p - 1) / 2;                 /* j = 0..L-1, 2j <= p-3 */
    fact[0] = 1; for (u32 i = 1; i <= p - 1; i++) fact[i] = mulm(fact[i - 1], i, m);
    ifact[p - 1] = invm(fact[p - 1], m);
    for (u32 i = p - 1; i >= 1; i--) ifact[i - 1] = mulm(ifact[i], i, m);
    u64 pw = 2;                           /* 2^{2j+1} */
    for (u32 j = 0; j < L; j++) { Aser[j] = mulm(pw, ifact[2 * j + 2], m); pw = mulm(pw, 4, m); }
    series_inv(Aser, Cser, L, m);
    u64 inv4 = invm(4, m), i4 = 1;
    for (u32 j = 0; j < L; j++) {
        u64 v = mulm(Cser[j], fact[2 * j], m);
        v = mulm(v, i4, m);
        if (j >= 1) {   /* divide by (1-2j) = -(2j-1);  1/(2j-1) = (2j-2)! / (2j-1)! */
            u64 inv = mulm(fact[2 * j - 2], ifact[2 * j - 1], m);
            v = mulm(v, inv, m); v = v ? m - v : 0;
        }
        B[2 * j] = v; if (2 * j + 1 <= p - 2) B[2 * j + 1] = 0;
        i4 = mulm(i4, inv4, m);
    }
    B[1] = m - invm(2, m);   /* -1/2 */
}

static u32 *primes; static u32 nprimes;
static void sieve(u32 N) {
    isp = calloc(N + 1, 1); memset(isp, 1, N + 1); isp[0] = isp[1] = 0;
    for (u64 i = 2; i * i <= N; i++) if (isp[i]) for (u64 j = i * i; j <= N; j += i) isp[j] = 0;
    primes = malloc(sizeof(u32) * (N / 2 + 10)); nprimes = 0;
    for (u32 i = 2; i <= N; i++) if (isp[i]) primes[nprimes++] = i;
}
static void alloc_all(u32 PMAX) {
    for (int i = 0; i < NQ; i++) init_mod(&MQ[i], QS[i], GS[i]);
    u32 sz = 1; while (sz < PMAX) sz <<= 1;  /* n2 <= 2^ceil(log2 L) * ... <= sz */
    for (int i = 0; i < NQ; i++) { Gt[i] = malloc(sizeof(u32) * sz); T2[i] = malloc(sizeof(u32) * sz); }
    E = malloc(sizeof(u64) * sz);
    fact = malloc(sizeof(u64) * (PMAX + 2)); ifact = malloc(sizeof(u64) * (PMAX + 2));
    Aser = malloc(sizeof(u64) * (PMAX + 2)); Cser = malloc(sizeof(u64) * (PMAX + 2));
    B = malloc(sizeof(u64) * (PMAX + 2));
}

int main(int argc, char **argv) {
    if (argc >= 3 && !strcmp(argv[1], "-dump")) {
        u32 p = atoi(argv[2]), NM = atoi(argv[3]);
        sieve(p + 10); alloc_all(p + 10); bern_mod_p2(p);
        u64 m = (u64)p * p, pr = 1, S = 0;     /* pr = k# */
        for (u32 n = 0; n <= NM && n <= p - 1; n++) {
            u64 prn = (n >= 2 && isp[n]) ? mulm(pr, n, m) : pr;   /* n# */
            printf("%u %llu %llu\n", n, (unsigned long long)mulm(prn, S, m), (unsigned long long)m);
            if (n >= 2 && isp[n]) pr = prn;
            /* S_{n+1} = S_n + n# B_n */
            if (n <= p - 2) S = (S + mulm(pr, B[n], m)) % m;
        }
        return 0;
    }
    if (argc >= 3 && !strcmp(argv[1], "-bern")) {
        u32 p = atoi(argv[2]); sieve(p + 10); alloc_all(p + 10); bern_mod_p2(p);
        for (int i = 3; i < argc; i++) { u32 k = atoi(argv[i]); printf("%u %llu\n", k, (unsigned long long)B[k]); }
        return 0;
    }
    if (argc < 3) { fprintf(stderr, "usage: bsearch P0 P1 [stride offset]\n"); return 1; }
    u32 P0 = atoi(argv[1]), P1 = atoi(argv[2]);
    u32 stride = argc > 3 ? atoi(argv[3]) : 1, off = argc > 4 ? atoi(argv[4]) : 0;
    {   /* CRT safety: kept coefficients are sums of at most kmax terms < m^2, kmax = largest power of 2 below L */
        long double Q = (long double)QS[0] * QS[1] * QS[2], m = (long double)P1 * P1;
        u32 L = (P1 - 1) / 2, kmax = 1; while (2 * kmax < L) kmax *= 2;
        if ((long double)kmax * m * m >= Q) { fprintf(stderr, "p too large for 3-prime CRT bound\n"); return 1; }
    }
    if (P0 < 5) P0 = 5;
    sieve(P1 + 10); alloc_all(P1 + 10);
    clock_t t0 = clock();
    u64 nproc = 0, cnt_modp = 0, cnt_vals = 0; double wsum = 0;
    u64 cnt_modp66 = 0;
    u32 idx = 0, lastp = 0;
    for (u32 ii = 0; ii < nprimes; ii++) {
        u32 p = primes[ii]; if (p < P0) continue; if (p > P1) break;
        if ((idx++) % stride != off) continue;
        bern_mod_p2(p);
        u64 m = (u64)p * p, pr = 1, S = 0;
        for (u32 k = 0; k <= p - 2; k++) {       /* S_{k+1} = S_k + k# B_k */
            if (k >= 2 && isp[k]) pr = mulm(pr, k, m);
            if (B[k] == 0) continue;               /* odd k >= 3: S unchanged */
            S += mulm(pr, B[k], m); if (S >= m) S -= m;
            u32 n = k + 1;                         /* new value a(n) (also = a(n+1) if n+1 composite) */
            cnt_vals++;
            if (S % p == 0) cnt_modp++;
            if (S == 0) { printf("HIT A403965 n=%u p=%u (S_n == 0 mod p^2)\n", n, p); fflush(stdout); }
            if (n >= 2) {
                u64 S66 = S + 1; if (S66 == m) S66 = 0;
                if (S66 % p == 0) cnt_modp66++;
                if (S66 == 0) { printf("HIT A403966 n=%u p=%u\n", n, p); fflush(stdout); }
            }
        }
        wsum += (double)((p - 1) / 2) / ((double)p * p);
        nproc++; lastp = p;
        if (nproc % 200 == 0) {
            printf("progress p=%u primes=%llu vals=%llu modp0=%llu modp0_66=%llu sum(vals/p^2)=%.5f cpu=%.1fs\n", p,
                   (unsigned long long)nproc, (unsigned long long)cnt_vals, (unsigned long long)cnt_modp,
                   (unsigned long long)cnt_modp66, wsum, (double)(clock() - t0) / CLOCKS_PER_SEC);
            fflush(stdout);
        }
    }
    printf("DONE P0=%u P1=%u stride=%u off=%u primes=%llu lastp=%u vals=%llu modp0=%llu modp0_66=%llu sum=%.5f cpu=%.1fs\n",
           P0, P1, stride, off, (unsigned long long)nproc, lastp, (unsigned long long)cnt_vals,
           (unsigned long long)cnt_modp, (unsigned long long)cnt_modp66, wsum, (double)(clock() - t0) / CLOCKS_PER_SEC);
    return 0;
}
