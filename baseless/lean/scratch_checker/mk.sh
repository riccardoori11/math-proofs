# standalone native prototype (no Mathlib) of the definitions, with a node counter
sed -e 's/^import.*//' -e 's/^namespace Baseless/notation "ℕ" => Nat\nnamespace Baseless/' -e '/All baseless `a`/d' -e '/^def search/d' -e 's/(run \(.*\)).filter.*/(dfsAll \1)/' proto.lean > proto2.lean
lean -c proto2.c proto2.lean && leanc -O3 -o proto2 proto2.c
