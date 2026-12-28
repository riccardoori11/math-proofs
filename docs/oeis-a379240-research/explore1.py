import sys
sys.argv=['x','3e5']
exec(open('search_struct.py').read().split("if __name__ == '__main__':")[0])
from collections import Counter
out=[]
for Msf in gen_Ms(3e5, SMALL):
    dig = Rdigits(Msf)
    allowed = [p for p in PR[:40] if (Msf.get(p,0) % p == 0)]
    cp1 = [p for p in allowed if dig.get(p,0) == p-1]
    if not cp1: continue
    T=set(cp1)
    for p in cp1:
        i=PIDX[p]
        for j in range(i+1,i+4):
            if PR[j] in allowed: T.add(PR[j])
    T=sorted(T)[:9]
    for assign in itertools.product((0,1,2), repeat=len(T)):
        A=[T[i] for i in range(len(T)) if assign[i]==1]; B=[T[i] for i in range(len(T)) if assign[i]==2]
        if not (set(A)|set(B)) & set(cp1): continue
        try_candidate(Msf,A,B,out)
seen=set()
for o in sorted(out,key=lambda o:abs(o[0]))[:60]:
    k=(o[1],min(o[4],o[5]),max(o[4],o[5]))
    if k in seen: continue
    seen.add(k)
    print(round(o[0],4), factor(o[1]), 'alpha',o[4],factor(o[4]),'beta',o[5],factor(o[5]),'A',o[2],'B',o[3],'r',o[6])
