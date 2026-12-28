# Independent verification (Claude, 27 December 2026)

[indep.c](indep.c) is an exhaustive search written from scratch, without Codex's code. It uses exact multi-limb integers for every decision. A floating-point value is used only to skip branches that fail by a wide margin, and anything near a boundary is decided exactly. [drive.py](drive.py) runs it, recomputes every hit in Python, and compares the results with [../codex/complete.csv](../codex/complete.csv) and [../ALL_LISTS.txt](../ALL_LISTS.txt).

| Check | Result | Record |
|---|---|---|
| Bases 3–25 | Match both lists exactly | rerun with `python3 drive.py 3 25 1` |
| Bases 26–37 | Match Codex's lists exactly | [run26_37.log](run26_37.log) |
| Base 38 | Only 324224. It checks 10,215,693,486 tail multisets, the same number as Codex's separate census | [run38.log](run38.log) |
| Lean rebuild | All 15 modules rebuilt from source, standard axioms only | [lean-check.mine.txt](lean-check.mine.txt) |
| Compiled regions 19..0 | All `true`, same checker hash `b9d42f5e…` as Codex's regions 136..20 | [regions_*.txt](.) |

Build and run from the result folder:

```bash
gcc -O2 -march=native -o independent-check/indep independent-check/indep.c -lpthread -lm
python3 independent-check/drive.py 3 38 6
```

`indep_v1.c` is the slower first version, kept for comparison. Before the 28 December restructure, `lean-check.mine.txt` was produced with the module paths of the time.
