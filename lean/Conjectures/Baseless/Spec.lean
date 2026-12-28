import Mathlib

/-!
# Baseless numbers (OEIS A334916): frozen specification

OEIS A334916: a(n) is the smallest number > 1 whose base n digits yield the original
number when added and multiplied left to right. For digits d₁ … d_k (most significant
first): v := 0; for each digit x: v := (v + x) * x. The number is *baseless* when the
final v equals the number. Example: 8385 = ((((8)*8+3)*3+8)*8+5)*5 in base 10.

Open question (OEIS comment): are there bases other than 6 and 10 with a unique
baseless number? `Baseless.conjecture` states that one exists.

THIS FILE IS FROZEN. Every other file imports these definitions and must not change them.
-/

namespace Baseless

/-- The left-to-right "add then multiply by the digit" fold over a big-endian digit list. -/
def fList (ds : List ℕ) : ℕ := ds.foldl (fun v x => (v + x) * x) 0

/-- `f_b(a)`. Mathlib's `Nat.digits` is little-endian, so reverse it. -/
def fb (b a : ℕ) : ℕ := fList (Nat.digits b a).reverse

/-- `a` is baseless in base `b`. -/
def IsBaseless (b a : ℕ) : Prop := 1 < a ∧ fb b a = a

instance (b a : ℕ) : Decidable (IsBaseless b a) := by
  unfold IsBaseless; infer_instance

/-- Base `b` has exactly one baseless number. -/
def UniqueBase (b : ℕ) : Prop := ∃! a, IsBaseless b a

/-- The open conjecture: some base > 1 other than 6 and 10 has exactly one baseless number. -/
def conjecture : Prop := ∃ b, 1 < b ∧ b ≠ 6 ∧ b ≠ 10 ∧ UniqueBase b

/-! ## Sanity checks against the OEIS entry (kernel-checked) -/

example : fList [8, 3, 8, 5] = 8385 := by decide
example : IsBaseless 10 8385 := by
  refine ⟨by norm_num, ?_⟩
  simp [fb, fList]
example : IsBaseless 4 6 := ⟨by norm_num, by simp [fb, fList]⟩
example : IsBaseless 4 27 := ⟨by norm_num, by simp [fb, fList]⟩
example : IsBaseless 4 46 := ⟨by norm_num, by simp [fb, fList]⟩
example : IsBaseless 6 160 := ⟨by norm_num, by simp [fb, fList]⟩
example : ¬ IsBaseless 10 8384 := by
  rintro ⟨-, h⟩; simp [fb, fList] at h

/-- Computable cross-check: the baseless numbers of base 4 below 4^4 are 6, 27, 46,
matching the OEIS example (base 4 has exactly these three). -/
example : (List.range 256).filter (fun a => decide (IsBaseless 4 a)) = [6, 27, 46] := by
  decide

end Baseless
