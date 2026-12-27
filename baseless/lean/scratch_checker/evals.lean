import Leanproofs.Baseless.Checker
open Baseless
#eval show IO Unit from do
  let t ← IO.monoMsNow
  let r := search 4 9
  IO.println s!"b=4 D=9 {r} {if r == [6, 27, 46] then "MATCH" else "MISMATCH"}"
  IO.println s!"  {(← IO.monoMsNow)-t} ms"
#eval show IO Unit from do
  let t ← IO.monoMsNow
  let r := search 5 13
  IO.println s!"b=5 D=13 {r} {if r == [12, 64] then "MATCH" else "MISMATCH"}"
  IO.println s!"  {(← IO.monoMsNow)-t} ms"
#eval show IO Unit from do
  let t ← IO.monoMsNow
  let r := search 6 18
  IO.println s!"b=6 D=18 {r} {if r == [160] then "MATCH" else "MISMATCH"}"
  IO.println s!"  {(← IO.monoMsNow)-t} ms"
#eval show IO Unit from do
  let t ← IO.monoMsNow
  let r := search 7 24
  IO.println s!"b=7 D=24 {r} {if r == [324, 928] then "MATCH" else "MISMATCH"}"
  IO.println s!"  {(← IO.monoMsNow)-t} ms"
#eval show IO Unit from do
  let t ← IO.monoMsNow
  let r := search 8 30
  IO.println s!"b=8 D=30 {r} {if r == [405, 11645] then "MATCH" else "MISMATCH"}"
  IO.println s!"  {(← IO.monoMsNow)-t} ms"
#eval show IO Unit from do
  let t ← IO.monoMsNow
  let r := search 9 36
  IO.println s!"b=9 D=36 {r} {if r == [12, 21, 196, 2075, 2172, 29869] then "MATCH" else "MISMATCH"}"
  IO.println s!"  {(← IO.monoMsNow)-t} ms"
#eval show IO Unit from do
  let t ← IO.monoMsNow
  let r := search 10 42
  IO.println s!"b=10 D=42 {r} {if r == [8385] then "MATCH" else "MISMATCH"}"
  IO.println s!"  {(← IO.monoMsNow)-t} ms"
#eval show IO Unit from do
  let t ← IO.monoMsNow
  let r := search 11 49
  IO.println s!"b=11 D=49 {r} {if r == [36, 405, 1257, 11225] then "MATCH" else "MISMATCH"}"
  IO.println s!"  {(← IO.monoMsNow)-t} ms"
#eval show IO Unit from do
  let t ← IO.monoMsNow
  let r := search 12 56
  IO.println s!"b=12 D=56 {r} {if r == [189, 2673, 9738, 1677823] then "MATCH" else "MISMATCH"}"
  IO.println s!"  {(← IO.monoMsNow)-t} ms"
#eval show IO Unit from do
  let t ← IO.monoMsNow
  let r := search 13 63
  IO.println s!"b=13 D=63 {r} {if r == [784, 1484] then "MATCH" else "MISMATCH"}"
  IO.println s!"  {(← IO.monoMsNow)-t} ms"
#eval show IO Unit from do
  let t ← IO.monoMsNow
  let r := search 14 70
  IO.println s!"b=14 D=70 {r} {if r == [32, 261, 339, 679, 705, 1813] then "MATCH" else "MISMATCH"}"
  IO.println s!"  {(← IO.monoMsNow)-t} ms"
#eval show IO Unit from do
  let t ← IO.monoMsNow
  let r := search 15 77
  IO.println s!"b=15 D=77 {r} {if r == [1656, 7872, 226061, 340300, 386528, 8989990, 488982340] then "MATCH" else "MISMATCH"}"
  IO.println s!"  {(← IO.monoMsNow)-t} ms"
#eval show IO Unit from do
  let t ← IO.monoMsNow
  let r := search 16 84
  IO.println s!"b=16 D=84 {r} {if r == [20, 52, 845, 1204, 1491, 6253] then "MATCH" else "MISMATCH"}"
  IO.println s!"  {(← IO.monoMsNow)-t} ms"
#eval show IO Unit from do
  let t ← IO.monoMsNow
  let r := search 17 92
  IO.println s!"b=17 D=92 {r} {if r == [721, 12384] then "MATCH" else "MISMATCH"}"
  IO.println s!"  {(← IO.monoMsNow)-t} ms"
#eval show IO Unit from do
  let t ← IO.monoMsNow
  let r := search 18 100
  IO.println s!"b=18 D=100 {r} {if r == [25215, 819708] then "MATCH" else "MISMATCH"}"
  IO.println s!"  {(← IO.monoMsNow)-t} ms"
#eval show IO Unit from do
  let t ← IO.monoMsNow
  let r := search 19 107
  IO.println s!"b=19 D=107 {r} {if r == [80, 117, 1536, 47089, 252840] then "MATCH" else "MISMATCH"}"
  IO.println s!"  {(← IO.monoMsNow)-t} ms"
#eval show IO Unit from do
  let t ← IO.monoMsNow
  let r := search 20 115
  IO.println s!"b=20 D=115 {r} {if r == [45, 1026, 2245, 29030] then "MATCH" else "MISMATCH"}"
  IO.println s!"  {(← IO.monoMsNow)-t} ms"
