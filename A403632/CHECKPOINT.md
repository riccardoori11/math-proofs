# A403632 checkpoint (paused 2026-12-27 at the user's request)

Problem: k with psi(k) = phi(sigma(k)). Conjecture: k = m^2, m squarefree, every p | m has
S_p := p^2+p+1 prime. Notation: k = m^2, m = prod p^{a_p}, S_p = sigma(p^{2a_p}),
D_p = sigma(p^{2a_p-2}) (D_p = 1 if a_p = 1), N = sigma(k) = prod S_p,
psi(p^{2a}) = p^{2a-1}(p+1) = S_p - D_p. The equation is phi(N) = prod_p (S_p - D_p),
equivalently  prod_p (1 - D_p/S_p) = prod_{q | N} (1 - 1/q).

No background processes of mine are running. Every computation so far ran in the foreground and finished.
(The python processes `search2.py` and `run.py` on this machine belong to other agents, not this one.)

## Status

(a) "if" direction (m squarefree, all S_p prime => m^2 is a term). The OEIS entry proves it,
    and I re-checked the proof on paper: sigma(m^2) = prod S_p is a product of distinct primes,
    because p -> p^2+p+1 is injective. It is NOT in Lean yet.

(b) "only if" direction (converse): OPEN. It is not proven in general, and not even in the squarefree case.

(c) Lemmas:

| # | Statement | Status |
|---|-----------|--------|
| L0 | Every term is a square | OEIS entry, paper proof; not in Lean |
| L1 | Prime powers m = p^a (Thm 4 of the preprint) | preprint, paper proof; not in Lean |
| L2 | Descent: if P = max prime, P exactly divides m, and S_P is prime, then m/P is a solution (Thm 5 of the preprint) | preprint; not in Lean |
| L3 | If m is squarefree, then 3 does not divide N (Thm 6a of the preprint; my own elementary bound: sum_{p|m} 1/S_p <= 1/7+1/13+1/31+1/57+1/20 < 1/3, so prod(1-1/S_p) > 2/3 >= phi(N)/N whenever 3 divides N) | proven on paper |
| L4 | **Reduced equation (NEW, any m).** Let A_pr = {p : a_p = 1, S_p prime}, Z = {S_p : p in A_pr}, A' = the other primes of m, N' = prod_{A'} S_p, Y = primes of N' not in Z. Then the equation is equivalent to prod_{q in Y}(1-1/q) = prod_{p in A'}(1 - D_p/S_p), and in integers to N'_Z * phi(N'_Y) = prod_{A'} psi(p^{2a_p}). Proof: phi(N) = prod_{q in Z} q^{v_q(N)-1}(q-1) * phi(N_Y); here q-1 = S_p - 1 = psi(p^2) cancels, and v_q(N) - 1 = v_q(N'). Conjecture <=> A' is empty in every solution. | proven on paper |
| L5 | **Allocation inequality (NEW).** For a prime y and reals x_i >= 0 with sum x_i <= 1/y: 1 - 1/y <= prod(1 - x_i), strictly if some x_i < 1/y or the family is empty. (Uses prod(1-x_i) >= 1 - sum x_i.) | proven on paper |
| L6 | **Load bound (NEW, squarefree).** Let m be squarefree, y a prime of N, and y not in Z. Then sum over p | m with y | S_p, S_p composite, of y/S_p is < 2/7 + 4/y <= 6/7. Proof: y = 1 mod 3 (L3), so x^2+x+1 = 0 mod y has exactly 2 roots r1, r2 in (0, y). For p < y we need p in {r1, r2}, and then S_p = y*c with c > 1 and every prime of c >= 7, so c >= 7. For p > y in class r we have p = r + n*y, n >= 1, so y/S_p < 1/(n^2 y), and sum 1/n^2 <= 2. | proven on paper |
| L7 | **Theorem S (NEW).** Let m be squarefree with m^2 a term. Then either every S_p is prime (and m conforms), or some p | m is "stuck": S_p is composite and EVERY prime factor of S_p lies in Z, i.e. S_p = prod S_{p_i}^{e_i} with p_i | m and S_{p_i} prime. Proof: if no p is stuck, give each p in A' a prime y_p | S_p, y_p not in Z. By L6 every y in Y gets load < 1. By L5, prod_Y(1-1/q) < prod_{A'}(1-1/S_p) strictly, which contradicts L4. Strengthening: the stuck primes can also be put on any y in Y with spare capacity, so a counterexample also needs min Y > 1/(7 * sum_{stuck} 1/S_p). Also N'_Z divides prod_{A'}(p+1), since Z primes are coprime to m. If no C (composite, non-stuck) prime exists, we get an immediate contradiction: prod_{Z} q^{v-1} = prod_{stuck} p(p+1) is impossible. | proven on paper; must still be re-read adversarially |
| L8 | Computation (code/stuck.c, output code/stuck_1e8.txt): among primes p <= 10^8 with p = 5 mod 6, the ONLY p with S_p composite and all prime factors of the form S_r (r prime, S_r prime) is **p = 191: S_191 = 36673 = 7 * 13^2 * 31 = S_2 * S_3^2 * S_5**. So a squarefree counterexample with all primes <= 10^8 must contain 2, 3, 5 and 191. | computed (C, Miller-Rabin deterministic below 3.3e24) |
| L9 | Matching criterion (NEW, any m): if there is an injection p -> q_p from primes of m to distinct primes of N with q_p <= T_p := S_p/D_p, then m conforms. For a_p >= 2, T_p lies in (p^2, p^2+1). | proven on paper (simple) |

Not yet done: the numerical test of Theorem S. The script was drafted but never run; its logic is
"random squarefree m from {2,3} and primes = 2 mod 3; if no stuck p and some S_p is composite, assert phi(N) < psi".

## Exact remaining gap
1. Squarefree case: rule out stuck configurations. We need a p with S_p = prod_i S_{p_i}^{e_i}
   (an S-unit-type Diophantine coincidence; 191 is a real instance), together with min Y large and N'_Z | prod_{A'}(p+1).
   This probably needs Diophantine input beyond elementary arguments. Ljunggren's theorem handles only the single-prime case S_p = S_{p_1}^e.
