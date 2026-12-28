import Fast
open Fast38
def main (args : List String) : IO UInt32 := do
  let out ← IO.getStdout
  let tab := table
  if args.head? == some "trial" then
    let t ← IO.monoMsNow
    let fuel := args[1]!.toNat!
    let ok := dfs tab fuel 37 [] [] 0 0 scale
    IO.println s!"trial {fuel} {ok} {(← IO.monoMsNow)-t} ms"
    return if ok then 0 else 1
  let lo := (args[0]?.getD "0").toNat!
  let hi := (args[1]?.getD "136").toNat!
  if lo > hi || hi > 136 then return 2
  for i in [lo:hi+1] do
    let t ← IO.monoMsNow
    let ok := region tab i
    out.putStrLn s!"region {i} {ok} {(← IO.monoMsNow)-t} ms"
    out.flush
    if !ok then return 1
  return 0
