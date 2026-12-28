import Conjectures.Baseless.Bound

/-!
Interval arithmetic used by independent.c, proved here over natural numbers.
These lemmas do not assert that a particular binary implements these operations.
-/
namespace Baseless.Intervals

/-- r/U ≤ P/B < (r+e)/U, expressed without division. -/
def encloses (U e P B r : ℕ) := r*B ≤ U*P ∧ U*P < (r+e)*B

theorem initial {b : ℕ} (hb : 0 < b) (U : ℕ) :
    encloses U b 1 1 U := by simp [encloses, hb]

theorem extend {U b P B r x : ℕ} (hb : 0 < b) (hx : 0 < x) (hxb : x < b)
    (h : encloses U b P B r) : encloses U b (P*x) (B*b) (r*x/b) := by
  have hd := Nat.div_mul_le_self (r*x) b
  have hu : r*x < (r*x/b+1)*b := (Nat.div_lt_iff_lt_mul hb).mp (by omega)
  have he : (r+b)*x ≤ (r*x/b+b)*b := by nlinarith
  constructor
  · calc
      _ = (r*x/b*b)*B := by ring
      _ ≤ (r*x)*B := Nat.mul_le_mul_right _ hd
      _ = r*B*x := by ring
      _ ≤ U*P*x := Nat.mul_le_mul_right _ h.1
      _ = _ := by ring
  · calc
      _ = U*P*x := by ring
      _ < (r+b)*B*x := Nat.mul_lt_mul_of_pos_right h.2 hx
      _ = (r+b)*x*B := by ring
      _ ≤ (r*x/b+b)*b*B := Nat.mul_le_mul_right _ he
      _ = _ := by ring

/-- Each new factor can only incur an error below one extra unit. -/
theorem bucket {D N b P B r : ℕ} (hD : 0 < D) (hb : b ≤ D)
    (h : encloses (N*D) b P B r) : encloses N 2 P B (r/D) := by
  have hd := Nat.div_mul_le_self r D
  have hu : r < (r/D+1)*D := (Nat.div_lt_iff_lt_mul hD).mp (by omega)
  have he : r+b ≤ (r/D+2)*D := by nlinarith
  constructor
  · apply Nat.le_of_mul_le_mul_right _ hD
    calc
      _ = r/D*D*B := by ring
      _ ≤ r*B := Nat.mul_le_mul_right _ hd
      _ ≤ _ := h.1
      _ = _ := by ring
  · apply Nat.lt_of_mul_lt_mul_right (a:=D)
    calc
      _ = N*D*P := by ring
      _ < _ := h.2
      _ ≤ (r/D+2)*D*B := Nat.mul_le_mul_right _ he
      _ = _ := by ring

theorem keep {U b P B r : ℕ} (hU : 0 < U)
    (h : encloses U b P B r) (ht : B < b*P) : U < (r+b)*b := by
  apply Nat.lt_of_mul_lt_mul_right (a:=B)
  calc
    U*B < U*(b*P) := Nat.mul_lt_mul_of_pos_left ht hU
    _ = U*P*b := by ring
    _ ≤ (r+b)*B*b := Nat.mul_le_mul_right b h.2.le
    _ = _ := by ring

/-- For selected product u and base power T, leaving product p and power q.
The non-strict version is used for buckets where a solution may terminate. -/
theorem window {U e u T p q r F V c : ℕ}
    (hq : 0 < q) (hc : 0 < c)
    (h : encloses U e (u*p) (T*q) r)
    (h1 : F*p ≤ V*q) (h2 : V*q ≤ (F+c)*p) :
    F*T*r ≤ V*u*U ∧ V*u*U < (F+c)*T*(r+e) := by
  constructor
  · apply Nat.le_of_mul_le_mul_right _ hq
    calc
      _ = F*(r*(T*q)) := by ring
      _ ≤ F*(U*(u*p)) := Nat.mul_le_mul_left F h.1
      _ = F*p*(u*U) := by ring
      _ ≤ V*q*(u*U) := Nat.mul_le_mul_right _ h1
      _ = _ := by ring
  · apply Nat.lt_of_mul_lt_mul_right (a:=q)
    calc
      _ = V*q*(u*U) := by ring
      _ ≤ (F+c)*p*(u*U) := Nat.mul_le_mul_right _ h2
      _ = (F+c)*(U*(u*p)) := by ring
      _ < (F+c)*((r+e)*(T*q)) := Nat.mul_lt_mul_of_pos_left h.2 (by omega)
      _ = _ := by ring

theorem strict_lower {U e u T p q r F V : ℕ}
    (hu : 0 < u) (hU : 0 < U)
    (h : encloses U e (u*p) (T*q) r) (h1 : F*p < V*q) :
    F*T*r < V*u*U := by
  apply Nat.lt_of_mul_lt_mul_right (a:=q)
  calc
    _ = F*(r*(T*q)) := by ring
    _ ≤ F*(U*(u*p)) := Nat.mul_le_mul_left F h.1
    _ = F*p*(u*U) := by ring
    _ < V*q*(u*U) := Nat.mul_lt_mul_of_pos_right h1 (Nat.mul_pos hu hU)
    _ = _ := by ring

-- Numerical inequalities used for base and precision limits in the C check.
example : 44^13 * 2^55 < (2:ℕ)^128 := by decide +kernel
example : 44^194 < (2:ℕ)^1200 := by decide +kernel
example : 44 * 43^190 * 2^54 + 44^2 * 44^190 < (44:ℕ)^190 * 2^54 := by decide +kernel

#print axioms extend
#print axioms bucket
#print axioms keep
#print axioms window
#print axioms strict_lower
end Baseless.Intervals
