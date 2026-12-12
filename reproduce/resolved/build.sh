#!/bin/sh
# ReSolveD-alpha, all 8 sets (sign-21): with the shipped GF(2^lambda)
# arithmetic, decoder and grinding check, plant two roots in the degree-2
# verifier residual. Then the independent GF(2^16) model. Under a minute.
# usage: sh reproduce/resolved/build.sh <ngcc-harness checkout>
here=$(cd "$(dirname "$0")" && pwd); . "$here/../common.sh"
R=$REF/sign-21/Implementations/Reference_Implementation
# extracted.h: verbatim copies of the static helpers quicksilver_degree and
# check_challenge_3 from voleith_impl.c (identical in all 8 sets).
{ printf '#include <stdbool.h>\n#include "macros.h"\n#include "instances.h"\n#include "utils.h"\n'
  awk '/static inline unsigned int quicksilver_degree\(const/,/^}/' "$R/ReSolveD-alpha-256s/voleith_impl.c"
  awk '/^static bool check_challenge_3\(/,/^}/' "$R/ReSolveD-alpha-256s/voleith_impl.c"; } > "$OUT/extracted.h"
for s in 160s 160f 256s 256f 384s 384f 512s 512f; do
  P=RESOLVED_ALPHA_$(echo $s | tr a-z A-Z)
  (cd "$R/ReSolveD-alpha-$s" && $CC $CFLAGS -I"$OUT" -I. -DPID=$P -DBITS=${s%[sf]} -o "$OUT/h$s" "$here/harness.c" fields.c instances.c utils.c) || exit 1
  "$OUT/h$s" >> "$OUT/out.txt"
done
check "ReSolveD-alpha (8 sets)" "$here/expected.txt" "$OUT/out.txt"
python3 -I "$here/repro_scaled.py" > "$OUT/scaled.txt"; check "GF(2^16) model" "$here/expected_scaled.txt" "$OUT/scaled.txt"
exit $fail
