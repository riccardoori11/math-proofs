import Conjectures.Baseless.Final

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
  (6, 27) /- 4 -/,
  (12, 64) /- 5 -/,
  (0,0) /- 6 -/,
  (324, 928) /- 7 -/,
  (405, 11645) /- 8 -/,
  (12, 21) /- 9 -/,
  (0,0) /- 10 -/,
  (36, 405) /- 11 -/,
  (189, 2673) /- 12 -/,
  (784, 1484) /- 13 -/,
  (32, 261) /- 14 -/,
  (1656, 7872) /- 15 -/,
  (20, 52) /- 16 -/,
  (721, 12384) /- 17 -/,
  (25215, 819708) /- 18 -/,
  (80, 117) /- 19 -/,
  (45, 1026) /- 20 -/,
  (559, 1060) /- 21 -/,
  (2585, 3009) /- 22 -/,
  (5525, 3209470240) /- 23 -/,
  (323844, 4441303293) /- 24 -/,
  (30, 105) /- 25 -/,
  (160, 800) /- 26 -/,
  (60, 7185) /- 27 -/,
  (90, 1834) /- 28 -/,
  (150, 4375) /- 29 -/,
  (1071, 1385) /- 30 -/,
  (11650, 27973) /- 31 -/,
  (1038448, 2908381) /- 32 -/,
  (6275, 1754703) /- 33 -/,
  (2669, 14624) /- 34 -/,
  (77, 112) /- 35 -/,
  (42, 186) /- 36 -/,
  (2224, 4464) /- 37 -/,
  (0,0) /- 38 -/,
  (1817, 2191) /- 39 -/,
  (2016, 6976) /- 40 -/,
  (252, 10368) /- 41 -/,
  (7425, 254800) /- 42 -/,
  (0,0) /- 43 -/,
  (96, 4257) /- 44 -/,
  (5450, 6855) /- 45 -/,
  (192, 6925) /- 46 -/,
  (345906, 876052) /- 47 -/,
  (23541, 37220) /- 48 -/,
  (56, 301) /- 49 -/,
  (2929, 5440) /- 50 -/,
  (162, 5698) /- 51 -/,
  (525, 35451) /- 52 -/,
  (1080289, 10957023504) /- 53 -/,
  (117, 225) /- 54 -/,
  (392, 20850) /- 55 -/,
  (1044820, 510377399) /- 56 -/,
  (154017, 325432) /- 57 -/,
  (10880, 2137600) /- 58 -/,
  (126736, 4340138173461) /- 59 -/,
  (190, 2359392) /- 60 -/,
  (8096, 16245) /- 61 -/,
  (575501, 8080965) /- 62 -/,
  (636, 32724) /- 63 -/,
  (72, 456) /- 64 -/,
  (140, 13320) /- 65 -/,
  (405, 7659) /- 66 -/,
  (45600, 557193) /- 67 -/,
  (350, 18160) /- 68 -/,
  (22505500, 213639306) /- 69 -/,
  (25792, 40980125) /- 70 -/,
  (576, 21004) /- 71 -/,
  (928992, 7907314) /- 72 -/,
  (0,0) /- 73 -/,
  (17723, 3727872) /- 74 -/,
  (460, 7660) /- 75 -/,
  (6579, 118112) /- 76 -/,
  (165, 396) /- 77 -/,
  (6615, 7815) /- 78 -/,
  (26125, 34771) /- 79 -/,
  (252, 9925) /- 80 -/,
  (90, 336) /- 81 -/,
  (14801, 24689) /- 82 -/,
  (17926545, 61597662) /- 83 -/,
  (7469, 185066) /- 84 -/,
  (39287, 109515) /- 85 -/,
  (466245, 1102416) /- 86 -/,
  (10969, 5372325) /- 87 -/,
  (48609, 62909) /- 88 -/,
  (810, 72171) /- 89 -/,
  (192, 35125) /- 90 -/,
  (286, 377) /- 91 -/,
  (1386, 18538) /- 92 -/,
  (30700, 88660) /- 93 -/,
  (576, 63504) /- 94 -/,
  (2757742, 10798480) /- 95 -/,
  (313720, 1971397) /- 96 -/,
  (16316136, 16503264) /- 97 -/,
  (30821, 231329) /- 98 -/,
  (10384, 2223369) /- 99 -/,
  (110, 910) /- 100 -/,
  (1421, 2025) /- 101 -/,
  (22113, 37341) /- 102 -/,
  (0,0) /- 103 -/,
  (221, 637) /- 104 -/,
  (23296, 24196) /- 105 -/,
  (259435, 4520704) /- 106 -/,
  (0,0) /- 107 -/,
  (75294, 109104) /- 108 -/,
  (1100, 65632) /- 109 -/,
  (13904, 171424) /- 110 -/,
  (27780, 150553) /- 111 -/,
  (278901, 44357092) /- 112 -/,
  (15804189, 1926431320) /- 113 -/,
  (1377, 14104) /- 114 -/,
  (360, 21624) /- 115 -/,
  (1632, 15360) /- 116 -/,
  (600, 44499) /- 117 -/,
  (321491, 36878560) /- 118 -/,
  (252, 15092) /- 119 -/,
  (611270772, 716065728) /- 120 -/,
  (132, 1221) /- 121 -/,
  (51255, 6372864) /- 122 -/,
  (337284, 29094994) /- 123 -/,
  (512, 882) /- 124 -/,
  (765, 17319) /- 125 -/]

