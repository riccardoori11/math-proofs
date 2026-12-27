#!/usr/bin/env python3
"""Driver: exact dmax, run ./bl, verify every candidate with exact integers.
usage: run.py b [T]   -> prints the complete list for base b and appends to results.txt"""
import sys, subprocess, time, os
HERE = os.path.dirname(os.path.abspath(__file__))

def fval(ds):
    v = 0
    for x in ds: v = (v + x) * x
    return v

def val(ds, b):
    v = 0
    for x in ds: v = v * b + x
    return v

def dmax_exact(b):
    # largest d with fmax(d) = sum_{j=2}^{d+1} (b-1)^j >= vmin(d) = (b^d-1)/(b-1)  (digits >= 1)
    # once it fails for some d >= 3 it fails for all larger d (see RESULT.md)
    d, last = 1, 1
    while True:
        fmax = sum((b - 1) ** j for j in range(2, d + 2))
        vmin = (b ** d - 1) // (b - 1)
        if fmax >= vmin: last = d
        elif d >= 3: return last
        d += 1

def main():
    b = int(sys.argv[1])
    T = int(sys.argv[2]) if len(sys.argv) > 2 else None
    if T is None:
        T = 1
        while (b - 1) ** (T + 1) <= 6_000_000: T += 1
    dm = dmax_exact(b)
    t0 = time.time()
    p = subprocess.run([os.path.join(HERE, os.environ.get("BL","bl")), str(b), str(dm), str(T), os.environ.get("SBUDGET","4000000"), os.environ.get("JX","999"), os.environ.get("CAP","256")], capture_output=True, text=True)
    el = time.time() - t0
    out = p.stdout
    sols = set(); ok_end = False; nodes = None
    for line in out.splitlines():
        if line.startswith('CAND'):
            ds = [int(x) for x in line.split('digits=')[1].split(',')]
            assert len(ds) == int(line.split('d=')[1].split()[0])
            if fval(ds) == val(ds, b) and val(ds, b) > 1 and all(1 <= x < b for x in ds):
                sols.add(val(ds, b))
        if line.startswith('END'):
            ok_end = True; nodes = line
    if not ok_end or p.returncode != 0:
        print('FAILED', b, p.returncode, p.stderr[-500:]); sys.exit(1)
    sols = sorted(sols)
    res = f"b={b} dmax={dm} T={T} wall={el:.1f}s count={len(sols)} sols={sols} | {nodes}"
    print(res, flush=True)
    with open(os.path.join(HERE, 'results.txt'), 'a') as fh: fh.write(res + '\n')
    with open(os.path.join(HERE, 'logs', f'b{b}.log'), 'w') as fh: fh.write(out)

if __name__ == '__main__':
    main()
