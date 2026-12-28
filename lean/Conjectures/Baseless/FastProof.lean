import Conjectures.Baseless.Fast
import Conjectures.Baseless.Intervals
import Conjectures.Baseless.Enumeration
import Conjectures.Baseless.Witnesses

/-! Correctness of the functions compiled and run by Main38.lean.
The proofs below do not assume the output of the compiled program. -/
namespace Fast38
open Baseless Baseless.Multisets

structure Bad (v f : ℕ) (s : List ℕ) : Prop where
  dig : Dig 37 s
  high : rich 38 s
  eq : f*s.prod + fList s = v*38^s.length + vList 38 s
  wrong : v*38^s.length + vList 38 s ≠ 324224

theorem Bad.step {v f x : ℕ} {s : List ℕ} (h : Bad v f (x::s)) :
    Bad (v*38+x) ((f+x)*x) s := by
  have he : v*38^(x::s).length + vList 38 (x::s) =
      (v*38+x)*38^s.length+vList 38 s := by
    rw [List.length_cons, pow_succ, vList_cons]; ring
  refine ⟨h.dig.tail,(high_prod_cons (b:=38) h.dig.head.2 h.high).2,?_,he ▸ h.wrong⟩
  rw [← he, ← h.eq, List.prod_cons, fList_cons]; ring

theorem Bad.window {v f : ℕ} {s : List ℕ} (h : Bad v f s) :
    f*s.prod ≤ v*38^s.length ∧ v*38^s.length < (f+37)*s.prod := by
  have hh : vList 38 s ≤ fList s := by
    by_cases hz : s = []
    · simp [hz, vList, fList]
    exact (residual_pos h.dig h.high hz).le
  have hu := residual_upper (b:=38) (by decide) h.dig
  have he := h.eq
  rw [add_mul]
  omega

theorem Bad.empty {v f : ℕ} (h : Bad v f []) : (v != f || v == 324224) = false := by
  have he := h.eq
  have hn := h.wrong
  simp [fList,vList] at he hn
  simp [he,hn]

theorem finish_reject {v f : ℕ} {s bag : List ℕ} (hyp : Bad v f s) (hp : s.Perm bag) :
    finish s.length bag v f = false := by
  induction s generalizing v f bag with
  | nil => exact hyp.empty
  | cons x s ih =>
    have hx : x ∈ bag := hp.mem_iff.mp List.mem_cons_self
    have he := hyp.eq
    have hu := hyp.window.2
    have hl := residual_pos hyp.dig hyp.high (by simp)
    have hlt : f*(x::s).prod < v*38^(x::s).length := by omega
    rw [List.length_cons] at hu hlt ⊢
    rw [finish, ← List.prod_eq_foldl, ← hp.prod_eq]
    simp only [decide_eq_true hlt, decide_eq_true hu, Bool.and_self, ite_true]
    by_contra! h
    have ht := List.all_eq_true.mp (Bool.eq_true_of_not_eq_false h) x (List.mem_eraseDups.mpr hx)
    have hs : s.Perm (bag.erase x) := by simpa using hp.erase x
    exact Bool.false_ne_true ((ih hyp.step hs).symm.trans ht)

def enclosure (s : List ℕ) (r t : ℕ) : Prop :=
  r*38^s.length ≤ scale*s.prod ∧ scale*s.prod < t*38^s.length

theorem consume {x r t : ℕ} {s : List ℕ} (hx : 0 < x)
    (h : enclosure (x::s) r t) : enclosure s (down r x) (up t x) := by
  unfold enclosure at h
  rw [List.prod_cons, List.length_cons,pow_succ] at h
  have h1 : down r x * x ≤ r*38 := Nat.div_mul_le_self _ _
  have h2 : t*38 < up t x*x := (Nat.div_lt_iff_lt_mul hx).mp (by unfold up; omega)
  constructor
  · apply Nat.le_of_mul_le_mul_right _ hx
    calc
      _ = down r x*x*38^s.length := by ring
      _ ≤ r*38*38^s.length := Nat.mul_le_mul_right _ h1
      _ = r*(38^s.length*38) := by ring
      _ ≤ _ := h.1
      _ = _ := by ring
  · apply Nat.lt_of_mul_lt_mul_right (a:=x)
    calc
      _ = scale*(x*s.prod) := by ring
      _ < _ := h.2
      _ = t*38*38^s.length := by ring
      _ ≤ up t x*x*38^s.length := Nat.mul_le_mul_right _ h2.le
      _ = _ := by ring

