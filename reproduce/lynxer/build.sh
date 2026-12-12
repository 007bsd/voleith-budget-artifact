#!/bin/sh
# Lynxer-256s (sign-14): plant two roots in the QuickSilver identity of the
# submitted reference verifier. About 2 to 4 minutes.
# usage: sh reproduce/lynxer/build.sh <ngcc-harness checkout>
here=$(cd "$(dirname "$0")" && pwd); . "$here/../common.sh"
T=$REF/sign-14/Implementations/Reference_Implementation/Lynxer-256s
(cd "$T" && $CC $CFLAGS -DXOF_PSEUDO -I. -o "$OUT/lynx" "$here/qs_roots_lynxer256s.c" bavc.c drng.c enc.c prg.c fields.c instances.c lynx_matrices.c quicksilver.c owf.c random_oracle.c tccr.c universal_hashing.c utils.c voleith_impl.c vole.c auxfunc.c) || exit 1
"$OUT/lynx" > "$OUT/out.txt"; check Lynxer-256s "$here/expected.txt" "$OUT/out.txt"
exit $fail
