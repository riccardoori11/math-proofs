"""Small-base reference. No rounding, masks, or digit table. Pure integer arithmetic."""
from collections import Counter
import sys
def baseless(b):
    def order(v,f,digits,B,P):
        if B==1:
            if v==f: yield v
            return
        if not (f*P<v*B<(f+b-1)*P):return
        for x in digits:
            if digits[x]:
                digits[x]-=1
                yield from order(v*b+x,(f+x)*x,digits,B//b,P//x)
                digits[x]+=1
    def sets(xs,B,P):
        if xs:
            for a in range(1,b):
                if a*P<B and a*B<(a*a+b-1)*P:
                    yield from order(a,a*a,Counter(xs),B,P)
        for x in range(xs[-1] if xs else b-1,1,-1):
            if x*P<=B:break
            yield from sets(xs+[x],B*b,P*x)
    return sorted(sets([],1,1))
if __name__=='__main__':
    end=int(sys.argv[1]) if len(sys.argv)>1 else 12
    if not 3<=end<=18: raise SystemExit('Use the compiled versions for larger bases.')
    for b in range(3,end+1): print(b,baseless(b),flush=True)
