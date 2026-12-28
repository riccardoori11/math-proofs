# Preparing a contribution about A334916

**27 December 2026 · Private checklist for the contributor**

The research result answers the uniqueness question in [OEIS A334916](https://oeis.org/A334916). The entry already gives the minimum 324224 in base 38. The additional finding is that 324224 is the **only** example in that base and that 38 is the **least** such base other than 6 and 10. The argument does not resolve existence in every base above 3.

## Materials for review

- [Research note](pdf/A334916-base-38.pdf) gives a self-contained account of the product bound, search, checks and summary table.
- [Verification package](A334916-verification.zip) contains the proof source, replay instructions, individual run records, all 177 examples, the count and maximum tables, and an integrity manifest.
- [Six orders of the same three digits](A334916-walkthrough.html) illustrates the pruning step offline. It has no scripts or external resources.
- The [archive checksum](A334916-verification.zip.sha256) is for checking a downloaded copy against this local copy.

## Before approaching OEIS

1. Recheck the [entry and its history](https://oeis.org/A334916/history) for any earlier resolution or pending update. A search of the available OEIS and discussion pages found the question and the known minimum. Priority has not been established.
2. Read the proof and personally verify the claims. In particular, explain why the tail product gives a strict bound, how sorting still covers all orders, why five threshold ties are harmless and which computational step uses the compiler. The archive's `PROOF_GUIDE.md` traces these points to individual Lean declarations.
3. Review the [OEIS guidance for AI-assisted work](https://oeis.org/wiki/Use_of_AI_for_OEIS_Submissions) and the [submission instructions](https://oeis.org/Submit.html). OEIS requires a responsible human contributor. Write the actual update and any replies to editors personally. Do not copy AI-written comments into OEIS.
4. If you take responsibility for the result, add your own name and appropriate credits. Retain the AI disclosure. Credit Matej Veselovac's [sequence](https://oeis.org/A334916) and the [earlier small-base discussion](https://math.stackexchange.com/questions/3658214/does-every-number-base-have-at-least-one-baseless-number). The shared note intentionally has no unconfirmed byline.
5. For an OEIS update, host a reviewed, dated version of the proof and sources at a stable public URL. Use that URL with title, author and date. The OEIS guidance favors retaining the original question and making a minimal addition linking to the proof. A local file path cannot serve as this public link.

## How to describe the verification accurately

The kernel proves the classification of bases 2 through 37, the minimum of every nonempty row, the validity of every reported example, and the correctness of the optimized base-38 checker. The final theorem in `FastProof.lean` has an explicit computational hypothesis. The compiled Lean run evaluates all 137 regions, and two separately implemented full searches check the result. Describe the result as a computer-assisted proof with a Lean-checked reduction. A claim of end-to-end kernel reduction would overstate what was done.

The count and maximum tables are separate possible contributions. Their indices run from 2 through 38 and their empty rows use 0. Review them independently for duplication, interest and correctness. Inclusion in the research package implies no claim that either table is a new OEIS sequence.

