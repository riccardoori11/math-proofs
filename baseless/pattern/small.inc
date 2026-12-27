theorem none_two (n : ℕ) : ¬ IsBaseless 2 n := by
  have h : ∀ k : ℕ, fb 2 k ≤ k ∧ (1 < k → fb 2 k < k) := by
    intro k
    induction k using Nat.strongRecOn with
    | ind k ih =>
      by_cases hz : k = 0
      · simp [hz, fb_zero]
      have hp : 0 < k := by omega
      have hh := (ih (k/2) (Nat.div_lt_self hp (by decide))).1
      rw [fb_step (by decide) hp]
      rcases (show k % 2 = 0 ∨ k % 2 = 1 by omega) with he|he <;>
        simp only [he, mul_zero, mul_one] <;> omega
  intro hn
  exact (ne_of_lt ((h n).2 hn.1)) hn.2

theorem none_three (n : ℕ) : ¬ IsBaseless 3 n := by
  rw [← mem_search_iff (by decide : 3 ≤ 3)]
  rw [show search 3 (dmax 3) = [] by decide +kernel]
  simp

theorem small_classification {b : ℕ} (hb : 2 ≤ b) (hl : b ≤ 37) :
    UniqueBase b ↔ b = 6 ∨ b = 10 := by
  constructor
  · intro hu
    by_contra! h
    rcases (show b=2 ∨ b=3 ∨ 4 ≤ b by omega) with rfl|rfl|h4
    · obtain ⟨n,hn,_⟩ := hu
      exact none_two n hn
    · obtain ⟨n,hn,_⟩ := hu
      exact none_three n hn
    · exact through_37 h4 hl h.1 h.2 hu
  · rintro (rfl|rfl)
    · exact uniqueBase_six
    · exact uniqueBase_ten

#print axioms small_classification
