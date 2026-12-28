# Faster structured search (see NOTES.md for the reduction).
# usage: python3 search2.py <log10 bound for Ms> <max prime in Ms> <outfile>
import sys, itertools, math, time
from fractions import Fraction as F
from karlib import *

LOG = float(sys.argv[1]); PMAX = int(sys.argv[2]); OUT = open(sys.argv[3], 'w')
BOUND = 10**LOG
MSP = [p for p in PR if p <= PMAX]

def dval(d):
    v = 1
    for p,k in d.items(): v *= p**k
    return v

def add_ones(dig, plist):
    e = {PIDX[p]:k for p,k in dig.items() if p in PIDX}
    for p in plist: e[PIDX[p]] = e.get(PIDX[p],0)+1
    i = min(PIDX[p] for p in plist)
    while i <= max(e):
        if e.get(i,0) >= PR[i]:
            c, r = divmod(e[i], PR[i]); e[i] = r; e[i+1] = e.get(i+1,0)+c
        i += 1
    return {PR[i]:k for i,k in e.items() if k}

def gen(idx, cur, v):
    if idx == len(MSP):
        if any(e >= p for p,e in cur.items()): yield dict(cur)
        return
    p = MSP[idx]; e = 0
    while v <= BOUND:
        if e: cur[p] = e
        yield from gen(idx+1, cur, v)
        e += 1; v *= p
    cur.pop(p, None)

stats = {'Ms':0, 'sol':0, 'tpos':0, 'twin':0, 'den_ok':0}
t0 = time.time()
for Msf in gen(0, {}, 1):
    stats['Ms'] += 1
    Ms = dval(Msf); dig = Rdigits(Msf); rho = dval(dig); mu = F(Ms, rho)
    LMs = sum(F(e,p) for p,e in Msf.items())
    allowed = [p for p in PR[:40] if Msf.get(p,0) % p == 0]
    cp1 = [p for p in allowed if dig.get(p,0) == p-1]
    if not cp1: continue
    T = set(cp1)
    for p in cp1:
        i = PIDX[p]
        for j in range(i+1, i+4):
            if PR[j] in allowed: T.add(PR[j])
    T = sorted(T)[:10]
    phicache = {}
    def phi(S):
        S = tuple(S)
        if S not in phicache:
            phicache[S] = F(dval(add_ones(dig, S)), rho) if S else F(1)
        return phicache[S]
    for assign in itertools.product((0,1,2), repeat=len(T)):
        A = [T[i] for i in range(len(T)) if assign[i]==1]
        B = [T[i] for i in range(len(T)) if assign[i]==2]
        if not (set(A)|set(B)) & set(cp1): continue
        if (A[0] if A else 10**9) > (B[0] if B else 10**9): continue        # symmetric: keep one order
        Av = math.prod(A); Bv = math.prod(B)
        num = mu*Bv - phi(B); den = mu*Av - phi(A)
        if num <= 0 or den <= 0: continue
        ratio = num/den; P, Q = ratio.numerator, ratio.denominator
        alpha = Av*P; beta = Bv*Q
        if alpha == beta or math.gcd(alpha,beta) != 1: continue
        if math.gcd(alpha*beta, math.prod(T)) != Av*Bv: continue   # P,Q must avoid T (else other assignment)
        if max(alpha,beta) > 10**36: continue
        fa = factor(alpha); fb = factor(beta)
        if any(e>1 for e in fa.values()) or any(e>1 for e in fb.values()): continue
        if any(Msf.get(p,0) % p for p in list(fa)+list(fb)): continue
        fx = dict(Msf); fy = dict(Msf)
        for p in fa: fx[p] = fx.get(p,0)+1
        for p in fb: fy[p] = fy.get(p,0)+1
        dx = Rdigits(fx); dy = Rdigits(fy)
        if Ms*(alpha-beta) != dval(dx) - dval(dy): continue
        inert = [q for q,e in Msf.items() if e < q and dig.get(q,0)==e and dx.get(q,0)==e and dy.get(q,0)==e]
        if inert: continue     # same (alpha,beta) is found from the core; inert primes belong to Mf
        stats['sol'] += 1
        r = (sum(F(alpha,p) for p in fb if False) + sum(F(beta,p) for p in fb) - sum(F(alpha,p) for p in fa))/(alpha-beta)
        t = r - LMs
        OUT.write(f"SOL t={float(t):.6g} mu={float(mu):.6g} LMs={float(LMs):.4g} r={float(r):.6g} Ms={Msf} A={A} B={B} alpha={alpha} beta={beta}\n")
        if t <= 0:
            if t == 0: OUT.write(f'CANDIDATE t=0 {Msf} {alpha} {beta}\n'); OUT.flush()
            continue
        stats['tpos'] += 1
        b = t.denominator; a = t.numerator
        fbd = factor(b)
        touched = set(Msf)|set(fa)|set(fb)|set(dig)|set(dx)|set(dy)
        sq = all(e==1 for e in fbd.values()); unt = not any(q in touched for q in fbd)
        k = len(fbd)
        status = 'bad'
        if sq and unt:
            stats['den_ok'] += 1
            fs = {q: a*pow(b//q, -1, q) % q for q in fbd}
            S = sum(F(f,q) for q,f in fs.items())
            status = f'intpart_off={t-S}'
            if S == t:
                status = 'CANDIDATE'
                OUT.write(f'CANDIDATE {Msf} alpha={alpha} beta={beta} Mf={fs}\n')
        if float(t) < 3*k + 1 or status != 'bad':
            OUT.write(f'tpos {float(t):.4f} k={k} sq={sq} unt={unt} {status} Ms={Msf} alpha={alpha} beta={beta} A={A} B={B} den={fbd}\n')
        OUT.flush()
    if stats['Ms'] % 2000 == 0:
        OUT.write(f'# progress {stats} {time.time()-t0:.0f}s\n'); OUT.flush()
OUT.write(f'# done {stats} {time.time()-t0:.0f}s\n')
