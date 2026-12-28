"""Consolidate only complete searches, enforcing agreement on every overlap."""
from pathlib import Path
from audit import good,read_list
from run import read_old
from replay_lists import records
from math import prod
import csv
if not __debug__:raise RuntimeError('Assertions required')
rows=read_old()
sources={b:['prior'] for b in rows}
for kind in ['cpp','c']:
    log=kind+'-full.log'
    assert list(records(kind,Path(log)))==list(range(4,39))
    for b,values in read_list(log):
        assert all(good(n,b) for n in values)
        if b in rows:assert rows[b]==values,(b,log)
        rows[b]=values
        sources.setdefault(b,[]).append(log)
assert set(rows)==set(range(2,39))
assert [b for b in rows if len(rows[b])==1 and b<38]==[6,10]
assert rows[38]==[324224]
for b in range(4,39):
    assert 'cpp-full.log' in sources[b] and 'c-full.log' in sources[b]
for line in Path('short.txt').read_text().splitlines():
    b,*vals=map(int,line.split())
    if b<=38:assert set(vals).issubset(rows[b])
for b in range(4,39):
    for n in rows[b]:
        tail=[]
        a=n
        while a>=b:
            a,d=divmod(a,b)
            tail.append(d)
        assert tail and min(tail)>=2 and a*prod(tail)<b**len(tail)<b*prod(tail)
with Path('complete.csv').open('w',newline='') as f:
    w=csv.writer(f)
    w.writerow(['base','count','minimum_or_0','maximum_or_0','all_decimal_values','sources'])
    for b in sorted(rows):
        v=rows[b]
        w.writerow([b,len(v),min(v,default=0),max(v,default=0),' '.join(map(str,v)),' '.join(sources[b])])
for name,fun in [('counts',len),('largest',lambda a:max(a,default=0))]:
    Path(name+'.txt').write_text(''.join(f'{b} {fun(rows[b])}\n' for b in sorted(rows)))
print('Checked and wrote all bases 2..38.')
