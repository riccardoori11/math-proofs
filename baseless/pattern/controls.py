"""Small positive and negative controls for the compiled Lean checker.
Run temporary copies only. Never change the research sources or the run journal.
"""
from pathlib import Path
import tempfile,subprocess,shutil,os,time
from fast_run import digest
from guard import limit,ready

src=Path(__file__).resolve().parent
os.chdir(src)
original=digest()
os.environ.update(LEAN_NUM_THREADS='1', LEAN_MAIN_USE_THREAD='0', LEAN_STACK_SIZE_KB='8192', LEAN_ABORT_ON_PANIC='1')
with tempfile.TemporaryDirectory() as d:
    work=Path(d)
    for name in ['Main38.lean','compile38.sh']:
        shutil.copyfile(src/name,work/name)
    for target in [324224,324225]:
        while not ready():time.sleep(1)
        (work/'Fast.lean').write_text((src/'Fast.lean').read_text().replace('324224',str(target)))
        subprocess.run(['nice','-n','16','bash','compile38.sh',d],cwd=work,timeout=60,check=True)
        for depth in (2,3,4):
            expected=target==324224 or depth<3
            p=subprocess.run([work/'check38','trial',str(depth)],capture_output=True,preexec_fn=limit,timeout=10,text=True)
            result=p.stdout.strip().split()
            if p.returncode!=int(not expected) or result[:3]!=['trial',str(depth),str(expected).lower()]:
                raise RuntimeError((p.returncode,p.stdout,p.stderr))
            print('admitted value',target,'tail depth',depth,'accepted',expected)
if original!=digest():raise RuntimeError('Source changed')
