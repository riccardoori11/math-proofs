import Conjectures.Baseless.Spec

/-!
# A verified pruned search for baseless numbers

`search b D` lists all baseless `a` in base `b` whose base-`b` digits are all `≥ 1` and number at
most `D`; see `search_sound` and `search_complete`.

Depth-first search over big-endian digit strings. A state is `(F, V)`, the value of the
"add then multiply" fold and the numeric value of the prefix, with `m` digits still to come.
For a suffix `s` of `m ≥ 1` digits in `[1,c]`, `c = b - 1`, with product `P`, a solution needs
`F * P + fList s = V * b^m + value s`, where

* `P ≤ fList s ≤ P * (m + c - 1)`, `fList s ≤ c^2 + … + c^(m+1)`, `P ≤ c^m`;
* `1 + b + … + b^(m-1) ≤ value s ≤ b^m - 1`.

This confines `P` to an explicit interval `[lo,hi]`. The branch is cut if the interval is empty, or
if it contains no product of `m` digits. The latter is read off a precomputed table of all products
`P` of `m` digits with `b^m ≤ P * K`, consulted only when `b^m ≤ lo * K`. All arithmetic is exact.
-/

namespace Baseless

/-! ## Range trees: sets of naturals with a sound "no element in `[lo,hi]`" query -/

/-- A leaf holds one number; a node caches the least and greatest number below it. -/
inductive Tree where
  | leaf (v : ℕ)
  | node (mn mx : ℕ) (l r : Tree)

namespace Tree

def mn : Tree → ℕ
  | leaf v => v
  | node a _ _ _ => a

def mx : Tree → ℕ
  | leaf v => v
  | node _ a _ _ => a

/-- Node with correctly computed bounds. -/
def mk' (l r : Tree) : Tree :=
  node (bif Nat.ble l.mn r.mn then l.mn else r.mn) (bif Nat.ble l.mx r.mx then r.mx else l.mx) l r

/-- `false` guarantees that no element lies in `[lo,hi]`. -/
def hit (lo hi : ℕ) : Tree → Bool
  | leaf v => Nat.ble lo v && Nat.ble v hi
  | node a z l r =>
    bif Nat.ble a hi && Nat.ble lo z then hit lo hi l || hit lo hi r else false

/-- Build a balanced tree from the first `2^k` entries; return the rest as well. -/
def build : ℕ → List ℕ → Option Tree × List ℕ
  | 0, [] => (none, [])
  | 0, x :: xs => (some (leaf x), xs)
  | k + 1, xs =>
    match build k xs with
    | (none, r) => (none, r)
    | (some l, r) =>
      match build k r with
      | (none, r') => (some l, r')
      | (some t, r') => (some (mk' l t), r')

