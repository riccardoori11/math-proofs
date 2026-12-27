"""One bounded compiled Lean worker, with resumable journals of complete regions.
Usage (from this directory): python3 fast_run.py [highest [lowest [journal]]]
"""
import hashlib, os, re, resource, sys, tempfile, time, subprocess
from pathlib import Path
from guard import run, ready

def digest():
    h=hashlib.sha256()
    for name in ['Fast.lean','Main38.lean','compile38.sh']:
        h.update(Path(name).read_bytes())
    return h.hexdigest()
def read_report(path):
    if not path.exists():return {}
    lines=path.read_text().splitlines()
    if not lines or lines[0]!='sources '+digest():raise ValueError('Different source hash in '+str(path))
    results={}
    for line in lines[1:]:
        m=re.fullmatch(r'region (\d+) true (\d+) ms CPU=([0-9.]+)',line)
        if not m:raise ValueError('Incomplete line in '+str(path))
        idx=int(m[1])
        if not 0<=idx<=136 or idx in results:raise ValueError('Invalid range or duplicate')
        results[idx]=float(m[3])
    return results
def cpu():
    r=resource.getrusage(resource.RUSAGE_CHILDREN)
    return r.ru_utime+r.ru_stime
def main():
    hi=int(sys.argv[1]) if len(sys.argv)>1 else 136
    lo=int(sys.argv[2]) if len(sys.argv)>2 else 0
    if not 136>=hi>=lo>=0:raise ValueError('Use 136 down to 0')
    path=Path(sys.argv[3] if len(sys.argv)>3 else 'compiled38.txt')
    results=read_report(path)
    if not path.exists():
        with path.open('x') as out:out.write('sources '+digest()+'\n')
    src=digest()
    os.environ.update(LEAN_NUM_THREADS='1',LEAN_MAIN_USE_THREAD='0',LEAN_STACK_SIZE_KB='8192',LEAN_ABORT_ON_PANIC='1')
    with tempfile.TemporaryDirectory() as d:
        while not ready():time.sleep(2)
        subprocess.run(['nice','-n','16','bash','compile38.sh',d],check=True,timeout=90)
        exe=d+'/check38'
        for i in range(hi,lo-1,-1):
            if i in results:continue
            if digest()!=src:raise RuntimeError('Source changed')
            start=cpu()
            raw=run([exe,str(i),str(i)],5500).strip()
            sec=cpu()-start
            if not re.fullmatch('region '+str(i)+r' true \d+ ms',raw):raise RuntimeError(raw)
            row=raw+' CPU=%.3f'%sec
            with path.open('a') as out:
                out.write(row+'\n')
                out.flush()
                os.fsync(out.fileno())
            if i%10==0 or i<30 or i==lo:print(row,flush=True)
    results=read_report(path)
    print('regions',len(results),'total CPU seconds',round(sum(results.values()),3),flush=True)
if __name__=='__main__':main()
