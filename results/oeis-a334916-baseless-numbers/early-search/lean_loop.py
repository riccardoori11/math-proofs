#!/usr/bin/env python3
"""Overnight driver: run the compiled Lean search (proto2_lean) base by base under a memory cap,
verify every candidate exactly, append to results_lean.txt. Flags any base with exactly one."""
import subprocess, sys, time, re, os
HERE = '/home/riccardo/MATH_DISCOVERIES/baseless'
sys.path.insert(0, HERE)
from run import dmax_exact
def f(a, b):
    ds = []
    while a: a, r = divmod(a, b); ds.append(r)
    v = 0
    for x in reversed(ds): v = (v + x) * x
    return v
for b in range(int(sys.argv[1]), int(sys.argv[2]) + 1):
    D = dmax_exact(b)
    for K in (None, b // 2, b // 4):
        t0 = time.time()
        cmd = ['systemd-run', '--user', '--scope', '-q', '-p', 'MemoryMax=7G', '-p', 'MemorySwapMax=0',
               'nice', '-n', '10', 'timeout', '14400', *( [os.path.join(HERE, 'cands_native'), str(b), str(D)] if K is None else [os.path.join(HERE, 'proto2_lean'), str(b), str(D), str(K)] )]
        p = subprocess.run(cmd, capture_output=True, text=True)
        el = time.time() - t0
        m = re.search(r'\[([^\]]*)\]', p.stdout)
        if p.returncode == 0 and m:
            cands = [int(x) for x in m.group(1).split(',') if x.strip()]
            sols = sorted(a for a in cands if a > 1 and f(a, b) == a)
            flag = '   <<<<<< EXACTLY ONE >>>>>>' if len(sols) == 1 else ''
            line = f"b={b} D={D} K={K} count={len(sols)} sols={sols} wall={el:.0f}s{flag}"
            break
        line = f"b={b} D={D} K={K} FAILED rc={p.returncode} wall={el:.0f}s (retrying with smaller table)"
        print(line, flush=True)
        with open(os.path.join(HERE, 'results_lean.txt'), 'a') as fh: fh.write(line + '\n')
    else:
        line = f"b={b} GAVE UP"
    print(line, flush=True)
    with open(os.path.join(HERE, 'results_lean.txt'), 'a') as fh: fh.write(line + '\n')
