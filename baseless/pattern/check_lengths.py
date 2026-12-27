"""Cross-check every value up to nine digits using an independent suffix-product join."""
import csv, subprocess,tempfile
from pathlib import Path
from guard import limit,run
from audit import good

if __name__=='__main__':
    if not __debug__:raise RuntimeError('Assertions required')
    here=Path(__file__).parent
    with tempfile.TemporaryDirectory() as d:
        exe=d+'/join'
        subprocess.run(['g++','-std=c++20','-Wall','-O3','-march=native',str(here/'join.cpp'),'-o',exe],check=True,preexec_fn=limit,timeout=30)
        for row in csv.DictReader((here/'complete.csv').open()):
            b=int(row['base'])
            if b<27:continue
            expected=list(map(int,row['all_decimal_values'].split()))
            found=[]
            for n in range(2,10):
                out=run([exe,str(b),str(n),str((n+1)//2),'100'],120)
                hits=[int(line.split()[1]) for line in out.splitlines()]
                assert len(hits)<100 and all(b**(n-1)<=v<b**n and good(v,b) for v in hits)
                found.extend(hits)
            assert sorted(found)==[v for v in expected if v<b**9],(b,found,expected)
            print(b,'through 9 digits',sorted(found),flush=True)
