import Leanproofs.Baseless.Checker
open Baseless
#eval show IO Unit from do
  let t ← IO.monoMsNow
  let r := search 21 123
  IO.println s!"b=21 D=123 {r} {"(no reference)"}"
  IO.println s!"  {(← IO.monoMsNow)-t} ms"
