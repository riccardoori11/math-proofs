# A334916 · the first further base with a unique baseless number

**Computer-assisted result.** Base **38** has exactly one baseless number greater than one, **324224**. Among bases 2 through 38 the complete list of bases with exactly one example is **6, 10, 38**.

[OEIS A334916](https://oeis.org/A334916) already lists 324224 as the *least* example in base 38. The question addressed here is whether anything else works, including much larger numbers. The OEIS entry asks whether a base other than 6 and 10 can have exactly one example.

## The example

The digits are \((5,34,20,8)_{38}\). Their value in ordinary positional notation is
\[
 5\cdot38^3+34\cdot38^2+20\cdot38+8=324224.
\]
Applying \(v\gets(v+x)x\) successively to the same digits gives
\[
 0\longrightarrow25\longrightarrow2006\longrightarrow40520
 \longrightarrow324224.
\]

## Why the search ends

A baseless number cannot contain a zero. To see this, take the string after the last zero. The fold resets there. If the string has length \(m\), the fold of its first \(j\) digits is less than \(b^{j+1}\). For the first digit this follows from \((b-1)^2<b^2\). For a subsequent step use \((b^{j+1}-1+b-1)(b-1)<b^{j+2}\) for \(j\ge1\). The whole number has at least \(m+2\) digits, so it is at least \(b^{m+1}\). An empty suffix gives fold zero.

For a positive digit string write \(F,V,P\) for its fold, positional value and digit product. Write \(c=b-1\). The useful estimate is
\[
 F-V<cP.
\]
For the empty string this reads \(0<c\). If a digit \(x\) is prepended to a string of length \(m\), the difference increases by \(x^2P-xb^m\). Use \(P\le b^m\) and \((x-1)(c-x)\ge0\) to get the new strict upper bound \(cxP\).

Let \(a\) be the leading digit and let the other \(m\) digits have product \(P\). Equality of the two evaluations implies
\[
 a b^m = a^2 P + F-V < (a^2+c)P \le abP.
\]
Thus **\(b^m < bP\)**, so every digit after the first is at least 2. At base 38, \(38^{137}\ge38\cdot37^{137}\). The ratio only gets worse as \(m\) increases. Therefore at most 136 digits follow the first.

## Exhaustion

The product inequality depends only on the multiset of remaining digits. Removing any digit preserves it. This lets us enumerate each tail in sorted order, then test all feasible orders without assuming that permutations have the same fold.

For every nonempty remaining suffix, \(0<F-V<cP\). The lower bound follows by peeling off its first digit \(x\). If the remainder has product \(p\) and length \(k\), then \(xp>b^k\), so prepending \(x\) strictly increases the difference. Consequently, if a proposed prefix has value \(v\) and fold \(f\), the necessary condition for completion is
\[
 fP<vb^m<(f+c)P.
\]
Check this interval before extending the prefix. At an empty suffix test \(v=f\) directly. Exclude 1.

There are exactly **10,215,693,486** eligible nonempty tail multisets in base 38, as verified separately by [a two-list count](census.txt). The [primary search](cpp-full.log) handles all these multisets and the empty starting state. Its only nontrivial equality is the one above.

The [second enumeration](c-full.log) used ascending multisets, the reciprocal product ratio and a different arithmetic filter. Its 10,215,693,491 candidate tails include five threshold ties. It too returned only **324224**. Both runs used one worker each. The logs give process CPU time and wall time. The five ties are explained in the [case count](METHOD.md#checking-the-number-of-cases-separately).

For every smaller base except 6 and 10, either there are no examples (2 and 3) or there are two explicit distinct ones. [Witnesses.lean](../../../lean/Conjectures/Baseless/Witnesses.lean) checks these claims and combines them with the existing proofs for 6 and 10.

## Three exhaustive checks and the scope of the proof

In addition to the two enumerators, the [Lean checker](Fast.lean) splits the search into 137 sections by the number of copies of digit 37. [FastProof.lean](../../../lean/Conjectures/Baseless/FastProof.lean) proves that a second solution would force at least one of these sections to return false. The [compiled run](compiled38.txt) evaluates these same functions with the Lean compiler. It must return true on every section for the conclusion to hold.

* **Kernel proofs.** The base-38 example, product and prefix bounds, length limit, correctness of the optimized checker and the classification through 37. Separate kernel tests prove the minimum in each row, all 177 listed examples and absence of any second base-38 example below \(38^4\).
* **Compiled evaluation.** `Fast38.exact_result` explicitly assumes the 137 Boolean results. Evaluating them uses the compiler and runtime. The kernel does not evaluate that full premise and no external result is introduced as an axiom.
* **Other checks.** Independent C++ and C enumerations cover all possible lengths. A separate count verifies the number of eligible multisets. A suffix-product join covers lengths 2 through 9 for bases 27 through 38.

See the [proof guide](PROOF_GUIDE.md), [mathematical and implementation audit](METHOD.md), [reproduction instructions](README.md), [complete data](complete.csv) and [short exact Python program](reference.py). The investigation, code, formalization and exposition are AI-assisted. No external review or publication priority is claimed.
