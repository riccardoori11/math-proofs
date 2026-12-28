# A379240 working notes (paper proofs; NOT formalized in Lean)

Notation: n' arithmetic derivative, L(n) = n'/n = Σ e_p/p, g(n) = gcd(n, n'),
R(n) = A276086(A276085(n)) (carry definition), c(n) = n − R(n), μ(n) = n/R(n).

## Lemma 1 (gcd closed form)
g(n) = n / K(n), where K(n) = ∏_{p | n, p ∤ e_p(n)} p.
Proof: n' = Σ_q e_q n/q. The q = p term has v_p = e_p − 1 + v_p(e_p); every other term has v_p ≥ e_p.
If p ∤ e_p then v_p(n') = e_p − 1 exactly; if p | e_p then v_p(n') ≥ e_p.
(Checked numerically for n ≤ 2·10^5 in check_bfile.py.)

## Lemma 2 (reduction; necessary and sufficient)
x ≠ y have g(x) = g(y) iff x = Mα, y = Mβ with α, β coprime squarefree, α ≠ β, and every prime p | αβ
has p ∤ M or p | v_p(M). (Take G = g(x) = g(y), a = K(x), b = K(y), d = gcd(a,b), M = G·d, α = a/d, β = b/d.)
Then g(x) = g(y) = g(M), and x ∈ A100716 iff y ∈ A100716 iff M ∈ A100716.
The other two conditions become
  (i)  L(M) = (β' − α')/(α − β)
  (ii) M(α − β) = R(Mα) − R(Mβ).

## Lemma 3: α > 1 and β > 1.
If β = 1, (i) gives M'(α−1) = −Mα' < 0. Same for α.

## Lemma 4 (a carry is necessary)
R(Mα) comes from adding 1 at the primorial-base digit of each p | α. If neither α nor β causes a carry,
R(Mα) = R(M)α and R(Mβ) = R(M)β, so (ii) gives M = R(M), which is impossible for M ∈ A100716.
Carries only shrink: φ(α) := R(Mα)/R(M) ≤ α, with equality iff there is no carry.
Position 2 never carries: 2 ∈ αβ needs v_2(M) even, and then the digit at 2 is 0.
A carry at p ≥ 3 needs digit p − 1 at p. Since v_p(M) ≡ 0 (mod p), that digit must come entirely from the carry
arriving from below, i.e. from large exponents of smaller primes.

## Lemma 5 (rigidity)
Write α = A·P, β = B·Q, where A and B collect the primes at carrying positions. Then (ii) reads
P(μA − φ(A)) = Q(μB − φ(B)), μ = M/R(M). Since gcd(P, Q) = 1, the pair (P, Q) is FORCED:
P/Q = (μB − φ(B))/(μA − φ(A)) in lowest terms. So the carry core of M, together with the choice of A and B,
determines α and β completely.

## Lemma 6 (the free part of M is forced too)
Write M = M_core · M_f, with M_f = ∏ q^{f_q}, 0 < f_q < q, at primes untouched by any carry. Then μ and φ do not
depend on M_f, and (i) says L(M_f) = t := r − L(M_core), with r = (β'−α')/(α−β).
Σ f_q/q has denominator exactly ∏ q, so t must have a squarefree denominator made of untouched primes. Each
f_q ≡ t·D·(D/q)^{-1} (mod q) is then forced, where D = den(t), and the integer part must come out 0. In particular
0 ≤ t < ω(den t). Exponents f ≥ q cannot be used in M_f (they carry and change μ).

## Consequence / heuristic
Expanding: r = [B(μA−φA)L(β) − A(μB−φB)L(α)] / [Bφ(A) − Aφ(B)] ≈ μ·AB(L(β) − L(α))/(Bφ(A) − Aφ(B)).
So r grows like μ = M/R(M), which is exponential in the carried exponents, unless L(α) and L(β) agree to within
about L(M)/μ. What is needed is r = L(M) + t with 0 ≤ t < ω(den t), which is only logarithmic in μ.
Observed: r/μ ∈ [0.05, 0.7] for 35 of the 37 distinct (α,β) found with M_core ≤ 10^12, and r/μ ≫ 1 for the other two.

## Data: (ii)+(gcd) solutions
Brute force over all n ≤ 5·10^5 in A100716, bucketed by (c, g): the only cofactor pairs are (α,β) = (21,43)
(M_core = 16) and (267, 277) (M_core = 2^10 or 2^11, possibly ·5^k). The structured search finds both.
- (21, 43), M_core = 2^4: r = 9/22 < L(16) = 2, so t < 0.
- (267, 277), M_core = 2^10 / 2^11 (·5^k): r = 9.1 and t ∈ [3.2, 4.1], but den(t) ⊂ {2,5}, both touched primes: impossible.
