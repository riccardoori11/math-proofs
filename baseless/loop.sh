#!/bin/bash
# usage: loop.sh start end budget
cd /home/riccardo/MATH_DISCOVERIES/baseless
for b in $(seq $1 $2); do SBUDGET=$3 timeout 900 python3 run.py $b || echo "b=$b TIMEOUT/FAIL"; done
