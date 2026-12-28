# Target shortlist (checked 27 December 2026)

Four small conjectures that look open, plus one stretch goal. "Open" means: no resolution in the live OEIS entry, its revision notes, the DataCite/Zenodo preprint registry, GitHub issues/repositories, or the Left to Solve tracker, as of today. This is a screen, not a guarantee. Re-check right before you publish anything, because this area moves in days.

## 1. A403965: is every term squarefree? (disprove by computer search)

- **Statement.** a(n) = n# · Σ_{k=0}^{n−1} k# · B_k(0), where k# is the primorial. Conjecture (Peter Luschny, 20 Dec 2026): a(n) is squarefree for n ≥ 1. <https://oeis.org/A403965>
- **Why it is a good target.** Its twin A403966 (same sum with B_k(1)) was disproved on 26 Dec 2026: 1709² divides the term at n = 1589 ([Zenodo 10.5281/zenodo.25661838](https://doi.org/10.5281/zenodo.25661838)). That paper says A403965 "remains open". A heuristic count suggests square factors keep turning up, but rarely.
- **Already searched.** n ≤ 4000 with all primes p ≤ 150,000, with no witness for A403965 ([their search log](https://github.com/sarveshkapre/discoveries/tree/7c4d24b5b10a6e209d4bd85325d215f6216a8c70/solves/bernoulli-square/checks)). Every prime factor of a(n) is larger than n (stated in the entry).
- **How to attack.** Push n past 4000, or p past 150,000, working modulo p² so you never handle the huge integers. Write it in C (`gcc` is installed).
- **My check.** `scripts/bern.py` reproduces the OEIS terms for n ≤ 260, and finds no p² | a(n) for p ≤ 20,000 in that range.

## 2. A334916: is there another base with exactly one "baseless number"? (computer search)

- **Statement.** A number is baseless in base b if feeding its digits back in, multiplying by each digit instead of by b, returns the number. Example: 8385 = ((((8)8+3)3+8)8+5)5. Bases 6 and 10 each have exactly one. Open question in the entry: does any other base? <https://oeis.org/A334916>
- **Known.** Complete lists exist for bases ≤ 13 ([Math StackExchange 3658214](https://math.stackexchange.com/q/3658214)), and in those only 6 and 10 have exactly one. A 2026 update there found some example in every base ≤ 1300 except 107. It did not list them all, so uniqueness is unchecked above 13.
- **How to attack.** Search bases 14, 15, … exhaustively with digit-prefix pruning, in C. Base 13 took about an hour with the original naive code.
- **My check.** `scripts/baseless.py` reproduces the published complete lists for bases 4–10 exactly (base 10 takes 7 s in Python).
- **Not found** on Left to Solve, DataCite or GitHub.

## 3. A403632: describe every k with ψ(k) = φ(σ(k)) (a proof)

- **Statement.** Conjecture (13 Dec 2026): the solutions are exactly k = m² with m squarefree and p² + p + 1 prime for every prime p | m. The entry already proves that every solution is a perfect square, and that these squares are solutions. <https://oeis.org/A403632>
- **Known.** Checked to k ≤ 10¹⁴ by the proposer. A partial result ([Zenodo 10.5281/zenodo.25582938](https://doi.org/10.5281/zenodo.25582938), 23 Dec) proves it for prime powers, reduces it to a statement about the largest prime factor, and finds no counterexample up to 10¹⁸. It says plainly that the conjecture is not settled.
- **How to attack.** Elementary number theory on σ(m²) = Π σ(p^{2e}). Start from the reduction in that preprint.
- **My check.** `scripts/psi.py`: up to 3·10⁶ the characterization holds and matches the b-file (112 terms).

## 4. A379240: find two distinct numbers x, y that share all three of these values (disprove by construction)

- **Statement.** Are there x ≠ y, each divisible by p^p for some prime p, with the same arithmetic derivative x′, the same gcd(x, x′), and the same A376418 value? Karttunen conjectures not. <https://oeis.org/A379240>
- **Why interesting.** The weaker Conjecture 2 of A399369 fell in Nov 2026 to a scaling trick: j = 1024·241⁶⁷ and k = 3916·241⁶⁷ ([repo](https://github.com/257-1807/oeis-a399369)). That pair fails only the gcd condition (gcds 1024·241⁶⁶ versus 4·241⁶⁶). A similar construction with one more degree of freedom might work. Epoch's August "disproof" was wrong: it misread A376418.
- **Benchmark trap (found 27 Dec).** Epoch's LeanOpenProblems-results marks `A379240_conjecture_equality` as disproved (runs oeis-full-50usd-ant/gdm/oai and oeis-open-full-gemini31pro; witness 56 and 60). Its Spec defines A376418 as #{k ≥ 1 : k^k | n}, but the real A376418 is n − A276086(A276085(n)) (primorial base: 0,0,0,1,0,0,0,2,…). So that Lean disproof refutes a misformalized statement. The real conjecture is still open (rechecked: the correct transforms agree for n ≤ 20000). Report filed 27 Dec as https://github.com/epoch-research/LeanOpenProblems/issues/87 (draft: docs/oeis-a379240-research/MISFORMALIZATION.md).
- **Caveat.** Crowded. On [Left to Solve](https://lefttosolve.com/p/oeis-a379240) at least 10 people took it on and handed it back, 7 of their notes saying "dead end".
- **My check.** `scripts/kar.py`: below 60,000 the only pair with equal A376418 and equal derivative is (16, 28), matching the entry.

## Stretch: A403639, an exact formula for Erdős Problem 635 with t = 2

- a(n) = ⌈n/2⌉ + ⌈⌊log₂ n⌋/2⌉, checked for n ≤ 10,000 and proved in Lean for that range. Erdős's asymptotic question is answered, but Tao says the precision this needs is "well beyond" known methods. <https://oeis.org/A403639>, <https://www.erdosproblems.com/635>

## Ruled out while screening (already settled or claimed)

A284852 (proved true), A380275 (proved), A370092 (proved), A060957 (disproved), A399369 Conjecture 2 (disproved), A403966 (disproved), A402918, A401850, A403651 (claimed proofs), most Kimberling bound conjectures (A284365 fails at n = 8,933,313), and about 50 OEIS Open "resolutions" that only beat a wrongly formalized statement.

## Rule: proofs in Lean

The user wants every proof or disproof delivered as Lean 4 + Mathlib source: a `Spec.lean` (definitions plus statement, checked against OEIS b-file terms by a computable test) and a `Proof.lean` or `Disproof.lean` with no `sorry`. Any `native_decide` gets flagged. Lean 4 v4.38.0-rc2 + Mathlib are installed (27 Dec) in `leanproofs/`; compile with `cd leanproofs && PATH=$HOME/.elan/bin:$PATH lake env lean /abs/File.lean`.

## Lessons from the screen

- Fresh OEIS entries get attacked by AI agents within days. Search DataCite (`api.datacite.org/dois?query=A______`), GitHub issues and Left to Solve before starting.
- A Lean proof only checks the formal statement. Compare it word for word with the OEIS text.
- Example: the benchmark's A379240 "disproof" passed Lean only because its Spec misdefined A376418. Always test a Spec's helper definitions against OEIS data.

## Status, 27 Dec: first round paused, swarm on A334916

- A403965: no p² for any prime p ≤ 257,903. Paused, see A403965/CHECKPOINT.md.
- A403632: paper-only reduction (not yet re-read adversarially), "only if" direction still open. Paused, see A403632/CHECKPOINT.md.
- A379240: no counterexample; corrected Lean Spec, and Epoch's 56/60 pair refuted in Lean (recompiled, standard axioms only). Paused, see A379240/CHECKPOINT.md.
- **A334916 (active).** Bases 14–19 have 6, 7, 6, 2, 2, 5 baseless numbers, so none is unique. Search of bases 20–30 running (900 s cap per base). Lean files in leanproofs/Leanproofs/Baseless/: Spec.lean (frozen), Lemmas.lean DONE (digits_pos, len_le_dmax; standard axioms only, rebuilt by me), Checker.lean (being written).
- Base 20: 4 baseless numbers (45, 1026, 2245, 29030), 308 s, 34M nodes (base 19: 255k). Search cost jumps sharply here.

## A334916 results (27 Dec, overnight)

- **Finished Lean proof** (compiles, no sorry, no native_decide, standard axioms only): `Baseless.uniqueBase_ten` and `uniqueBase_six` in leanproofs/Leanproofs/Baseless/Final.lean. 8385 is the only baseless number in base 10, and 160 the only one in base 6. This was already known (MSE/OEIS), so it is a formal verification, not new math.
- `conjecture_of_search`: if `search b (dmax b) = [a₀]` for some b ≥ 3, b ≠ 6, 10, then the conjecture holds. One successful search is all that remains.
- Complete counts: b=21..28 are 7, 7, 2, 2, 3, 10, 5, 6. Minimums match the OEIS b-file, and a brute-force check below 10^6 agrees for every base. No unique base in 4..28 apart from 6 and 10.
- Overnight: bases 29–60 with the compiled Lean search (cands_native; same `cands` as Checker.lean), 7 GB memory cap, output in baseless/results_lean.txt.
- Open issue for a large base: `decide +kernel` runs out of memory at about base 12, and native_decide needs `trustEvalAsAxioms` (the user must decide whether to trust the compiler).
