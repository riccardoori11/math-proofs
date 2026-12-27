# conj 2 of A399369, small range only. A276085: additive, p_k -> primorial P(k-1); A276086: primorial-base digits -> prime exponents
import sys
N=60000
spf=list(range(N+1))
for i in range(2,int(N**.5)+1):
    if spf[i]==i:
        for j in range(i*i,N+1,i):
            if spf[j]==j: spf[j]=i
P=[i for i in range(2,N+1) if spf[i]==i]; idx={p:i for i,p in enumerate(P)}
prim=[1]
for p in P[:7000]: prim.append(prim[-1]*p)
def fac(n):
    f={}
    while n>1: p=spf[n]; f[p]=f.get(p,0)+1; n//=p
    return f
def a376418(n,f):
    # carry: exponents in primorial base, avoids huge numbers
    e={idx[p]:k for p,k in f.items()}; i=0
    while e and i<=max(e):
        if i in e and e[i]>=P[i]:
            c,e[i]=divmod(e[i],P[i]); e[i+1]=e.get(i+1,0)+c
        i+=1
    v=1
    for i,k in e.items(): v*=P[i]**k
    return n-v
seen={}; hits=[]; first=[]
for n in range(1,N+1):
    f=fac(n); c=a376418(n,f)
    if n<=36: first.append(c)
    if any(k>=p for p,k in f.items()):
        d=sum(k*n//p for p,k in f.items()); t=(c,d)
        if t in seen: hits.append((seen[t],n))
        seen[t]=n
print(first); print('pairs with equal A376418 and arithmetic derivative, n<=',N,':',hits)
