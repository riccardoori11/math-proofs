# Math proofs

Repo for math proofs: attempts to settle open problems from the OEIS, with machine-checked Lean 4 proofs where possible.

This is AI-assisted work, done with Claude (Anthropic) and Codex (OpenAI). Nothing here has been peer reviewed. Every claim below says what is proven in Lean and what is only computed.

## Main result: baseless numbers (OEIS A334916)

Read the digits of n in base b from left to right, starting from v = 0. For each digit x, set v ← (v + x)·x. If the final v equals n > 1, then n is **baseless** in base b. For example, 8385 = ((((8)·8+3)·3+8)·8+5)·5 in base 10.

[A334916](https://oeis.org/A334916) asks whether any base other than 6 and 10 has exactly one baseless number.

**Answer: yes. Base 38 has exactly one, 324224 (digits 5, 34, 20, 8), and 38 is the smallest such base.**

| Claim | Status |
|---|---|
| Bases 6 and 10 have exactly one baseless number (160 and 8385) | Proven in Lean, kernel-checked |
| No other base from 2 to 37 has exactly one | Proven in Lean, kernel-checked |
| Base 38 has only 324224, and 38 is the least such base | Lean proves this assuming 137 finite checks pass. The checks run as compiled Lean code. Three separate exhaustive searches also agree, one of them written independently with exact integers throughout |

Lean proofs use only the standard axioms: no `sorry` and no `native_decide`. The step that is not kernel-checked is the compiled run of the 137 finite checks.

## Layout

| Path | Contents |
|---|---|
| `leanproofs/Leanproofs/Baseless/` | Frozen spec (`Spec.lean`), bound lemmas, verified search, proofs for bases 6 and 10 |
| `baseless/pattern/` | Product-bound method, base-38 reduction (`FastProof.lean`), classification of bases 2–37, data (`complete.csv`), reproduction guide (`README.md`, `PROOF_GUIDE.md`) |
| `baseless/claude_check/` | Independent exact checker (`indep.c`) and its run logs |
| `baseless/ALL_LISTS.txt` | Complete lists of baseless numbers for bases 2–29 |
| `reports/` | Drafts: OEIS submission notes and the A379240 misformalization report |
| `A403965/`, `A403632/`, `A379240/` | Other targets, paused with checkpoints |
| `SHORTLIST.md`, `HANDOFF.md` | Target shortlist and session handoff notes |

## Rebuild

```bash
cd leanproofs
lake exe cache get                                   # Mathlib cache, several GB
lake build Leanproofs.Baseless.Final                 # bases 6 and 10
lake env python3 ../baseless/pattern/lean_check.py   # all 15 modules, with axiom report
```

The search programs and how to rerun each check are described in `baseless/pattern/README.md`.

## Other output

- Filed [epoch-research/LeanOpenProblems#87](https://github.com/epoch-research/LeanOpenProblems/issues/87). The benchmark's A379240 "disproof" relies on a misdefined A376418.
