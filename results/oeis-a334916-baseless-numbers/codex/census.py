"""Reproduce the exact combinatorial count with the bounded driver."""
from guard import limit,run
import tempfile,subprocess
from pathlib import Path
with tempfile.TemporaryDirectory() as d:
    exe=d+'/census'
    subprocess.run(['g++','-Wall','-O3','census.cpp','-o',exe],check=True,preexec_fn=limit,timeout=30)
    text=run([exe],60)
    if text!=Path('census.txt').read_text():raise ValueError(text)
    print(text,end='')
