# compare bsearch -dump output (n, a(n) mod p^2, p^2) with the OEIS b-files
import sys, subprocess
b65={int(l.split()[0]):int(l.split()[1]) for l in open('data/b403965.txt') if l.strip() and l[0]!='#'}
ok=True
for p in map(int, sys.argv[1:]):
    out=subprocess.run(['./bsearch','-dump',str(p),'450'],capture_output=True,text=True).stdout.split('\n')
    cnt=0
    for line in out:
        if not line.strip(): continue
        n,r,m=map(int,line.split())
        if n in b65:
            cnt+=1
            if b65[n]%m!=r: ok=False; print('MISMATCH p=%d n=%d'%(p,n))
    print('p=%d compared %d terms'%(p,cnt), 'ok' if ok else 'FAIL')
print('ALL OK' if ok else 'FAILURES')
