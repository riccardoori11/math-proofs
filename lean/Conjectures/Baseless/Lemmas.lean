import Conjectures.Baseless.Spec

/-!
# Bounds on baseless numbers

* `digits_pos`: a baseless number has no zero digit.
* `len_le_dmax`: its number of digits is at most the computable bound `dmax b`, which is
  the last `d` before `(b-1)^2 + ⋯ + (b-1)^(d+1)` drops below the repunit `11…1` (`d` ones).
-/

namespace Baseless

theorem fb_zero (b : ℕ) : fb b 0 = 0 := by simp [fb, fList]

/-- `fb` peels off the last digit. -/
theorem fb_step {b a : ℕ} (hb : 1 < b) (ha : 0 < a) :
    fb b a = (fb b (a / b) + a % b) * (a % b) := by
  unfold fb
  rw [Nat.digits_def' hb ha]
  simp [fList, List.foldl_append]

/-! ## No zero digits -/

/-- A positive number with a zero digit exceeds its `fb` by at least `b - 1`. -/
theorem fb_add_le_of_zero_mem {b : ℕ} (hb : 1 < b) (a : ℕ) (ha : 0 < a)
    (h0 : 0 ∈ Nat.digits b a) : fb b a + (b - 1) ≤ a := by
  induction a using Nat.strongRecOn with
  | ind a ih =>
    have hdiv : b * (a / b) + a % b = a := Nat.div_add_mod a b
    have hx : a % b < b := Nat.mod_lt _ (by omega)
    rw [fb_step hb ha]
    rw [Nat.digits_def' hb ha] at h0
    rcases Nat.eq_zero_or_pos (a % b) with hz | hpos
    · have hq : 0 < a / b := by
        rcases Nat.eq_zero_or_pos (a / b) with hq | hq
        · rw [hq, hz] at hdiv; omega
        · exact hq
      rw [hz] at hdiv ⊢
      have : b * 1 ≤ b * (a / b) := Nat.mul_le_mul_left b hq
      omega
    · have h0' : 0 ∈ Nat.digits b (a / b) := by
        rcases List.mem_cons.1 h0 with h | h
        · omega
        · exact h
      have hq : 0 < a / b := by
        rcases Nat.eq_zero_or_pos (a / b) with hq | hq
        · rw [hq] at h0'; simp at h0'
        · exact hq
      have h := ih (a / b) (Nat.div_lt_self ha hb) hq h0'
      generalize a / b = q at *
      generalize a % b = x at *
      generalize fb b q = f at *
      rw [← hdiv]
      obtain ⟨c, rfl⟩ : ∃ c, b = c + 1 := ⟨b - 1, by omega⟩
      obtain ⟨y, rfl⟩ : ∃ y, x = y + 1 := ⟨x - 1, by omega⟩
      obtain ⟨z, rfl⟩ : ∃ z, c = y + 1 + z := ⟨c - (y + 1), by omega⟩
      simp only [Nat.add_sub_cancel] at *
      nlinarith [Nat.mul_le_mul_right (y + 1) h, Nat.zero_le (y * z), Nat.zero_le (z * q)]

theorem digits_pos {b a : ℕ} (hb : 3 ≤ b) (h : IsBaseless b a) :
    ∀ x ∈ Nat.digits b a, 1 ≤ x := by
  intro x hx
  by_contra hlt
  obtain rfl : x = 0 := by omega
  have := fb_add_le_of_zero_mem (by omega) a (by have := h.1; omega) hx
  rw [h.2] at this
  omega

/-! ## Length bound -/

/-- `n^2 + ⋯ + n^(d+1)`: the largest value of the fold on `d` digits, each at most `n`. -/
def top (n : ℕ) : ℕ → ℕ
  | 0 => 0
  | d + 1 => n * (top n d + n)

/-- The base `b` repunit with `d` ones. -/
def rep (b : ℕ) : ℕ → ℕ
  | 0 => 0
  | d + 1 => b * rep b d + 1

/-- Search for the first `d` with `S < R`, where `S = top (b-1) d` and `R = rep b d`;
returns `d - 1`. -/
def dmaxGo (b : ℕ) : ℕ → ℕ → ℕ → ℕ → ℕ
  | 0, d, _, _ => d - 1
  | f + 1, d, S, R =>
    if S < R then d - 1 else dmaxGo b f (d + 1) ((b - 1) * (S + (b - 1))) (b * R + 1)

/-- Largest `d` for which a `d`-digit baseless number is not excluded by size. The fuel
`3 * (b-1)^2` is never exhausted before the search succeeds. -/
def dmax (b : ℕ) : ℕ := dmaxGo b (3 * (b - 1) ^ 2) 0 0 0

theorem fb_le_top {b : ℕ} (hb : 1 < b) (a : ℕ) :
    fb b a ≤ top (b - 1) (Nat.digits b a).length := by
  induction a using Nat.strongRecOn with
  | ind a ih =>
    rcases Nat.eq_zero_or_pos a with rfl | ha
    · simp [fb_zero]
    · have hx : a % b ≤ b - 1 := by have := Nat.mod_lt a (show 0 < b by omega); omega
      rw [fb_step hb ha, Nat.digits_def' hb ha, List.length_cons, top, Nat.mul_comm]
      exact Nat.mul_le_mul hx (Nat.add_le_add (ih _ (Nat.div_lt_self ha hb)) hx)

theorem rep_le {b : ℕ} (hb : 1 < b) (a : ℕ) (h : ∀ x ∈ Nat.digits b a, 1 ≤ x) :
    rep b (Nat.digits b a).length ≤ a := by
  induction a using Nat.strongRecOn with
  | ind a ih =>
    rcases Nat.eq_zero_or_pos a with rfl | ha
    · simp [rep]
    · rw [Nat.digits_def' hb ha] at h ⊢
      rw [List.length_cons, rep]
      have h1 := ih _ (Nat.div_lt_self ha hb) fun x hx => h x (List.mem_cons_of_mem _ hx)
      have h2 : 1 ≤ a % b := h _ List.mem_cons_self
      calc _ ≤ b * (a / b) + a % b := Nat.add_le_add (Nat.mul_le_mul_left b h1) h2
        _ = a := Nat.div_add_mod a b

/-- Once the repunit wins, it keeps winning. -/
theorem top_lt_rep_succ {n d : ℕ} (h : top n d < rep (n + 1) d) :
    top n (d + 1) < rep (n + 1) (d + 1) := by
  cases d with
  | zero => simp [top, rep] at h
  | succ d =>
    have h1 : n * n ≤ top n (d + 1) := by
      rw [top]; exact Nat.mul_le_mul_left n (Nat.le_add_left _ _)
    rw [top, rep]
    generalize top n (d + 1) = S at *
    generalize rep (n + 1) (d + 1) = R at *
    nlinarith [Nat.mul_le_mul_left n (Nat.succ_le_of_lt h)]

theorem top_lt_rep_mono {n d e : ℕ} (hde : d ≤ e) (h : top n d < rep (n + 1) d) :
    top n e < rep (n + 1) e := by
  induction e, hde using Nat.le_induction with
  | base => exact h
  | succ e _ ih => exact top_lt_rep_succ ih

theorem rep_closed (n d : ℕ) : n * rep (n + 1) d + 1 = (n + 1) ^ d := by
  induction d with
  | zero => simp [rep]
  | succ d ih => rw [rep, pow_succ, ← ih]; ring

theorem top_le (n d : ℕ) (hn : 2 ≤ n) : top n d + n ^ 2 ≤ n ^ (d + 2) := by
  induction d with
  | zero => simp [top]
  | succ d ih =>
    rw [top, show d + 1 + 2 = (d + 2) + 1 by ring, pow_succ n (d + 2)]
    nlinarith [Nat.mul_le_mul_right n ih, Nat.mul_le_mul_right (n ^ 2) hn]

theorem bernoulli (n m : ℕ) : n ^ m * (n + m) ≤ (n + 1) ^ m * n := by
  induction m with
  | zero => simp
  | succ m ih =>
    calc n ^ (m + 1) * (n + (m + 1)) = n ^ m * (n * (n + m + 1)) := by ring
      _ ≤ n ^ m * ((n + m) * (n + 1)) := Nat.mul_le_mul_left _ (by nlinarith)
      _ = n ^ m * (n + m) * (n + 1) := by ring
      _ ≤ (n + 1) ^ m * n * (n + 1) := Nat.mul_le_mul_right _ ih
      _ = (n + 1) ^ (m + 1) * n := by ring

theorem two_mul_pow_le (n : ℕ) (hn : 0 < n) : 2 * n ^ n ≤ (n + 1) ^ n := by
  have h := bernoulli n n
  refine Nat.le_of_mul_le_mul_right ?_ hn
  calc 2 * n ^ n * n = n ^ n * (n + n) := by ring
    _ ≤ _ := h

/-- The search succeeds within the fuel. -/
theorem top_lt_rep_fuel (n : ℕ) (hn : 2 ≤ n) :
    top n (3 * n ^ 2) < rep (n + 1) (3 * n ^ 2) := by
  have hn0 : 0 < n := by omega
  have h1 : n ^ 3 < 2 ^ (3 * n) := by
    rw [mul_comm, pow_mul]
    exact Nat.pow_lt_pow_left Nat.lt_two_pow_self (by norm_num)
  have h2 : n ^ (3 * n ^ 2 + 3) < (n + 1) ^ (3 * n ^ 2) := by
    calc n ^ (3 * n ^ 2 + 3) = n ^ 3 * n ^ (3 * n ^ 2) := by rw [pow_add, mul_comm]
      _ < 2 ^ (3 * n) * n ^ (3 * n ^ 2) := Nat.mul_lt_mul_of_pos_right h1 (by positivity)
      _ = (2 * n ^ n) ^ (3 * n) := by
          rw [mul_pow, ← pow_mul]; congr 2; ring
      _ ≤ ((n + 1) ^ n) ^ (3 * n) := Nat.pow_le_pow_left (two_mul_pow_le n hn0) _
      _ = (n + 1) ^ (3 * n ^ 2) := by rw [← pow_mul]; congr 1; ring
  have h3 := top_le n (3 * n ^ 2) hn
  have h4 := rep_closed n (3 * n ^ 2)
  have h5 := Nat.mul_le_mul_left n h3
  have h6 : n * n ^ (3 * n ^ 2 + 2) = n ^ (3 * n ^ 2 + 3) := by
    rw [mul_comm, ← pow_succ]
  have h7 : 0 < n * n ^ 2 := by positivity
  rw [h6, Nat.mul_add] at h5
  exact Nat.lt_of_mul_lt_mul_left (a := n) (by omega)

theorem dmaxGo_spec (n f d : ℕ) (h : top n (d + f) < rep (n + 1) (d + f)) :
    top n (dmaxGo (n + 1) f d (top n d) (rep (n + 1) d) + 1) <
      rep (n + 1) (dmaxGo (n + 1) f d (top n d) (rep (n + 1) d) + 1) := by
  have key : ∀ d, top n d < rep (n + 1) d → top n (d - 1 + 1) < rep (n + 1) (d - 1 + 1) := by
    intro d hd
    cases d with
    | zero => simp [top, rep] at hd
    | succ d => exact hd
  induction f generalizing d with
  | zero => exact key d h
  | succ f ih =>
    rw [dmaxGo]
    split_ifs with hlt
    · exact key d hlt
    · exact ih (d + 1) (by rwa [show d + 1 + f = d + (f + 1) by ring])

theorem dmax_spec {b : ℕ} (hb : 3 ≤ b) :
    top (b - 1) (dmax b + 1) < rep b (dmax b + 1) := by
  obtain ⟨n, rfl⟩ : ∃ n, b = n + 1 := ⟨b - 1, by omega⟩
  exact dmaxGo_spec n (3 * n ^ 2) 0 (by simpa using top_lt_rep_fuel n (by omega))

theorem len_le_dmax {b a : ℕ} (hb : 3 ≤ b) (h : IsBaseless b a) :
    (Nat.digits b a).length ≤ dmax b := by
  by_contra hlt
  have h1 := dmax_spec hb
  have h2 := fb_le_top (show 1 < b by omega) a
  have h3 := rep_le (show 1 < b by omega) a (digits_pos hb h)
  rw [h.2] at h2
  obtain ⟨n, rfl⟩ : ∃ n, b = n + 1 := ⟨b - 1, by omega⟩
  have h4 := top_lt_rep_mono (n := n) (e := (Nat.digits (n + 1) a).length) (by omega) h1
  exact absurd (h3.trans h2) (Nat.not_le.2 h4)

/-! ## Checks -/

/-- `dmax` also evaluates in the kernel. -/
example : dmax 10 = 42 := by decide +kernel

#eval (List.range 27).map dmax

end Baseless

open Baseless in
#print axioms digits_pos
open Baseless in
#print axioms len_le_dmax
