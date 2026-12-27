import Mathlib

/-! Sanity check of the corrected spec: the Epoch "counterexample" pair (56, 60) has
A376418(56) = 14 and A376418(60) = 15, so it is NOT a counterexample to the real conjecture.
Definitions copied verbatim from Spec.lean. -/

namespace A379240

def A276085 (n : ℕ) : ℕ := ∑ p ∈ n.primeFactors, n.factorization p * primorial (p - 1)

noncomputable def A276086aux : ℕ → ℕ → ℕ → ℕ
  | 0, _, _ => 1
  | fuel + 1, n, k =>
    if n = 0 then 1
    else
      let p := Nat.nth Nat.Prime k
      p ^ (n % p) * A276086aux fuel (n / p) (k + 1)

noncomputable def A276086 (n : ℕ) : ℕ := A276086aux (n + 1) n 0

noncomputable def A376418 (n : ℕ) : ℕ := n - A276086 (A276085 n)

lemma p0 : Nat.nth Nat.Prime 0 = 2 := Nat.nth_prime_zero_eq_two
lemma p1 : Nat.nth Nat.Prime 1 = 3 := Nat.nth_prime_one_eq_three
lemma p2 : Nat.nth Nat.Prime 2 = 5 := Nat.nth_prime_two_eq_five
lemma p3 : Nat.nth Nat.Prime 3 = 7 := Nat.nth_prime_three_eq_seven

lemma A276086_33 : A276086 33 = 42 := by
  simp [A276086, A276086aux]

lemma A276086_10 : A276086 10 = 45 := by
  simp [A276086, A276086aux]

lemma primorial_1 : primorial 1 = 1 := by decide
lemma primorial_2 : primorial 2 = 2 := by decide
lemma primorial_4 : primorial 4 = 6 := by decide
lemma primorial_6 : primorial 6 = 30 := by decide

lemma A276085_56 : A276085 56 = 33 := by
  have hf : (56 : ℕ).primeFactors = {2, 7} := by
    rw [show (56 : ℕ) = 2 ^ 3 * 7 by norm_num, Nat.primeFactors_mul (by norm_num) (by norm_num),
      Nat.primeFactors_prime_pow (by norm_num) Nat.prime_two, Nat.Prime.primeFactors (by norm_num)]
    rfl
  have h2 : (56 : ℕ).factorization 2 = 3 := by
    rw [show (56 : ℕ) = 2 ^ 3 * 7 by norm_num, Nat.factorization_mul (by norm_num) (by norm_num),
      Nat.factorization_pow]
    simp [Nat.Prime.factorization_self Nat.prime_two,
      Nat.factorization_eq_zero_of_not_dvd (show ¬ 2 ∣ 7 by norm_num)]
  have h7 : (56 : ℕ).factorization 7 = 1 := by
    rw [show (56 : ℕ) = 2 ^ 3 * 7 by norm_num, Nat.factorization_mul (by norm_num) (by norm_num),
      Nat.factorization_pow]
    simp [Nat.Prime.factorization_self (show Nat.Prime 7 by norm_num),
      Nat.factorization_eq_zero_of_not_dvd (show ¬ 7 ∣ 2 by norm_num)]
  rw [A276085, hf, Finset.sum_pair (by norm_num), h2, h7]
  simp [primorial_1, primorial_6]

lemma A276085_60 : A276085 60 = 10 := by
  have hf : (60 : ℕ).primeFactors = {2, 3, 5} := by
    rw [show (60 : ℕ) = 2 ^ 2 * (3 * 5) by norm_num,
      Nat.primeFactors_mul (by norm_num) (by norm_num),
      Nat.primeFactors_mul (by norm_num) (by norm_num),
      Nat.primeFactors_prime_pow (by norm_num) Nat.prime_two,
      Nat.Prime.primeFactors Nat.prime_three, Nat.Prime.primeFactors (by norm_num)]
    rfl
  have h2 : (60 : ℕ).factorization 2 = 2 := by
    rw [show (60 : ℕ) = 2 ^ 2 * 15 by norm_num, Nat.factorization_mul (by norm_num) (by norm_num),
      Nat.factorization_pow]
    simp [Nat.Prime.factorization_self Nat.prime_two,
      Nat.factorization_eq_zero_of_not_dvd (show ¬ 2 ∣ 15 by norm_num)]
  have h3 : (60 : ℕ).factorization 3 = 1 := by
    rw [show (60 : ℕ) = 3 * 20 by norm_num, Nat.factorization_mul (by norm_num) (by norm_num)]
    simp [Nat.Prime.factorization_self Nat.prime_three,
      Nat.factorization_eq_zero_of_not_dvd (show ¬ 3 ∣ 20 by norm_num)]
  have h5 : (60 : ℕ).factorization 5 = 1 := by
    rw [show (60 : ℕ) = 5 * 12 by norm_num, Nat.factorization_mul (by norm_num) (by norm_num)]
    simp [Nat.Prime.factorization_self (show Nat.Prime 5 by norm_num),
      Nat.factorization_eq_zero_of_not_dvd (show ¬ 5 ∣ 12 by norm_num)]
  rw [A276085, hf, Finset.sum_insert (by decide), Finset.sum_pair (by norm_num), h2, h3, h5]
  simp [primorial_1, primorial_2, primorial_4]

theorem A376418_56 : A376418 56 = 14 := by
  rw [A376418, A276085_56, A276086_33]

theorem A376418_60 : A376418 60 = 15 := by
  rw [A376418, A276085_60, A276086_10]

/-- The pair (56, 60) does not have equal A376418 values, so it is not a counterexample. -/
theorem epoch_pair_fails : A376418 56 ≠ A376418 60 := by
  rw [A376418_56, A376418_60]; decide

#print axioms epoch_pair_fails

end A379240