def skip : List ℕ := [6, 10, 38, 43, 73, 103, 107]

set_option maxHeartbeats 1500000 in
theorem checked : ((List.range' 4 122).zip pairs).all
    (fun z => skip.contains z.1 || validPair z.1 z.2) = true := by decide +kernel

theorem excludes {b : ℕ} (hb : 4 ≤ b) (hl : b ≤ 125) (hs : b ∉ skip) :
    ¬ UniqueBase b := by
  have hh := List.all_eq_true.mp checked
  let i := b - 4
  have il : i < (List.range' 4 122).length := by simp [i]; omega
  have ip : i < pairs.length := by rw [show pairs.length = 122 by decide +kernel]; unfold i; omega
  have iz : i < ((List.range' 4 122).zip pairs).length := by
    rw [List.length_zip]; omega
  have h := hh _ (List.getElem_mem iz)
  rw [List.getElem_zip, List.getElem_range', one_mul, show 4+i=b by unfold i; omega] at h
  simp [hs] at h
  exact two (by omega : 1 < b) h

theorem through_37 {b : ℕ} (hb : 4 ≤ b) (hl : b ≤ 37) (h6 : b ≠ 6) (h10 : b ≠ 10) :
    ¬ UniqueBase b := by
  apply excludes hb (by omega)
  simp [skip]; omega

theorem none_two (n : ℕ) : ¬ IsBaseless 2 n := by
  have h : ∀ k : ℕ, fb 2 k ≤ k ∧ (1 < k → fb 2 k < k) := by
    intro k
    induction k using Nat.strongRecOn with
    | ind k ih =>
      by_cases hz : k = 0
      · simp [hz, fb_zero]
      have hp : 0 < k := by omega
      have hh := (ih (k/2) (Nat.div_lt_self hp (by decide))).1
      rw [fb_step (by decide) hp]
      rcases (show k % 2 = 0 ∨ k % 2 = 1 by omega) with he|he <;>
        simp only [he, mul_zero, mul_one] <;> omega
  intro hn
  exact (ne_of_lt ((h n).2 hn.1)) hn.2

theorem none_three (n : ℕ) : ¬ IsBaseless 3 n := by
  rw [← mem_search_iff (by decide : 3 ≤ 3)]
  rw [show search 3 (dmax 3) = [] by decide +kernel]
  simp

theorem small_classification {b : ℕ} (hb : 2 ≤ b) (hl : b ≤ 37) :
    UniqueBase b ↔ b = 6 ∨ b = 10 := by
  constructor
  · intro hu
    by_contra! h
    rcases (show b=2 ∨ b=3 ∨ 4 ≤ b by omega) with rfl|rfl|h4
    · obtain ⟨n,hn,_⟩ := hu
      exact none_two n hn
    · obtain ⟨n,hn,_⟩ := hu
      exact none_three n hn
    · exact through_37 h4 hl h.1 h.2 hu
  · rintro (rfl|rfl)
    · exact uniqueBase_six
    · exact uniqueBase_ten

#print axioms small_classification
#print axioms excludes
#print axioms through_37
end Witnesses
end Baseless
