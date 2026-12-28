# heuristic expected number of (n,p) with p^2 | a(n): sum over distinct values a(n) (n=1,2 and odd n<p) of 1/p^2
import sys
P=int(sys.argv[1]) if len(sys.argv)>1 else 379999
s=bytearray([1])*(P+1); s[0]=s[1]=0
for i in range(2,int(P**.5)+1):
    if s[i]: s[i*i::i]=bytearray(len(s[i*i::i]))
def nvals(lo,hi):  # distinct values with lo<=n<=hi: n in {1,2} or n odd >=3
    c=sum(1 for n in (1,2) if lo<=n<=hi)
    a=max(lo,3); a+= (a%2==0)
    if hi>=a: c+=(hi-a)//2+1
    return c
tot=new=old=0.0
for p in range(5,P+1):
    if not s[p]: continue
    w=nvals(1,p-1)/p/p; tot+=w
    if p<=150000: o=nvals(1,min(4000,p-1))/p/p; old+=o; new+=w-o
    else: new+=w
print("all (n<p<=%d): %.4f   previously covered part (n<=4000,p<=150000): %.4f   NEW: %.4f"%(P,tot,old,new))
