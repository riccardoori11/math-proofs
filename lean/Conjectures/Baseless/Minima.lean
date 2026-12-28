import Conjectures.Baseless.Witnesses

/-!
A short, independent kernel check of the minima in the table.
For n = b*v+x with last digit x ≥ 1 and f the fold of v, the equation is
b*v = x*(f+x-1). The right side strictly increases with x and is ≥ x*f.
The small search below is used only when v has at most three digits.
-/
namespace Baseless.Minima

def last (p f target : ℕ) : ℕ → Bool
  | 0 => true
  | t+1 =>
    let z := (t+1)*(f+t)
    bif decide (z < p) then true
    else (bif decide (z = p) then decide (p+(t+1) = target) else true)
      && last p f target t

theorem last_ok {p f target x c : ℕ} (h : last p f target c = true)
    (hx : 0 < x) (hxc : x ≤ c) (he : x*(f+(x-1)) = p) : p+x = target := by
  induction c with
  | zero => omega
  | succ t ih =>
    have hle : p ≤ (t+1)*(f+t) := by
      rw [← he]
      exact Nat.mul_le_mul hxc (by omega)
    rw [last] at h
    simp only [decide_eq_false (not_lt.mpr hle), Bool.cond_false,
      Bool.and_eq_true] at h
    by_cases hw : x=t+1
    · subst x
      simp only [Nat.add_sub_cancel] at he
      simpa [he] using h.1
    exact ih h.2 (by omega)

def fold (b : ℕ) : ℕ → ℕ → ℕ
  | 0, _ => 0
  | k+1, v => (fold b k (v/b) + v%b)*(v%b)

theorem fold_eq {b k v : ℕ} (hb : 1 < b) (hv : v < b^k) : fold b k v = fb b v := by
  induction k generalizing v with
  | zero =>
    simp at hv
    simp [hv,fold,fb_zero]
  | succ k ih =>
    rw [pow_succ] at hv
    rw [fold,ih ((Nat.div_lt_iff_lt_mul (by omega : 0 < b)).mpr hv)]
    by_cases hz : v = 0
    · simp [hz,fb_zero]
    exact (fb_step hb (by omega)).symm

def test (b target v : ℕ) : Bool :=
  let f := fold b 3 v
  let p := b*v
  last p f target (bif decide (f = 0) then b-1 else min (b-1) (p/f))

theorem test_ok {b target n : ℕ} (hb : 1 < b) (hn : IsBaseless b n)
    (hv : n/b < b^3) (h : test b target (n/b) = true) : n = target := by
  have hn' := hn.1
  have he := hn.2
  rw [fb_step hb (by omega)] at he
  let x := n%b
  let f := fb b (n/b)
  let p := b*(n/b)
  have heq : p+x = n := Nat.div_add_mod n b
  have hp : (f+x)*x = n := he
  have hx : 0 < x := by
    by_contra! hle
    rw [show x=0 by omega, mul_zero] at hp
    omega
  have hxb : x ≤ b-1 := by have : x < b := Nat.mod_lt _ (by omega); omega
  have hxp : x*(f+(x-1)) = p := by
    apply Nat.add_right_cancel (m:=x)
    rw [heq, ← hp, ← Nat.mul_succ, show (f+(x-1)).succ = f+x by omega, Nat.mul_comm]
  unfold test at h
  rw [fold_eq hb hv] at h
  rw [← heq]
  apply last_ok h hx _ hxp
  change x ≤ (bif decide (f = 0) then b-1 else min (b-1) (p/f))
  by_cases hz : f=0
  · simpa [hz]
  simp only [decide_eq_false hz, Bool.cond_false]
  refine le_min hxb ((Nat.le_div_iff_mul_le (by omega : 0 < f)).mpr ?_)
  rw [← hxp]
  exact Nat.mul_le_mul_left _ (by omega)

/-- Check precisely the prefixes lo+1 through lo+size. -/
def block (b target lo : ℕ) : ℕ → Bool
  | 0 => true
  | k+1 => test b target (lo+(k+1)) && block b target lo k

def Covered (b target lo hi : ℕ) : Prop :=
  ∀ n, IsBaseless b n → lo < n/b → n/b ≤ hi → n = target

theorem block_ok {b target lo k : ℕ} (hb : 1 < b) (hi : lo+k < b^3)
    (h : block b target lo k = true) : Covered b target lo (lo+k) := by
  intro n hn hl hu
  induction k with
  | zero => omega
  | succ k ih =>
    rw [block,Bool.and_eq_true] at h
    by_cases he : n/b = lo+(k+1)
    · apply test_ok hb hn (by omega)
      exact he.symm ▸ h.1
    exact ih (by omega) h.2 (by omega)

theorem join {b target l m r : ℕ} (hl : Covered b target l m) (hr : Covered b target m r) :
    Covered b target l r := by
  intro n hn hlo hhi
  by_cases h : n/b ≤ m
  · exact hl n hn hlo h
  exact hr n hn (by omega) hhi

theorem div_pos {b n : ℕ} (hb : 1 < b) (hn : IsBaseless b n) : 0 < n/b := by
  by_contra! h
  have he := hn.2
  have hm := hn.1
  have h0 : n/b = 0 := Nat.eq_zero_of_le_zero h
  have h1 := Nat.div_add_mod n b
  rw [h0,mul_zero,zero_add] at h1
  rw [fb_step hb (by omega),h0,fb_zero,zero_add,h1] at he
  nlinarith

theorem minimum {b target m : ℕ} (hb : 1 < b) (hex : IsBaseless b target)
    (hv : target/b ≤ m) (h : Covered b target 0 m) :
    IsLeast {n | IsBaseless b n} target := by
  refine ⟨hex, ?_⟩
  intro n hn
  by_contra! hlt
  exact hlt.ne (h n hn (div_pos hb hn) ((Nat.div_le_div_right hlt.le).trans hv))

end Baseless.Minima