/-- Add one entry to a possibly empty tree. -/
def add (o : Option Tree) (x : ℕ) : Option Tree :=
  match o with
  | none => some (leaf x)
  | some t => some (mk' t (leaf x))

/-- A tree holding all entries of the list; `none` for the empty list. (`build` normally consumes
the whole list; leftovers, if any, are added one by one so that no adequacy proof is needed.) -/
def ofList (xs : List ℕ) : Option Tree :=
  let p := build (Nat.log2 xs.length + 1) xs
  p.2.foldl add p.1

end Tree

/-! ## Tables of digit products -/

/-- Merge two sorted lists, dropping duplicates. -/
def mergeAcc : ℕ → List ℕ → List ℕ → List ℕ → List ℕ
  | 0, xs, ys, acc => acc.reverseAux (xs ++ ys)
  | _ + 1, [], ys, acc => acc.reverseAux ys
  | _ + 1, x :: xs, [], acc => acc.reverseAux (x :: xs)
  | n + 1, x :: xs, y :: ys, acc =>
    bif Nat.blt x y then mergeAcc n xs (y :: ys) (x :: acc)
    else bif Nat.blt y x then mergeAcc n (x :: xs) ys (y :: acc)
    else mergeAcc n xs ys (x :: acc)

/-- All products `x * p` with `x ∈ ds`, `p ∈ S` that satisfy `t ≤ x * p * K`. -/
def nextProds (K t : ℕ) (S : List ℕ) : List ℕ → List ℕ
  | [] => []
  | x :: ds =>
    let r := nextProds K t S ds
    let u := (t + (x * K - 1)) / (x * K)
    let q := S.filterMap fun p => bif Nat.ble u p then some (x * p) else none
    mergeAcc (q.length + r.length) q r []

/-! ## The search -/

/-- Constants for the situation "`m` digits remain". -/
structure Level where
  m : ℕ
  /-- `b^m` -/
  B : ℕ
  /-- least value of `m` digits, `1 + b + … + b^(m-1)` -/
  R : ℕ
  /-- greatest `fList` of `m` digits, `c^2 + … + c^(m+1)` -/
  G : ℕ
  /-- `c^m` -/
  C : ℕ
  /-- contains every product `P` of `m` digits with `b^m ≤ P * K` -/
  tab : Option Tree

/-- Is there possibly a table entry in `[lo,hi]`? (`none` is the empty table.) -/
def tabHit (lo hi : ℕ) : Option Tree → Bool
  | none => false
  | some T => T.hit lo hi

/-- `false` guarantees that the state `(F, V)` with `l.m` digits left has no solution. -/
def ok (c K : ℕ) (l : Level) (F V : ℕ) : Bool :=
  bif Nat.beq l.m 0 then Nat.beq F V else
  let A := V * l.B
  bif Nat.ble (A + l.R) (F * l.C + l.G) then
    let q := F + l.m + c - 1
    let lo := (A + l.R + (q - 1)) / q
    let hi := (A + l.B - 1) / (F + 1)
    bif Nat.ble lo hi then
      bif Nat.ble l.B (lo * K) then tabHit lo hi l.tab else true
    else false
  else false

def dfs (ds : List ℕ) (b c K : ℕ) : List Level → ℕ → ℕ → List ℕ
  | [], F, V => bif Nat.beq F V then [V] else []
  | l :: ls, F, V =>
    ds.flatMap fun x =>
      let F' := (F + x) * x
      let V' := V * b + x
      bif ok c K l F' V' then dfs ds b c K ls F' V' else []

/-- Run the search for `n` more lengths. `l` is the level for `m` digits, `S` its product list,
`ls` the levels below it. -/
def run (ds : List ℕ) (b c K : ℕ) : ℕ → Level → List ℕ → List Level → List ℕ
  | 0, _, _, _ => []
  | n + 1, l, S, ls =>
    let ls' := l :: ls
    let B' := l.B * b
    let S' := nextProds K B' S ds.reverse
    let l' : Level := ⟨l.m + 1, B', l.B + l.R, c * (l.C * c) + l.G, l.C * c, Tree.ofList S'⟩
    dfs ds b c K ls' 0 0 ++ run ds b c K n l' S' ls'

def digitList (b : ℕ) : List ℕ := List.range' 1 (b - 1)

/-- Candidates produced by the pruned search. The table parameter `3 * b / 4` only affects speed. -/
def cands (b D : ℕ) : List ℕ :=
  run (digitList b) b (b - 1) (3 * b / 4) D ⟨0, 1, 0, 0, 1, some (.leaf 1)⟩ [1] []

/-- All baseless `a` in base `b` with at most `D` base-`b` digits, all of them `≥ 1`. -/
def search (b D : ℕ) : List ℕ := (cands b D).filter fun a => decide (IsBaseless b a)

/-! ## Correctness of trees and tables -/

theorem ble_iff {a b : ℕ} : Nat.ble a b = true ↔ a ≤ b := by rw [Nat.ble_eq]

namespace Tree

/-- `v` is a leaf of the tree, and all cached bounds on the way to it are right. -/
def Mem (v : ℕ) : Tree → Prop
  | leaf w => v = w
  | node a z l r => a ≤ v ∧ v ≤ z ∧ (Mem v l ∨ Mem v r)

theorem Mem.bounds {v : ℕ} : ∀ {t : Tree}, t.Mem v → t.mn ≤ v ∧ v ≤ t.mx
  | leaf _, h => by simp only [Mem] at h; simp [mn, mx, h]
  | node _ _ _ _, h => ⟨h.1, h.2.1⟩

theorem mem_mk' {v : ℕ} {l r : Tree} (h : l.Mem v ∨ r.Mem v) : (mk' l r).Mem v := by
  have e1 : (bif Nat.ble l.mn r.mn then l.mn else r.mn) = min l.mn r.mn := by
    rcases Nat.lt_or_ge r.mn l.mn with h | h
    · have : Nat.ble l.mn r.mn = false := by
        rw [Bool.eq_false_iff, ne_eq, Nat.ble_eq]; omega
      rw [this]; simp; omega
    · rw [ble_iff.2 h]; simp [h]
  have e2 : (bif Nat.ble l.mx r.mx then r.mx else l.mx) = max l.mx r.mx := by
    rcases Nat.lt_or_ge r.mx l.mx with h | h
    · have : Nat.ble l.mx r.mx = false := by
        rw [Bool.eq_false_iff, ne_eq, Nat.ble_eq]; omega
      rw [this]; simp; omega
    · rw [ble_iff.2 h]; simp [h]
  rw [mk', e1, e2]
  refine ⟨?_, ?_, h⟩ <;> rcases h with h | h <;> have := h.bounds <;> omega

theorem hit_of_mem {v lo hi : ℕ} (h1 : lo ≤ v) (h2 : v ≤ hi) :
    ∀ {t : Tree}, t.Mem v → t.hit lo hi = true
  | leaf w, h => by
    simp only [Mem] at h
    subst h
    simp [hit, h1, h2]
  | node a z l r, h => by
    obtain ⟨ha, hz, h⟩ := h
    have e1 : Nat.ble a hi = true := ble_iff.2 (ha.trans h2)
    have e2 : Nat.ble lo z = true := ble_iff.2 (h1.trans hz)
    simp only [hit, e1, e2, Bool.and_self, Bool.cond_true, Bool.or_eq_true]
    exact h.imp (hit_of_mem h1 h2) (hit_of_mem h1 h2)

/-- `v` is in a possibly empty tree. -/
def OMem (v : ℕ) (o : Option Tree) : Prop := ∃ t, o = some t ∧ t.Mem v

theorem build_mem {v : ℕ} : ∀ (k : ℕ) (xs : List ℕ), v ∈ xs →
    OMem v (build k xs).1 ∨ v ∈ (build k xs).2
  | 0, [], h => by simp at h
  | 0, x :: xs, h => by
    rcases List.mem_cons.1 h with h | h
    · exact Or.inl ⟨_, rfl, h⟩
    · exact Or.inr h
  | k + 1, xs, h => by
    have ih := build_mem k xs h
    rw [build]
    split
    · rename_i r e
      rw [e] at ih
      exact ih
    · rename_i l r e
      rw [e] at ih
      have ih2 : v ∈ r → _ := build_mem k r
      split
      · rename_i r' e'
        rw [e'] at ih2
        rcases ih with ih | ih
        · exact Or.inl ih
        · rcases ih2 ih with ⟨_, h, _⟩ | h
          · simp at h
          · exact Or.inr h
      · rename_i t r' e'
        rw [e'] at ih2
        rcases ih with ⟨_, h, hm⟩ | ih
        · cases h
          exact Or.inl ⟨_, rfl, mem_mk' (Or.inl hm)⟩
        · rcases ih2 ih with ⟨_, h, hm⟩ | h
          · cases h
            exact Or.inl ⟨_, rfl, mem_mk' (Or.inr hm)⟩
          · exact Or.inr h

theorem add_mem {v x : ℕ} {o : Option Tree} (h : OMem v o ∨ v = x) : OMem v (add o x) := by
  cases o with
  | none =>
    rcases h with ⟨_, h, _⟩ | h
    · simp at h
    · exact ⟨_, rfl, h⟩
  | some t =>
    refine ⟨_, rfl, mem_mk' ?_⟩
    rcases h with ⟨_, h, hm⟩ | h
    · cases h; exact Or.inl hm
    · exact Or.inr h

theorem foldl_add_mem {v : ℕ} : ∀ (xs : List ℕ) (o : Option Tree), OMem v o ∨ v ∈ xs →
    OMem v (xs.foldl add o)
  | [], o, h => by simpa using h
  | x :: xs, o, h => by
    refine foldl_add_mem xs _ ?_
    rcases h with h | h
    · exact Or.inl (add_mem (Or.inl h))
    · rcases List.mem_cons.1 h with h | h
      · exact Or.inl (add_mem (Or.inr h))
      · exact Or.inr h

theorem ofList_mem {v : ℕ} {xs : List ℕ} (h : v ∈ xs) : OMem v (ofList xs) :=
  foldl_add_mem _ _ (build_mem _ _ h)

end Tree

theorem mem_mergeAcc {v : ℕ} : ∀ (n : ℕ) (xs ys acc : List ℕ), v ∈ xs ∨ v ∈ ys ∨ v ∈ acc →
    v ∈ mergeAcc n xs ys acc
  | 0, xs, ys, acc, h => by
    simp only [mergeAcc, List.reverseAux_eq, List.mem_append, List.mem_reverse]; tauto
  | n + 1, [], ys, acc, h => by
    simp only [mergeAcc, List.reverseAux_eq, List.mem_append, List.mem_reverse]
    simp only [List.not_mem_nil, false_or] at h; tauto
  | n + 1, x :: xs, [], acc, h => by
    simp only [mergeAcc, List.reverseAux_eq, List.mem_append, List.mem_reverse]
    simp only [List.not_mem_nil, false_or] at h; tauto
  | n + 1, x :: xs, y :: ys, acc, h => by
    rw [mergeAcc]
    cases h1 : Nat.blt x y with
    | true =>
      refine mem_mergeAcc n _ _ _ ?_
      simp only [List.mem_cons] at h ⊢; tauto
    | false =>
      cases h2 : Nat.blt y x with
      | true =>
        refine mem_mergeAcc n _ _ _ ?_
        simp only [List.mem_cons] at h ⊢; tauto
      | false =>
        have e : x = y := by
          rw [Bool.eq_false_iff, ne_eq, Nat.blt_eq] at h1 h2; omega
        subst e
        refine mem_mergeAcc n _ _ _ ?_
        simp only [List.mem_cons] at h ⊢; tauto

theorem mem_nextProds {K t x p : ℕ} {S : List ℕ} (hp : p ∈ S) (ht : t ≤ x * p * K) :
    ∀ {ds : List ℕ}, x ∈ ds → x * p ∈ nextProds K t S ds
  | [], h => by simp at h
  | y :: ds, h => by
    rw [nextProds]
    refine mem_mergeAcc _ _ _ _ ?_
    rcases List.mem_cons.1 h with h | h
    · subst h
      left
      rw [List.mem_filterMap]
      refine ⟨p, hp, ?_⟩
      have hu : (t + (x * K - 1)) / (x * K) ≤ p := by
        rcases Nat.eq_zero_or_pos (x * K) with h0 | h0
        · rw [h0, Nat.div_zero]; exact Nat.zero_le _
        · rw [← Nat.lt_succ_iff, Nat.div_lt_iff_lt_mul h0]
          have : p.succ * (x * K) = x * p * K + x * K := by rw [Nat.succ_eq_add_one]; ring
          omega
      simp only [ble_iff.2 hu, Bool.cond_true]
    · exact Or.inr (Or.inl (mem_nextProds hp ht h))

/-! ## Bounds for digit strings -/

/-- Numeric value of a big-endian digit string. -/
def vList (b : ℕ) (s : List ℕ) : ℕ := s.foldl (fun v x => v * b + x) 0

/-- All entries lie in `[1,c]`. -/
def Dig (c : ℕ) (s : List ℕ) : Prop := ∀ x ∈ s, 1 ≤ x ∧ x ≤ c

theorem foldl_f (s : List ℕ) : ∀ F : ℕ,
    s.foldl (fun v x => (v + x) * x) F = F * s.prod + fList s := by
  induction s with
  | nil => simp [fList]
  | cons x s ih =>
    intro F
    have h0 := ih ((0 + x) * x)
    simp only [fList, List.foldl_cons, List.prod_cons] at h0 ⊢
    rw [ih, h0]; simp only [fList]; ring

theorem foldl_v (b : ℕ) (s : List ℕ) : ∀ V : ℕ,
    s.foldl (fun v x => v * b + x) V = V * b ^ s.length + vList b s := by
  induction s with
  | nil => simp [vList]
  | cons x s ih =>
    intro V
    have h0 := ih (0 * b + x)
    simp only [vList, List.foldl_cons, List.length_cons] at h0 ⊢
    rw [ih, h0]; simp only [vList]; ring

theorem fList_cons (x : ℕ) (s : List ℕ) : fList (x :: s) = x * x * s.prod + fList s := by
  have := foldl_f s ((0 + x) * x)
  rw [fList, List.foldl_cons, this]; ring

theorem vList_cons (b x : ℕ) (s : List ℕ) :
    vList b (x :: s) = x * b ^ s.length + vList b s := by
  have := foldl_v b s (0 * b + x)
  rw [vList, List.foldl_cons, this]; ring

theorem Dig.tail {c x : ℕ} {s : List ℕ} (h : Dig c (x :: s)) : Dig c s :=
  fun y hy => h y (List.mem_cons_of_mem _ hy)

theorem Dig.head {c x : ℕ} {s : List ℕ} (h : Dig c (x :: s)) : 1 ≤ x ∧ x ≤ c :=
  h x List.mem_cons_self

theorem Dig.prod_pos {c : ℕ} : ∀ {s : List ℕ}, Dig c s → 1 ≤ s.prod
  | [], _ => by simp
  | x :: s, h => by
    rw [List.prod_cons]; exact Nat.mul_pos h.head.1 h.tail.prod_pos

theorem prod_le_fList {c : ℕ} : ∀ {s : List ℕ}, Dig c s → s ≠ [] → s.prod ≤ fList s
  | [], _, h => absurd rfl h
  | x :: s, h, _ => by
    rw [List.prod_cons, fList_cons]
    have := Nat.mul_le_mul_right s.prod (Nat.le_mul_of_pos_left x h.head.1)
    omega

theorem fList_le {c : ℕ} : ∀ {s : List ℕ}, Dig c s → s ≠ [] →
    fList s ≤ s.prod * (s.length + c - 1)
  | [], _, h => absurd rfl h
  | [x], h, _ => by
    have := h.head.2
    simp only [fList_cons, List.prod_cons, List.prod_nil, List.length_cons, List.length_nil]
    simp only [fList, List.foldl_nil]
    have e : 0 + 1 + c - 1 = c := by omega
    rw [e]; nlinarith
  | x :: y :: s, h, _ => by
    have ih := fList_le h.tail (by simp)
    obtain ⟨h1, h2⟩ := h.head
    have e0 : (x :: y :: s).prod = x * (y :: s).prod := List.prod_cons
    rw [fList_cons, e0]
    set P := (y :: s).prod
    simp only [List.length_cons] at ih ⊢
    obtain ⟨u, rfl⟩ := Nat.exists_eq_add_of_le h1
    obtain ⟨w, rfl⟩ := Nat.exists_eq_add_of_le h2
    have e1 : s.length + 1 + (1 + u + w) - 1 = s.length + 1 + u + w := by omega
    have e2 : s.length + 1 + 1 + (1 + u + w) - 1 = s.length + 2 + u + w := by omega
    rw [e1] at ih; rw [e2]
    have : (1 + u) * (1 + u) * P + P * (s.length + 1 + u + w) + P * (u * (s.length + w))
        = (1 + u) * P * (s.length + 2 + u + w) := by ring
    have := Nat.zero_le (P * (u * (s.length + w)))
    omega

theorem vList_lt {b c : ℕ} (hc : c < b) : ∀ {s : List ℕ}, Dig c s → vList b s + 1 ≤ b ^ s.length
  | [], _ => by simp [vList]
  | x :: s, h => by
    have ih := vList_lt hc h.tail
    rw [vList_cons, List.length_cons, pow_succ']
    have : (x + 1) * b ^ s.length ≤ b * b ^ s.length :=
      Nat.mul_le_mul_right _ (by have := h.head.2; omega)
    rw [add_mul, one_mul] at this
    omega

/-! ## Correctness of the search -/

/-- The constants of a level are correct. -/
structure LOK (b c K : ℕ) (l : Level) : Prop where
  hB : l.B = b ^ l.m
  hR : ∀ s, Dig c s → s.length = l.m → l.R ≤ vList b s
  hG : ∀ s, Dig c s → s.length = l.m → fList s ≤ l.G
  hC : ∀ s, Dig c s → s.length = l.m → s.prod ≤ l.C
  hT : ∀ s, Dig c s → s.length = l.m → l.B ≤ s.prod * K → Tree.OMem s.prod l.tab

/-- The product list of a level is complete. -/
def SOK (c K : ℕ) (l : Level) (S : List ℕ) : Prop :=
  ∀ s, Dig c s → s.length = l.m → l.B ≤ s.prod * K → s.prod ∈ S

theorem ok_complete {b c K : ℕ} (hc : c < b) {l : Level} (hl : LOK b c K l) {F V : ℕ}
    {s : List ℕ} (hs : Dig c s) (hlen : s.length = l.m)
    (h : s.foldl (fun v x => (v + x) * x) F = s.foldl (fun v x => v * b + x) V) :
    ok c K l F V = true := by
  rw [foldl_f, foldl_v, hlen, ← hl.hB] at h
  rw [ok]
  cases h0 : Nat.beq l.m 0 with
  | true =>
    have h0 : l.m = 0 := Nat.eq_of_beq_eq_true h0
    have hs0 : s = [] := List.length_eq_zero_iff.1 (hlen.trans h0)
    subst hs0
    have hB : l.B = 1 := by rw [hl.hB, h0, pow_zero]
    simp only [List.prod_nil, fList, vList, List.foldl_nil, hB, mul_one, add_zero] at h
    subst h
    simp
  | false =>
    have h0 : l.m ≠ 0 := by
      intro e; rw [e] at h0; simp at h0
    have hne : s ≠ [] := by
      intro e; subst e; exact h0 hlen.symm
    have hP := hs.prod_pos
    have g1 := prod_le_fList hs hne
    have g2 := fList_le hs hne
    rw [hlen] at g2
    have w1 := hl.hR s hs hlen
    have w2 := vList_lt hc hs
    rw [hlen, ← hl.hB] at w2
    have hG := hl.hG s hs hlen
    have hC := Nat.mul_le_mul_left F (hl.hC s hs hlen)
    have hT := hl.hT s hs hlen
    set P := s.prod
    have hc1 : 1 ≤ c := by
      obtain ⟨x, hx⟩ := List.exists_mem_of_ne_nil s hne
      exact (hs x hx).1.trans (hs x hx).2
    have c1 : Nat.ble (V * l.B + l.R) (F * l.C + l.G) = true := ble_iff.2 (by omega)
    have q0 : F + l.m + c - 1 = F + (l.m + c - 1) := by omega
    have hlo : (V * l.B + l.R + (F + l.m + c - 1 - 1)) / (F + l.m + c - 1) ≤ P := by
      rw [q0]
      have hq : 0 < F + (l.m + c - 1) := by omega
      rw [← Nat.lt_succ_iff, Nat.div_lt_iff_lt_mul hq]
      have : P.succ * (F + (l.m + c - 1)) = F * P + P * (l.m + c - 1) + (F + (l.m + c - 1)) := by
        rw [Nat.succ_eq_add_one]; ring
      omega
    have hhi : P ≤ (V * l.B + l.B - 1) / (F + 1) := by
      rw [Nat.le_div_iff_mul_le (by omega : 0 < F + 1)]
      have : P * (F + 1) = F * P + P := by ring
      omega
    simp only [Bool.cond_false, c1, Bool.cond_true, ble_iff.2 (hlo.trans hhi)]
    cases c2 : Nat.ble l.B ((V * l.B + l.R + (F + l.m + c - 1 - 1)) / (F + l.m + c - 1) * K) with
    | false => rfl
    | true =>
      rw [Nat.ble_eq] at c2
      obtain ⟨T, e, hm⟩ := hT (c2.trans (Nat.mul_le_mul_right K hlo))
      rw [e]
      exact Tree.hit_of_mem hlo hhi hm

/-- A list of levels for `k-1, …, 1, 0` remaining digits. -/
def Chain (b c K : ℕ) : List Level → Prop
  | [] => True
  | l :: ls => l.m = ls.length ∧ LOK b c K l ∧ Chain b c K ls

theorem dfs_complete {b c K : ℕ} (hc : c < b) {ds : List ℕ} (hds : ∀ x, 1 ≤ x → x ≤ c → x ∈ ds) :
    ∀ (ls : List Level) (F V : ℕ) (s : List ℕ), Chain b c K ls → Dig c s → s.length = ls.length →
      s.foldl (fun v x => (v + x) * x) F = s.foldl (fun v x => v * b + x) V →
      s.foldl (fun v x => v * b + x) V ∈ dfs ds b c K ls F V
  | [], F, V, s, _, _, hlen, h => by
    obtain rfl := List.length_eq_zero_iff.1 hlen
    simp only [List.foldl_nil] at h ⊢
    subst h
    simp [dfs]
  | l :: ls, F, V, [], _, _, hlen, _ => by simp at hlen
  | l :: ls, F, V, x :: s, hch, hs, hlen, h => by
    obtain ⟨hm, hl, hch⟩ := hch
    simp only [List.length_cons, Nat.add_right_cancel_iff] at hlen
    simp only [List.foldl_cons] at h ⊢
    rw [dfs, List.mem_flatMap]
    refine ⟨x, hds x hs.head.1 hs.head.2, ?_⟩
    simp only [ok_complete hc hl hs.tail (hlen.trans hm.symm) h, Bool.cond_true]
    exact dfs_complete hc hds ls _ _ s hch hs.tail hlen h

theorem next_SOK {b c K : ℕ} (hc : c < b) {ds : List ℕ} (hds : ∀ x, 1 ≤ x → x ≤ c → x ∈ ds)
    {l : Level} {S : List ℕ} (hS : SOK c K l S) {s : List ℕ} (hs : Dig c s)
    (hlen : s.length = l.m + 1) (h : l.B * b ≤ s.prod * K) :
    s.prod ∈ nextProds K (l.B * b) S ds.reverse := by
  match s, hs, hlen, h with
  | x :: s, hs, hlen, h =>
    simp only [List.length_cons, Nat.add_right_cancel_iff] at hlen
    rw [List.prod_cons] at h ⊢
    refine mem_nextProds (hS s hs.tail hlen ?_) h
      (List.mem_reverse.2 (hds x hs.head.1 hs.head.2))
    by_contra hlt
    rw [not_le] at hlt
    have h1 : x * s.prod * K ≤ b * (s.prod * K) := by
      rw [mul_assoc]; exact Nat.mul_le_mul_right _ (hs.head.2.trans hc.le)
    have h2 : b * (s.prod * K) < b * l.B := Nat.mul_lt_mul_of_pos_left hlt (by omega)
    rw [mul_comm b l.B] at h2
    omega

theorem run_complete {b c K : ℕ} (hc : c < b) {ds : List ℕ} (hds : ∀ x, 1 ≤ x → x ≤ c → x ∈ ds) :
    ∀ (n : ℕ) (l : Level) (S : List ℕ) (ls : List Level) (s : List ℕ),
      l.m = ls.length → LOK b c K l → SOK c K l S → Chain b c K ls → Dig c s →
      l.m < s.length → s.length ≤ l.m + n → fList s = vList b s →
      vList b s ∈ run ds b c K n l S ls
  | 0, l, S, ls, s, _, _, _, _, _, h1, h2, _ => by omega
  | n + 1, l, S, ls, s, hm, hl, hS, hch, hs, h1, h2, h => by
    have hch' : Chain b c K (l :: ls) := ⟨hm, hl, hch⟩
    rw [run, List.mem_append]
    rcases Nat.lt_or_ge (l.m + 1) s.length with h3 | h3
    · right
      have hS' : ∀ s, Dig c s → s.length = l.m + 1 → l.B * b ≤ s.prod * K →
          s.prod ∈ nextProds K (l.B * b) S ds.reverse := fun s hs hlen h =>
        next_SOK hc hds hS hs hlen h
      refine run_complete hc hds n _ _ _ s ?_ ?_ hS' hch' hs h3 (by simp only; omega) h
      · simp [hm]
      · constructor
        · simp only [hl.hB, pow_succ]
        · rintro (_ | ⟨x, t⟩) ht hlen
          · simp at hlen
          · simp only [List.length_cons, Nat.add_right_cancel_iff] at hlen
            have := hl.hR t ht.tail hlen
            have h4 := Nat.le_mul_of_pos_left (b ^ t.length) ht.head.1
            rw [vList_cons]
            simp only [hl.hB, ← hlen] at *
            omega
        · rintro (_ | ⟨x, t⟩) ht hlen
          · simp at hlen
          · simp only [List.length_cons, Nat.add_right_cancel_iff] at hlen
            have h4 := hl.hG t ht.tail hlen
            have h5 := Nat.mul_le_mul (Nat.mul_le_mul ht.head.2 ht.head.2) (hl.hC t ht.tail hlen)
            have h6 : c * (l.C * c) = c * c * l.C := by ring
            rw [fList_cons]
            simp only [h6]
            omega
        · rintro (_ | ⟨x, t⟩) ht hlen
          · simp at hlen
          · simp only [List.length_cons, Nat.add_right_cancel_iff] at hlen
            rw [List.prod_cons, mul_comm]
            exact Nat.mul_le_mul (hl.hC t ht.tail hlen) ht.head.2
        · exact fun s hs hlen h => Tree.ofList_mem (hS' s hs hlen h)
    · left
      refine dfs_complete hc hds (l :: ls) 0 0 s hch' hs ?_ h
      simp only [List.length_cons]; omega

theorem vList_reverse (b : ℕ) (l : List ℕ) : vList b l.reverse = Nat.ofDigits b l := by
  rw [vList, List.foldl_reverse, Nat.ofDigits_eq_foldr]
  congr 1
  funext x v
  simp only [Nat.cast_id]; ring

/-- Everything listed by `search` is baseless. -/
theorem search_sound {b D a : ℕ} : a ∈ search b D → IsBaseless b a := by
  intro h
  rw [search, List.mem_filter] at h
  exact of_decide_eq_true h.2

/-- `search b D` finds every baseless number with at most `D` digits, all nonzero. -/
theorem search_complete {b D a : ℕ} (hb : 2 ≤ b) (h : IsBaseless b a)
    (hpos : ∀ x ∈ Nat.digits b a, 1 ≤ x) (hlen : (Nat.digits b a).length ≤ D) :
    a ∈ search b D := by
  rw [search, List.mem_filter]
  refine ⟨?_, decide_eq_true h⟩
  have hv : vList b (Nat.digits b a).reverse = a := by
    rw [vList_reverse, Nat.ofDigits_digits]
  have hf : fList (Nat.digits b a).reverse = a := h.2
  have key := run_complete (b := b) (c := b - 1) (K := 3 * b / 4) (by omega) (ds := digitList b)
    (fun x h1 h2 => by rw [digitList, List.mem_range'_1]; omega) D
    ⟨0, 1, 0, 0, 1, some (.leaf 1)⟩ [1] [] (Nat.digits b a).reverse rfl
    ⟨by simp, fun _ _ _ => Nat.zero_le _, ?_, ?_, ?_⟩ ?_ trivial ?_ ?_ ?_ (hf.trans hv.symm)
  · rw [hv] at key; exact key
  · intro s _ hs
    obtain rfl := List.length_eq_zero_iff.1 hs
    simp [fList]
  · intro s _ hs
    obtain rfl := List.length_eq_zero_iff.1 hs
    simp
  · intro s _ hs _
    obtain rfl := List.length_eq_zero_iff.1 hs
    exact ⟨_, rfl, by simp [Tree.Mem]⟩
  · intro s _ hs _
    obtain rfl := List.length_eq_zero_iff.1 hs
    simp
  · intro x hx
    rw [List.mem_reverse] at hx
    have := Nat.digits_lt_base (by omega : 1 < b) hx
    exact ⟨hpos x hx, by omega⟩
  · rw [List.length_reverse]
    refine List.length_pos_iff.2 ?_
    rw [Nat.digits_ne_nil_iff_ne_zero]
    have := h.1; omega
  · rw [List.length_reverse]; simpa using hlen

/-! ## Bases 6 and 10 -/

theorem search_6 : search 6 18 = [160] := by decide +kernel

theorem search_10 : search 10 42 = [8385] := by decide +kernel

end Baseless

#print axioms Baseless.search_sound
#print axioms Baseless.search_complete
#print axioms Baseless.search_6
#print axioms Baseless.search_10
