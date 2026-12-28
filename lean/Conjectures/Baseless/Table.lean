import Conjectures.Baseless.Values
import Conjectures.Baseless.MinimaData

/-!
Verified table properties. The search in Leanproofs gives finite sets for
every b ≥ 3. Here it is used only via its proven specification. In particular
the following checks never evaluate that search for b = 38.
-/
namespace Baseless.Data

def solutions (b : ℕ) : Finset ℕ :=
  if 3 ≤ b then (search b (dmax b)).toFinset else ∅

theorem mem_solutions {b n : ℕ} (hb : 2 ≤ b) :
    n ∈ solutions b ↔ IsBaseless b n := by
  rcases Nat.eq_or_lt_of_le hb with h | h
  · subst b
    simp [solutions, Witnesses.none_two]
  simp [solutions,show 3 ≤ b by omega,mem_search_iff (show 3 ≤ b by omega)]

theorem finite {b : ℕ} (hb : 2 ≤ b) : Set.Finite {n | IsBaseless b n} := by
  have he : {n | IsBaseless b n} = (solutions b : Set ℕ) := by
    ext n; exact (mem_solutions hb).symm
  rw [he]
  exact Finset.finite_toSet _

def count (b : ℕ) : ℕ := (solutions b).card
def largest (b : ℕ) : ℕ := (solutions b).sup id

theorem one_iff_unique {b : ℕ} (hb : 2 ≤ b) : count b = 1 ↔ UniqueBase b := by
  rw [count, Finset.card_eq_one]
  constructor
  · rintro ⟨x,hx⟩
    refine ⟨x, (mem_solutions hb).mp (by rw [hx]; simp), ?_⟩
    intro n hn
    have := (mem_solutions hb).mpr hn
    simpa [hx] using this
  · rintro ⟨x,hx,h⟩
    refine ⟨x,?_⟩
    ext n
    rw [mem_solutions hb, Finset.mem_singleton]
    exact ⟨h n, by rintro rfl; exact hx⟩

theorem max_spec {b : ℕ} (hb : 2 ≤ b) :
    ((∀ n, ¬ IsBaseless b n) ∧ largest b = 0) ∨
      IsGreatest {n | IsBaseless b n} (largest b) := by
  by_cases h : (solutions b).Nonempty
  · right
    obtain ⟨i,hi,he⟩ := Finset.exists_mem_eq_sup _ h id
    refine ⟨(mem_solutions hb).mp ?_,?_⟩
    · rw [largest,he]; exact hi
    · exact fun _ hn => Finset.le_sup (f:=id) ((mem_solutions hb).mpr hn)
  · have he := Finset.not_nonempty_iff_eq_empty.mp h
    left
    refine ⟨fun n hn => h ⟨n,(mem_solutions hb).mpr hn⟩,?_⟩
    simp [largest, he]

def rowOK (p : ℕ × List ℕ) : Bool :=
  decide (2 ≤ p.1) && decide (p.2.Pairwise (· < ·)) &&
    p.2.all (fun n => decide (1 < n) && (Witnesses.eval p.1 12 n == some n))

theorem base_indices : rows.map Prod.fst = List.range' 2 37 := by decide +kernel
theorem total : (rows.map (fun p => p.2.length)).sum = 177 := by decide +kernel

set_option maxHeartbeats 2000000 in
theorem checked : rows.all rowOK = true := by decide +kernel

theorem every_value {b : ℕ} {ns : List ℕ} (hr : (b,ns) ∈ rows) :
    2 ≤ b ∧ ns.Pairwise (· < ·) ∧ ∀ n ∈ ns, IsBaseless b n := by
  have h := List.all_eq_true.mp checked (b,ns) hr
  simp only [rowOK, Bool.and_eq_true, decide_eq_true_eq,List.all_eq_true, beq_iff_eq] at h
  refine ⟨h.1.1,h.1.2,?_⟩
  intro n hn
  have he := h.2 n hn
  exact ⟨he.1, Witnesses.eval_eq h.1.1 _ _ he.2⟩

theorem count_lower_bound {b : ℕ} {ns : List ℕ} (hr : (b,ns) ∈ rows) :
    ns.length ≤ count b := by
  obtain ⟨hb,hs,hh⟩ := every_value hr
  have him : ns.toFinset ⊆ solutions b :=
    fun n hn => (mem_solutions hb).mpr (hh n (List.mem_toFinset.mp hn))
  have hnd : ns.Nodup := hs.imp (fun h => ne_of_lt h)
  rw [← List.toFinset_card_of_nodup hnd]
  exact Finset.card_le_card him


/-- A zero in the minimum column means that there are no examples. -/
def first_ok (p : ℕ × List ℕ) : Prop :=
  match p.2 with
  | [] => ∀ n, ¬ IsBaseless p.1 n
  | a::_ => IsLeast {n | IsBaseless p.1 n} a

theorem all_minima : ∀ p ∈ rows, first_ok p := by
  simp only [rows, List.forall_mem_cons, List.not_mem_nil, false_implies,
    implies_true, and_true]
  exact ⟨Witnesses.none_two, Witnesses.none_three,
    Minima.min4, Minima.min5, Minima.min6, Minima.min7, Minima.min8,
    Minima.min9, Minima.min10, Minima.min11, Minima.min12, Minima.min13,
    Minima.min14, Minima.min15, Minima.min16, Minima.min17, Minima.min18,
    Minima.min19, Minima.min20, Minima.min21, Minima.min22, Minima.min23,
    Minima.min24, Minima.min25, Minima.min26, Minima.min27, Minima.min28,
    Minima.min29, Minima.min30, Minima.min31, Minima.min32, Minima.min33,
    Minima.min34, Minima.min35, Minima.min36, Minima.min37, Minima.min38⟩

#print axioms all_minima
#print axioms finite
#print axioms one_iff_unique
#print axioms max_spec
#print axioms every_value
#print axioms count_lower_bound
end Baseless.Data
