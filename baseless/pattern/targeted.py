from guard import limit,run
from scan import valid
import sys,subprocess,tempfile
with tempfile.TemporaryDirectory() as d:
 exe=d+'/scan'
 subprocess.run(['g++','-std=c++20','-O3','witnesses.cpp','-o',exe],check=True,preexec_fn=limit)
 for b in map(int,sys.argv[2:]):
    line=run([exe,str(b),sys.argv[1]],350)
    assert all(valid(b,v) for v in list(map(int,line.split()))[1:])
    print(line.strip(),flush=True)
