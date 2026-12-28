# A403965 square-factor search: checkpoint (paused 27 Dec 2026 at the user's request)

## Status
- **No witness found.** No (n, p) with p^2 | A403965(n) anywhere in the region searched.
- The search was **paused**: both workers were stopped by PID (344952, 344954) partway through their run.

## Exact coverage (complete, every n)
- **All primes 5 <= p <= 257,903, and every n with 1 <= n < p.** That is the full set of (n, p) that can matter for these primes, since gcd(a(n), n#) = 1 means p cannot divide a(n) when n >= p.
  - Primes 5..4999: logs/run_5_5000.txt (also serves as validation).
  - Primes 5001..257,903: two workers alternating through the prime list (stride 2). Worker 0 finished every one of its primes up to 257,903 and worker 1 up to 257,921. Logs: logs/run_5001_379999_s2o0.txt and logs/run_5001_379999_s2o1.txt. A hit would have been printed the moment it was found, and none was printed.
- p = 2 and p = 3 are trivial: for n > 2 every prime factor of a(n) is larger than n.
- **Not yet done:** primes 257,903 < p <= 379,999 (the planned range), and 380k..490k, which the current 3-prime CRT bound allows.

## Heuristic expected number of hits (P(p^2 | value) ~ 1/p^2, summed over distinct values)
- Region newly covered (beyond the earlier PARI screen of n <= 4000, p <= 150,000): **0.150 expected hits**, so a null result had about an 86% prior probability. Running the rest of the range up to 380k would add only about 0.015.
- The heuristic checks out against the data: the count of p | S_n events matches sum(vals/p) (for example 5600 observed against about 5500 expected).

## Validation (all passed)
1. **b-file match:** a(n) mod p^2 for every n <= 450 agrees with the OEIS b-file for p in {5, 7, 11, 13, 101, 457, 461, 1009, 5003, 30011, 100003, 199999, 299993, 379999, 489989} (check_bfile.py).
2. **Faulhaber check:** B_k mod p^2 agrees with an independent computation via sum_{j<p} j^k == p B_k (mod p^3), at large k up to p-3, for p = 1709, 30011, 299993, 379999, 489989 (logs/faulhaber_check.txt). k = 2 is excluded because the identity has an extra B_1 term there.
3. **Known A403966 results reproduced:** the search (B_1 sign flipped, i.e. S_n == -1 mod p^2) finds exactly 7^2 | A403966(5) and **1709^2 | A403966(1589)**, and nothing else, for p < 5000.
4. **Akiyama–Tanigawa check:** an independent O(N^2) table, at_check.c, reproduces the paper's residue A403966(1589) == 806107956 (mod 1709^3). A planned full cross-check of every n < p for p ~ 10^4 to 3*10^4 has not been run yet.

## Method
For each prime p, B_{2j} mod p^2 for all 2j <= p-3 come from one power-series inversion of (sinh t/t)^2 = sum 2^{2j+1} t^{2j}/(2j+2)! in y = t^2. Then t^2/sinh^2 t = sum (1-2j) 4^j B_{2j}/(2j)! t^{2j}. The inversion is a Newton iteration with a 3-prime NTT (Montgomery arithmetic) and CRT back to Z/p^2. Then S_n = sum k# B_k is accumulated mod p^2 and tested for S_n == 0 (A403965) and S_n == -1 (A403966). The cost is O(p log p) per prime: about 0.09 s at p = 150k and about 0.2 s at p = 250k.

## Files
- bsearch.c / bsearch: the search (`./bsearch P0 P1 [stride offset]`, `-dump p N`, `-bern p k...`).
- faulhaber_check.c, at_check.c: the independent checkers. check_bfile.py: the b-file comparison. expected.py: the heuristic.
- data/: the b-files, the reference PARI script and paper (saved as .txt data), and the OEIS entry text.
- logs/: all run logs.

## How to resume
```
cd /home/riccardo/MATH_DISCOVERIES/A403965
nohup ./bsearch 257904 379999 2 0 > logs/run_257904_379999_s2o0.txt 2>&1 &
nohup ./bsearch 257904 379999 2 1 > logs/run_257904_379999_s2o1.txt 2>&1 &
```
This takes about 25–30 min wall time on 2 cores, because the NTT size doubles at p > 262k. Going past 490k would need a 4th NTT prime.

## Lean status
- **No Lean files were written.** Lean is only needed if a witness exists, and none has been found. With nothing to formalize, a "complete compiled Lean disproof" is not possible at present.
- **If a witness (n, p) is found, what would a compiled Lean disproof require?**
  - Spec: A403965 n := ((n.primorial : ℚ) * ∑ k in range n, (k.primorial : ℚ) * bernoulli k).num, or an Int-valued form. Note that Mathlib's `bernoulli` has B_1 = -1/2, which matches B_k(0), and `primorial n` is the product of primes <= n. That makes the A403965 convention the natural one, unlike A403966.
  - The obstacle is checking p^2 | a(n) for n > 4000 inside the kernel. a(n) has on the order of n log n digits (B_4000 alone has about 10^4 digits, and the sum needs all B_k for k < n). Evaluating Mathlib's `bernoulli` (defined by the recursive sum) with `decide` is hopeless, and even `norm_num` would choke.
  - A feasible route is a certificate. Prove in Lean a modular recurrence lemma: B_k mod p^2 is determined by the Akiyama–Tanigawa or binomial recurrence carried out in ZMod (p^2), valid because the denominators are units for k < p-1. Then check the O(n^2) table of ZMod (p^2) values. With n ~ 10^5 that is about 10^10 kernel operations, out of reach for `decide`. It could only run under `native_decide`, which brings in Lean.ofReduceBool and would have to be flagged. The A403966 authors did n = 1589 with an exact certificate. For n > 10^4 a kernel-checked proof would need a cleverer certificate: an exact integer value checked by GMP-backed `Nat` kernel arithmetic, with numbers of about 10^5–10^6 digits, which is possibly feasible with `decide := true` on Nat.mod since the kernel uses GMP for Nat literals. That still requires a proof that the computed integer equals the Spec value, which is the hard, unsolved part.
- **Honest odds of a finished compiled Lean disproof of A403965 from this line of work:** under 5%. Finishing the search gives about a 1.5% further chance of a witness, and a large n would then still make a kernel-checked certificate very hard.
