# Where verification stands (27 Dec 2026, 17:15)

Done and passed:
- Claude's independent exact checker `indep.c`: bases 3-25 match both lists. Base 38 gives only 324224 over 10,215,693,486 tails, matching Codex's census (`run38.log`).
- All 15 Lean modules rebuilt from source, standard axioms only (`lean-check.mine.txt`).
- Compiled base-38 regions: 136..20 by Codex (`../pattern/compiled38.txt`); 19..13 and 10..0 here (`regions_*.txt`).

Left:
1. Regions 12 and 11: DONE. All 137 regions true, same checker hash b9d42f5e... (fast_run digest of Fast.lean, Main38.lean, compile38.sh).
2. Cross-check bases 26-37 against Codex's lists (plugged in):
   cd baseless && nice -n 19 python3 -I claude_check/drive.py 26 37 6
   (first: cd claude_check && gcc -O2 -march=native -o indep indep.c -lpthread -lm)
