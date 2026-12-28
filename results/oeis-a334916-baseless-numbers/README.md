# Unique baseless numbers beyond bases 6 and 10 (OEIS A334916)

**Prior work.** [OEIS A334916](https://oeis.org/A334916) (Matej Veselovac, 2020) lists 324224 as the *least* baseless number in base 38. The entry asks whether any base other than 6 and 10 has exactly one baseless number. No answer was found anywhere as of 28 December 2026; see [NOVELTY.md](NOVELTY.md).

**Lean status: verified, with one compiled computation.** `Fast38.exact_result` proves the base-38 statement from one hypothesis: 137 finite Boolean checks all return `true`. Those checks run as compiled Lean code, not in the kernel, and all 137 pass. Everything else is kernel-checked: bases 6 and 10 (`Baseless.uniqueBase_six`, `Baseless.uniqueBase_ten`), the classification of bases 2–37 (`Baseless.Witnesses.small_classification`) and the reduction itself. [ProofAudit](../../lean/ProofAudit.lean) fails the build if any of these depends on `sorry`, `native_decide` or a non-standard axiom.

Read the digits of $n$ in base $b$ from most significant to least, starting from $v=0$. For each digit $x$, set $v \gets (v+x)\,x$. If the final $v$ equals $n>1$, then $n$ is **baseless** in base $b$.

**Theorem.** Base 38 has exactly one baseless number, $324224=(5,34,20,8)_{38}$. Among all bases $b\ge2$ other than 6 and 10, 38 is the least with exactly one. Among bases 2 to 38, exactly 6, 10 and 38 have a unique baseless number.

```lean
theorem Fast38.exact_result (rows : ∀ i : ℕ, i < 137 → region table i = true) :
    (∀ n, IsBaseless 38 n ↔ n = 324224) ∧
    IsLeast {b : ℕ | 1 < b ∧ b ≠ 6 ∧ b ≠ 10 ∧ UniqueBase b} 38
```

## The example

| Digit | Positional value so far | Fold so far |
|---:|---:|---:|
| 5 | 5 | 25 |
| 34 | 224 | 2006 |
| 20 | 8532 | 40520 |
| 8 | 324224 | 324224 |

## Proof and audit

[PROOF.md](PROOF.md) gives the whole argument. The key step is a product bound: if $a$ is the leading digit and the other $m$ digits have product $P$, then $b^m < bP$. This makes the search finite (at most 137 digits in base 38). It also depends only on *which* digits occur, so digit collections can be enumerated before orderings.

[codex/PROOF_GUIDE.md](codex/PROOF_GUIDE.md) maps each step to its Lean declaration. [codex/METHOD.md](codex/METHOD.md) audits the search programs.

Three exhaustive searches agree that base 38 has only 324224. [independent-check/](independent-check/) is a separate program, written without Codex's code, using exact integers for every decision. It matches Codex's complete lists for every base from 3 to 38. For base 38 it checks the same 10,215,693,486 digit collections that Codex counted separately.

[codex/compiled38.txt](codex/compiled38.txt) and [independent-check/regions_*.txt](independent-check/) record all 137 compiled checks returning `true`. The checker's source hash is `b9d42f5e…`, taken over `Fast.lean`, `Main38.lean` and `compile38.sh`.

## Data

[codex/complete.csv](codex/complete.csv) lists every baseless number for bases 2 to 38: 177 in all. [ALL_LISTS.txt](ALL_LISTS.txt) holds the earlier lists for bases 2 to 29. [verify.py](verify.py) is a short, exact Python program for small bases. It reproduces the published lists for bases 2–13 and needs only Python 3.

| Base | 2–5 | 6 | 7–9 | 10 | 11–37 | 38 |
|---|---|---|---|---|---|---|
| Baseless numbers | 0, 0, 3, 2 | 1 | 2, 2, 6 | 1 | 2 to 15 each | **1** |

## Reproduce

```bash
cd lean && lake exe cache get && lake build      # all proofs + ProofAudit
cd ../results/oeis-a334916-baseless-numbers/codex
python3 fast_run.py                              # the 137 compiled checks (hours)
cd ../independent-check && gcc -O2 -march=native -o indep indep.c -lpthread -lm
cd .. && python3 independent-check/drive.py 3 38 6
```

## Sources

- Conjecture: [OEIS A334916](https://oeis.org/A334916), comment by Matej Veselovac.
- Small bases: [Math StackExchange 3658214](https://math.stackexchange.com/q/3658214).
- OEIS submission notes: [OEIS-SUBMISSION.md](OEIS-SUBMISSION.md).

Search, formalization and write-up were AI-assisted (OpenAI Codex and Claude). There has been no external review.
