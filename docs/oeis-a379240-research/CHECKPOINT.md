# CHECKPOINT: A379240 (paused 27 Dec 2026 on the user's request)

## Status
No counterexample found. No candidate pair, and no "near miss" that satisfies all three conditions.
The real conjecture is still open. (Epoch's 56/60 "disproof" used a wrong A376418. With the real definition,
c(56) = 14 and c(60) = 15. This is now proved in Lean: lean/Epoch5660.lean.)

## Structural results (paper proofs in NOTES.md, not formalized)
1. gcd(n, n') = n / ∏_{p|n, p∤e_p} p.
2. Exact reduction: any counterexample has the form x = Mα, y = Mβ, with M ∈ A100716, α ≠ β coprime squarefree > 1,
   and every p | αβ either coprime to M or with p | v_p(M). Conditions: (i) L(M) = (β'−α')/(α−β) and
   (ii) M(α−β) = R(Mα) − R(Mβ).
3. (ii) needs a primorial-base carry triggered by α or β. Position 2 never carries.
4. Rigidity: the carry core of M plus the choice of carrying primes forces α and β. The carry-free part of M is then
   forced by (i), and must satisfy 0 ≤ t < ω(den t).
5. Heuristic obstruction: r ≈ μ·(L(β)−L(α))·const with μ = M/R(M), but r must be about log μ. Needs a Diophantine
   near-coincidence L(α) ≈ L(β) to precision L(M)/μ. The expected number of counterexamples looks finite and small,
   and is dominated by the small cores, which have all been searched.

## Constructions tried and why they failed
- Single-prime scaling (A399369 style, x = u1·q^e, y = u2·q^e): gcd(uC, (uC)') = (C/b)·g(u), so it needs g(u1) = g(u2).
  This is subsumed by Lemma 2 (the scaling factor is part of M_f).
- Multi-prime scaling C = ∏ q_i^{e_i}: same gcd obstruction, and C'/C has a squarefree denominator with integer part 0.
  Subsumed by Lemma 6.
- Exponents e ≥ q in the multiplier: these carry, change μ, and break c-equality unless built into the core.
- Structured search over all carry cores (primes ≤ 13, core ≤ 10^9; primes ≤ 17, core ≤ 10^12; primes ≤ 23,
  core ≤ 10^18, partial: 6.78M of the cores enumerated before the pause) and all splits into carrying primes:
  860+ (ii)-solutions. t < 0 for the (21,43) family. t ∈ [3.2, 4.1] for (267,277), but with a touched denominator.
  Every other solution has t ≥ 61, and most have t ~ 0.1–0.5·μ (up to 10^8). Zero solutions passed the t test.
- Brute force: all n ≤ 5·10^5 bucketed by (c, gcd). Only the cofactor types (21,43) and (267,277) occur, matching the
  structured search, which validates its completeness in that range.

## Files
- karlib.py: exact library (c by carries and by A276085/A276086, factoring, derivative).
  check_bfile.py: both c routes match all 65,537 b-file terms. The gcd closed form holds for n ≤ 2·10^5.
- search2.py `<log10 bound> <max prime> <logfile>`: structured search (the main tool).
  search2_all.py logs every (ii)-solution. search_struct.py is an earlier version. explore1.py, brute_cg.py `<N>`.
- logs/: s2_12_17.txt, all_12_17.txt (complete), s2_18_23.txt (partial, stopped at 6.78M cores, 393 s).
- data/b376418.txt: OEIS b-file.
- To resume: `python3 search2.py 18 23 logs/s2_18_23_full.txt` (about 40 min, 1 core). Before going further,
  add a cap on Pollard rho iterations (α, β up to 10^36 can stall factor()), widen T beyond 10 primes, and raise
  the allowed-prime list above PR[:40].

## Lean state (Lean 4.38.0-rc2 + Mathlib; compiled with the leanproofs project)
- lean/Spec.lean: corrected spec. A376418 = n − A276086(A276085(n)) via primorial base, the A100716 predicate,
  `Conjecture : Prop`, and a computable mirror tested by #eval: n = 1..36 matches the OEIS data (true), and
  (c(56), c(60)) = (14, 15). COMPILES. No theorems in it.
- lean/Epoch5660.lean: proves `A376418 56 = 14`, `A376418 60 = 15`, and `epoch_pair_fails`, using the
  noncomputable spec definitions. COMPILES, no sorry. Axioms: propext, Classical.choice, Quot.sound. No native_decide.
- Not formalized: Lemmas 1–6.

## What a complete compiled Lean result would still need
- Disproof: first a counterexample, which needs new mathematics or luck (the heuristics argue against one). If one were
  found, its numbers would probably be huge, so the Lean proof would need a lemma on how R/A276085 behave under
  multiplication by coprime, carry-free factors, plus Lemma-1-style gcd lemmas. Estimate: days of Lean work.
- Proof of the conjecture: would have to rule out the coincidences L(α) ≈ L(β) forced by Lemma 5 in every case.
  I see no route to that. It looks like a genuinely hard Diophantine problem. Odds of a complete proof in Lean: < 2%.
- Most realistic Lean output: formalize Lemmas 1–3 (gcd closed form, reduction, α,β > 1). That is moderate work,
  maybe 1–2 days of iterations.
