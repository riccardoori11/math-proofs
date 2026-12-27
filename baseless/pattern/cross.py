"""Recompute complete lists via a separate C23 implementation. No guesses accepted."""
import sys, subprocess, tempfile, time, resource
from pathlib import Path
from run import read_old, check
from guard import limit, run
import ast
def read_log(p):
    for line in p.read_text().splitlines():
        if line.startswith('done '):
            yield int(line.split()[1].split('=')[1]),ast.literal_eval(line[line.index('['):])
if __name__=='__main__':
    if not __debug__: raise RuntimeError('Assertions required')
    here=Path(__file__).parent
    known=read_old()
    for p in here.glob('*.log'):
        for b,row in read_log(p):
            if b in known:assert known[b]==row,(b,p)
            known[b]=row
    with tempfile.TemporaryDirectory() as d:
        exe=d+'/cross'
        for b in map(int,sys.argv[1:]):
            subprocess.run(['gcc','-std=c23','-O3','-march=native','-Wall',f'-DBASE={b}',str(here/'independent.c'),'-o',exe],check=True,timeout=30,preexec_fn=limit)
            start=time.monotonic()
            before=resource.getrusage(resource.RUSAGE_CHILDREN).ru_utime
            nums,info=check(b,run([exe,str(b)],3000))
            used=resource.getrusage(resource.RUSAGE_CHILDREN)
            print(info,"user=%.2f"%(used.ru_utime-before),"peak_kib=%d"%used.ru_maxrss,'wall=%.2f'%(time.monotonic()-start),nums,flush=True)
            if b in known:assert nums==known[b],(b,nums,known[b])
