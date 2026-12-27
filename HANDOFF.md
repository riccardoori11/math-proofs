# Handoff: baseless numbers (OEIS A334916), 27 Dec 2026

Everything is paused. No background jobs are running. Paths are relative to `/home/riccardo/MATH_DISCOVERIES/`.

## 1. Goal

The user wants to submit something **new** to OEIS: not just a Lean proof of a known fact. They also want proofs written in Lean 4 + Mathlib wherever possible.

## 2. The problem

Start from v = 0 and read the base-n digits of a left to right. For each digit x, set v := (v + x)·x. The number a > 1 is **baseless in base n** when the final v equals a. Example: 8385 = ((((8)·8+3)·3+8)·8+5)·5.

- OEIS A334916 lists only the *smallest* baseless number per base.
- Open question in that entry: *"Are there number bases n, other than 6 and 10, that have a unique example?"* It was still open on the live entry on 27 Dec 2026.

## 3. What we have

### 3a. Complete lists for every base 2–29 (new)

The full table is in `baseless/ALL_LISTS.txt`. Every entry is re-verified exactly. The smallest entry matches the OEIS b-file for every base. A brute-force check below 10^6 agrees for bases 21–28.

```
count,   n=2..29: 0,0,3,2,1,2,2,6,1,4,4,2,6,7,6,2,2,5,4,7,7,2,2,3,10,5,6,8
largest, n=2..29: 0,0,46,64,160,928,11645,29869,8385,11225,1677823,1484,1813,488982340,6253,
                  12384,819708,252840,29030,23299790860,46334001,3209470240,4441303293,2646,
                  141364127619,468762117856,313777825,236045985
```

- No base from 4 to 29 has exactly one baseless number, apart from 6 and 10.
- **Neither sequence is in OEIS.** On 27 Dec, an OEIS search for `baseless` returns only A334916, and searches for the data return "No results". These are the candidate new submissions.

### 3b. Finished Lean proof (compiles; no sorry, no native_decide, standard axioms only)

`leanproofs/Leanproofs/Baseless/`. Build with:

```
cd leanproofs && PATH=$HOME/.elan/bin:$PATH lake build Leanproofs.Baseless.Final
```

(Lean v4.38.0-rc2 with Mathlib, installed via elan in `~/.elan`.)

| File | Contents |
|---|---|
| `Spec.lean` | **Frozen, read-only.** `fList`, `fb`, `IsBaseless`, `UniqueBase`, `conjecture`, with sanity checks against the OEIS examples. |
| `Lemmas.lean` | `digits_pos` (no zero digits for b ≥ 3); `dmax` and `len_le_dmax` (digit-count bound, exact: 42 for b=10, 190 for b=29). |
| `Checker.lean` | `search b D`, a pruned DFS with exact interval plus product-table pruning; `search_sound`, `search_complete`; `search_6`, `search_10` by `decide +kernel`. |
| `Final.lean` | `uniqueBase_ten`, `uniqueBase_six`, `mem_search_iff`, `unique_of_search`, and `conjecture_of_search` (one search returning a single number for b ∉ {6,10} proves the conjecture). |

### 3c. Tools (baseless/)

| Tool | What it is |
|---|---|
| `cands_native` (source `cands_native.lean`) | The `cands` definitions from Checker.lean, compiled to native code. **Fastest finder.** Usage: `./cands_native b D`, with D = dmax(b). Not itself a proof: it's a separate build without Mathlib. |
| `proto2_lean` (source `proto2_lean.lean`) | Same code, plus a table parameter K. `./proto2_lean b D K`; default K = 3b/4, and a smaller K saves memory. |
| `lean_loop.py A B` | Driver that runs bases A..B with a 7 GB cap (`systemd-run --user --scope -p MemoryMax=7G -p MemorySwapMax=0`). It verifies hits exactly and appends to `results_lean.txt`. |
| `bl.c` / `bl` | The original independent C search (meet-in-the-middle plus product tables). It agrees with the Lean search for b ≤ 20. Much slower beyond about b=20 unless SBUDGET is large: `SBUDGET=80000000` brought b=20 from 427 s to 78 s, and used about 1.8 GB. |
| `bl_par.c` / `bl_par` | My multi-core fork of bl.c: workers pull digit lengths from a shared counter. Set the number of workers with `NW=4`. **Not validated:** the check against b=4..20 was interrupted. Validate before trusting. |
| `check.py` | Slow, independent pure-Python checker. It confirms b ≤ 14. |
| `reports/oeis_baseless.py` | Short exact Python program for an OEIS entry. It matches all lists for b=2..13 (b ≤ 13 takes 23 s). |