2. Non-squarefree case (some a_p >= 2): the demand D_p/S_p is about 1/p^2, but sigma(p^{2a}) can have all its prime factors > p^2.
   Also 3 | N is possible when 4 | m, and the load bound L6 fails. The preprint does only m = p^a. No general argument is known yet.

## What the preprint (Zenodo 10.5281/zenodo.25582938) already covers
Prime powers (Thm 4), descent on the largest prime (Thm 5), and Thm 6:
3 | N => 4 | m, and squarefree solutions have all p = 3 or p = 2 mod 3. It states that the conjecture is not settled.
The live OEIS entry and DataCite (checked 2026-12-27) show no newer claims.

## Lean
No Lean files have been written yet; nothing compiles yet. Plan: lean/Spec.lean (psi via factorization,
Nat.totient, sigma 1, statement plus a decide-check against the b-file), and lean/Proof.lean (the "if" direction,
L4, L5, L6, Theorem S, with sorry only for clearly labelled steps). Compile command from the coordinator:
cd /home/riccardo/MATH_DISCOVERIES/leanproofs && PATH=$HOME/.elan/bin:$PATH lake env lean /abs/path/File.lean

## How to resume
1. Run the numerical test of Theorem S (above) and re-read L4, L6 and L7 adversarially.
2. Write RESULT.md with the full prose proofs of L3-L7 and L9.
3. Lean: the "if" direction and L4/L5 are the most tractable. L6 needs roots of x^2+x+1 mod y plus tail sums, which is harder.
4. Optional: extend L8 beyond 10^8 (needs a hash- or segment-based sieve because of memory), and attack stuck configurations containing 191.
