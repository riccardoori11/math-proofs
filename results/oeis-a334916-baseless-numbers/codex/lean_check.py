"""Re-elaborate from source under lake env. Only dependencies use built oleans."""
import os,subprocess,tempfile,time,resource,sys,re,signal
from pathlib import Path
from guard import ready
from lean_sources import MODULES,BASE,HERE,PROJECT,source_for,sources_hash

def check():
    os.nice(16)
    resource.setrlimit(resource.RLIMIT_CORE,(0,0))
    version=subprocess.check_output(['lean','--version'],text=True).strip()
    print(version,flush=True)
    tag=(PROJECT/'lean-toolchain').read_text().strip().split(':v')[-1]
    if 'version '+tag+',' not in version:raise RuntimeError('Wrong Lean toolchain')
    src=sources_hash()
    print('Proof inputs SHA256',src,flush=True)
    os.environ['LEAN_NUM_THREADS']='1'
    with tempfile.TemporaryDirectory() as d:
        oldpaths=os.environ['LEAN_PATH'].split(os.pathsep)
        def dependency(s):
            p=Path(s).resolve()
            return s and p!=PROJECT/'.lake/build/lib/lean' and p!=HERE and not (p/'Conjectures/Baseless/Spec.olean').exists()
        os.environ['LEAN_PATH']=os.pathsep.join([d]+[s for s in oldpaths if dependency(s)])
        for name in MODULES:
            root=PROJECT if name in BASE else HERE
            output=Path(d)/(name+'.olean')
            output.parent.mkdir(exist_ok=True,parents=True)
            cmd=['lean','-j1','-R',str(root),str(source_for(name)),'-o',str(output)]
            start=time.monotonic()
            while not ready():
                if time.monotonic()-start>120:raise RuntimeError('Still warm')
                time.sleep(1)
            p=subprocess.Popen(cmd,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,text=True)
            peak=0
            try:
                while True:
                    try:
                        out,_=p.communicate(timeout=.08)
                        break
                    except subprocess.TimeoutExpired:pass
                    try:
                        info=Path(f'/proc/{p.pid}/status').read_text()
                        if 'RssAnon:' in info:
                            peak=max(peak,int(info.split('RssAnon:')[1].split()[0]))
                    except FileNotFoundError:pass
                    if peak>1550000 or time.monotonic()-start>300:raise RuntimeError('Lean resource limit')
                    if not ready():
                        p.send_signal(signal.SIGSTOP)
                        try:
                            while not ready():
                                if time.monotonic()-start>300:raise RuntimeError('Lean timeout')
                                time.sleep(.8)
                        finally:p.send_signal(signal.SIGCONT)
                print(out.replace(str(root)+'/',''),end='')
                print(name,'peak sampled anonymous KiB',peak,flush=True)
                bad=re.search(r'sorryAx|declaration uses|Lean.ofReduceBool|warning:|error:',out)
                if p.returncode or bad or not output.is_file():sys.exit(1)
            finally:
                if p.poll() is None:p.kill();p.wait()
    if src!=sources_hash():raise RuntimeError('Proof inputs changed')
    print('Rebuilt',len(MODULES),'modules successfully.')

if __name__=='__main__':check()
