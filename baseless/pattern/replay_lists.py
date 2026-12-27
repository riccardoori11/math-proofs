"""Repeat one all-length traversal for each base from 4 through 38.

Usage: python3 replay_lists.py {cpp|c} NEW_JOURNAL
A new journal evaluates every base. A partial journal resumes after the last
completed base only when the source digest and coverage checks match.
"""
import argparse, ast, hashlib, os, re, resource, subprocess, tempfile, time
from pathlib import Path
from guard import limit, run
from run import check

HERE=Path(__file__).resolve().parent
PROGRAMS={'cpp':('pattern.cpp','g++','-std=c++20'),'c':('independent.c','gcc','-std=c23')}
FLAGS=['-O3','-march=native','-Wall']

def digest(kind):
    h=hashlib.sha256()
    for name in (PROGRAMS[kind][0],'guard.py','run.py','replay_lists.py'):
        h.update(name.encode()+b'\0')
        h.update(hashlib.sha256((HERE/name).read_bytes()).digest())
    return h.hexdigest()

def records(kind,path):
    lines=path.read_text().splitlines()
    if not lines or lines[0]!=f'{kind} SHA256 '+digest(kind):
        raise ValueError(f'Wrong inputs or journal type for {path}')
    out={}
    for b,line in enumerate(lines[1:],4):
        if b>38 or not re.fullmatch(r'done b='+str(b)+r' hits=\d+ sets=\d+ (?:walks=\d+ exact=\d+ cpu=[\d.]+|deep=\d+) CPU=\d+\.\d+ wall=\d+\.\d+ \[[\d, ]*\]',line):
            raise ValueError(f'Invalid line or missing base {b} in {path}')
        fields=dict(t.split('=') for t in line[:line.index('[')].split()[1:])
        values=ast.literal_eval(line[line.index('['):])
        if len(values)!=int(fields['hits']) or values!=sorted(set(values)):
            raise ValueError(f'Result count mismatch at base {b}')
        if ('deep' in fields)!=(kind=='c'):raise ValueError('Wrong program output')
        out[b]=(fields,values)
    return out

def cpu():
    usage=resource.getrusage(resource.RUSAGE_CHILDREN)
    return usage.ru_utime+usage.ru_stime

def main():
    if not __debug__:raise SystemExit('Python assertions required')
    arg=argparse.ArgumentParser(description=__doc__)
    arg.add_argument('kind',choices=tuple(PROGRAMS))
    arg.add_argument('journal',type=Path)
    opt=arg.parse_args()
    kind,path=opt.kind,opt.journal.resolve()
    name,compiler,std=PROGRAMS[kind]
    src=digest(kind)
    if not path.exists():
        with path.open('x') as out:out.write(f'{kind} SHA256 {src}\n')
    results=records(kind,path)
    print(compiler,subprocess.check_output([compiler,'-dumpfullversion'],text=True).strip(),flush=True)
    with tempfile.TemporaryDirectory() as tmp:
        exe=tmp+'/search'
        for b in range(4,39):
            if b in results:continue
            if digest(kind)!=src:raise RuntimeError('Source change during run')
            # The C++ worker takes the base at run time, while C specializes each build.
            if kind=='c' or not Path(exe).exists():
                extra=[f'-DBASE={b}'] if kind=='c' else []
                cmd=[compiler,std,*FLAGS,*extra,str(HERE/name),'-o',exe]
                subprocess.run(cmd,check=True,preexec_fn=limit,timeout=60)
            started=time.monotonic()
            before=cpu()
            raw=run([exe,str(b)],3600)
            used=cpu()-before
            elapsed=time.monotonic()-started
            nums,info=check(b,raw)
            line=f'{info} CPU={used:.3f} wall={elapsed:.2f} {nums}'
            with path.open('a') as out:
                out.write(line+'\n')
                out.flush()
                os.fsync(out.fileno())
            print(line,flush=True)
    if list(records(kind,path))!=list(range(4,39)):raise RuntimeError('Missing bases')

if __name__=='__main__':main()

