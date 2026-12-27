# Core library for A379240 work. Exact integer arithmetic only.
from fractions import Fraction as F
import math, random

def sieve(n):
    s = bytearray([1])*(n+1); s[0]=s[1]=0
    for i in range(2,int(n**.5)+1):
        if s[i]: s[i*i::i]=bytearray(len(s[i*i::i]))
    return [i for i in range(n+1) if s[i]]

PR = sieve(200000)
PIDX = {p:i for i,p in enumerate(PR)}

def is_prime(n):
    if n < 2: return False
    for p in PR[:20]:
        if n % p == 0: return n == p
    d, s = n-1, 0
    while d % 2 == 0: d//=2; s+=1
    for a in [2,3,5,7,11,13,17,19,23,29,31,37,41]:
        x = pow(a,d,n)
        if x in (1,n-1): continue
        for _ in range(s-1):
            x = x*x % n
            if x == n-1: break
        else: return False
    return True

def rho(n):
    if n % 2 == 0: return 2
    while True:
        c = random.randrange(1,n); f = lambda x:(x*x+c)%n
        x = y = random.randrange(2,n); d = 1
        while d == 1:
            x = f(x); y = f(f(y)); d = math.gcd(abs(x-y),n)
        if d != n: return d

def factor(n, out=None, tdlim=10000):
    """full factorization dict (Pollard rho); fine for numbers up to ~1e30-ish"""
    if out is None: out = {}
    for p in PR:
        if p > tdlim or p*p > n: break
        while n % p == 0: out[p]=out.get(p,0)+1; n//=p
    if n > 1: _fr(n,out)
    return out

def _fr(n,out):
    if n == 1: return
    if is_prime(n): out[n]=out.get(n,0)+1; return
    d = rho(n); _fr(d,out); _fr(n//d,out)

def deriv(f):
    """arithmetic derivative from factorization dict"""
    n = 1
    for p,e in f.items(): n *= p**e
    return sum(e*(n//p) for p,e in f.items())

def val(f):
    n = 1
    for p,e in f.items(): n *= p**e
    return n

def Rdigits(f):
    """carry definition: dict prime->exponent  ->  dict prime->digit (all digits < p)"""
    big = {p:k for p,k in f.items() if k and (p not in PIDX)}
    assert all(k < p for p,k in big.items())
    e = {PIDX[p]:k for p,k in f.items() if k and p in PIDX}
    i = 0
    while e and i <= max(e):
        if i in e and e[i] >= PR[i]:
            c, e[i] = divmod(e[i], PR[i])
            if e[i] == 0: del e[i]
            e[i+1] = e.get(i+1,0)+c
        i += 1
    d = {PR[i]:k for i,k in e.items() if k}
    d.update(big)   # primes beyond the table: exponent < p, no carry can reach them (asserted)
    return d

def c_carry(f):
    return val(f) - val(Rdigits(f))

# independent route: A276085 (additive: p -> primorial(p-1)) then A276086 (primorial base digits -> exponents)
def A276085(f):
    s = 0
    for p,e in f.items():
        pr = 1
        for q in PR:
            if q >= p: break
            pr *= q
        s += e*pr
    return s

def A276086(n):
    r = 1; i = 0
    while n:
        p = PR[i]; n, d = divmod(n, p); r *= p**d; i += 1
    return r

def c_comp(f):
    return val(f) - A276086(A276085(f))

def gcdnd(f):
    n = val(f); return math.gcd(n, deriv(f))

def in_A100716(f):
    return any(e >= p for p,e in f.items())
