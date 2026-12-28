"""One fixed-length search at a time. Arguments are b:length:tail:stop_after."""
from guard import limit,run
from scan import valid
import sys,subprocess,tempfile
with tempfile.TemporaryDirectory() as d:
 exe=d+'/join'
 subprocess.run(['g++','-std=c++20','-Wall','-O3','-march=native','join.cpp','-o',exe],check=True,preexec_fn=limit,timeout=30)
 for arg in sys.argv[1:]:
    b,n,m,g=map(int,arg.split(':'))
    lines=run([exe,*arg.split(':')],1800)
    nums=[]
    for row in lines.splitlines():
        base,v=map(int,row.split())
        if b!=base or not valid(b,v) or not (b**(n-1)<=v<b**n):raise ValueError(row)
        nums.append(v)
    print(b,n,sorted(nums),flush=True)
