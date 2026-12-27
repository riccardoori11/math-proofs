import Mathlib
import Leanproofs.Baseless.Spec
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

/-- Candidates produced by the pruned search. -/
def cands (b D : ℕ) : List ℕ :=
  run (digitList b) b (b - 1) b D ⟨0, 1, 0, 0, 1, some (.leaf 1)⟩ [1] []

/-- All baseless `a` in base `b` with at most `D` base-`b` digits, all of them `≥ 1`. -/
def search (b D : ℕ) : List ℕ := (cands b D).filter fun a => decide (IsBaseless b a)

def cnt (ds : List ℕ) (b c K : ℕ) : List Level → ℕ → ℕ → ℕ
  | [], _, _ => 1
  | l :: ls, F, V =>
    ds.foldl (fun n x =>
      let F' := (F + x) * x
      let V' := V * b + x
      bif ok c K l F' V' then n + cnt ds b c K ls F' V' else n) 1
end Baseless
open Baseless
def main (a : List String) : IO Unit := do
  let b := a[0]!.toNat!; let D := a[1]!.toNat!; let K := a[2]!.toNat!
  let c := b-1
  let ds := digitList b
  let t0 ← IO.monoMsNow
  let mut l : Level := ⟨0, 1, 0, 0, 1, some (.leaf 1)⟩
  let mut S := [1]
  let mut ls : List Level := []
  let mut tot := 0
  let mut sz := 0
  let mut tT := 0
  for d in [1:D+1] do
    ls := l :: ls
    let n := cnt ds b c K ls 0 0
    tot := tot + n
    sz := sz + S.length
    if a.length > 3 then IO.println s!"d={d} {n} S={S.length} {(← IO.monoMsNow)-t0}"
    (← IO.getStdout).flush
    let tt ← IO.monoMsNow
    let B' := l.B * b
    S := nextProds K B' S ds.reverse
    l := ⟨l.m + 1, B', l.R * b + 1, c * (l.C * c) + l.G, l.C * c, Tree.ofList S⟩
    let mm := l.m
    if mm > 100000 then IO.println ""
    tT := tT + ((← IO.monoMsNow) - tt)
  let t2 ← IO.monoMsNow
  IO.println s!"b={b} nodes={tot} S={sz} K={K} {t2-t0}ms tables {tT}ms"
  if a.length > 4 then return
  let r := (run (digitList b) b (b - 1) K D ⟨0, 1, 0, 0, 1, some (.leaf 1)⟩ [1] [])
  IO.println s!"{r} {(← IO.monoMsNow)-t2}ms"
