# CHECKPOINT: baseless numbers (OEIS A334916). Paused on request.

## Problem
Find a base b >= 14 with exactly one baseless number (f_b(a) = a, where v=0; for each digit x: v=(v+x)*x).

## What is done
- `bl.c` (C, compiled as `bl`) is an exhaustive search. Its pruning is provably valid and it has no unproved `break`:
  1. Exact digit-count bound dmax, computed with exact integers in `run.py`. dmax is the largest d with sum_{j=2}^{d+1}(b-1)^j >= (b^d-1)/(b-1). Once the inequality fails at some d >= 3 it fails for every larger d.
  2. Zero digits are impossible. Proof: if a_k is the last zero, f(a) = f(suffix of length m <= d-2) <= (b-1)^2((b-1)^m-1)/(b-2) < b^{m+1} <= b^{d-1} <= a. For m >= 1 this uses (b-1)^3 < b^2(b-2), and m = 0 gives f = 0.
  3. Two-sided interval pruning. f and the value are both nondecreasing in every digit, since both are polynomials with nonnegative coefficients. A branch is pruned when [min f, max f] and [min value, max value] are disjoint by a relative margin of 1e-15. That margin is far larger than the long-double rounding error (at most ~(4d+10)*2^-64).
  4. Digit-product pruning. f = F*P + g, where P is the product of the remaining m digits and P <= g <= P*(m+b-2). So P lies in a narrow interval, and the branch is pruned if no product of m digits from [1,b-1] falls in it. The exact sorted product sets S_m are kept as 128-bit integers for m <= M0. For M0 < m <= 2*M0 the test splits P = x*y with x in S_j and y in S_M0, and it gives up conservatively after CAP x values.
  5. The last t (5 or 6) digits are handled by meet-in-the-middle with a suffix table of (P, D = f - value), using the exact equation V*b^t - F*P = D looked up mod 2^64. Every hit is then checked exactly with Python big integers in `run.py`.
- `check.py` is an independent pure-Python checker: exact integers, no floats, no suffix tables, and a cruder bound g <= P*m*(b-1).

## Settled bases (complete lists, every candidate covered)
Validation: b = 4..13 reproduce the published lists exactly, with both `bl` and `check.py` (check.py has been run on b = 4..14).

| b | count | baseless numbers |
|---|---|---|
| 14 | 6 | 32, 261, 339, 679, 705, 1813 (check.py agrees) |
| 15 | 7 | 1656, 7872, 226061, 340300, 386528, 8989990, 488982340 |
| 16 | 6 | 20, 52, 845, 1204, 1491, 6253 |
| 17 | 2 | 721, 12384 |
| 18 | 2 | 25215, 819708 (25215 matches the MSE "smallest example") |
| 19 | 5 | 80, 117, 1536, 47089, 252840 |

Raw lines are in `results.txt`; per-base logs are in `logs/bN.log`. Earlier code versions (bl_v1..v4.c) gave the same lists for b <= 18 (see `results_v1_v3.txt`).
- b=20 and b=21 were stopped mid-run during the pause and are NOT settled.
- **No base in 14..19 has exactly one baseless number.** So far this is a null result.

## Lean status
- No Lean files have been written. The Lean deliverable was required only if a unique base turned up, and none has.

## How to resume
```
cd /home/riccardo/MATH_DISCOVERIES/baseless
gcc -O2 -march=native -o bl bl.c          # if needed
SBUDGET=20000000 python3 run.py 20        # one base; appends to results.txt
nohup ./loop.sh 20 80 20000000 > logs/loop20.out 2>&1 &   # bases 20..80, 900 s cap each
python3 check.py B 14                     # independent confirmation (fast up to b~14-15)
```
Costs: b=19 took 13 s. Node growth is now about x2 per base (it was x10 before the product pruning), so b = 20..30 looks feasible within the budget.

## What a complete compiled Lean proof would still need (honest estimate)
For a hypothetical unique base b:
1. Spec: `f` via List.foldl over `Nat.digits b a` (reversed, since Mathlib stores digits little-endian). Then the statement `{a | 1 < a ∧ f b a = a} = {a0}`. This part is easy.
2. Lemmas to prove by hand, which is moderate work: (i) zero digits are impossible; (ii) the length bound d <= dmax (geometric-sum inequality); (iii) monotonicity of f in each digit; (iv) the affine composition f(prefix ++ s) = F*prod(s) + f(s).
3. Exhaustiveness is the hard part. dmax is about 100 for b around 20, so brute force over all numbers is impossible. Lean would need a verified version of the pruned search: a `Bool` DFS together with a soundness theorem saying that every pruned branch contains no solution. The product-set pruning also needs a certified S_m (several million entries). With `decide` this is infeasible. It is realistic only with `native_decide`, which brings in `Lean.ofReduceBool` and must be flagged, or with a proof-producing certificate checker. My estimate is several days of Lean work. Odds of a finished, sorry-free, kernel-only (no native_decide) proof: low (<15%). With native_decide: moderate (~40-50%), and conditional on a unique base existing at all.
