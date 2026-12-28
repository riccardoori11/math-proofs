# A product bound and an unordered search for baseless numbers

Let a numeral in base \(b\ge 3\) have first digit \(a\) and remaining digit string \(s\). The full number is greater than one. Put \(c=b-1\). For a digit string \(s\), write

* \(V(s)\) for the value in base \(b\),
* \(F(s)\) for the fold starting at 0 and updating \(f\gets(f+x)x\),
* \(P(s)\) for the product of its digits and \(B(s)=b^{|s|}\).

Empty strings have \(F=V=0\) and \(P=B=1\). A baseless numeral has \(F=V\). We use the fact that its digits are positive, already proved in [Lemmas.lean](../../../lean/Conjectures/Baseless/Lemmas.lean) as `digits_pos`. A zero resets the fold, leaving too few digits to reach the original number.

## The key restriction

For **every** string of positive digits,

\[
 F(s)-V(s)<cP(s).
\]

This holds for the empty string. Prepending \(x\) to \(s\) adds \(x^2P(s)-xB(s)\) to the difference. Since \(B(s)\ge P(s)\) and \((x-1)(c-x)\ge0\), the new difference is strictly below
\((x^2-x+c)P(s)\le cxP(s)\).

If \(as\) is baseless, the identity \(aB(s)=a^2P(s)+F(s)-V(s)\) therefore gives
\[
 aB(s)<(a^2+c)P(s)\le abP(s).
\]
Consequently **\(P(s)>b^{|s|-1}\)**. There are no one-digit solutions greater than one. Four consequences guide the search.

1. No digit after the first can be 1. Even one 1 would give \(P(s)\le b^{|s|-1}\).
2. The bound also holds for any nonempty submultiset of the tail. Each removed digit has ratio \(x/b<1\), so removing it increases \(P/B\).
3. A tail of length \(m\) must satisfy \(b^m<b(b-1)^m\). Once it fails it stays false. The maximum **total** digit counts are 22 at base 10, 96 at base 29 and 137 at base 38. In particular \(38^{137}\ge38\cdot37^{137}\).
4. The sum of the digit deficits \(b-x\) over the tail is less than \(b\log b\), since \(-\log(x/b)\ge (b-x)/b\). The search uses only integer comparisons.

For a nonempty high-product suffix \(xs\), \(xP(s)>B(s)\), so prepending \(x\) adds a positive amount to \(F-V\). Induction gives \(F>V\) on every such suffix. Hence we have the two-sided bounds
\[
 aP(s)<B(s)< bP(s).
\]

## How to discard permutations

Enumerate the tails as **multisets** in sorted order. The product test uses no information about the order. The original fold is order-sensitive, so the search must still consider every feasible ordering. For a chosen prefix with value \(V\) and fold \(F\), and remaining digits with product \(P\) and base power \(B\), equality requires

\[
 FP<VB<(F+c)P
\]

when at least one digit remains. This follows because appending the remaining string \(t\) gives \(VB+V(t)=FP+F(t)\). When no digit remains, test \(F=V\) exactly. These lemmas, including the prefix test, are proved in [Bound.lean](../../../lean/Conjectures/Baseless/Bound.lean).

### First implementation — pattern.cpp

Write \(Q=B/P\) and \(H=VQ-F\) for the unfilled part of a candidate. Initially, after the leading digit, \(H=a(Q-a)\). On selecting a remaining digit \(x\),