theorem interval_test {v f x r t N : ℕ} {s : List ℕ}
    (h : Bad v f s)
    (e : r*38^(x::s).length ≤ N*(x::s).prod ∧ N*(x::s).prod < t*38^(x::s).length) :
    f*38*r ≤ v*x*N ∧ v*x*N ≤ (f+37)*38*t := by
  rw [List.length_cons, pow_succ', List.prod_cons] at e
  have hr : r < t := Nat.lt_of_mul_lt_mul_right (e.1.trans_lt e.2)
  have he : Intervals.encloses N (t-r) (x*s.prod) (38*38^s.length) r := by
    rw [Intervals.encloses, Nat.add_sub_of_le hr.le]; exact e
  have hs := Intervals.window (by positivity) (by decide) he h.window.1 h.window.2.le
  rw [Nat.add_sub_of_le hr.le] at hs
  exact ⟨hs.1, hs.2.le⟩

theorem fits_true {v f x r t : ℕ} {s : List ℕ}
    (h : Bad v f s) (e : enclosure (x::s) r t) : fits v f x r t = true := by
  have hh := interval_test h e
  simp [fits, hh.1, hh.2]

theorem refine_reject (k : ℕ) {v f r t : ℕ} {s bag ds : List ℕ}
    (h : Bad v f s) (hp : s.Perm bag) (hd : ∀ x ∈ s, x ∈ ds)
    (e : enclosure s r t) :
    refineTail k s.length bag ds v f r t = false := by
  induction k generalizing v f r t s bag with
  | zero => exact finish_reject h hp
  | succ k ih =>
    cases s with
    | nil => exact h.empty
    | cons x s =>
      have hx := hd x List.mem_cons_self
      have hh := fits_true h.step e
      have hs : s.Perm (bag.erase x) := by simpa using hp.erase x
      have hi := ih h.step hs (fun y hy => hd y (List.mem_cons_of_mem _ hy))
        (consume h.dig.head.1 e)
      rw [refineTail]
      simp only [List.length_cons, beq_iff_eq, Nat.succ_ne_zero, ↓reduceIte]
      by_contra! hbad
      have ht := List.all_eq_true.mp (Bool.eq_true_of_not_eq_false hbad) x hx
      simp [hh,hi] at ht

theorem lookup_eq {i : ℕ} (hi : i < bins) : lookup table i = row i := by
  simp [lookup, table, hi]

theorem pair_in_row {a x i : ℕ} (ha : 1 ≤ a ∧ a ≤ 37) (hx : 2 ≤ x ∧ x ≤ 37)
    (h1 : a*i ≤ bins) (h2 : a*bins ≤ (a*a+37)*(i+2))
    (h3 : (pair a x).f*38*i ≤ (pair a x).v*x*bins)
    (h4 : (pair a x).v*x*bins ≤ ((pair a x).f+37)*38*(i+2)) :
    pair a x ∈ row i := by
  apply List.mem_flatMap.mpr
  refine ⟨a,by rw [List.mem_range'_1];omega,?_⟩
  simp only [decide_eq_true h1, decide_eq_true h2, Bool.and_self, ite_true]
  apply List.mem_filterMap.mpr
  exact ⟨x,by rw [List.mem_range'_1];omega,by simp [h3,h4]⟩

theorem row_ok {a x r : ℕ} {s : List ℕ}
    (h : Bad a (a*a) (x::s)) (ha : 1 ≤ a ∧ a ≤ 37) (hx : 2 ≤ x)
    (e : enclosure (x::s) r (r+38)) :
    pair a x ∈ lookup table (r/stride) := by
  let i := r/stride
  have he : Intervals.encloses bins 2 (x::s).prod (38^(x::s).length) i :=
    Intervals.bucket (D:=stride) (b:=38) (by decide) (by decide) e
  have hp : (x::s).prod < 38^(x::s).length :=
    (prod_bound (b:=38) h.dig).trans_lt (Nat.pow_lt_pow_left (by decide) (by simp))
  have hi : i < bins := by
    apply Nat.lt_of_mul_lt_mul_right (a:=38^(x::s).length)
    exact he.1.trans_lt (Nat.mul_lt_mul_of_pos_left hp (by decide))
  rw [lookup_eq hi]
  have hw := Intervals.window (u:=1) (T:=1) (by positivity) (by decide : 0 < 37)
    (show Intervals.encloses bins 2 (1*(x::s).prod) (1*38^(x::s).length) i by
      simpa only [one_mul] using he) h.window.1 h.window.2.le
  simp only [mul_one] at hw
  have h1 : a*i ≤ bins := by
    apply Nat.le_of_mul_le_mul_left _ ha.1
    rw [← mul_assoc]
    exact hw.1
  have hpair := interval_test h.step (show i*38^(x::s).length ≤ bins*(x::s).prod ∧
      bins*(x::s).prod < (i+2)*38^(x::s).length from he)
  exact pair_in_row ha ⟨hx,h.dig.head.2⟩ h1 hw.2.le hpair.1 hpair.2

def covers (mask : ℕ) (s : List ℕ) : Prop := ∀ x ∈ s, mask.testBit x = true

theorem inspect_reject {a x mask r : ℕ} {s bag ds : List ℕ}
    (h : Bad a (a*a) (x::s)) (ha : 1 ≤ a ∧ a ≤ 37) (hx : 2 ≤ x)
    (hp : (x::s).Perm bag) (hd : ∀ y ∈ x::s, y ∈ ds)
    (hm : covers mask (x::s)) (e : enclosure (x::s) r (r+38)) :
    inspectBag table bag ds (x::s).length mask r = false := by
  have hpair := row_ok h ha hx e
  have hbit : (mask &&& 2^x) ≠ 0 := by
    intro hz
    have := congrArg (fun n : ℕ => n.testBit x) hz
    simp [hm x List.mem_cons_self, Nat.testBit_two_pow_self] at this
  have hs : s.Perm (bag.erase x) := by simpa using hp.erase x
  have hr := refine_reject 2 h.step hs (ds:=ds)
    (fun y hy => hd y (List.mem_cons_of_mem _ hy)) (consume h.dig.head.1 e)
  rw [inspectBag]
  simp only [List.length_cons, beq_iff_eq, Nat.succ_ne_zero, ↓reduceIte]
  by_contra! hbad
  have ht := List.all_eq_true.mp (Bool.eq_true_of_not_eq_false hbad) _ hpair
  simp [pair,hbit, fits_true h.step e,hr] at ht

theorem choices_ok {r n x : ℕ} {visit : ℕ → ℕ → Bool}
    (h : choices r visit n = true) (hlo : 2 ≤ x) (hhi : x ≤ n+1)
    (ht : scale < (r*x/38+38)*38) : visit x (r*x/38) = true := by
  induction n with
  | zero => omega
  | succ n ih =>
    have hmono : r*x/38 ≤ r*(n+2)/38 := Nat.div_le_div_right (c:=38) (Nat.mul_le_mul_left r hhi)
    have hl : ¬ (r*(n+2)/38+38)*38 ≤ scale := by omega
    rw [choices,ite_eq_right hl, Bool.and_eq_true] at h
    by_cases hx : x=n+2
    · exact hx.symm ▸ h.1
    exact ih h.2 (by omega)

def Enc (bag : List ℕ) (r : ℕ) : Prop :=
  Intervals.encloses scale 38 bag.prod (38^bag.length) r

theorem Enc.cons {x r : ℕ} {bag : List ℕ} (e : Enc bag r) (hx : 2 ≤ x ∧ x ≤ 37) :
    Enc (x::bag) (r*x/38) := by
  rw [Enc,List.prod_cons,List.length_cons,pow_succ,mul_comm x]
  exact Intervals.extend (by decide) (by omega) (by omega) e

theorem Enc.perm {xs ys : List ℕ} {r : ℕ} (h : Enc xs r) (hp : xs.Perm ys) : Enc ys r := by
  rw [Enc,← hp.prod_eq, ← hp.length_eq]
  exact h

theorem Enc.alive {bag : List ℕ} {r : ℕ} (e : Enc bag r) (h : rich 38 bag) :
    scale < (r+38)*38 := Intervals.keep (by decide) e h

theorem covers_more {mask x : ℕ} {bag : List ℕ} (h : covers mask bag) :
    covers (mask ||| 2^x) (x::bag) := by
  intro y hy
  rcases List.mem_cons.mp hy with rfl|hy
  · simp [Nat.testBit_two_pow_self]
  · simp [h y hy]

def Safe (l : List ℕ) := ∀ (a x : ℕ) (s : List ℕ), 1 ≤ a ∧ a ≤ 37 → 2 ≤ x →
  (x::s).Perm l → Bad a (a*a) (x::s) → False

theorem inspect_safe {bag ds : List ℕ} {r mask : ℕ}
    (ok : inspectBag table bag ds bag.length mask r = true)
    (e : Enc bag r) (hd : ∀ y ∈ bag, y ∈ ds) (hm : covers mask bag) : Safe bag.reverse := by
  intro a x s ha hx hp h
  have p := hp.trans (List.reverse_perm bag)
  rw [← p.length_eq] at ok
  have hno := inspect_reject h ha hx p (ds:=ds) (mask:=mask) (r:=r)
    (fun y hy => hd y (p.mem_iff.mp hy)) (fun y hy => hm y (p.mem_iff.mp hy)) (e.perm p.symm)
  exact Bool.false_ne_true (hno.symm.trans ok)

theorem dfs_safe (xs : List ℕ) {fuel cap mask r : ℕ} {bag ds : List ℕ}
    (ok : dfs table fuel cap bag ds bag.length mask r = true)
    (e : Enc bag r) (hd : ∀ y ∈ bag, y ∈ ds) (hm : covers mask bag)
    (hlen : xs.length ≤ fuel) (sorted : xs.Pairwise (· ≥ ·))
    (bounds : ∀ y ∈ xs, 2 ≤ y ∧ y ≤ cap)
    (d : Dig 37 (bag.reverse++xs)) (hr : rich 38 (bag.reverse++xs)) :
    Safe (bag.reverse++xs) := by
  induction xs generalizing fuel cap mask r bag ds with
  | nil =>
    rw [List.append_nil]
    cases fuel with
    | zero => exact inspect_safe ok e hd hm
    | succ n =>
      rw [dfs,Bool.and_eq_true] at ok
      exact inspect_safe ok.1 e hd hm
  | cons x xs ih =>
    cases fuel with
    | zero => simp at hlen
    | succ n =>
      have hx := bounds x List.mem_cons_self
      have hxb := (d x (List.mem_append_right _ List.mem_cons_self)).2
      have ep := e.cons (x:=x) ⟨hx.1,hxb⟩
      have heq : bag.reverse++(x::xs) = (x::bag).reverse++xs := by simp
      rw [heq] at d hr ⊢
      have hr' := rich_left _ _ d hr
      have hk := (ep.perm (List.reverse_perm _).symm).alive hr'
      rw [dfs,Bool.and_eq_true] at ok
      have hn := choices_ok ok.2 hx.1 (by omega) hk
      have hs := List.pairwise_cons.mp sorted
      apply ih hn ep _ (covers_more hm) (by simpa using hlen) hs.2 _ d hr
      · intro y hy
        split
        next ht =>
          have he : ds.head? = some x := by simpa using ht
          rcases List.mem_cons.mp hy with rfl|hy'
          · exact List.mem_of_mem_head? (by rw [he]; simp)
          · exact hd _ hy'
        next =>
          rcases List.mem_cons.mp hy with rfl|hy'
          · exact List.mem_cons_self
          exact List.mem_cons_of_mem _ (hd _ hy')
      · intro y hy
        exact ⟨(bounds _ (List.mem_cons_of_mem _ hy)).1,hs.1 _ hy⟩

theorem seed_bounds (i j : ℕ) : ∀ x ∈ seed i j, x = 36 ∨ x = 37 := by
  intro x hx
  simp [seed,List.mem_replicate] at hx
  omega

theorem fold_mask (xs : List ℕ) (k : ℕ) :
    ∀ x ∈ xs, (xs.foldl (fun m y => m ||| 2^y) k).testBit x = true := by
  have monotone : ∀ (s : List ℕ) (m x : ℕ), m.testBit x = true →
      (s.foldl (fun r y => r ||| 2^y) m).testBit x = true := by
    intro s
    induction s with
    | nil => simp
    | cons y s ih =>
      intro m x ht
      rw [List.foldl_cons]
      apply ih
      simp [ht]
  induction xs generalizing k with
  | nil => simp
  | cons y ys ih =>
    intro x hx
    rw [List.foldl_cons]
    rcases List.mem_cons.mp hx with rfl|hs
    · apply monotone; simp [Nat.testBit_two_pow_self]
    · exact ih _ x hs

theorem fold_enc (xs : List ℕ) (h : ∀ x ∈ xs, 2 ≤ x ∧ x ≤ 37) :
    Enc xs.reverse (xs.foldl (fun r x => r*x/38) scale) := by
  suffices hh : ∀ (bag : List ℕ) (r : ℕ), Enc bag r →
      Enc (xs.reverse ++ bag) (xs.foldl (fun u x => u*x/38) r) by
    simpa using hh [] scale (by simp [Enc, Intervals.encloses])
  induction xs with
  | nil => simp
  | cons x xs ih =>
    intro bag r e
    rw [List.reverse_cons,List.append_assoc,List.singleton_append,List.foldl_cons]
    exact ih (fun y hy => h y (List.mem_cons_of_mem _ hy)) _ _ (e.cons (h _ List.mem_cons_self))

theorem task_safe {i j : ℕ} (ok : task table i j = true) (xs : List ℕ)
    (hlen : (seed i j ++ xs).length ≤ 136) (hs : xs.Pairwise (· ≥ ·))
    (bounds : ∀ y ∈ xs, 2 ≤ y ∧ y ≤ 35)
    (d : Dig 37 (seed i j ++ xs)) (hr : rich 38 (seed i j ++ xs)) :
    Safe (seed i j ++ xs) := by
  let l := seed i j
  have e := fold_enc l (fun x hx => by have := seed_bounds i j x hx; omega)
  have he := (e.perm (List.reverse_perm _)).alive (rich_left _ _ d hr)
  unfold task at ok
  dsimp only at ok
  rw [ite_eq_right (not_le_of_gt he)] at ok
  have hsub : ∀ x ∈ l.reverse, x ∈ [36,37] := by
    intro x hx
    simpa using seed_bounds i j x (List.mem_reverse.mp hx)
  have hm : covers (l.foldl (fun mask x => mask ||| 2^x) 0) l.reverse :=
    fun x hx => fold_mask l 0 x (List.mem_reverse.mp hx)
  have hx : xs.length ≤ 136-l.length := by
    rw [List.length_append] at hlen
    unfold l; omega
  have hn := dfs_safe xs (bag:=l.reverse) (by rw [List.length_reverse]; exact ok)
    e hsub hm hx hs bounds (by simpa using d) (by simpa using hr)
  simpa using hn

theorem split_top (k : ℕ) (l : List ℕ) (hs : l.Pairwise (· ≥ ·))
    (h : ∀ x ∈ l, 2 ≤ x ∧ x ≤ k+1) :
    ∃ i rest, l = List.replicate i (k+1) ++ rest ∧ rest.Pairwise (· ≥ ·) ∧
        ∀ x ∈ rest, 2 ≤ x ∧ x ≤ k := by
  induction l with
  | nil => exact ⟨0, [], by simp⟩
  | cons a t ih =>
    have hh := List.pairwise_cons.mp hs
    by_cases ha : a = k+1
    · obtain ⟨i,r,he,hr,hb⟩ := ih hh.2 (fun x hx => h _ (List.mem_cons_of_mem _ hx))
      exact ⟨i+1, r, by rw [he,ha,List.replicate_succ,List.cons_append],hr,hb⟩
    · refine ⟨0, a::t, rfl, hs, ?_⟩
      intro x hx
      have hcap := h _ List.mem_cons_self
      have hl := h _ hx
      rcases List.mem_cons.mp hx with rfl|hx
      · omega
      have := hh.1 x hx
      omega

theorem sorted_safe (ok : verify table = true) {l : List ℕ}
    (hlen : l.length ≤ 136) (hs : l.Pairwise (· ≥ ·))
    (bounds : ∀ x ∈ l, 2 ≤ x ∧ x ≤ 37) (hr : rich 38 l) : Safe l := by
  obtain ⟨i,xs,he,hx,bx⟩ := split_top 36 l hs bounds
  obtain ⟨j,ys,hf,hy,by'⟩ := split_top 35 xs hx bx
  have heq : l = seed i j ++ ys := by rw [he,hf,seed,List.append_assoc]
  have d : Dig 37 l := fun x hx' => by have := bounds x hx'; omega
  rw [heq] at hlen hr d ⊢
  have hn := hlen
  simp only [seed,List.length_append,List.length_replicate] at hn
  have hi := List.all_eq_true.mp ok i (List.mem_range.mpr (by omega))
  have hj := List.all_eq_true.mp hi j (List.mem_range.mpr (by omega))
  exact task_safe hj _ hlen hy by' d hr

theorem only (ok : verify table = true) {n : ℕ} (h : IsBaseless 38 n) : n = 324224 := by
  have hv : vList 38 (Nat.digits 38 n).reverse = n := by
    rw [vList_reverse, Nat.ofDigits_digits]
  have hf : fList (Nat.digits 38 n).reverse = n := h.2
  have hd : Dig 37 (Nat.digits 38 n).reverse := by
    intro x hx
    rw [List.mem_reverse] at hx
    have := Nat.digits_lt_base (by decide : 1 < 38) hx
    exact ⟨digits_pos (by decide) h x hx, by omega⟩
  have hl := length_38 h
  rw [← List.length_reverse] at hl
  have hn := h.1
  cases he : (Nat.digits 38 n).reverse with
  | nil => rw [he] at hv; simp [vList] at hv; omega
  | cons a t =>
    rw [he] at hv hf hd hl
    have pat := baseless_pattern (by decide) h he
    rw [vList_cons] at hv
    rw [fList_cons] at hf
    let l := t.mergeSort (· ≥ ·)
    have hp : t.Perm l := (List.mergeSort_perm _ _).symm
    have hs : l.Pairwise (· ≥ ·) := List.pairwise_mergeSort' _ _
    have hb : ∀ y ∈ l, 2 ≤ y ∧ y ≤ 37 := fun y hy =>
      ⟨pat.2.1 _ (hp.mem_iff.mpr hy),(hd.tail y (hp.mem_iff.mpr hy)).2⟩
    have hr : rich 38 l := by rw [rich,← hp.prod_eq, ← hp.length_eq]; exact pat.1
    have safe := sorted_safe ok (by rw [← hp.length_eq]; simp at hl; omega) hs hb hr
    by_contra hno
    have bad : Bad a (a*a) t := ⟨hd.tail,pat.1,hf.trans hv.symm, by rwa [hv]⟩
    cases t with
    | nil =>
      simp [vList] at hv
      simp [fList] at hf
      nlinarith only [hv,hf,hn]
    | cons x s => exact safe _ _ _ hd.head (pat.2.1 x List.mem_cons_self) hp bad

theorem unique38 (ok : verify table = true) : UniqueBase 38 :=
  ⟨324224, example_38, fun _ h => only ok h⟩

theorem classification (ok : verify table = true) {b : ℕ} (hb : 2 ≤ b) (hu : b ≤ 38) :
    UniqueBase b ↔ b = 6 ∨ b = 10 ∨ b = 38 := by
  by_cases h : b=38
  · subst b; exact iff_of_true (unique38 ok) (by simp)
  rw [Witnesses.small_classification hb (by omega)]
  simp [h]

theorem answer (ok : verify table = true) : conjecture :=
  ⟨38, by decide, by decide, by decide, unique38 ok⟩

#print axioms unique38
#print axioms classification
#print axioms answer
end Fast38

namespace Fast38
open Baseless

/-- Each row printed by the executable checks one of these 137 cases.
This is the precise interface between the proof and the external run. -/
theorem verify_iff_regions :
    verify table = true ↔ ∀ i : ℕ, i < 137 → region table i = true := by
  rw [verify, List.all_eq_true]
  simp only [List.mem_range]

theorem exact_result (rows : ∀ i : ℕ, i < 137 → region table i = true) :
    (∀ n, IsBaseless 38 n ↔ n = 324224) ∧
    IsLeast {b : ℕ | 1 < b ∧ b ≠ 6 ∧ b ≠ 10 ∧ UniqueBase b} 38 := by
  have ok := verify_iff_regions.mpr rows
  constructor
  · intro n
    exact ⟨only ok, by rintro rfl; exact example_38⟩
  refine ⟨⟨by decide,by decide,by decide,unique38 ok⟩,?_⟩
  intro b hb
  obtain ⟨hl, h6, h10, hu⟩ := hb
  by_contra! hlt
  have := (Witnesses.small_classification hl (by omega)).mp hu
  omega

#print axioms verify_iff_regions
#print axioms exact_result
end Fast38
