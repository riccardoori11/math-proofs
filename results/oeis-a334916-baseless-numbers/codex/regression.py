"""Small bounded differential tests, including nontrivial, negative and unique cases."""
from pathlib import Path
import tempfile,subprocess
from guard import limit,run
from run import check,read_old
from reference import baseless
from scan import valid
from audit import good

if not __debug__:raise RuntimeError('Assertions required')
old=read_old()
with tempfile.TemporaryDirectory() as d:
    def build(src):
        exe=d+'/'+src.split('.')[0]
        cc=['gcc','-std=c23'] if src.endswith('.c') else ['g++','-std=c++20']
        subprocess.run(cc+['-O2','-Wall','-fsanitize=undefined','-fno-sanitize-recover=all',src,'-o',exe],
                       preexec_fn=limit,check=True,timeout=40)
        return exe
    for b in range(3,15):
        assert baseless(b)==old[b]
    for src in ('plain.cpp','pattern.cpp','independent.c'):
        exe=build(src)
        for b in range(4,21):
            row,info=check(b,run([exe,str(b)],20))
            assert row==old[b],(src,b)
        print(src,'4..20 complete lists agree',flush=True)
    exe=build('witnesses.cpp')
    for b in range(4,30):
        vals=list(map(int,run([exe,str(b),'7'],10).split()))[1:]
        assert set(vals).issubset(old[b])
        assert len(set(vals))>=min(2,sum(n<b**7 for n in old[b]))
    print('Witness checks through 7 digits, bases 4..29 passed',flush=True)
    exe=build('join.cpp')
    for b in (4,6,9,10,12,17,20,23,24,26,27,28,29):
        for n in range(2,9):
            args=[exe,str(b),str(n),str(n//2),'100']
            out=subprocess.run(args,preexec_fn=limit,check=True,capture_output=True,timeout=10,text=True)
            values=sorted(int(line.split()[1]) for line in out.stdout.splitlines())
            assert values==[a for a in old[b] if b**(n-1)<=a<b**n],(b,n,values)
    print('Fixed-length product joins agree across 91 length/base cases',flush=True)
    print('All checks passed with undefined-behavior sanitization enabled.')
