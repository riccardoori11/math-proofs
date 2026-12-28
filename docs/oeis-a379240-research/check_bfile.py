from karlib import *
bad=0;n_checked=0
for line in open('data/b376418.txt'):
    if line.startswith('#') or not line.strip(): continue
    n,v=map(int,line.split())
    f=factor(n) if n>1 else {}
    a=c_carry(f); b=c_comp(f)
    if a!=v or b!=v: bad+=1; print('MISMATCH',n,v,a,b)
    n_checked+=1
print('checked',n_checked,'bad',bad)
# also check closed form g(n)=n/K(n), K = prod p|n, p∤e_p
bad=0
for n in range(1,200001):
    f=factor(n) if n>1 else {}
    K=1
    for p,e in f.items():
        if e%p: K*=p
    if gcdnd(f)!=n//K: bad+=1
print('gcd closed form bad:',bad)
