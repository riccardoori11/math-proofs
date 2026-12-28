# How to review the base-38 result

The mathematical claim is that among integer bases \(b\ge 2\) other than 6 and 10, the least one having exactly one baseless integer greater than one is 38. Its unique example has decimal value 324224. The [research note](../drafts/pdf/A334916-base-38.pdf) gives the argument. This guide connects the argument to the code.

## 1. Check what is being counted

[Spec.lean](../../../lean/Conjectures/Baseless/Spec.lean) defines `IsBaseless b n` by \(1<n\) and equality between the fold of the most-significant-first digits and \(n\). It reverses Mathlib's little-endian digits exactly once. `UniqueBase b` uses unique existence. The spec is unchanged from the earlier project.

A quick test with the proposed value gives the following table.

| Digit | Positional value so far | Fold so far |
|---:|---:|---:|
| 5 | 5 | 25 |
| 34 | 224 | 2006 |
| 20 | 8532 | 40520 |
| 8 | 324224 | 324224 |

The decimal values in [complete.csv](complete.csv) all use the same definition. A zero in a minimum or maximum column denotes an empty row. The range starts at base 2. OEIS A334916 also has a position for 1, outside the base convention used here.

## 2. Check the kernel proofs

Run the [clean Lean build](README.md#rebuild-the-proofs). Each source is elaborated again in an empty temporary build directory. The report names the toolchain, fingerprints the inputs and prints the axioms of selected declarations.

| Claim | Main declarations |
|---|---|
| No zero digit in a solution for \(b\ge3\) | `Baseless.digits_pos` in [Lemmas.lean](../../../lean/Conjectures/Baseless/Lemmas.lean) |
| The product bound, prefix interval and length at most 137 | `baseless_pattern`, `prefix_window`, `length_38` in [Bound.lean](../../../lean/Conjectures/Baseless/Bound.lean) |
| The example itself | `Baseless.example_38` in [Bound.lean](../../../lean/Conjectures/Baseless/Bound.lean) |
| Exactly bases 6 and 10 are unique in 2–37 | `Baseless.Witnesses.small_classification` in [Witnesses.lean](../../../lean/Conjectures/Baseless/Witnesses.lean), using [Final.lean](../../../lean/Conjectures/Baseless/Final.lean) |
| Every listed value, strict ordering and the least value of every nonempty row | `Baseless.Data.every_value` and `Baseless.Data.all_minima` in [Table.lean](../../../lean/Conjectures/Baseless/Table.lean) |
| No second example with at most four digits in base 38 | `Baseless.Minima.four_digits_38` in [MinimaData.lean](../../../lean/Conjectures/Baseless/MinimaData.lean) |
| All bases have finite solution sets, and a count of one is equivalent to uniqueness | `Baseless.Data.finite` and `Baseless.Data.one_iff_unique` in [Table.lean](../../../lean/Conjectures/Baseless/Table.lean) |

For the first two rows, `none_two` and `none_three` prove absence. For every other nonempty row, the first number is the true minimum. Every listed number is a witness. This proves lower bounds on the counts. Establishing that no further numbers occur uses the exhaustive runs.

## 3. Check how a counterexample would be detected

[FastProof.lean](../../../lean/Conjectures/Baseless/FastProof.lean) analyzes the exact definitions in [Fast.lean](Fast.lean). A state satisfying `Bad` would complete to a different baseless number. Follow its forced consequences.

1. `only` extracts the positive digit string, sorts the tail and obtains the product and length bounds. It also excludes the one-digit case.
2. `sorted_safe` and `split_top` locate the counts of 37 and 36 in the sorted string. Every such pair is within the limits of `region` and `task`.
3. `task_safe` and `dfs_safe` show that all remaining digits of that multiset must be reached. The scaled product interval cannot reject a genuine solution.
4. `row_ok` and `inspect_reject` preserve the true leading pair through the lookup table and mask. `consume` and `refine_reject` preserve the true order through the next two digits.
5. `finish_reject` proves that exact checking eventually returns `false` on that counterexample. In particular, a `true` result for every region rules it out.

The result needed from each region is explicit in the statement of `Fast38.exact_result`.

```lean
theorem exact_result (rows : ∀ i : ℕ, i < 137 → region table i = true) :
    (∀ n, IsBaseless 38 n ↔ n = 324224) ∧
    IsLeast {b : ℕ | 1 < b ∧ b ≠ 6 ∧ b ≠ 10 ∧ UniqueBase b} 38
```

`Fast38.verify_iff_regions` proves that these are precisely the components of the single check `verify table = true`. The kernel checks the implication, including all of its hypotheses. The standard axiom report for this theorem does **not** establish its `rows` hypothesis.

## 4. Reproduce the computation

[Main38.lean](Main38.lean) calls `region table i`. The driver accepts one successful line for each of the 137 distinct indices 0 through 136. [compiled38.txt](compiled38.txt) is the recorded transcript. The source hash covers the checker, entry point and build script. Checksums detect changes to the distributed files. Only rerunning the computations reproduces the mathematical evidence.

The large evaluation relies on the Lean compiler, runtime and machine executing those definitions correctly. No execution result is imported into Lean as an axiom. The two other programs, [pattern.cpp](pattern.cpp) and [independent.c](independent.c), perform all-length searches and give the same base-38 answer. Their arithmetic and the separate count of eligible tails are described in [METHOD.md](METHOD.md). The [reproduction guide](README.md) includes the commands for all three.

This supports a computer-assisted proof with a kernel-checked reduction and a compiled evaluation. A proof of the `rows` hypothesis by kernel reduction alone is outside this package.
