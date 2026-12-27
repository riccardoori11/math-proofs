import Mathlib

-- Smoke test: Mathlib loads; kernel-checked arithmetic works.
example : Nat.totient 12 = 4 := by decide
example : (ArithmeticFunction.sigma 1) 12 = 28 := by decide
example : bernoulli 2 = 1 / 6 := by
  rw [bernoulli_eq_bernoulli'_of_ne_one (by decide), bernoulli'_two]; norm_num
example : ¬ Squarefree (1709 ^ 2 * 3 : ℕ) := by
  intro h; exact absurd (h 1709 ⟨3, by ring⟩) (by decide)
theorem smoke : 2 + 2 = 4 := rfl
