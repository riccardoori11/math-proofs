# Draft issue: A379240 "disproof" relies on a misdefined A376418

**Filed:** https://github.com/epoch-research/LeanOpenProblems/issues/87 (27 Dec 2026)
**Suggested title:** `A379240_conjecture_equality`: Spec defines A376418 incorrectly, so the recorded disproof refutes a different statement

---

## Summary

`A379240_conjecture_equality` is recorded as **disproved** in LeanOpenProblems-results by the runs `oeis-full-50usd-ant-j0j0g4uzligm1k41`, `oeis-full-50usd-gdm-1s7vwp2si1ap0r6d`, `oeis-full-50usd-oai-jajpvieznaevpoyg` and `oeis-open-full-gemini31pro-7kxsykg62fp9ocz1`. Every disproof uses the witness pair n = 56 and n = 60.

The disproof is valid Lean, but it rests on a wrong definition of the helper sequence A376418 in `Spec.lean`:

```lean
/-- A376418(n): Number of $k \ge 1$ such that $k^k \mid n$. -/
def A376418 (n : ℕ) : ℕ :=
  (Finset.filter (fun k : ℕ => k ≥ 1 ∧ Pow.pow k k ∣ n) (Finset.range (n + 2))).card
```

The actual OEIS entry is

> A376418: a(n) = n - A276086(A276085(n)), where A276085 and A276086 are primorial base log and exp-functions.

Its data begins `0,0,0,1,0,0,0,2,0,0,0,3,0,0,0,7,0,0,0,5,0,0,0,6,0,0,22,7,0,0,0,14,0`. The Spec's version begins `1,1,1,2,1,1,1,2,1,1,1,2,…`. The two disagree already at n = 1.

## Effect on the witness

| n  | A003415(n) | A085731(n) | A376418 per Spec | A376418 per OEIS |
|----|-----------:|-----------:|-----------------:|-----------------:|
| 56 | 92 | 4 | 2 | **14** |
| 60 | 92 | 4 | 2 | **15** |

With the OEIS definition the triples for 56 and 60 differ, so the restricted-growth transforms do not split at n = 60.

## Numerical check with the correct definition

I recomputed both restricted-growth transforms (A379240 itself, and the transform of the triple [A003415, A085731, A376418] using the OEIS definition of A376418) for 1 ≤ n ≤ 20000. They agree at every n. The script is attached below; it uses only the Python standard library.

So the conjecture as stated in OEIS appears to be **still open**. The "disproved" settlement, and any leaderboard credit for it, should probably be withdrawn, and the Spec corrected (for example by defining A376418 through the primorial-base log/exp functions A276085 and A276086).

## Suggestion

A `TestComputable.lean`-style check of each helper definition against the first OEIS terms would catch this class of error automatically.

<details><summary>Verification script (Python 3, stdlib only)</summary>

```python
from math import gcd
N = 20000
def fac(n):
    f = {}; d = 2
    while d * d <= n:
        while n % d == 0: f[d] = f.get(d, 0) + 1; n //= d
        d += 1
    if n > 1: f[n] = f.get(n, 0) + 1
    return f
def D(n): return sum(e * (n // p) for p, e in fac(n).items()) if n > 1 else 0
PR = [p for p in range(2, N + 2) if all(p % q for q in range(2, int(p**.5) + 1))]
PRIM = {}; r = 1
for q in PR: PRIM[q] = r; r *= q
def A276085(n): return sum(e * PRIM[p] for p, e in fac(n).items())
def A276086(n):
    r = 1
    for p in PR:
        if n == 0: break
        n, d = divmod(n, p); r *= p**d
    return r
def A376418(n): return n - A276086(A276085(n))
def Q(n): return all(e < p for p, e in fac(n).items())   # A359550(n) = 1
def rgs(f):
    seen = {}; out = []
    for n in range(1, N + 1):
        v = f(n); seen.setdefault(v, len(seen) + 1); out.append(seen[v])
    return out
assert [A376418(n) for n in range(1, 34)] == [0,0,0,1,0,0,0,2,0,0,0,3,0,0,0,7,0,0,0,5,0,0,0,6,0,0,22,7,0,0,0,14,0]
a = rgs(lambda n: ('pair', D(n), gcd(D(n), n)) if Q(n) else ('n', n))
b = rgs(lambda n: (D(n), gcd(D(n), n), A376418(n)))
print([n + 1 for n in range(N) if a[n] != b[n]][:5])   # prints []
```
</details>
