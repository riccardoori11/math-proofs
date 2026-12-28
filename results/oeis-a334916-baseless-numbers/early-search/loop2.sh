#!/bin/bash
# usage: loop2.sh start end budget cap_seconds   (larger product tables than loop.sh)
cd /home/riccardo/MATH_DISCOVERIES/baseless
for b in $(seq $1 $2); do SBUDGET=$3 timeout $4 python3 run.py $b || echo "b=$b TIMEOUT/FAIL"; done
