# Structured search based on the reduction lemma (see NOTES.md):
#  x = M*alpha, y = M*beta, alpha,beta coprime squarefree >1, each prime p | alpha*beta has p∤M or p | v_p(M),
#  (i)  L(M) = (beta'-alpha')/(alpha-beta)      L(n)=n'/n
#  (ii) M*(alpha-beta) = R(M alpha) - R(M beta)
# M = Ms * Mf, Ms = carry structure (enumerated), Mf = prod q^f_q, f_q<q, at untouched positions.
# For fixed (Ms, A_c, B_c) the non-carrying cofactors are forced:  P/Q = (mu*B - phi(B)) / (mu*A - phi(A)).
import sys, itertools, math
from fractions import Fraction as F
from karlib import *

SMALL = PR[:12]          # primes up to 37 used in Ms
def digits_to_val(d):
    v = 1
    for p,k in d.items(): v *= p**k
    return v

def add_ones(dig, plist):
    """add 1 at each prime position in plist to a digit dict, propagate carries"""
    e = {PIDX[p]:k for p,k in dig.items()}
    for p in plist: e[PIDX[p]] = e.get(PIDX[p],0)+1
    i = min(PIDX[p] for p in plist)
    while i <= max(e):
        if e.get(i,0) >= PR[i]:
            c, r = divmod(e[i], PR[i]); e[i] = r; e[i+1] = e.get(i+1,0)+c
        i += 1
    return {PR[i]:k for i,k in e.items() if k}

def sqfree_info(n, forbid_small):
    """return factor dict if n squarefree (n>=1), else None"""
    f = factor(n)
    if any(e>1 for e in f.values()): return None
    return f

def try_candidate(Msf, A, B, out):
    Ms = val(Msf); dig = Rdigits(Msf); rho = digits_to_val(dig); mu = F(Ms, rho)
    dA = add_ones(dig, A) if A else dig; dB = add_ones(dig, B) if B else dig
    phiA = F(digits_to_val(dA), rho); phiB = F(digits_to_val(dB), rho)
    Aval = math.prod(A); Bval = math.prod(B)
    num = mu*Bval - phiB; den = mu*Aval - phiA
    if num <= 0 or den <= 0: return
    ratio = num/den
    P, Q = ratio.numerator, ratio.denominator
    alpha = Aval*P; beta = Bval*Q
    if alpha == beta: return
    if math.gcd(alpha, beta) != 1: return
    if max(P,Q) > 10**40: return
    fa = factor(alpha); fb = factor(beta)
    if any(e>1 for e in fa.values()) or any(e>1 for e in fb.values()): return
    for p in list(fa)+list(fb):
        v = Msf.get(p,0)
        if v and v % p: return
    # exact check of (ii) with full recomputation
    fx = dict(Msf); fy = dict(Msf)
    for p in fa: fx[p] = fx.get(p,0)+1
    for p in fb: fy[p] = fy.get(p,0)+1
    Rx = digits_to_val(Rdigits(fx)); Ry = digits_to_val(Rdigits(fy))
    if Ms*(alpha-beta) != Rx - Ry: return
    LMs = sum(F(e,p) for p,e in Msf.items())
    da = sum(F(alpha,p) for p in fa); db = sum(F(beta,p) for p in fb)
    r = (db-da)/(alpha-beta)
    t = r - LMs
    out.append((float(t), Ms, A, B, alpha, beta, r, t))
    if t < 0: return
    # representation of t as sum f_q/q
    if t == 0:
        print('!!! CANDIDATE t=0', Msf, alpha, beta, flush=True); return
    b = t.denominator; a = t.numerator
    fbd = factor(b)
    if any(e>1 for e in fbd.values()): return
    touched = set(Msf)|set(fa)|set(fb)|set(Rdigits(Msf))|set(Rdigits(fx))|set(Rdigits(fy))
    if any(q in touched for q in fbd):
        return
    fs = {q: a*pow(b//q, -1, q) % q for q in fbd}
    if sum(F(f,q) for q,f in fs.items()) == t:
        print('!!! CANDIDATE', Msf, alpha, beta, 'Mf=', fs, flush=True)
    else:
        print('  near: t-den ok but wrong integer part', Msf, alpha, beta, float(t), len(fbd), flush=True)

def gen_Ms(bound, plist, idx=0, cur=None, val_=1):
    if cur is None: cur = {}
    if idx == len(plist):
        if in_A100716(cur): yield dict(cur)
        return
    p = plist[idx]; e = 0; v = val_
    while v <= bound:
        if e: cur[p] = e
        yield from gen_Ms(bound, plist, idx+1, cur, v)
        e += 1; v *= p
    cur.pop(p, None)

if __name__ == '__main__':
    bound = int(float(sys.argv[1])) if len(sys.argv)>1 else 10**8
    out = []; nM = 0
    for Msf in gen_Ms(bound, SMALL):
        nM += 1
        dig = Rdigits(Msf)
        allowed = [p for p in PR[:40] if (Msf.get(p,0) % p == 0)]
        cp1 = [p for p in allowed if dig.get(p,0) == p-1]
        if not cp1: continue
        # positions that can be reached by carry chains from cp1 positions (next few primes)
        T = set(cp1)
        for p in cp1:
            i = PIDX[p]
            for j in range(i+1, i+4):
                if PR[j] in allowed: T.add(PR[j])
        T = sorted(T)[:9]
        # ordered disjoint pairs (A,B) of subsets of T, at least one containing a cp1 prime
        for assign in itertools.product((0,1,2), repeat=len(T)):
            A = [T[i] for i in range(len(T)) if assign[i]==1]
            B = [T[i] for i in range(len(T)) if assign[i]==2]
            if not (set(A)|set(B)) & set(cp1): continue
            try_candidate(Msf, A, B, out)
    import collections
    print('Ms enumerated', nM, 'valid (ii)-solutions', len(out))
    ts = sorted(out)
    pos = [o for o in out if o[0] >= 0]
    print('t>=0 count', len(pos))
    for o in ts[-10:]: print('largest t', o[0], o[1], o[4], o[5])
    for o in sorted(pos)[:20]: print('small t>=0', o[0], o[1], o[4], o[5], o[7])
    hist = collections.Counter(int(math.floor(math.log10(abs(o[0])))) if o[0] else -99 for o in out)
    print('log10|t| histogram (neg & pos mixed):', sorted(hist.items()))
    hist2 = collections.Counter((o[0]>0, int(math.floor(math.log10(abs(o[0])+1e-300)))) for o in out)
    print(sorted(hist2.items()))
