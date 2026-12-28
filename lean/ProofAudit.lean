import Conjectures
import Lean.Util.CollectAxioms

/-! Fail the build if any listed declaration uses an axiom beyond Lean's standard
logical axioms (`propext`, `Classical.choice`, `Quot.sound`). This rejects `sorryAx`,
`native_decide` (which adds `Lean.ofReduceBool`) and any project-specific axiom,
transitively through every proof the declaration depends on. -/
open Lean Elab Command in
run_cmd do
  let required : Array Name := #[
    -- A334916: bases 6 and 10, and the verified search they use
    `Baseless.search_sound, `Baseless.search_complete,
    `Baseless.uniqueBase_six, `Baseless.uniqueBase_ten, `Baseless.conjecture_of_search,
    -- the product bound and the prefix window
    `Baseless.tail_product, `Baseless.baseless_pattern, `Baseless.prefix_window,
    `Baseless.length_38, `Baseless.example_38,
    -- bases 2 to 37
    `Baseless.Witnesses.small_classification, `Baseless.Witnesses.through_37,
    -- least examples and the table of all examples for bases 2 to 38
    `Baseless.Minima.min38, `Baseless.Minima.four_digits_38,
    `Baseless.Data.all_minima, `Baseless.Data.one_iff_unique, `Baseless.Data.every_value,
    -- base 38: the reduction to 137 finite checks
    `Baseless.Multisets.conjecture_of_check,
    `Fast38.unique38, `Fast38.classification, `Fast38.answer,
    `Fast38.verify_iff_regions, `Fast38.exact_result]
  let allowed : Array Name := #[``propext, ``Classical.choice, ``Quot.sound]
  for n in required do
    unless (← getEnv).contains n do
      throwError m!"ProofAudit: missing declaration {n}"
    let axs ← Lean.collectAxioms n
    for a in axs do
      unless allowed.contains a do
        throwError m!"ProofAudit: {n} depends on non-standard axiom {a}"
  logInfo m!"ProofAudit: all {required.size} declarations use only standard axioms"
