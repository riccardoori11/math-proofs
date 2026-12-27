# exhaustive baseless-number search for small bases, pruning by digit prefixes (MSE method); reproduces known lists
import sys,time
def f(ds):
    v=0
    for d in ds: v=(v+d)*d   # f_b: ((((a1)a1+a2)a2+...)ad) per the definition
    return v
def val(ds,b):
    v=0
    for d in ds: v=v*b+d
    return v
def search(b):
    sols=[]; D=1
    while (b-1)*((b-1)**(D+1)-1)//(b-2)*(1) >= 0:
        lo=sum(b**(D-1-i) for i in range(D))            # all digits >=1
        hi=sum((b-1)**i for i in range(1,D+2))           # upper bound on f for D digits
        if hi<lo: break
        def rec(pref):
            k=len(pref)
            if k==D:
                if val(pref,b)==f(pref): sols.append(val(pref,b))
                return
            for d in range(b-1,0,-1):
                p=pref+[d]
                # max f with remaining digits b-1 vs min value with remaining digits 1
                if f(p+[b-1]*(D-k-1)) < val(p+[1]*(D-k-1),b): break
                rec(p)
        rec([]); D+=1
    return sorted(s for s in sols if s>1)
t0=time.time()
for b in range(4,int(sys.argv[1])+1):
    print(b,search(b),round(time.time()-t0,1),flush=True)
