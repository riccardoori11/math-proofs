"""Small independent sanity checks. Runs no long searches and needs no imports outside stdlib."""
from pathlib import Path
import math, ast
def read_list(name):
    for line in Path(name).read_text().splitlines():
        if line.startswith("done "):
            fields=dict(t.split('=') for t in line.split('[')[0].split()[1:])
            b=int(fields['b'])
            vals=ast.literal_eval(line[line.index('['):])
            assert len(vals)==len(set(vals))==int(fields['hits'])
            yield b,vals

def good(n,b):
    # Evaluate sum_i x_i prod_{j>=i} x_j directly from low digits.
    s,p,k=0,1,n
    while k:
        k,x=divmod(k,b)
        p*=x
        s+=x*p
    return n>1 and s==n
def limit(b):
    t=1
    while b**t<b*(b-1)**t:t+=1
    return t
def count_brackets(b,scale=2048):
    # Integer log brackets from bit lengths. If x is a digit then
    # floor(log2((b/x)^scale)) is its lower cost. Use in a partition DP.
    top=b**scale
    bound=top.bit_length()-1
    def count(delta):
        a=[1]+[0]*bound
        for x in range(2,b):
            cost=(top//x**scale).bit_length()-1+delta
            for i in range(cost,bound+1):a[i]+=a[i-cost]
        return sum(a)
    return count(1)-1,count(0) # empty multiset and boundary slack

if __name__=='__main__':
    if not __debug__: raise RuntimeError('Assertions required')
    assert 64**320*(2**47-320)>64*63**320*2**47
    assert 44*43**190*2**54 + 44**2*44**190 < 44**190*2**54
    assert 44**13 * 2**55 < 2**128 and 44**194 < 2**1200
    data={}
    for file in sorted(Path('.').glob('*.log')):
        for b,sol in read_list(file):
            assert all(good(n,b) and n<b**limit(b) for n in sol),(file,b)
            if b in data:assert sol==data[b],(file,b)
            data[b]=sol
    for b in sorted(data):
        if b<=34:
            assert [v for v in range(2,50001) if good(v,b)]==[v for v in data[b] if v<=50000]
    print('All logged hits verified and overlap checked. Brute force through 50000 for listed bases <=34.')
    print('bases',sorted(data))
    for b in (10,29,34,38):
        print('b',b,'max digits',limit(b),'multiset count bracket',count_brackets(b))
