import Leanproofs.Baseless.Checker
open Baseless
#eval show IO Unit from do
  let t ← IO.monoMsNow
  let r := search 29 190
  IO.println s!"b=29 D=190 {r} {"(no reference)"}"
  IO.println s!"  {(← IO.monoMsNow)-t} ms"
