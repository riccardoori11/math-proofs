#!/bin/bash
set -eu
dest=${1:?output directory needed}
mkdir -p "$dest"
export PATH="$HOME/.elan/bin:$PATH"
export ELAN_TOOLCHAIN=leanprover/lean4:v4.38.0-rc2 LEAN_NUM_THREADS=1
export LEAN_PATH="$dest"
ulimit -c 0
lean -j1 -o "$dest/Fast.olean" -c "$dest/Fast.c" Fast.lean
lean -j1 -c "$dest/Main38.c" Main38.lean
leanc -O3 -o "$dest/check38" "$dest/Fast.c" "$dest/Main38.c"
