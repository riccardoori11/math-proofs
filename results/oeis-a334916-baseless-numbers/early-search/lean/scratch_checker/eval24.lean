import Leanproofs.Baseless.Checker
open Baseless
#eval show IO Unit from do
  let t ← IO.monoMsNow
  let r := search 24 148
  IO.println s!"b=24 D=148 {r} {"(no reference)"}"
  IO.println s!"  {(← IO.monoMsNow)-t} ms"
