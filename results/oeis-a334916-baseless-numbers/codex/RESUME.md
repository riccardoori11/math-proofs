# A334916 · verification in progress · 27 December 2026

The user requested full resumption, Lean verification and a package for review. No external publication, no native_decide or extra trust flag. Preserve the earlier Claude project and HANDOFF.md unchanged. Work is in baseless/pattern. The earlier paused archive and incomplete PDF are superseded.

## Confirmed

The first further base with only one baseless number > 1 is 38. Its decimal value is 324224, digits (5,34,20,8). Two exhaustive programs returned exactly this value. The original run records are result38.log, confirm38.log, first.log and extension.log. The exact census gives 10,215,693,486 strict nonempty tail multisets. All lists 2–38 have been compiled in complete.csv, 177 examples. The two independent lists for the final source versions must be produced below.

The kernel verifies the pruning lemmas, example, classification through 37, and Fast38.exact_result conditional on 137 Boolean checks. Minima.lean, MinimaData.lean, Values.lean and Table.lean also passed development checks, including the minimum in every row, all recorded values and the full four-digit interval in base 38. The complete proof build needs to be repeated from scratch with the expanded modules. Controls passed in temporary copies. Full compiled Lean evaluation is separate.

## Safe restart on AC only

At 13:10 UTC the AC adapter was disconnected. The guard stopped the search on battery while evaluating section 19. The journal includes 117 sections (136 down to 20). It is source-bound. Never append by hand. Recheck the journal and power. Work sequentially under the provided resource guards. From baseless/pattern on stable mains power, run

    python3 fast_run.py

This skips completed sections. All 137 must pass. If this succeeds, run the two updated sources one at a time

    python3 replay_lists.py cpp cpp-full.log
    python3 replay_lists.py c c-full.log

The updated C++ initializes unused storage and adds assertions. Old binaries are not needed. Local earlier sources are preserved in previous/. In leanproofs/, with the already installed Mathlib environment, run

    export PATH="$HOME/.elan/bin:$PATH" LEAN_NUM_THREADS=1
    lake env python3 ../baseless/pattern/lean_check.py > ../baseless/pattern/lean-check.new

Only upon success, move lean-check.new to lean-check.txt in baseless/pattern. From baseless/pattern run

    python3 collect.py
    python3 audit.py > audit.txt
    python3 regression.py > tests.txt
    python3 check_lengths.py > lengths.txt 2> lengths.check
    python3 census.py
    python3 controls.py
    python3 verify_release.py
    python3 walkthrough.py
    python3 note.py
    python3 package.py

Ensure updated CSV values still exactly match generated Values.lean and MinimaData.lean. If any disagreement occurs investigate before release. Verify all five final rendered pages, all extracted PDF table rows, ZIP manifest, quick checks, a small independent region, and a clean source rebuild of the extracted proofs under the existing lake env. The optional walkthrough was checked for all six choices with exact integer arithmetic and CSS selectors. The sandbox had no working browser for visual preview.

Make no external submission. The private contributor checklist is output/A334916-review.md. Do not add a byline without confirmation.
