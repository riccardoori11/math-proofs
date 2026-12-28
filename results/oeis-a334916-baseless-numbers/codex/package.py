"""Collect an explicit allowlist into a portable verification archive."""
import hashlib,os,re,zipfile,posixpath
from pathlib import Path
from verify_release import verify

SRC=Path(__file__).resolve().parent
REPO=SRC.parents[1]
DST=REPO/'output'/'A334916-verification.zip'
INTRO="""# The unique baseless number in base 38

27 December 2026 · OEIS A334916 · AI-assisted research and writing

Base 38 is the least integer base above one, apart from 6 and 10, with exactly
one baseless number greater than one. Its decimal value is 324224.

* Read the [five-page paper](output/pdf/A334916-base-38.pdf) or the [short argument](baseless/pattern/RESULT.md).
* Try the [six possible orders](output/A334916-walkthrough.html) of the example's tail. This optional page works offline and contains no scripts.
* Trace the [Lean proof](baseless/pattern/PROOF_GUIDE.md) and [implementation details](baseless/pattern/METHOD.md).
* Inspect [all 177 examples](baseless/pattern/complete.csv), [counts](baseless/pattern/counts.txt) and [maxima](baseless/pattern/largest.txt).
* Follow the [reproduction guide](baseless/pattern/README.md) to run each check.

The Lean kernel verifies the reduction to 137 Boolean results and the classification
through 37. The compiled Lean checker evaluates all 137 results. Separate C++ and C
traversals agree on the complete lists. The base-38 uniqueness proof therefore
includes an external computation. No publication priority or outside review is claimed.

From this directory on Linux, first check archive integrity and the recorded evidence.

```bash
sha256sum -c SHA256SUMS
python3 baseless/pattern/verify_release.py
```

The archive contains sources, a pinned dependency manifest, the paper, data and logs.
The full proof rebuild requires the Lean and Mathlib dependencies in the guide.
The optional C, C++ and compiled Lean searches are separate from the quick checks.
"""
INCLUDE="""
README.md RESULT.md METHOD.md PROOF_GUIDE.md
reference.py pattern.cpp plain.cpp independent.c census.cpp census.py counts.txt
largest.txt complete.csv run.py cross.py collect.py audit.py regression.py guard.py
Bound.lean Intervals.lean Enumeration.lean Witnesses.lean Fast.lean FastProof.lean
Main38.lean Minima.lean MinimaData.lean Values.lean Table.lean
lean_sources.py lean_check.py make_data.py compile38.sh fast_run.py verify_release.py
controls.py controls.txt compiled38.txt replay_lists.py cpp-full.log c-full.log
census.txt tests.txt lean-check.txt
reference.txt audit.txt witnesses.cpp scan.py targeted.py make_lean.py small.inc
short.txt deeper.txt nine.txt join.cpp join.py check_lengths.py lengths.txt
lengths.check note.py walkthrough.py
"""

def main():
    if not __debug__:raise SystemExit('Assertions required')
    os.chdir(SRC)
    verify(SRC/'compiled38.txt')
    files={}
    def add(p):
        data=p.read_bytes()
        if not data:raise ValueError('Empty file '+p.name)
        files[p.relative_to(REPO).as_posix()]=data
    for name in INCLUDE.split():add(SRC/name)
    for name in ('Spec','Lemmas','Checker','Final'):
        add(REPO/'leanproofs'/'Leanproofs'/'Baseless'/(name+'.lean'))
    for name in ('lean-toolchain','lake-manifest.json','lakefile.toml'):
        add(REPO/'leanproofs'/name)
    add(REPO/'baseless'/'ALL_LISTS.txt')
    add(REPO/'output'/'pdf'/'A334916-base-38.pdf')
    add(REPO/'output'/'A334916-walkthrough.html')
    files['README.md']=INTRO.encode()
    files['leanproofs/Leanproofs.lean']=b'import Leanproofs.Baseless.Final\n'
    for key,data in files.items():
        if b'/home/' in data and not key.endswith('.pdf'):raise ValueError('Local path in '+key)
        if key.endswith('.md'):
            for ref in re.findall(r'\]\(([^)]+)\)',data.decode('utf-8')):
                if ref.startswith(('https://','http://','#')):continue
                target=posixpath.normpath(posixpath.join(posixpath.dirname(key),ref.split('#')[0]))
                if target not in files:raise ValueError(f'Broken link from {key} to {target}')
    files['SHA256SUMS']=''.join(f'{hashlib.sha256(data).hexdigest()}  {key}\n' for key,data in sorted(files.items())).encode()
    staging=DST.with_suffix('.tmp')
    with zipfile.ZipFile(staging,'w',compression=zipfile.ZIP_DEFLATED) as z:
        for key,data in sorted(files.items()):
            info=zipfile.ZipInfo('A334916/'+key,date_time=(2026,12,27,0,0,0))
            info.external_attr=0o100644 << 16
            z.writestr(info,data,compress_type=zipfile.ZIP_DEFLATED)
    with zipfile.ZipFile(staging) as z:
        assert z.testzip() is None
        assert len(z.infolist())==len(files)
        for entry in z.read('A334916/SHA256SUMS').decode().splitlines():
            checksum,key=entry.split('  ',1)
            assert hashlib.sha256(z.read('A334916/'+key)).hexdigest()==checksum
    staging.replace(DST)
    digest=hashlib.sha256(DST.read_bytes()).hexdigest()
    DST.with_suffix('.zip.sha256').write_text(f'{digest}  {DST.name}\n')
    print(DST.name,len(files),'files',DST.stat().st_size,'bytes',digest)
if __name__=='__main__':main()

