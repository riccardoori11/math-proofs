"""Portable inventory of proof inputs for the recorded Lean rebuild."""
from pathlib import Path
import hashlib

HERE=Path(__file__).resolve().parent
PROJECT=HERE.parents[2]/'lean'
BASE=['Conjectures/Baseless/'+x for x in ('Spec','Lemmas','Checker','Final','Fast','Bound','Intervals',
     'Enumeration','Witnesses','Minima','MinimaData','Values','Table','FastProof')]
EXT=['Fast','Main38']  # Main38 imports Fast; codex/Fast.lean is a symlink to the same file
MODULES=BASE+EXT

def source_for(module):
    return (PROJECT if module in BASE else HERE)/(module+'.lean')

def sources_hash():
    result=hashlib.sha256()
    files=[source_for(name) for name in MODULES]
    files.extend(PROJECT/file for file in ('lean-toolchain','lake-manifest.json','lakefile.toml'))
    for path in files:
        result.update(path.relative_to(PROJECT.parent).as_posix().encode('utf-8')+b'\0')
        result.update(hashlib.sha256(path.read_bytes()).digest())
    return result.hexdigest()
