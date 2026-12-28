import Conjectures.Baseless.Bound

/-!
Verified reduction of base-38 uniqueness to a concrete, finite multiset traversal.
This file proves the correctness implication. The large evaluation is external.
-/
namespace Baseless.Multisets

def rich (b : ℕ) (s : List ℕ) : Prop := b^s.length < b*s.prod
instance (b : ℕ) (s : List ℕ) : Decidable (rich b s) := by unfold rich; infer_instance

/-- Check only permutations whose prefixes meet the exact feasibility condition. -/
def order (b target : ℕ) : ℕ → List ℕ → ℕ → ℕ → Bool
  | 0, _, V, F => decide (F = V → V = 1 ∨ V = target)
  | fuel+1, bag, V, F =>
    if F*bag.prod < V*b^bag.length ∧ V*b^bag.length < (F+(b-1))*bag.prod then
      bag.all fun x => order b target fuel (bag.erase x) (V*b+x) ((F+x)*x)
    else true

def checkBag (b target : ℕ) (bag : List ℕ) : Bool :=
  (List.range' 1 (b-1)).all fun a => order b target bag.length bag a (a*a)

/-- Append digits in weakly decreasing order, visiting each eligible bag once. -/
def generate (b target : ℕ) : ℕ → ℕ → List ℕ → Bool
  | 0, _, bag => checkBag b target bag
  | fuel+1, cap, bag =>
    if rich b bag then
      checkBag b target bag &&
        (List.range' 2 (cap-1)).all fun x => generate b target fuel x (bag++[x])
    else true

theorem order_sound {b target : ℕ} (hb : 3 ≤ b) (s : List ℕ) {bag : List ℕ}
    (hp : s.Perm bag) (d : Dig (b-1) s) (hr : rich b s)
    (V F : ℕ) (eq : F*s.prod+fList s = V*b^s.length+vList b s)
    (ok : order b target s.length bag V F = true) :
    V*b^s.length+vList b s = 1 ∨ V*b^s.length+vList b s = target := by
  induction s generalizing bag V F with
  | nil =>
    simp [fList, vList] at eq
    simpa [order,eq,vList] using ok
  | cons x s ih =>
    have hu := residual_upper hb d
    have hl := residual_pos d hr (by simp)
    have hw : F*bag.prod < V*b^bag.length ∧ V*b^bag.length < (F+(b-1))*bag.prod := by
      rw [← hp.prod_eq, ← hp.length_eq, add_mul]
      omega
    rw [List.length_cons, order, ite_eq_left hw] at ok
    have hx : x ∈ bag := hp.mem_iff.mp List.mem_cons_self
    have hnext := List.all_eq_true.mp ok x hx
    have hperm : s.Perm (bag.erase x) := by simpa using hp.erase x
    have hval : V*b^(x::s).length+vList b (x::s) =
        (V*b+x)*b^s.length+vList b s := by
      rw [List.length_cons, pow_succ, vList_cons]; ring
    rw [hval] at eq ⊢
    apply ih hperm d.tail (high_prod_cons d.head.2 hr).2 _ _ _ hnext
    rw [← eq, List.prod_cons, fList_cons]
    ring

theorem rich_left {b : ℕ} (p xs : List ℕ) (d : Dig (b-1) (p++xs))
    (hr : rich b (p++xs)) : rich b p := by
  have ds : Dig (b-1) (xs++p) := by
    intro x hx
    apply d
    exact List.mem_append.mpr (List.mem_append.mp hx).symm
  apply subtail_high xs p ds
  unfold rich at hr
  simpa only [List.length_append, List.prod_append, add_comm, mul_comm] using hr

theorem generate_sound {b target : ℕ} (xs : List ℕ) {bag : List ℕ} {cap fuel : ℕ}
    (hlen : xs.length ≤ fuel) (sorted : xs.Pairwise (· ≥ ·))
    (bounds : ∀ x ∈ xs, 2 ≤ x ∧ x ≤ cap)
    (d : Dig (b-1) (bag++xs)) (hr : rich b (bag++xs))
    (ok : generate b target fuel cap bag = true) :
    checkBag b target (bag++xs) = true := by
  induction xs generalizing fuel cap bag with
  | nil =>
    have hh := rich_left _ _ d hr
    rw [List.append_nil]
    cases fuel with
    | zero => exact ok
    | succ n =>
      simp only [generate, ite_eq_left hh, Bool.and_eq_true] at ok
      exact ok.1
  | cons x xs ih =>
    have hh := rich_left _ _ d hr
    cases fuel with
    | zero => simp at hlen
    | succ n =>
      simp only [generate, ite_eq_left hh, Bool.and_eq_true] at ok
      have hx := bounds x List.mem_cons_self
      have hx' : x ∈ List.range' 2 (cap-1) := by rw [List.mem_range'_1]; omega
      have next := List.all_eq_true.mp ok.2 x hx'
      have hs := List.pairwise_cons.mp sorted
      rw [show bag++(x::xs) = (bag++[x])++xs by simp] at d hr ⊢
      apply ih (by simp at hlen; exact hlen) hs.2 _ d hr next
      · intro y hy
        exact ⟨(bounds y (List.mem_cons_of_mem _ hy)).1, hs.1 y hy⟩

theorem only_of_generate {n b target L : ℕ} (hb : 3 ≤ b) (h : IsBaseless b n)
    (hlen : (Nat.digits b n).length ≤ L+1)
    (ok : generate b target L (b-1) [] = true) : n = target := by
  have hv : vList b (Nat.digits b n).reverse = n := by
    rw [vList_reverse, Nat.ofDigits_digits]
  have hf : fList (Nat.digits b n).reverse = n := h.2
  rw [← List.length_reverse] at hlen
  cases he : (Nat.digits b n).reverse with
  | nil => rw [he] at hv; simp [vList] at hv; have := h.1; omega
  | cons a s =>
    rw [he] at hv hf hlen
    have ds : Dig (b-1) (a::s) := by
      rw [← he]
      intro x hx
      rw [List.mem_reverse] at hx
      have := Nat.digits_lt_base (by omega : 1 < b) hx
      exact ⟨digits_pos hb h x hx, by omega⟩
    have pat := baseless_pattern hb h he
    let sorted := s.mergeSort (· ≥ ·)
    have hp : s.Perm sorted := (List.mergeSort_perm _ _).symm
    have hsort : sorted.Pairwise (· ≥ ·) := List.pairwise_mergeSort' _ _
    have hbound : ∀ x ∈ sorted, 2 ≤ x ∧ x ≤ b-1 := by
      intro x hx
      have hx' := hp.mem_iff.mpr hx
      exact ⟨pat.2.1 x hx', (ds.tail x hx').2⟩
    have d : Dig (b-1) ([]++sorted) := by
      intro x hx
      exact ds.tail x (hp.mem_iff.mpr hx)
    have hr : rich b ([]++sorted) := by
      rw [List.nil_append, rich, ← hp.prod_eq, ← hp.length_eq]
      exact pat.1
    have check := generate_sound sorted (by rw [← hp.length_eq]; simp at hlen; omega)
      hsort hbound d hr ok
    rw [List.nil_append, checkBag] at check
    have ha := ds.head
    have ha' : a ∈ List.range' 1 (b-1) := by rw [List.mem_range'_1]; omega
    have hcheck := List.all_eq_true.mp check a ha'
    rw [← hp.length_eq] at hcheck
    rw [vList_cons] at hv
    rw [fList_cons] at hf
    have hy := order_sound hb s hp ds.tail pat.1 a (a*a) (hf.trans hv.symm) hcheck
    rw [hv] at hy
    exact hy.resolve_left (ne_of_gt h.1)

theorem base38_of_check (ok : generate 38 324224 136 37 [] = true) :
    UniqueBase 38 := by
  exact ⟨324224, example_38, fun _ h => only_of_generate (by decide) h (length_38 h) ok⟩

theorem conjecture_of_check (ok : generate 38 324224 136 37 [] = true) :
    conjecture := ⟨38, by decide, by decide, by decide, base38_of_check ok⟩

-- Tiny regression case with all tail lengths through the new cap.
example : generate 4 6 4 3 [] = false := by decide +kernel
example : generate 6 160 9 5 [] = true := by decide +kernel

#print axioms conjecture_of_check
end Baseless.Multisets
