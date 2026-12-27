for b in $(seq 20 40); do D=$(python3 - $b <<'P'
import sys
b=int(sys.argv[1]);d=1;last=1
while True:
    f=sum((b-1)**j for j in range(2,d+2)); v=(b**d-1)//(b-1)
    if f>=v: last=d
    elif d>=3: break
    d+=1
print(last)
P
); echo "D=$D"; timeout 1800 ./proto2 $b $D $b || break; done
