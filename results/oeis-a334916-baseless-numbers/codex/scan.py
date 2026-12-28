"""Find (at least) two distinct baseless numbers per base when possible."""
import sys, subprocess, tempfile
from pathlib import Path
from guard import run, limit

def valid(b,n):
    if n<=1:return False
    digits=[]
    m=n
    while m:
        m,x=divmod(m,b)
        digits.append(x)
    f=0
    for d in digits[::-1]:f=(d+f)*d
    return f==n

if __name__=='__main__':
    lo,hi,length=map(int,sys.argv[1:])
    with tempfile.TemporaryDirectory() as d:
        exe=d+'/scan'
        subprocess.run(['g++','-std=c++20','-Wall','-O3',str(Path(__file__).with_name('witnesses.cpp')),'-o',exe],check=True,preexec_fn=limit,timeout=30)
        for b in range(lo,hi+1):
            line=run([exe,str(b),str(length)],120)
            base,*sol=map(int,line.split())
            if b!=base or len(set(sol))!=len(sol) or not all(valid(b,v) for v in sol):
                raise ValueError(line)
            print(b,*sol[:2],flush=True)
