while read b D; do timeout 1800 ./proto2 $b $D $((3*b/4)); done <<E
23 140
24 148
25 156
26 165
27 173
28 182
29 190
30 199
E
