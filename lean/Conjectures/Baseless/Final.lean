import Conjectures.Baseless.Lemmas
import Conjectures.Baseless.Checker

/-! # Baseless numbers: final assembly

`unique_of_search`: if the verified search returns a single number, the base has exactly one
baseless number. Applied to bases 6 and 10, whose uniqueness is already known. -/

namespace Baseless

/-- For `b ≥ 3` the search with length bound `dmax b` finds exactly the baseless numbers. -/
theorem mem_search_iff {b a : ℕ} (hb : 3 ≤ b) : a ∈ search b (dmax b) ↔ IsBaseless b a :=
  ⟨search_sound, fun h => search_complete (by omega) h (digits_pos hb h) (len_le_dmax hb h)⟩

theorem unique_of_search {b a₀ : ℕ} (hb : 3 ≤ b) (h : search b (dmax b) = [a₀]) :
    ∀ a, IsBaseless b a ↔ a = a₀ := by
  intro a; rw [← mem_search_iff hb, h, List.mem_singleton]

/-- The baseless numbers of base 10 are exactly {8385}. -/
theorem baseless_ten (a : ℕ) : IsBaseless 10 a ↔ a = 8385 :=
  unique_of_search (by norm_num)
    (by rw [show dmax 10 = 42 by decide +kernel]; exact search_10) a

/-- The baseless numbers of base 6 are exactly {160}. -/
theorem baseless_six (a : ℕ) : IsBaseless 6 a ↔ a = 160 :=
  unique_of_search (by norm_num)
    (by rw [show dmax 6 = 18 by decide +kernel]; exact search_6) a

theorem uniqueBase_ten : UniqueBase 10 := ⟨8385, (baseless_ten _).2 rfl, fun a h => (baseless_ten a).1 h⟩
theorem uniqueBase_six : UniqueBase 6 := ⟨160, (baseless_six _).2 rfl, fun a h => (baseless_six a).1 h⟩

/-- How the open conjecture would follow from one successful search. -/
theorem conjecture_of_search {b a₀ : ℕ} (hb : 3 ≤ b) (h6 : b ≠ 6) (h10 : b ≠ 10)
    (h : search b (dmax b) = [a₀]) : conjecture :=
  ⟨b, by omega, h6, h10, a₀, (unique_of_search hb h _).2 rfl, fun a ha => (unique_of_search hb h a).1 ha⟩

end Baseless

#print axioms Baseless.uniqueBase_ten
#print axioms Baseless.uniqueBase_six
#print axioms Baseless.conjecture_of_search
