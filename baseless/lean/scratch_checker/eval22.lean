import Leanproofs.Baseless.Checker
open Baseless
#eval show IO Unit from do
  let t ← IO.monoMsNow
  let r := search 22 131
  IO.println s!"b=22 D=131 {r} {"(no reference)"}"
  IO.println s!"  {(← IO.monoMsNow)-t} ms"
