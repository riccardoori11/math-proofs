import Mathlib

/-!
# Corrected specification of OEIS A379240 (Karttunen's conjecture)

Epoch AI's `LeanOpenProblems` spec defined A376418 as `#{k ≥ 1 : k^k ∣ n}`; that is NOT A376418.
The real A376418 is `n - A276086(A276085(n))` (primorial-base "log" then "exp").
This file gives the correct definitions and checks them against the OEIS data.
-/

namespace A379240

/-- Arithmetic derivative A003415: n' = Σ_{p | n} v_p(n) · n / p. -/
def ader (n : ℕ) : ℕ := ∑ p ∈ n.primeFactors, n.factorization p * (n / p)

/-- A276085: completely additive, p ↦ primorial(p-1) = product of primes < p. -/
def A276085 (n : ℕ) : ℕ := ∑ p ∈ n.primeFactors, n.factorization p * primorial (p - 1)

/-- Helper: digits of `n` in the primorial base, read against the primes starting at the `k`-th
prime; returns `∏ prime_{k+i}^{digit_i}`.  `fuel` bounds the recursion (n < 2^fuel suffices). -/
noncomputable def A276086aux : ℕ → ℕ → ℕ → ℕ
  | 0, _, _ => 1
  | fuel + 1, n, k =>
    if n = 0 then 1
    else
      let p := Nat.nth Nat.Prime k
      p ^ (n % p) * A276086aux fuel (n / p) (k + 1)

/-- A276086: primorial base exp. -/
noncomputable def A276086 (n : ℕ) : ℕ := A276086aux (n + 1) n 0

/-- A376418(n) = n - A276086(A276085(n)). -/
noncomputable def A376418 (n : ℕ) : ℕ := n - A276086 (A276085 n)

/-- A100716: n is divisible by p^p for some prime p. -/
def InA100716 (n : ℕ) : Prop := ∃ p, p.Prime ∧ p ^ p ∣ n

/-- Karttunen's conjecture in A379240 (stated as a Prop; conjectured TRUE).
No two distinct positive terms of A100716 share all three of
A003415 (derivative), A085731 (gcd(n, n')), and A376418. -/
def Conjecture : Prop :=
  ∀ x y : ℕ, 0 < x → 0 < y → InA100716 x → InA100716 y →
    ader x = ader y → Nat.gcd x (ader x) = Nat.gcd y (ader y) → A376418 x = A376418 y → x = y

/-! ## Computable mirror used for testing against the OEIS data.
`Nat.nth Nat.Prime` is not computable, so we test a computable copy that uses trial division,
and prove nothing about it here: it is only a sanity check of the shape of the definitions. -/

def isPrimeB (n : ℕ) : Bool := n ≥ 2 && (List.range (n - 2)).all (fun d => n % (d + 2) != 0)

/-- the k-th prime (0-indexed), by search with fuel -/
def nthPrimeC (k : ℕ) : ℕ :=
  ((List.range 2000).filter isPrimeB).getD k 0

def primorialC (m : ℕ) : ℕ := ((List.range (m + 1)).filter isPrimeB).foldl (· * ·) 1

def vp (p n : ℕ) : ℕ := if h : p ≤ 1 ∨ n = 0 then 0 else
  if n % p = 0 then 1 + vp p (n / p) else 0
termination_by n
decreasing_by
  push Not at h
  exact Nat.div_lt_self (by omega) (by omega)

def primeFactorsC (n : ℕ) : List ℕ := (List.range (n + 1)).filter (fun p => isPrimeB p && n % p == 0)

def A276085C (n : ℕ) : ℕ := (primeFactorsC n).foldl (fun s p => s + vp p n * primorialC (p - 1)) 0

def A276086auxC : ℕ → ℕ → ℕ → ℕ
  | 0, _, _ => 1
  | fuel + 1, n, k =>
    if n = 0 then 1
    else
      let p := nthPrimeC k
      p ^ (n % p) * A276086auxC fuel (n / p) (k + 1)

def A376418C (n : ℕ) : ℕ := n - A276086auxC (A276085C n + 1) (A276085C n) 0

/-- OEIS A376418, n = 1..36 -/
def oeisData : List ℕ :=
  [0,0,0,1,0,0,0,2,0,0,0,3,0,0,0,7,0,0,0,5,0,0,0,6,0,0,22,7,0,0,0,14,0,0,0,31]

#eval ((List.range 36).map (fun i => A376418C (i + 1))) == oeisData   -- expect true

-- the pair used in the (wrong) Epoch disproof: real values are 14 and 15, so they differ
#eval (A376418C 56, A376418C 60)   -- expect (14, 15)

end A379240
