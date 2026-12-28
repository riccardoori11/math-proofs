# History

## 28 December 2026

- Restructured the repository into `results/`, `lean/` and `docs/`. All Lean proofs now build as one `Conjectures` library, and `ProofAudit` checks their axioms.

## 27 December 2026

- **A334916 answered.** Base 38 has exactly one baseless number, 324224, and 38 is the least base other than 6 and 10 with this property. Codex found it and formalized it. Claude verified it independently:
  - a separate exact search agrees on every base from 3 to 38;
  - all Lean modules were rebuilt from source;
  - the last 20 of the 137 compiled checks were run.
- Filed [epoch-research/LeanOpenProblems#87](https://github.com/epoch-research/LeanOpenProblems/issues/87): the benchmark's A379240 "disproof" uses a misdefined A376418.
- Shortlisted open OEIS conjectures. Searched A403965, A403632 and A379240, then paused them with checkpoints.
