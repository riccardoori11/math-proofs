import Leanproofs.Baseless.Checker
open Baseless
#eval show IO Unit from do
  let t ← IO.monoMsNow
  let r := search 25 156
  IO.println s!"b=25 D=156 {r} {"(no reference)"}"
  IO.println s!"  {(← IO.monoMsNow)-t} ms"