### 3d. Timings for the compiled Lean search (single core)

| b | 23 | 24 | 25 | 26 | 27 | 28 | 29 |
|---|---|---|---|---|---|---|---|
| time | 9 s | 19 s | 28 s | 54 s | 106 s | 169 s | 212 s |

- Growth is roughly 1.5–2× per base.
- Memory grows too: product table of 13.5M entries at b=28.
- Projection: b=30 takes about 6 min and b=35 about 1–3 h.

## 4. Ways to speed it up (ranked by value for effort)

1. **Multi-core.** `cands_native` uses one core, but every digit length L is independent, and so is every top-level digit branch. Add a split argument to the `main` in `cands_native.lean` (e.g. only lengths with L % k == i, or only first digit in a range), then run k processes. Rebuild as a standalone program (no Mathlib, plain Lean core): `cd baseless && export PATH=$HOME/.elan/bin:$PATH && lean +leanprover/lean4:v4.38.0-rc2 -c cands_native.c cands_native.lean && leanc +leanprover/lean4:v4.38.0-rc2 -O3 -o cands_native cands_native.c` (tested: rebuilt binary reproduces base 19 in 0.9 s). That is how `scratch_checker/mk.sh` builds `proto2`. If you edit anything other than `main`, re-check that the `cands` definitions still match `Checker.lean` (`diff` the definitions). Expect about 5× on 8 cores, which is 2–3 more bases. Cap total memory, because the product tables are duplicated per process; or use Lean `Task.spawn` inside one process.
2. **Faster data structures in the finder.** It uses `List` and an `Option Tree`. Arrays of UInt64 (or a C port of exactly the Lean `ok` pruning, using __int128 or GMP) would be several times faster. The finder doesn't need to be verified: the Lean `search` remains the certificate, and two independent finders agreeing is good evidence for OEIS data.
3. **Combine prunings.** The Lean search uses tables of products P of m digits with b^m ≤ P·K, which is stronger at the top of the tree. bl.c uses a meet-in-the-middle suffix table: the last t = 5–6 digits are matched exactly via V·b^t − F·P = D. Adding the suffix table to the Lean-style search should cut the deepest levels a lot.
4. **More pruning math.** a(n) is divisible by its last digit (OEIS comment). A congruence mod n, n², … on the last digits, propagated right to left, could prune early.
5. **Choose K.** K trades memory against nodes. Measure the time/memory curve per base before long runs.

## 5. Certifying a unique base in Lean, if one is found

`conjecture_of_search` reduces the conjecture to proving `search b (dmax b) = [a₀]`. For large b that is hard:

- `decide +kernel` runs out of memory around b=12: b=11 took 5.7 GB and b=12 was over 8 GB.
- `native_decide` is blocked by default in this Lean version. It needs `set_option trustEvalAsAxioms true` and adds an axiom that trusts the compiler. **That is the user's decision.** Don't enable it silently.
- The kernel-only alternative is a certificate checker. Have the finder emit the pruning tree, then check it with a kernel-friendly function, using GMP-accelerated Nat literals and no big Lists, and prove that function equals `search`. Untested.

## 6. Plan for OEIS (needs the user)

1. Submit **"Number of baseless numbers in base n"**, data above, offset 2, keywords `nonn,base,hard,more`, crossref A334916.
2. Submit **"Largest baseless number in base n (0 if none)"**.
3. Optionally submit an irregular triangle listing every baseless number, row n = base n.
4. Propose a comment on A334916: "No base n with 11 ≤ n ≤ 29 has a unique baseless number (exhaustive search)". Optionally link the Lean proof once it is hosted publicly.

Before submitting:
- Add a second independent check for b=27–29, which currently come from compiled Lean only. A validated `bl_par` with a large SBUDGET is one option.
- Read the OEIS submission guidelines.
- Submission needs the user's own OEIS account, under their real name. Don't submit or post on their behalf without explicit permission. The lists for b ≤ 13 come from Math StackExchange q/3658214, so cite it.

## 7. Other context

- **SHORTLIST.md** has the full target shortlist. Three other targets are paused, each with its own `CHECKPOINT.md`:
  - `A403965/`: no p² up to p = 257,903.
  - `A403632/`: reduction to "stuck" primes, proved on paper only.
  - `A379240/`: no counterexample found; corrected Lean spec.
- We filed https://github.com/epoch-research/LeanOpenProblems/issues/87 (A379240 misformalization in Epoch's benchmark). Draft in `reports/A379240_misformalization.md`.
- **Machine:** 8 cores, 23 GB RAM; swap filled up once. The user asked us not to harm the computer, so use memory caps and `nice`, and run one heavy job at a time.
