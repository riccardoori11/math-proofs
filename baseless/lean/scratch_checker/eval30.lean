import Leanproofs.Baseless.Checker
open Baseless
#eval show IO Unit from do
  let t ← IO.monoMsNow
  let r := search 30 199
  IO.println s!"b=30 D=199 {r} {"(no reference)"}"
  IO.println s!"  {(← IO.monoMsNow)-t} ms"
