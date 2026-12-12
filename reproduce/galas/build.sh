#!/bin/sh
# Galas-256S (sign-12): plant three roots in the degree-3 QuickSilver identity
# of the submitted reference verifier. Several minutes.
# usage: sh reproduce/galas/build.sh <ngcc-harness checkout>
here=$(cd "$(dirname "$0")" && pwd); . "$here/../common.sh"
T=$REF/sign-12/Implementations/Reference_Implementation/Galas-256S
G="galas/gf2n.c galas/owf.c galas/bf.c galas/xof.c galas/bavc.c galas/vole.c galas/instances.c galas/universal_hashing.c galas/vole_check_ref.c galas/qs_proof_ref.c galas/quicksilver.c galas/qs_gadgets.c galas/random_oracle.c galas/sign_helpers.c galas/challenge.c galas/qs_constraint.c galas/qs_full_constraints.c ngcc/auxfunc.c ngcc/drng.c"
# qs_roots_galas.c includes ../ngcc/SIG_AlgorithmInstance.c; -Ingcc resolves it.
(cd "$T" && $CC $CFLAGS -DGALAS_INSTANCE=GALAS_256S -DGALAS_INSTANCE_NAME='"Galas-256S"' -Igalas -Ingcc -o "$OUT/galas" "$here/qs_roots_galas.c" $G) || exit 1
"$OUT/galas" > "$OUT/out.txt"; check Galas-256S "$here/expected.txt" "$OUT/out.txt"
exit $fail
