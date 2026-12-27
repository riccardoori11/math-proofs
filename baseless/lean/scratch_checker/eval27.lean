import Leanproofs.Baseless.Checker
open Baseless
#eval show IO Unit from do
  let t ← IO.monoMsNow
  let r := search 27 173
  IO.println s!"b=27 D=173 {r} {"(no reference)"}"
  IO.println s!"  {(← IO.monoMsNow)-t} ms"
