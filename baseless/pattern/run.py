"""Checked run driver. Only completed, verified runs go into the data file."""
import ast, subprocess, sys
from pathlib import Path
from tempfile import TemporaryDirectory
root=Path(__file__).resolve().parent
def read_old():
    return {int(s[0]):ast.literal_eval(s[2].strip()) for line in (root.parent/'ALL_LISTS.txt').read_text().splitlines() if line[:1].isdigit() for s in [line.split('|')]}
from guard import limit, run
def check(b,raw):
    lines=raw.splitlines()
    assert lines[-1].startswith(f'done b={b} ')
    nums=[]
    for row in lines[:-1]:
        t,*ds=row.split()
        assert t=='digits' and len(ds)>1
        v=f=0
        for x in map(int,ds):
            assert 0<x<b
            v=v*b+x
            f=(f+x)*x
        assert v==f
        nums.append(v)
    assert len(set(nums))==len(nums)
    assert int(lines[-1].split()[2].split('=')[1])==len(nums)
    return sorted(nums),lines[-1]
def main():
    if not __debug__: raise RuntimeError('Assertions required')
    old=read_old()
    with TemporaryDirectory() as d:
        bin=d+'/pattern'
        subprocess.run(['g++','-std=c++20','-Wall','-O3','-march=native',str(root/'pattern.cpp'),'-o',bin],check=True,preexec_fn=limit,timeout=30)
        for b in range(int(sys.argv[1]),int(sys.argv[2])+1):
            raw=run([bin,str(b)],int(sys.argv[3]))
            nums,info=check(b,raw)
            if b in old: assert nums==old[b],(b,nums,old[b])
            print(info,nums,flush=True)
if __name__=='__main__':main()
