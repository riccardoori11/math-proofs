import Conjectures.Baseless.Checker
import Conjectures.Baseless.Lemmas

/-! A product bound for the tail of a baseless numeral.
No division, approximate arithmetic or trusted native evaluation is used. -/
namespace Baseless

theorem prod_bound {b : ℕ} {s : List ℕ} (d : Dig (b-1) s) :
    s.prod ≤ (b-1)^s.length := by
  induction s with
  | nil => simp
  | cons x s ih =>
    rw [List.prod_cons, List.length_cons, pow_succ']
    exact Nat.mul_le_mul d.head.2 (ih d.tail)

private theorem digit_ineq {x b : ℕ} (hx : 1 ≤ x) (h : x ≤ b-1) :
    x*x+(b-1) ≤ x*b := by
  have he : b = (b-1)+1 := by omega
  have ht := Nat.mul_le_mul_right (b-1-x) hx
  have hs : b-1-x+x = b-1 := by omega
  nlinarith [congrArg (x * ·) he, congrArg (x * ·) hs]

theorem residual_upper {b : ℕ} (hb : 3 ≤ b) {s : List ℕ} (d : Dig (b-1) s) :
    fList s < vList b s + (b-1)*s.prod := by
  induction s with
  | nil => simp [fList, vList]; omega
  | cons x s ih =>
    rw [fList_cons, vList_cons, List.prod_cons]
    have h := ih d.tail
    have hu := Nat.mul_le_mul_right s.prod (digit_ineq (b:=b) d.head.1 d.head.2)
    have hp := (prod_bound (b:=b) d.tail).trans
      (Nat.pow_le_pow_left (Nat.sub_le b 1) s.length)
    have he : b = (b-1)+1 := by omega
    nlinarith [Nat.mul_le_mul_left x hp, congrArg (fun t => x*t*s.prod) he]

theorem tail_product {b a : ℕ} (hb : 3 ≤ b) {s : List ℕ}
    (d : Dig (b-1) (a::s)) (eq : fList (a::s) = vList b (a::s)) :
    b^s.length < b*s.prod := by
  rw [fList_cons, vList_cons] at eq
  have h := residual_upper hb d.tail
  have hu := Nat.mul_le_mul_right s.prod (digit_ineq (b:=b) d.head.1 d.head.2)
  apply lt_of_mul_lt_mul_left' (a:=a)
  nlinarith

theorem high_prod_cons {b x : ℕ} {s : List ℕ} (hx : x ≤ b-1)
    (h : b^(x::s).length < b*(x::s).prod) :
    b^s.length < x*s.prod ∧ b^s.length < b*s.prod := by
  rw [List.length_cons, pow_succ', List.prod_cons] at h
  have ht := Nat.lt_of_mul_lt_mul_left h
  exact ⟨ht, ht.trans_le (Nat.mul_le_mul_right _ (by omega))⟩

theorem residual_pos {b : ℕ} {s : List ℕ}
    (d : Dig (b-1) s) (h : b^s.length < b*s.prod) (hne : s ≠ []) :
    vList b s < fList s := by
  induction s with
  | nil => contradiction
  | cons x s ih =>
    have ht := high_prod_cons d.head.2 h
    have hi : vList b s ≤ fList s := by
      by_cases hs : s = []
      · simp [hs, vList, fList]
      · exact (ih d.tail ht.2 hs).le
    rw [fList_cons, vList_cons]
    have hx := Nat.mul_lt_mul_of_pos_left ht.1 d.head.1
    rw [← mul_assoc] at hx
    exact Nat.add_lt_add_of_lt_of_le hx hi

theorem tail_ge_two {b : ℕ} {s : List ℕ} (d : Dig (b-1) s)
    (h : b^s.length < b*s.prod) : ∀ x ∈ s, 2 ≤ x := by
  induction s with
  | nil => simp
  | cons x s ih =>
    have ht := high_prod_cons d.head.2 h
    have hp := (prod_bound (b:=b) d.tail).trans
      (Nat.pow_le_pow_left (Nat.sub_le b 1) s.length)
    intro y hy
    rcases List.mem_cons.1 hy with rfl | hy
    · by_contra! hsmall
      have := Nat.mul_le_mul_right s.prod (show y ≤ 1 by omega)
      simp only [one_mul] at this
      omega
    · exact ih d.tail ht.2 y hy

theorem baseless_pattern {b n : ℕ} (hb : 3 ≤ b) (hn : IsBaseless b n)
    {a : ℕ} {s : List ℕ} (he : (Nat.digits b n).reverse = a::s) :
    b^s.length < b*s.prod ∧ (∀ x ∈ s, 2 ≤ x) ∧
    b^s.length < b*(b-1)^s.length ∧ a*s.prod < b^s.length := by
  have d : Dig (b-1) (a::s) := by
    rw [← he]
    intro x hx
    rw [List.mem_reverse] at hx
    have := Nat.digits_lt_base (by omega : 1 < b) hx
    exact ⟨digits_pos hb hn x hx, by omega⟩
  have hv : vList b (a::s) = n := by rw [← he, vList_reverse, Nat.ofDigits_digits]
  have eq : fList (a::s) = vList b (a::s) := by rw [hv, ← he]; exact hn.2
  have hi := tail_product hb d eq
  refine ⟨hi, tail_ge_two d.tail hi, hi.trans_le
    (Nat.mul_le_mul_left b (prod_bound (b:=b) d.tail)), ?_⟩
  rw [fList_cons, vList_cons] at eq
  have hs : s ≠ [] := by
    intro hz
    simp [hz, vList, fList] at hv eq
    have h := hn.1
    nlinarith
  have hr := residual_pos d.tail hi hs
  apply Nat.lt_of_mul_lt_mul_left (a:=a)
  nlinarith

#print axioms baseless_pattern
end Baseless

namespace Baseless

/-- After taking any number of further digits, the product bound still holds. -/
theorem subtail_high {b : ℕ} (p s : List ℕ) (d : Dig (b-1) (p++s))
    (h : b^(p++s).length < b*(p++s).prod) :
    b^s.length < b*s.prod := by
  induction p with
  | nil => exact h
  | cons x p ih =>
    rw [List.cons_append] at h d
    exact ih d.tail (high_prod_cons d.head.2 h).2

/-- Exact test used by the independent verifier on all nonterminal prefixes. -/
theorem prefix_window {b a : ℕ} (hb : 3 ≤ b) (p s : List ℕ)
    (d : Dig (b-1) (a::(p++s))) (hs : s ≠ [])
    (eq : fList (a::(p++s)) = vList b (a::(p++s))) :
    fList (a::p)*s.prod < vList b (a::p)*b^s.length ∧
    vList b (a::p)*b^s.length < (fList (a::p)+(b-1))*s.prod := by
  have hp := subtail_high p s d.tail (tail_product hb d eq)
  have ds : Dig (b-1) s := fun x hx => d.tail x (List.mem_append_right p hx)
  have hlo := residual_pos ds hp hs
  have hhi := residual_upper hb ds
  change fList ((a::p)++s) = vList b ((a::p)++s) at eq
  rw [fList, vList, List.foldl_append, List.foldl_append, foldl_f, foldl_v] at eq
  change fList (a::p) * s.prod + fList s =
    vList b (a::p) * b^s.length + vList b s at eq
  rw [add_mul]
  omega

theorem shorter_limit {b n L : ℕ} (hb : 3 ≤ b) (hn : IsBaseless b n)
    (threshold : b*(b-1)^L ≤ b^L) : (Nat.digits b n).length ≤ L := by
  have prop : ∀ k ≥ L, b*(b-1)^k ≤ b^k := by
    intro k hk
    induction k, hk using Nat.le_induction with
    | base => exact threshold
    | succ k _ ih =>
      rw [pow_succ, pow_succ, ← mul_assoc]
      exact Nat.mul_le_mul ih (Nat.sub_le b 1)
  rw [← List.length_reverse]
  cases he : (Nat.digits b n).reverse with
  | nil => simp
  | cons a s =>
    have h := (baseless_pattern hb hn he).2.2.1
    rw [List.length_cons]
    by_contra! hbad
    exact (not_lt_of_ge (prop s.length (by omega))) h

theorem length_38 {n : ℕ} (h : IsBaseless 38 n) : (Nat.digits 38 n).length ≤ 137 :=
  shorter_limit (by decide) h (by decide +kernel)

theorem example_38 : IsBaseless 38 324224 := by
  exact ⟨by decide, by simp [fb, fList]⟩

/-- Every square base k², k ≥ 3, has at least two solutions, with digits
(1,k) and (k-1,k). -/
theorem two_digit {a x b : ℕ} (ha : 0 < a) (ha' : a < b) (hx : x < b)
    (eq : (a*a+x)*x = a*b+x) : IsBaseless b (a*b+x) := by
  have hb : 1 < b := by omega
  have hn := Nat.le_mul_of_pos_left b ha
  have hd : (a*b+x)/b = a := by
    rw [Nat.add_comm, Nat.add_mul_div_right _ _ (by omega), Nat.div_eq_of_lt hx, zero_add]
  have hm : (a*b+x)%b = x := by simp [Nat.mod_eq_of_lt hx]
  refine ⟨by omega, ?_⟩
  rw [fb_step hb (by omega), hd, hm, fb_step hb ha, Nat.div_eq_of_lt ha',
      Nat.mod_eq_of_lt ha', fb_zero, zero_add, eq]

theorem square_nonunique {k : ℕ} (h : 3 ≤ k) : ¬ UniqueBase (k*k) := by
  obtain ⟨t, rfl⟩ : ∃ t, k = t+3 := ⟨k-3, by omega⟩
  have h1 := two_digit (a:=1) (x:=t+3) (b:=(t+3)*(t+3))
    (by omega) (by nlinarith) (by nlinarith) (by ring)
  have h2 := two_digit (a:=t+2) (x:=t+3) (b:=(t+3)*(t+3))
    (by omega) (by nlinarith) (by nlinarith) (by ring)
  rintro ⟨z,_,hu⟩
  have he := (hu _ h1).trans (hu _ h2).symm
  have hlt := Nat.mul_lt_mul_of_pos_right (by omega : 1 < t+2)
    (by positivity : 0 < (t+3)*(t+3))
  omega

#print axioms prefix_window
#print axioms length_38
#print axioms example_38
#print axioms square_nonunique
end Baseless

namespace Baseless

/-- Two distinct two-digit solutions in the same nonsquare base.
The leading digits are 2 and 3. -/
theorem witnesses23 {u y : ℕ} (hu : 11 ≤ u) (hy : 25 ≤ y)
    (he : 3*(u*(2*u+3)) = y*(y+8)) :
    let b := u*(2*u+3)
    IsBaseless b (2*b+2*u) ∧ IsBaseless b (3*b+y) ∧ 2*b+2*u < 3*b+y := by
  dsimp
  have ha : 2*u < u*(2*u+3) := by nlinarith
  have hb : y < u*(2*u+3) := by nlinarith
  exact ⟨two_digit (by decide) (by omega) ha (by ring),
    two_digit (by decide) (by omega) hb (by nlinarith), by omega⟩

/-- A Pell recurrence gives arbitrarily large bases ≡ 3 mod 4 with two solutions. -/
theorem nonsquare_family (L : ℕ) :
    ∃ b : ℕ, L < b ∧ b % 4 = 3 ∧ (∃ i j, IsBaseless b i ∧ IsBaseless b j ∧ i < j) := by
  have family : ∀ n : ℕ, ∃ u y : ℕ, n + 11 ≤ u ∧ 25 ≤ y ∧ u % 4 = 3 ∧
        3*(u*(2*u+3)) = y*(y+8) := by
    intro n
    induction n with
    | zero => exact ⟨11,25,by decide,by decide,by decide,by decide⟩
    | succ n ih =>
      obtain ⟨u,y,h1,h2,h3,h4⟩ := ih
      refine ⟨49*u+20*y+116,120*u+49*y+282,by omega,by omega,by omega,?_⟩
      nlinarith
  obtain ⟨u,y,h1,h2,h3,h4⟩ := family L
  refine ⟨u*(2*u+3),by nlinarith,?_,_,_,witnesses23 (by omega) h2 h4⟩
  rw [Nat.mul_mod, h3, show (2*u+3)%4 = 1 by omega]

#print axioms nonsquare_family
end Baseless
