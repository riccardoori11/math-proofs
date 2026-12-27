#!/usr/bin/env python3
"""Independent checker (pure Python, exact integers only, no floating point, no tables of suffixes).

For each digit count d <= dmax (exact), DFS over digits 1..b-1 left to right (no 'break').
At a node with exact f-state F and value V and m digits still to choose, a completion s
(digits in [1,b-1]) gives  f = F*P + g,  value = V*b^m + w, where P = prod(s), g = f(s), w = value(s).
Pruning rules (all provably valid):
  (A) f is nondecreasing in each digit, so f <= F*(b-1)^m + sum_{j=2}^{m+1}(b-1)^j ; value >= V*b^m + (b^m-1)/(b-1).
      Prune if max f < min value.
  (B) f >= F + m, value <= (V+1)*b^m - 1.  Prune if min f > max value.
  (C) P <= g <= P*m*(b-1)  (g = P * sum_i s_i/prod_{j<i}s_j, each term in (0, b-1], first term >= 1),
      so F*P + P <= value <= F*P + P*m*(b-1), giving an integer interval for P.
      Prune if no product of exactly m digits from [1,b-1] lies in it (only for m <= MP).
usage: check.py b [MP]
"""
import sys, bisect, time

def fval(ds):
    v = 0
    for x in ds: v = (v + x) * x
    return v

def val(ds, b):
    v = 0
    for x in ds: v = v * b + x
    return v

def dmax_exact(b):
    d, last = 1, 1
    while True:
        fmax = sum((b - 1) ** j for j in range(2, d + 2))
        vmin = (b ** d - 1) // (b - 1)
        if fmax >= vmin: last = d
        elif d >= 3: return last
        d += 1

def search(b, MP):
    dm = dmax_exact(b)
    # product sets
    S = [[1]]
    cur = {1}
    for m in range(1, MP + 1):
        cur = {x * a for x in cur for a in range(1, b)}
        S.append(sorted(cur))
    maxm = dm + 2
    Bp = [b ** m for m in range(maxm)]
    Cp = [(b - 1) ** m for m in range(maxm)]
    G = [sum((b - 1) ** j for j in range(2, m + 2)) for m in range(maxm)]
    W1 = [(b ** m - 1) // (b - 1) for m in range(maxm)]
    sols = []
    nodes = 0
    for d in range(1, dm + 1):
        stack = [(0, 0, 0, [])]
        while stack:
            k, F, V, ds = stack.pop()
            nodes += 1
            m = d - k - 1
            for a in range(1, b):
                F2 = (F + a) * a
                V2 = V * b + a
                if m == 0:
                    if F2 == V2 and V2 > 1:
                        sols.append(V2)
                    continue
                if F2 * Cp[m] + G[m] < V2 * Bp[m] + W1[m]:
                    continue
                if F2 + m > (V2 + 1) * Bp[m] - 1:
                    continue
                if m <= MP:
                    lo = -((-(V2 * Bp[m] + W1[m])) // (F2 + m * (b - 1)))   # ceil
                    hi = ((V2 + 1) * Bp[m] - 1) // (F2 + 1)
                    arr = S[m]
                    i = bisect.bisect_left(arr, lo)
                    if i >= len(arr) or arr[i] > hi:
                        continue
                stack.append((k + 1, F2, V2, ds + [a]))
    return dm, sorted(set(sols)), nodes

if __name__ == '__main__':
    b = int(sys.argv[1])
    MP = int(sys.argv[2]) if len(sys.argv) > 2 else 12
    t0 = time.time()
    dm, sols, nodes = search(b, MP)
    for s in sols:
        # recompute from scratch
        ds = []; x = s
        while x: ds.append(x % b); x //= b
        ds.reverse()
        assert fval(ds) == val(ds, b) == s
    print(f"CHECK b={b} dmax={dm} MP={MP} count={len(sols)} sols={sols} nodes={nodes} time={time.time()-t0:.1f}s", flush=True)
