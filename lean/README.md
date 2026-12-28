# Lean formalizations

Lean 4 `v4.38.0-rc2` with Mathlib. Every proof is in the `Conjectures` library.

| Folder | Result | Main declarations |
|---|---|---|
| [Conjectures/Baseless/](Conjectures/Baseless/) | [Unique baseless numbers, OEIS A334916](../results/oeis-a334916-baseless-numbers/) | `Fast38.exact_result`, `Baseless.Witnesses.small_classification`, `Baseless.uniqueBase_six`, `Baseless.uniqueBase_ten` |

`Conjectures/Baseless/Spec.lean` holds the problem statement: the definitions of baseless numbers and of the conjecture. It has not changed since it was first checked against the OEIS data.

[ProofAudit.lean](ProofAudit.lean) fails the build if a listed declaration depends on any axiom other than `propext`, `Classical.choice` and `Quot.sound`. In particular, it rejects `sorry` and `native_decide`.

## Build

```bash
cd lean
lake exe cache get   # download prebuilt Mathlib
lake build           # Conjectures + ProofAudit
```

The 137 compiled checks for base 38 are not part of `lake build`. They are run by [fast_run.py](../results/oeis-a334916-baseless-numbers/codex/fast_run.py). Its `Fast.lean` is a symlink to `Conjectures/Baseless/Fast.lean`, so it checks the same file.
