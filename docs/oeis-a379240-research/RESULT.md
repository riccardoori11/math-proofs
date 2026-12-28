# RESULT: A379240 (paused)

**No counterexample found.** The conjecture remains open. See CHECKPOINT.md for the full state and NOTES.md for the
proofs of the structural lemmas.

Main structural finding: every counterexample must be x = Mα, y = Mβ, with α, β coprime squarefree > 1, satisfying
L(M) = (β'−α')/(α−β) and M(α−β) = R(Mα) − R(Mβ). The carry core of M forces α, β and the rest of M. This rules out all
the scaling-type constructions, and a counterexample would need a near-coincidence L(α) ≈ L(β) to precision about
log μ / μ, with μ = M/R(M).

Search: carry cores up to 10^12 (primes ≤ 17) completely; up to 10^18 (primes ≤ 23) partially. Brute force on all
n ≤ 5·10^5. Result: no solutions.

Lean: lean/Spec.lean (corrected spec, tested against the OEIS data) and lean/Epoch5660.lean (proves that Epoch's 56/60
pair has c = 14 vs 15, so it is not a counterexample) both compile with no sorry, using only the standard axioms.
The lemmas in NOTES.md are not formalized.
