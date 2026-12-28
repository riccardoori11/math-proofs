# Math proofs

Repo for math proofs: answers to open problems from the OEIS, with Lean 4 proofs.

[Partial results](docs/partial-results.md) · [History](HISTORY.md) · [Lean formalizations](lean/)

Proofs and reproducible checks by [Riccardo](https://github.com/riccardoori11), with OpenAI Codex and Claude.

**Lean proofs of the 1 result:** ✅ 1 verified · 🟡 0 partial · ⬜ 0 none

## Results

| Problem | Lean verification status |
| :--- | :---: |
| **1.** [A third base with a unique baseless number (OEIS A334916)](results/oeis-a334916-baseless-numbers/) | ✅ |

✅ covers the whole statement. For A334916, the kernel checks everything except 137 finite checks, which run as compiled Lean code; all 137 pass. Each result's README states its exact scope.

## Checking a proof

```bash
cd lean
lake exe cache get   # prebuilt Mathlib
lake build           # every proof, then ProofAudit
```

[ProofAudit.lean](lean/ProofAudit.lean) fails the build if any main theorem depends on `sorry`, `native_decide` or a non-standard axiom. Computations that are not in Lean, such as the search programs, are run from each result's folder; its README gives the commands.

## Layout

| Path | Contents |
|---|---|
| `results/<problem>/` | `README.md` (statement, Lean status, sources), `PROOF.md`, `NOVELTY.md`, check programs and logs |
| `lean/Conjectures/<Problem>/` | Lean proofs, one folder per problem |
| `lean/ProofAudit.lean` | Axiom audit for every main theorem |
| `docs/` | Partial results, paused problems and the target shortlist |
| `scripts/` | Small exploration scripts |

<details>
<summary><strong>How to cite</strong></summary>

For a specific result, include its title, its folder and the commit you used. GitHub's **Cite this repository** uses [CITATION.cff](CITATION.cff). Also cite the original problem source, for example the OEIS entry.

</details>
