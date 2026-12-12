# Shared by the build.sh scripts. usage: . common.sh <ngcc-harness checkout>
[ -d "$1/sign-14" ] || { echo "usage: sh build.sh <ngcc-harness checkout>" >&2; exit 2; }
H=$(cd "$1" && pwd)
PIN=3fbf5a2788c055b7348c7b4784c60d55b1d69f9a
[ "$(git -C "$H" rev-parse HEAD 2>/dev/null)" = "$PIN" ] || echo "warning: ngcc-harness is not at $PIN; results may differ" >&2
CC=${CC:-cc}
CFLAGS="-O2 -std=gnu11 -w -Wno-psabi -fno-strict-aliasing -fwrapv -D_GNU_SOURCE"
REF=$H
OUT=$(mktemp -d) || exit 2
trap 'rm -rf -- "$OUT"' EXIT HUP INT TERM
# check <name> <expected file> <actual file>
check() { if cmp -s "$2" "$3"; then echo "PASS $1 (output identical to $(basename "$2"))"; else echo "FAIL $1"; diff "$2" "$3"; fail=1; fi; }
fail=0
