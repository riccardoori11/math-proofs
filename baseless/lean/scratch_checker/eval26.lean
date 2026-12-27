import Leanproofs.Baseless.Checker
open Baseless
#eval show IO Unit from do
  let t ← IO.monoMsNow
  let r := search 26 165
  IO.println s!"b=26 D=165 {r} {"(no reference)"}"
  IO.println s!"  {(← IO.monoMsNow)-t} ms"
