#!/bin/sh
# GreatWall 128s, 256s, 512s (sign-13): plant two roots in the QuickSilver
# identity of the submitted reference verifier, then check the degree with
# gf_check.py. 128s about 1.5 minutes; 512s is slow (bit-serial GF(2^512)).
# usage: sh reproduce/greatwall/build.sh <ngcc-harness checkout> [128 256 512]
here=$(cd "$(dirname "$0")" && pwd); . "$here/../common.sh"; shift
S="api.c aes.c aes_impl.c block.c block_impl.c faest.c greatwall.c greatwall_impl.c hash.c KeccakHash.c KeccakP-1600-reference.c KeccakSponge.c owf_proof.c polynomials.c polynomials_impl.c prgs.c quicksilver.c randomness_os.c small_vole.c transpose.c universal_hash.c util.c vector_com.c vole_check.c vole_commit.c"
for L in ${*:-128 256 512}; do
  T=$REF/sign-13/Implementations/Reference_Implementation/GreatWall${L}s
  X=; [ "$L" = 512 ] && X=-DNOTHER=256
  (cd "$T" && $CC $CFLAGS $X -I. -o "$OUT/gw$L" "$here/qs_roots_greatwall.c" $S greatwall-$L-matrix.c) || exit 1
  "$OUT/gw$L" > "$OUT/out$L.txt"; check GreatWall-${L}s "$here/expected_${L}s.txt" "$OUT/out$L.txt"
  python3 -I "$here/gf_check.py" $L < "$OUT/out$L.txt" | tail -1
done
exit $fail
