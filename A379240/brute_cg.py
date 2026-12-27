# brute force: all pairs x<y<=N in A100716 with equal c and equal gcd(n,n'); report structure
import sys, math
from karlib import Rdigits, val
N=int(float(sys.argv[1]))
spf=list(range(N+1))
for i in range(2,int(N**.5)+1):
    if spf[i]==i:
        for j in range(i*i,N+1,i):
            if spf[j]==j: spf[j]=i
buck={}
for n in range(2,N+1):
    f={}; m=n
    while m>1:
        p=spf[m]; f[p]=f.get(p,0)+1; m//=p
    if not any(e>=p for p,e in f.items()): continue
    K=1
    for p,e in f.items():
        if e%p: K*=p
    g=n//K
    c=n-val(Rdigits(f))
    d=sum(e*(n//p) for p,e in f.items())
    buck.setdefault((c,g),[]).append((n,d))
pairs=[(v,k) for k,v in buck.items() if len(v)>1]
print('buckets with >=2 members:',len(pairs))
from collections import Counter
cf=Counter()
for v,k in sorted(pairs):
    ns=[a for a,_ in v]; M=math.gcd(*ns); cf[tuple(a//M for a in ns)]+=1
print(cf)
for v,k in []:
    ns=[a for a,_ in v]
    M=math.gcd(*ns)
    print(k, v, 'M=',M, 'cofactors',[a//M for a in ns], 'equal deriv!' if len(set(d for _,d in v))<len(v) else '')
