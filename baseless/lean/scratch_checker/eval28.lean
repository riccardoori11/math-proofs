import Leanproofs.Baseless.Checker
open Baseless
#eval show IO Unit from do
  let t ← IO.monoMsNow
  let r := search 28 182
  IO.println s!"b=28 D=182 {r} {"(no reference)"}"
  IO.println s!"  {(← IO.monoMsNow)-t} ms"
