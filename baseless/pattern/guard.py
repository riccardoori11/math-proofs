"""Limit each compute child privately. No changes to host settings."""
import os, resource, signal, subprocess, time, sys
from pathlib import Path

def limit():
    resource.setrlimit(resource.RLIMIT_AS,(192<<20,192<<20))
    resource.setrlimit(resource.RLIMIT_CORE,(0,0))
    os.nice(16)

thermal = [p/'temp' for p in Path('/sys/class/thermal').glob('thermal_zone*')
           if (p/'type').read_text().strip() in ('x86_pkg_temp','TCPU')]
bats = list(Path('/sys/class/power_supply').glob('*/status'))

def ready(hot=75):
    if any(p.read_text().strip()=='Discharging' for p in bats):raise RuntimeError('On battery')
    if int(Path('/proc/meminfo').read_text().split('MemAvailable:')[1].split()[0]) < 2000000:
        raise RuntimeError('Low available memory')
    return all(int(p.read_text())<hot*1000 for p in thermal)

def run(cmd,seconds):
    start=time.monotonic()
    report=start+60
    def check_time():
        if time.monotonic()-start>seconds:raise TimeoutError(cmd)
    while not ready():
        check_time()
        time.sleep(1)
    with subprocess.Popen(cmd,stdout=subprocess.PIPE,text=True,preexec_fn=limit) as p:
        try:
            while True:
                check_time()
                try:
                    out,_=p.communicate(timeout=0.16)
                    if p.returncode:raise subprocess.CalledProcessError(p.returncode,cmd)
                    return out
                except subprocess.TimeoutExpired:
                    p.send_signal(signal.SIGSTOP)
                    if time.monotonic()>=report:
                        report+=60
                        print('elapsed %.0fs'%(time.monotonic()-start),*cmd[1:],file=sys.stderr,flush=True)
                    time.sleep(.20)
                    while not ready():
                        check_time()
                        time.sleep(.75)
                    p.send_signal(signal.SIGCONT)
        finally:
            if p.poll() is None:p.kill()
