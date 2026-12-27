"""Quick consistency checks only. This never runs Lean or an exhaustive search.
Execute from baseless/pattern on Linux with Python 3.10+ and assertions on.
Optional positional argument: a separately computed Lean run journal.
"""
import csv, re, sys, os, math
from pathlib import Path
from audit import good, limit
from fast_run import read_report
from lean_sources import MODULES, sources_hash, source_for
from make_data import render
from run import read_old
from replay_lists import records

def check_data():
    rows={}
    with Path('complete.csv').open() as stream:
        for record in csv.DictReader(stream):
            b=int(record['base'])
            assert b not in rows
            v=list(map(int,record['all_decimal_values'].split()))
            assert v==sorted(set(v)) and len(v)==int(record['count'])
            assert min(v,default=0)==int(record['minimum_or_0'])
            assert max(v,default=0)==int(record['maximum_or_0'])
            assert all(good(n,b) and n<b**limit(b) for n in v)
            rows[b]=v
    assert list(rows)==list(range(2,39))
    assert sum(map(len,rows.values()))==177
    assert [b for b,v in rows.items() if not v]==[2,3]
    assert [b for b,v in rows.items() if len(v)==1]==[6,10,38]
    assert rows[38]==[324224] and limit(38)==137
    assert all(rows[b]==v for b,v in read_old().items())
    for name,get in [('counts',len),('largest',lambda ns:max(ns,default=0))]:
        assert Path(name+'.txt').read_text()==''.join(f'{b} {get(v)}\n' for b,v in rows.items())
    for filename,s in render().items():
        assert Path(filename).read_text()==s,filename
    for kind,states in [('cpp',10215693487),('c',10215693491)]:
        log=records(kind,Path(kind+'-full.log'))
        assert list(log)==list(range(4,39)),kind
        assert all(rows[b]==v for b,(_,v) in log.items()),kind
        assert int(log[38][0]['sets'])==states
    assert Path('census.txt').read_text().strip().endswith('strict 10215693486; with boundary 10215693491')
    assert all(19**k*2**k==38**k and 2**k<38 for k in range(1,6))
    lines=Path('lengths.txt').read_text().splitlines()
    assert len(lines)==12
    for b,line in enumerate(lines,27):
        assert line==f'{b} through 9 digits {[n for n in rows[b] if n<b**9]}'
    assert 'All checks passed with undefined-behavior sanitization enabled.' in Path('tests.txt').read_text()
    print('All 177 examples, 37 rows, generated Lean sources and independent run lists agree.')

def check_proofs():
    log=Path('lean-check.txt').read_text()
    assert 'Proof inputs SHA256 '+sources_hash() in log
    assert f'Rebuilt {len(MODULES)} modules successfully.' in log
    banned=r'\b(sorry|sorryAx|admit|axiom|native_decide|trustEvalAsAxioms|unsafe|implemented_by|ofReduceBool)\b'
    for m in MODULES:
        assert not re.search(banned,source_for(m).read_text()),m
        assert m+' peak sampled anonymous KiB ' in log,m
    assert not re.search(r'warning:|error:|sorryAx|ofReduceBool',log)
    proof_names=set()
    for line in log.splitlines():
        if 'depends on axioms:' in line:
            name,deps=line.split(' depends on axioms: ')
            proof_names.add(name.strip("'"))
            assert set(deps.strip('[]').split(', '))<={'propext','Classical.choice','Quot.sound'}
    for thm in ('Fast38.verify_iff_regions','Fast38.exact_result','Baseless.Witnesses.small_classification',
                'Baseless.Minima.four_digits_38','Baseless.Data.all_minima','Baseless.Data.every_value',
                'Baseless.baseless_pattern','Baseless.length_38','Baseless.prefix_window'):
        assert thm in proof_names,thm
    print('Recorded clean Lean build matches all proof inputs and the expected axiom reports.')

def check_journal(path):
    results=read_report(path)
    assert set(results)==set(range(137)) and all(math.isfinite(t) and t>=0 for t in results.values())
    controls=Path('controls.txt').read_text().splitlines()
    assert controls==[f'admitted value {a} tail depth {d} accepted {a==324224 or d<3}'
                      for a in (324224,324225) for d in (2,3,4)]
    print(f'137 distinct true regions, indices 0 to 136. Total recorded CPU time {sum(results.values()):.3f} s.')
    print('Journal source hash and all six positive/negative controls match.')

def verify(path):
    if not __debug__:raise SystemExit('Re-run without -O. These checks require Python assertions.')
    os.chdir(Path(__file__).resolve().parent)
    check_data()
    check_proofs()
    check_journal(path)
    print('Consistency checks passed. To reproduce the evidence, follow README.md.')

if __name__=='__main__':
    if len(sys.argv)>2:raise SystemExit('Usage: python3 verify_release.py [journal]')
    verify(Path(sys.argv[1]).resolve() if len(sys.argv)==2 else Path('compiled38.txt'))
