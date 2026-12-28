# Proof

Lean declarations are in [lean/Conjectures/Baseless/](../../lean/Conjectures/Baseless/). The namespace `Baseless` is omitted below.

## Definitions

For a digit string $s=(s_1,\dots,s_k)$, most significant first:

- the **fold** $F(s)$ applies $v\gets(v+x)x$ to each digit, starting from $v=0$;
- the **value** is $V(s)=\sum s_i b^{k-i}$;
- the **product** is $P(s)=\prod s_i$.

$n>1$ is baseless in base $b$ when $F=V$ for its digit string. Lean: `IsBaseless`, `UniqueBase` and `conjecture` in `Spec.lean`. Mathlib's little-endian digits are reversed exactly once.

Write $c=b-1$.

## 1. No zero digits

A zero resets the fold to 0. The digits after the last zero are too few for the fold to reach $n$: after $j$ of them the fold is below $b^{j+1}$, while $n\ge b^{m+1}$. Lean: `digits_pos`.

## 2. The residual bound $F-V<cP$

The bound holds for every positive digit string. For the empty string it reads $0<c$. Prepending a digit $x$ to a string of length $m$ adds $x^2P - x b^m$ to $F-V$. Using $P\le b^m$ and $(x-1)(c-x)\ge0$, the new difference is below $cxP$. Lean: `residual_upper`.

## 3. The product bound $b^m<bP$

Let $a$ be the leading digit and let the other $m$ digits have product $P$. If $F=V$ then

$$ab^m = a^2P + (F-V) < (a^2+c)P \le abP .$$

So $b^m<bP$. Lean: `tail_product`, `baseless_pattern`.

Two consequences follow. Every tail digit is at least 2. And since $P\le c^m$, we need $(b/c)^m<b$. For $b=38$ this gives $m\le136$, so at most 137 digits (`length_38`).

The bound depends only on the multiset of tail digits. Removing any digit keeps it true (`subtail_high`).

## 4. The prefix window

For every nonempty suffix, $0<F-V<cP$. Suppose a prefix has value $v$ and fold $f$, and the remaining digits have product $P$ and length $m\ge1$. Then a completion is possible only if

$$fP < v b^m < (f+c)P .$$

At an empty suffix, test $v=f$ directly. Lean: `prefix_window`.

## 5. Bases 2 to 37

There is no baseless number in bases 2 and 3 (`none_two`, `none_three`). Every base from 4 to 37 other than 6 and 10 has two explicit, distinct baseless numbers, so it is not unique. Each pair is checked in the kernel (`Witnesses.small_classification`).

Bases 6 and 10 are unique: a verified search proves its soundness and completeness (`search_sound`, `search_complete`), and runs in the kernel (`uniqueBase_six`, `uniqueBase_ten`).

## 6. Base 38

1. Enumerate the multisets of tail digits that satisfy step 3. There are 10,215,693,486 of them.
2. For each multiset, try orderings with pruning by step 4.

`Fast.lean` organizes this as 137 regions, by the number of copies of the digit 37. `FastProof.lean` proves `exact_result`: if every region returns `true`, then 324224 is the only baseless number in base 38. Combined with step 5, 38 is then the least such base. `verify_iff_regions` shows that the 137 region checks are exactly the components of `verify table = true`.

The 137 checks are evaluated by the compiled Lean program `codex/Main38.lean`. All return `true`; see [codex/compiled38.txt](codex/compiled38.txt) and [independent-check/](independent-check/). This is the only step not checked by the kernel.

## 7. Independent confirmation

Three programs search base 38 exhaustively:

- [codex/pattern.cpp](codex/pattern.cpp)
- [codex/independent.c](codex/independent.c)
- [independent-check/indep.c](independent-check/indep.c), which shares no code with the other two and uses exact integers for every decision.

All three find only 324224.

`indep.c` also reproduces every list in [codex/complete.csv](codex/complete.csv), for bases 3 to 38.

**Scope.** This is a computer-assisted proof with a Lean-checked reduction. It is not an end-to-end kernel proof.
