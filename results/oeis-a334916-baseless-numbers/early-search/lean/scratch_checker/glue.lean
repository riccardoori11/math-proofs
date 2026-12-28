import Leanproofs.Baseless.Lemmas
import Leanproofs.Baseless.Checker
open Baseless
example {b a : ℕ} (hb : 3 ≤ b) (h : IsBaseless b a) : a ∈ search b (dmax b) :=
  search_complete (by omega) h (digits_pos hb h) (len_le_dmax hb h)
#eval (dmax 6, dmax 10, dmax 26)