\[
 Q'=Qx/b,\qquad H'=x(H-x+Q'),\qquad
 H=x(1-Q/b)+H'/x.
\]

A solution has \(0<H<c\) at every nonterminal step and \(H=0\) at the end. Hence with minimum remaining digit \(u\) a necessary interval is
\[
 u(1-Q/b)\le H\le \min(c,c(1-Q/b)+c/u).
\]
The code uses this for leading digits. The function \(a(q/U-a)\) is a parabola. If it already exceeds the upper bound at \(a\), every smaller digit down to its mirror \(q/U-a\) also fails. This justifies skipping the middle interval. The table of digit masks uses the last display for a fixed next digit with the term \(c/x\) and coarse enclosures for \(Q,H\). It only discards impossible choices.

#### Rounding and range audit

* Bases are restricted to 4–64. In multiset generation, start with \(q=U=2^{50}\) and append a digit with \(q\gets\lfloor qb/x\rfloor\). The exact scaled value is at least \(q\). Relative loss after \(m\) steps is at most \(m/U\) by induction, since each rounding loses less than one unit and the exact scaled quantity is at least \(U\). Every child is generated with \(q<bU\). No path can reach 320 digits, since \((64/63)^{320}(1-320/U)>64\), checkable by integer exponentiation. Thus \(UQ-q\le m b/(1-m/U)<32768=E\), including paths very slightly beyond the exact boundary.
* During permutation search \(q\gets\lfloor qx/b\rfloor\), so the error stays below \(E\) by contraction. For a leading digit \(a\), set \(h=a(q-aU)\) and \(e=aE\). Then \(h\le UH\le h+e\). The update \(h'=x(h-xU+q')\) preserves the bounds with \(e'=x(e+E)\). A state with error above \(U/64\) goes to exact arithmetic. Otherwise each grid index \(i\) covers the interval \([i/4,(i+2)/4]\) for any feasible true value, including when a slightly negative lower bound on \(H\) is clamped to 0.
* All signed 64-bit products fit. In generation \(qb<64^2U\). In the walk, \(-U/64\le h\le cU\), \(0\le q'\le xU\), so the updated magnitude is at most \(63(63+1/64)U<2^{63}\). The backup uses 96 limbs of 32 bits. With at most 320 total digits of at most 6 bits each, even the fold times the remaining product plus the allowance is below \(64^{323}\). Carries use 64-bit integers. Terminal hits are re-evaluated in Python from the actual digits.
* The original [plain.cpp](plain.cpp) is an earlier comparison build with scale \(2^{47}\) and no digit-mask table. The same inequalities hold at this scale. It shares code with the first implementation, so we count these as one line of evidence.

### Second implementation — independent.c

The second enumeration appends digits in **ascending** multiset order. It uses \(R=P/B\) in place of \(Q\), with \(r=\lfloor rx/b\rfloor\) starting at \(U=2^{54}\). Then \(r\le UR<r+b\), since one step reduces errors by a factor at most \((b-1)/b\) before rounding. A branch can be cut if \((r+b)b\le U\). Smaller candidate digits also fail. There are fewer than 190 tail digits at bases up to 44 because \(44(43/44)^{190}+44^2/U<1\).

A table indexed by \(i=\lfloor 2^{16}r/U\rfloor\) conservatively covers \([i/2^{16},(i+2)/2^{16}]\). It stores possible first two digits \(a,x\) using \(aR\le1\), \(a\le(a^2+c)R\), \(bR\le x\), and \(FbR\le Vx\le(F+c)bR\) for the prefix \(ax\). Endpoints are included, covering exact termination.

After \(k\) tail digits have been used with product \(p\), the remaining product ratio is \(Rb^k/p\). Nonterminal states require
\[
 Fb^k r < VpU < (F+c)b^k(r+b).
\]
This test recomputes from the original interval each time. This avoids accumulating the rounding errors of the first implementation. Through \(k=5\), intermediates fit in unsigned 128 bits since \(F+c<44^{k+3}\), so the largest is below \(44^{13} 2^{55}<2^{128}\). For longer prefixes the checker reconstructs the remaining product and uses exact 1200-bit unsigned integer arithmetic throughout. Even a bound of \(44^{194}\) fits. The executable requires a compiler that supports C23 `_BitInt`.

### Third implementation — Fast.lean

[Fast.lean](Fast.lean) uses unbounded natural numbers. The executable and [FastProof.lean](../../../lean/Conjectures/Baseless/FastProof.lean) import this same module. All pruning is one-sided. The Boolean must be false if a counterexample exists. Extra branches are allowed.

Let \(U=2^{34}\) and \(R=P/38^m\). Generate the multiset in descending order with \(r=U\) initially and \(r'=\lfloor rx/38\rfloor\) on adjoining a digit. Induction gives
\[
  r\le UR<r+38.
\]
If \(38(r'+38)\le U\), this child and every smaller digit fail the product condition. The upper rounding allowance may admit a few extra cases.

The outer loop fixes the number \(i\) of copies of 37 from 0 to 136. Within it, \(j\) copies of 36 range from 0 to \(136-i\). Remaining digits are chosen in descending order from 2 through 35 with repetition and a length budget of \(136-i-j\). Every sorted tail has exactly one such decomposition. The proof uses `split_top` twice, then `task_safe` and `dfs_safe`.

The ordering check has three stages.

1. For a nonempty multiset, `row` uses \(K=8192\) and \(q=\lfloor r/2^{21}\rfloor\). Then \(q\le KR<q+2\) and \(q<K\). The leading digit \(a\) must satisfy \(aq\le K\) and \(aK\le(a^2+37)(q+2)\). The table keeps a candidate first tail digit \(x\) only when, for \(v=38a+x\) and \(f=(a^2+x)x\),
   \[
   38fq\le vxK\le38(f+37)(q+2).
   \]
   The test includes equality to cover terminal pairs. A bit mask requires the chosen digit to be present in the multiset.
2. With \(r\le UR<s\) and the prefix **after** taking \(x\) having value \(v\) and fold \(f\), `fits` requires \(38fr\le vxU\le 38(f+37)s\). Indeed, removing \(x\) changes the ratio to \(38R/x\). Enclose that scaled ratio by \(\lfloor38r/x\rfloor\) and \(\lfloor38s/x\rfloor+1\). This test is applied to the first tail digit with \(s=r+38\), then to up to two more digits. The list of choices can be a superset of the available digits. Along every real ordering each choice is present and exactly one occurrence is removed. Supersets can only add tests.
3. `finish` computes the exact product on the remaining multiset. It applies the strict interval and tries each distinct remaining digit by removing one copy. At a terminal state the Boolean succeeds precisely when \(v\ne f\) or \(v=324224\).

`Bad` formalizes a completion to a baseless number other than 324224. The proofs `row_ok`, `inspect_reject`, `refine_reject` and `finish_reject` show that such a completion survives all necessary filters and forces rejection. The known value is checked independently by `Baseless.example_38`. Thus a successful run excludes all other values.

## The minimum of each row

A separate argument avoids the large multiset traversal when only a small initial interval is needed. Write \(n=bv+x\), with \(v>0\) the prefix, \(x>0\) the final digit and \(f\) the fold of \(v\). Equality holds precisely when
\[
 bv=x(f+x-1).
\]
The right side increases strictly in the positive integer \(x\). When \(f>0\), start at \(\min(b-1,\lfloor bv/f\rfloor)\), otherwise start at \(b-1\). Descend until the right side is below \(bv\), testing any equality. A one-digit numeral greater than 1 fails because \(x^2>x\). If the last digit is zero the fold is zero.

[Minima.lean](../../../lean/Conjectures/Baseless/Minima.lean) proves this test sufficient. For each base \(b=4,\ldots,37\), [MinimaData.lean](../../../lean/Conjectures/Baseless/MinimaData.lean) checks every positive prefix through \(\lfloor a(b)/b\rfloor\), where \(a(b)\) is the recorded minimum. For base 38 it goes all the way through \(38^3-1=54871\), covering every number below \(38^4=2085136\). The 104,559 prefix tests across all bases are split into blocks of at most 4096. The kernel evaluates these finite blocks directly. Bases 2 and 3 have no solutions by [Witnesses.lean](../../../lean/Conjectures/Baseless/Witnesses.lean).

[Table.lean](../../../lean/Conjectures/Baseless/Table.lean) proves that each of the 177 recorded entries is baseless, the rows are strictly ordered, and every minimum is correct. The table counts are therefore unconditional lower bounds. The all-length enumerations establish completeness computationally.

## Checking the number of cases separately

[census.cpp](census.cpp) partitions the digit alphabet 2–37 into two disjoint sets. Splitting a multiset by this partition and recombining the halves is a bijection. For each half the program enumerates multisets up to the product cutoff with an outward allowance, using the recurrence \(r\gets\lfloor rx/38\rfloor\), starting at \(U=2^{58}\). As in the second search, \(r\le UR<r+38\), where \(R=P/B\). Each factor is below one, so even the separate halves must meet the product threshold if the combined multiset does. The half lists include empty halves and contain 5,187,484 and 5,207,157 entries, counting multiplicities.

For sorted half lists the code counts pairs with \(38(r_1+e)(r_2+e)>U^2\) using a monotone pointer, first with \(e=0\) and then with \(e=38\). It removes the empty pair. The two counts are 10,215,693,486 and 10,215,693,491. **All five ambiguous cases are identifiable**. For \(k=1,2,3,4,5\), take \(k\) copies of 19 and one digit \(2^k\). Each product is exactly \(38^k\) for a tail of length \(k+1\), so all five are in the upper count and absent from the lower. There is no room for any other ambiguity.

That gives exactly **10,215,693,486 nonempty eligible tail multisets**. The first implementation reports one more state because it counts the empty root. The second explicitly allows the boundary when generating its candidates, but checks actual equality at the end. In the census, the largest one-step product is below \(38\cdot2^{58}<2^{64}\), and the combined comparison fits in 128 bits.

## An infinite family outside square bases

Two digits \((a,x)_b\) give a solution precisely when \(ab=x(a^2+x-1)\). For leading digits 2 and 3, put \(x=2u\) and let the other final digit be \(y\). Both work if

\[
 b=u(2u+3),\quad 3b=y(y+8).
\]

Start at \((u,y)=(11,25)\), giving base 275 with the distinct solutions \((2,22)_{275}=572\) and \((3,25)_{275}=850\). Iterate

\[
 (u,y)\longmapsto(49u+20y+116,\ 120u+49y+282).
\]

Substitution preserves \(3u(2u+3)-y(y+8)\). Both coordinates strictly increase and \(u\equiv3\pmod4\) persists. Thus \(b\equiv3\pmod4\), precluding squares. The size assumptions keep both digit pairs valid. The Lean theorem `nonsquare_family` proves that arbitrarily large bases in this congruence class have two distinct examples.

## Formal reduction and scope

[Intervals.lean](../../../lean/Conjectures/Baseless/Intervals.lean) proves scaled product enclosures, rounding, bucket and interval tests. [Enumeration.lean](../../../lean/Conjectures/Baseless/Enumeration.lean) contains a simple exact specification of the sorted multiset algorithm and small kernel examples. The optimized compiled checker uses [Fast.lean](Fast.lean) instead. Its own correctness proof in [FastProof.lean](../../../lean/Conjectures/Baseless/FastProof.lean) handles the actual optimized definitions, including the mask, table, rounding, traversal and exact fallback.

The main implication is `Fast38.exact_result`. If every `region table i` with \(0\le i<137\) returns true, then \(n\) is baseless in base 38 exactly when \(n=324224\), and 38 is the least further base with uniqueness. The kernel checks the implication. The compiled run supplies the 137 results. The C and C++ runs give independent checks. No premise about any program's output is added as an axiom.

For comparison, square bases \(b=k^2\) with \(k\ge3\) have two explicit examples, \((1,k)_b\) and \((k-1,k)_b\). In each case \((a^2+k)k=ak^2+k\) and the leading digits differ. The Lean proof is `square_nonunique` in [Bound.lean](../../../lean/Conjectures/Baseless/Bound.lean).
