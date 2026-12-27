# sanity check: A403965 small terms vs OEIS b-file, then test p^2 | a(n) for small primes p (n <= 400). ~1 min cap.
import sys,time
from fractions import Fraction as F
from math import comb
t0=time.time(); N=int(sys.argv[1]); PB=int(sys.argv[2])
B=[F(1)]
for m in range(1,N):
    B.append(-sum(comb(m+1,k)*B[k] for k in range(m))/(m+1))   # B_1 = -1/2 = Bernoulli(1,0)
sieve=bytearray([1])*(PB+1); sieve[0]=sieve[1]=0
for i in range(2,int(PB**.5)+1):
    if sieve[i]: sieve[i*i::i]=bytearray(len(sieve[i*i::i]))
P=[i for i in range(PB+1) if sieve[i]]
prim=[1]
for k in range(1,N+1): prim.append(prim[-1]*(k if k>1 and sieve[k] else 1))
S=F(0); a=[]
for n in range(N+1):
    v=S*prim[n]; assert v.denominator==1; a.append(v.numerator)
    if n<N: S+=prim[n]*B[n]
b={int(l.split()[0]):int(l.split()[1]) for l in open(sys.argv[3] if len(sys.argv)>3 else 'b403965.txt') if l.strip() and l[0]!='#'}
print('match b-file for n<=%d:'%N, all(a[n]==b[n] for n in range(N+1) if n in b), 'time',round(time.time()-t0,1))
hits=[(n,p) for n in range(1,N+1) for p in P if a[n]%(p*p)==0]
print('square factors p^2|a(n), p<=%d, 1<=n<=%d:'%(PB,N),hits,'time',round(time.time()-t0,1))
