#!/bin/sh
# Run every check. usage: sh reproduce/run_all.sh <ngcc-harness checkout>
# Exit status 0 iff every output matches its recorded expected file.
here=$(cd "$(dirname "$0")" && pwd); rc=0
python3 -I "$here/budget/budget.py" | cmp -s - "$here/budget/expected.txt" && echo "PASS budget.py" || { echo "FAIL budget.py"; rc=1; }
for c in resolved lynxer galas greatwall; do echo "== $c"; sh "$here/$c/build.sh" "$1" || rc=1; done
exit $rc
