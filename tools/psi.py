# A403632 sanity check up to N: psi(k)==phi(sigma(k)) <=> k=m^2, m squarefree, all p|m have p^2+p+1 prime
import time; t0=time.time(); N=3*10**6
spf=list(range(N+1))
for i in range(2,int(N**.5)+1):
    if spf[i]==i:
        for j in range(i*i,N+1,i):
            if spf[j]==j: spf[j]=i
def fac(n):
    f={}
    while n>1: p=spf[n]; f[p]=f.get(p,0)+1; n//=p
    return f
def isprime(n):
    if n<2: return False
    for p in (2,3,5,7,11,13,17,19,23,29,31,37):
        if n%p==0: return n==p
    d,s=n-1,0
    while d%2==0: d//=2; s+=1
    for a in (2,3,5,7,11,13,17,19,23,29,31,37):
        x=pow(a,d,n)
        if x in(1,n-1): continue
        for _ in range(s-1):
            x=x*x%n
            if x==n-1: break
        else: return False
    return True
def phi_of(n):  # n may exceed N: trial division with spf where possible
    r,m,p=n,n,2
    while p*p<=m:
        if m<=N: break
        if m%p==0:
            r-=r//p
            while m%p==0: m//=p
        p+=1 if p==2 else 2
    for q,_ in (fac(m).items() if m<=N else ([(m,1)] if m>1 else [])): r-=r//q
    return r
bad=[];cnt=0
m=1
while m*m<=N:   # all terms are squares (proved in the entry), so test k=m^2 only
    k=m*m; f=fac(k); sig=1;psi=k
    for p,e in f.items(): sig*=(p**(e+1)-1)//(p-1); psi=psi//p*(p+1)
    lhs= psi==phi_of(sig)
    fm=fac(m); rhs=all(e==1 for e in fm.values()) and all(isprime(p*p+p+1) for p in fm)
    cnt+=lhs
    if lhs!=rhs: bad.append(k)
    m+=1
b=[int(l.split()[1]) for l in open('oeis/b403632.txt') if l.strip() and l[0]!='#']
print('terms<=%d:'%N,cnt,'mismatch vs characterization:',bad,'| b-file terms<=N:',sum(x<=N for x in b),'time',round(time.time()-t0,1))
