# Verification: COMPLETE (27 Dec 2026)

Done and passed:
- Claude's independent exact checker `indep.c`: bases 3-25 match both lists. Base 38 gives only 324224 over 10,215,693,486 tails, matching Codex's census (`run38.log`).
- All 15 Lean modules rebuilt from source, standard axioms only (`lean-check.mine.txt`).
- Compiled base-38 regions: 136..20 by Codex (`../pattern/compiled38.txt`); 19..13 and 10..0 here (`regions_*.txt`).

Also done: bases 26-37 match Codex's lists exactly (`run26_37.log`).

Nothing left to run.
