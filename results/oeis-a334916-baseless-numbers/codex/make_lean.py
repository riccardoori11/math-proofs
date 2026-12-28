"""Generate Lean data from checked witnesses. Run here after collecting short.txt, etc."""
from pathlib import Path
from scan import valid
import sys
entries={}
for p in ['short.txt','deeper.txt','nine.txt']+sys.argv[1:]:
    for row in Path(p).read_text().splitlines():
        b,*sol=map(int,row.split())
        for n in sol:
            assert valid(b,n)
            entries.setdefault(b,set()).add(n)
limit=max(entries)
skip=[b for b in range(4,limit+1) if len(entries.get(b,()))<2]
out=Path('Witnesses.lean')
text="""import Leanproofs.Baseless.Final

/-! Small kernel certificates of two distinct baseless numbers per listed base. -/
namespace Baseless
namespace Witnesses

def eval (b : ℕ) : ℕ → ℕ → Option ℕ
  | 0, n => if n = 0 then some 0 else none
  | t+1, n =>
    if n = 0 then some 0
    else (eval b t (n/b)).map fun f => (f+n%b)*(n%b)

theorem eval_eq {b : ℕ} (hb : 1 < b) (t n : ℕ) {y : ℕ} (h : eval b t n = some y) :
    fb b n = y := by
  induction t generalizing n y with
  | zero =>
    by_cases hz : n = 0
    · simp [eval,hz] at h; simp [hz,fb_zero,← h]
    · simp [eval,hz] at h
  | succ t ih =>
    by_cases hz : n = 0
    · simp [eval,hz] at h; simp [hz,fb_zero,← h]
    simp only [eval, ite_eq_right hz] at h
    cases he : eval b t (n/b) with
    | none => simp [he] at h
    | some v =>
      rw [fb_step hb (by omega), ih _ he]
      simpa [he] using h

def validPair (b : ℕ) (p : ℕ × ℕ) : Bool :=
  1 < p.1 && 1 < p.2 && p.1 != p.2 &&
    eval b 12 p.1 == some p.1 && eval b 12 p.2 == some p.2

theorem two {b : ℕ} (hb : 1 < b) {p : ℕ × ℕ} (h : validPair b p = true) :
    ¬ UniqueBase b := by
  simp [validPair] at h
  obtain ⟨⟨⟨⟨hu,hv⟩,hne⟩,hu'⟩,hv'⟩ := h
  rintro ⟨x, _, uniq⟩
  exact hne ((uniq _ ⟨hu, eval_eq hb _ _ hu'⟩).trans
    (uniq _ ⟨hv, eval_eq hb _ _ hv'⟩).symm)

def pairs : List (ℕ × ℕ) := [
"""
text+=',\n'.join('  '+str(tuple(sorted(entries[b])[:2]))+' /- '+str(b)+' -/' if b not in skip else '  (0,0) /- '+str(b)+' -/' for b in range(4,limit+1))
text+="""]

def skip : List ℕ := """+str(skip)+"""

set_option maxHeartbeats 1500000 in
theorem checked : ((List.range' 4 """+str(limit-3)+""").zip pairs).all
    (fun z => skip.contains z.1 || validPair z.1 z.2) = true := by decide +kernel

theorem excludes {b : ℕ} (hb : 4 ≤ b) (hl : b ≤ """+str(limit)+""") (hs : b ∉ skip) :
    ¬ UniqueBase b := by
  have hh := List.all_eq_true.mp checked
  let i := b - 4
  have il : i < (List.range' 4 """+str(limit-3)+""").length := by simp [i]; omega
  have ip : i < pairs.length := by rw [show pairs.length = """+str(limit-3)+""" by decide +kernel]; unfold i; omega
  have iz : i < ((List.range' 4 """+str(limit-3)+""").zip pairs).length := by
    rw [List.length_zip]; omega
  have h := hh _ (List.getElem_mem iz)
  rw [List.getElem_zip, List.getElem_range', one_mul, show 4+i=b by unfold i; omega] at h
  simp [hs] at h
  exact two (by omega : 1 < b) h

theorem through_37 {b : ℕ} (hb : 4 ≤ b) (hl : b ≤ 37) (h6 : b ≠ 6) (h10 : b ≠ 10) :
    ¬ UniqueBase b := by
  apply excludes hb (by omega)
  simp [skip]; omega

#print axioms excludes
#print axioms through_37
end Witnesses
end Baseless
"""
out.write_text(text.replace('#print axioms excludes', Path('small.inc').read_text() + '#print axioms excludes'))
print('through',limit,'exceptions',skip)
