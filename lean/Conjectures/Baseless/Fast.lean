/-!
  Pure Lean checker for the unique baseless number in base 38.
  This file and its correctness proof share the very same definitions.
  The executable needs only Lean's built-in library.
-/
namespace Fast38

def scale : Nat := 17179869184
def bins : Nat := 8192
def stride : Nat := 2097152

def finish : Nat → List Nat → Nat → Nat → Bool
  | 0, _, v, f => v != f || v == 324224
  | t+1, bag, v, f =>
    let p := bag.foldl (· * ·) 1
    let a := v * 38^(t+1)
    if f*p < a && a < (f+37)*p then
      bag.eraseDups.all fun x => finish t (bag.erase x) (v*38+x) ((f+x)*x)
    else true

-- After consuming x, the true ratio lies between these updated integers.
@[inline] def down (r x : Nat) := (r*38)/x
@[inline] def up (s x : Nat) := (s*38)/x + 1

@[inline] def fits (v f x r s : Nat) : Bool :=
  let w := v*x*scale
  f*38*r <= w && w <= (f+37)*38*s

-- The first few digits can be tried from a superset of the available
-- digits. Only the exact fallback needs to erase them from the bag.
def refineTail : Nat → Nat → List Nat → List Nat → Nat → Nat → Nat → Nat → Bool
  | 0, m, bag, _, v, f, _, _ => finish m bag v f
  | k+1, m, bag, ds, v, f, r, s =>
    if m == 0 then v != f || v == 324224
    else ds.all fun x =>
      let w := v*38+x
      let g := (f+x)*x
      if fits w g x r s then
        refineTail k (m-1) (bag.erase x) ds w g (down r x) (up s x)
      else true

structure Pair where
  x : Nat
  bit : Nat
  v : Nat
  f : Nat

def pair (a x : Nat) : Pair := ⟨x,2^x,a*38+x,(a*a+x)*x⟩

def row (i : Nat) : List Pair :=
  (List.range' 1 37).flatMap fun a =>
    if a*i <= bins && a*bins <= (a*a+37)*(i+2) then
      (List.range' 2 36).filterMap fun x =>
        let t := pair a x
        let z := t.v*x*bins
        if t.f*38*i <= z && z <= (t.f+37)*38*(i+2) then some t else none
    else []

abbrev Table := Array (List Pair)
def table : Table := (List.range bins).map row |>.toArray

def lookup (tab : Table) (i : Nat) := tab[i]?.getD []

def inspectBag (tab : Table) (bag ds : List Nat) (m mask r : Nat) : Bool :=
  if m == 0 then true else
  (lookup tab (r / stride)).all fun t =>
    if (mask &&& t.bit) != 0 && fits t.v t.f t.x r (r+38) then
      refineTail 2 (m-1) (bag.erase t.x) ds t.v t.f (down r t.x) (up (r+38) t.x)
    else true

-- Descend from cap. Once the ratio is too small, smaller digits also fail.
def choices (r : Nat) (visit : Nat → Nat → Bool) : Nat → Bool
  | 0 => true
  | j+1 =>
    let x := j+2
    let u := r*x/38
    if (u+38)*38 <= scale then true
    else visit x u && choices r visit j

def dfs (tab : Table) : Nat → Nat → List Nat → List Nat → Nat → Nat → Nat → Bool
  | 0, _, bag, ds, m, mask, r => inspectBag tab bag ds m mask r
  | fuel+1, cap, bag, ds, m, mask, r =>
    inspectBag tab bag ds m mask r &&
    choices r (fun x u =>
      dfs tab fuel x (x::bag) (if ds.head? == some x then ds else x::ds)
        (m+1) (mask ||| 2^x) u) (cap-1)

-- Split by the exact counts of 37 and 36, for safe restarts.
def seed (i j : Nat) := List.replicate i 37 ++ List.replicate j 36

def task (tab : Table) (i j : Nat) : Bool :=
  let xs := seed i j
  let r := xs.foldl (fun r x => r*x/38) scale
  if (r+38)*38 <= scale then true
  else
    dfs tab (136-xs.length) 35 xs.reverse [36,37] xs.length
      (xs.foldl (fun mask x => mask ||| 2^x) 0) r

def region (tab : Table) (i : Nat) : Bool :=
  (List.range (137-i)).all (task tab i)

def verify (tab : Table) : Bool := (List.range 137).all (region tab)
end Fast38
