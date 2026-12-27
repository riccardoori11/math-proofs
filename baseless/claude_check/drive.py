"""Run indep for bases A..B; verify every hit exactly; compare with Codex's complete.csv and our ALL_LISTS.txt."""
import subprocess, sys, csv, ast, re, os
HERE = os.path.dirname(os.path.abspath(__file__))
def fold(ds):
    v = 0
    for x in ds: v = (v + x) * x
    return v
def val(ds, b):
    v = 0
    for x in ds: v = v * b + x
    return v
codex = {}
with open(os.path.join(HERE, '..', 'pattern', 'complete.csv')) as fh:
    for d in csv.DictReader(fh):
        codex[int(d['base'])] = sorted(int(x) for x in d['all_decimal_values'].split())
ours = {}
for line in open(os.path.join(HERE, '..', 'ALL_LISTS.txt')):
    if line[:1].isdigit():
        s = line.split('|'); ours[int(s[0])] = ast.literal_eval(s[2].strip())
A, B, T = int(sys.argv[1]), int(sys.argv[2]), sys.argv[3] if len(sys.argv) > 3 else '1'
for b in range(A, B + 1):
    p = subprocess.run([os.path.join(HERE, 'indep'), str(b), T], capture_output=True, text=True)
    if p.returncode: print('FAIL', b, p.stderr); sys.exit(1)
    sols = []
    for line in p.stdout.splitlines():
        if line.startswith('HIT'):
            ds = list(map(int, line.split()[1:]))
            assert all(1 <= x < b for x in ds) and fold(ds) == val(ds, b), line
            n = val(ds, b)
            assert n > 1
            sols.append(n)
    done = [l for l in p.stdout.splitlines() if l.startswith('DONE')][0]
    sols = sorted(sols); assert len(set(sols)) == len(sols)
    cx, ou = codex.get(b), ours.get(b)
    print(f"b={b} count={len(sols)} codex={'MATCH' if cx == sols else ('n/a' if cx is None else 'MISMATCH '+str(cx))} "
          f"ours={'MATCH' if ou == sols else ('n/a' if ou is None else 'MISMATCH '+str(ou))} {done.split(' ',2)[2]} {sols}", flush=True)
