# OEIS submission notes: A334916 (baseless numbers)

These are notes for **you** to write the submission from. They are not text to paste.

OEIS rules on AI-assisted work ([policy, approved 5 Dec 2026](https://oeis.org/wiki/Use_of_AI_for_OEIS_Submissions)):

- A human author is responsible for every word and number.
- Do not use AI to generate the full text of comments.
- Do not paste AI-written text into the editor discussion ("pink boxes").
- Do not list an AI as an author.
- Do not submit a program you don't understand.
- AI-assisted proofs must be added as a **minimal change**, and the proof should include a formal verification such as Lean.
- If AI-assisted contributions later turn out wrong, the editors may revert **all** your contributions and block the account.

So: write the wording yourself, and only submit what you can explain.

---

## 1. Recommended submission: minimal edit to A334916

### What the entry says now (checked 27 Dec 2026, revision #18 of 15 Dec 2026)

> The number 8385 … is known to be the unique baseless number in base 10. Are there number bases n, other than 6 and 10, that have a unique example?

The terms already list a(38) = 324224 as the *smallest* baseless number in base 38. The entry does not say it is the *only* one.

### What the policy asks for

1. **Leave the question intact.** Append a short bracketed note after it, following the policy's pattern:
   `<original text> [Answered in <Your Name> (2026). - ~~~~]`
   The `~~~~` becomes your OEIS signature.
2. **Add one Links entry** to a public, dated document or repository containing the proof and its Lean formalization. Format:
   `<Your Name>, <a href="<public URL>">Title of the document</a>, 2026.`
3. Optionally add **one single-line comment** with the result, in your own words. It should cover these facts:
   - Base 38 has exactly one baseless number, 324224 = (5,34,20,8)_38.
   - 38 is the least base other than 6 and 10 with a unique baseless number.
   - The bases from 2 to 38 with a unique baseless number are exactly 6, 10 and 38.

### What you need before submitting

- [ ] **A public URL.** The policy wants a link to a document or repository. This repo is local only. You could push it to GitHub, as a public repo or a reviewed snapshot, and link that. Nothing has been published yet.
- [x] **Verification finished** (27 Dec 2026). All 137 compiled Lean checks pass, and the independent checker agrees on every base 3-38. See section 4.
- [ ] Recheck the entry's [history](https://oeis.org/A334916/history) and pending edits right before submitting, in case someone answered it in the meantime.
- [ ] **You can explain the proof** (Tao's test in the policy). Work through section 3 until you could present it without notes.
- [ ] Credit Matej Veselovac (the sequence's author) and the [Math StackExchange thread](https://math.stackexchange.com/q/3658214) in your document.

---

## 2. Optional: two new sequences (submit later, one at a time)

Neither is in OEIS: on 27 Dec 2026, searches for the data and for "baseless" return only A334916. The data runs from n = 2 to n = 38. Every list was produced by Codex's search and checked against its own Lean data files. My independent checker agrees on every base from 3 to 38.

**Number of baseless numbers in base n**, n ≥ 2:
```
0,0,3,2,1,2,2,6,1,4,4,2,6,7,6,2,2,5,4,7,7,2,2,3,10,5,6,8,11,5,5,6,8,10,15,7,1
```

**Largest baseless number in base n, or 0 if none**, n ≥ 2:
```
0,0,46,64,160,928,11645,29869,8385,11225,1677823,1484,1813,488982340,6253,12384,819708,252840,29030,23299790860,46334001,3209470240,4441303293,2646,141364127619,468762117856,313777825,236045985,17443916585,2556927825,875998100460,198722110384,38064235,23036048,47794732409985,562911487290,324224
```

Notes for these:
- Policy: no bulk or serial AI-generated submissions. Do the A334916 edit first. If you add these later, submit them one at a time, keep them clearly derived from A334916, and give a crossref.
- A program is expected. `baseless/pattern/reference.py` (exact, small bases) or `reports/oeis_baseless.py` (exact, matches bases 2–13 in about 20 s) are candidates. Only submit one you have read and understood.
- Keywords to consider: `nonn,base,hard`. Use `more` if you think more terms are wanted.
- Index n = 1 is outside these sequences. A334916 lists a(1) = 0, so decide whether to start at offset 1 or 2.

---

## 3. Explainer: the proof in plain steps

You'll need to be able to say this yourself.

**Setup.** Write n's base-b digits as a (the leading digit) followed by the tail s₁…s_m. Write P for the product of the tail digits, V for the positional value of a string of digits, and F for its fold, i.e. v ← (v+x)x applied digit by digit.

1. **No zero digits.** A zero resets the fold to 0. What comes after it is too short to reach n. (`Lemmas.digits_pos`.)
2. **Key inequality, F − V < (b−1)·P.** For any digit string, induct on the digits. Prepending a digit x adds x²P − x·b^m to F − V, and x² + (b−1) ≤ x·b. (`Bound.residual_upper`.)
3. **Tail product bound, b^m < b·P.** In the full number, F = V gives a·b^m = a²P + (F−V) < (a² + b−1)·P ≤ a·b·P. So the tail digits must multiply to more than b^(m−1). Nearly all of them must be close to b−1, which leaves very few candidates. (`Bound.tail_product`.)
4. **Finitely many lengths.** Since P ≤ (b−1)^m, we need (b/(b−1))^m < b. For b = 38 that gives m ≤ 136, so at most 137 digits in total. (`Bound.length_38`.)
5. **Order doesn't matter for the bound.** Inequality 3 depends only on *which* digits are in the tail, not their order. So enumerate digit collections first (10,215,693,486 of them in base 38), then try orderings.
6. **Pruning the orderings.** For a prefix with value v and fold f, the rest must satisfy f·P < v·b^m < (f + b−1)·P. Otherwise the prefix is discarded. (`Bound.prefix_window`.)
7. **Bases 2–37** need no search. Each base except 6 and 10 has two explicit baseless numbers, so it is not unique (bases 2 and 3 have none). (`Witnesses.small_classification`.)
8. **Base 38.** Steps 3–6 turn "324224 is the only one" into 137 finite yes/no checks. Lean proves that if all 137 return true, the theorem holds (`FastProof.exact_result`).

---

## 4. How strong the evidence is (be exact when you describe it)

| Layer | What it shows | Status |
|---|---|---|
| Lean kernel | Steps 1–4, 6, 7; the base-38 example; the reduction of base 38 to 137 checks | Done. 15 modules rebuilt from source on 27 Dec, standard axioms only, no `sorry` or `native_decide` |
| Compiled Lean run of the 137 checks | The hypothesis of `exact_result` | Done. All 137 pass: 136..20 by Codex, 19..0 rerun by Claude, same checker hash `b9d42f5e…` |
| Codex's search `pattern.cpp` | Base 38 = {324224} | Done |
| Codex's search `independent.c` | Base 38 = {324224} | Done |
| Claude's checker `indep.c` (no shared code, exact integers) | Every base 3–38 matches Codex's lists exactly. Base 38 = {324224}, and its collection count 10,215,693,486 matches Codex's separate census | Done |

Accurate wording: **a computer-assisted proof with a Lean-checked reduction**. The final 137 checks run as compiled code, not in the Lean kernel. Don't call it "fully kernel-verified".
