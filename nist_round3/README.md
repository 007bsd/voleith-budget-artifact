# Enforced-challenge check on NIST round-3 VOLEitH / MPCitH signatures

Applies the decoded/forced bit check of the paper's Appendix B to the three
candidates of NIST's additional-signature round 3 in this family.

| Package (csrc.nist.gov/csrc/media/Projects/pqc-dig-sig/documents/) | SHA-256 |
|---|---|
| FAEST_round3.zip | cd3d2228db4244a825e8931daf90c1ca6f795184339358f1b32c4f14fd64bc48 |
| mqom3_submission_package.zip | e01f8e53bba57d9e355f3f524e6d88eb868092fd47cb36611686ae703b8aeb92 |
| sdith3_submission_package.zip | 3eedaba7c968096634754e9013ce5c50cbeacda33a43355f8a20985b06d34dc5 |

| Candidate | Sets | Method | Output | Result |
|---|---|---|---|---|
| FAEST (reference) | 12 | run on shipped `decode_all_chall_3` and `check_challenge_3` | `out/faest_ref.csv` | code enforces the spec rule b = lambda in 12/12 |
| SDitH | 12 | run on shipped `extract_kappabit_uint_inline` with the shipped call arguments; cipher-grinding mask read from the code | `out/sdith.csv` | matches the spec rule tau*kappa + w = lambda + log2 d (d = 4) |
| MQOM v3 | 18 | verifier read, arithmetic only | `out/mqom_static.csv` | matches tau*log2(N/2) + w = lambda in 18/18 |

The `.inc` files hold the one function each probe calls, copied verbatim
from the named packages (`faest_impl.c`, `src/ggm.c`) for reference; the
packages themselves are not redistributed here.

Build (from the unpacked packages):

    gcc -I<faest_128f dir> -I<faest_128f dir>/sha3 -DNDEBUG -DFAEST_EXPORT= faest_probe.c <dir>/utils.c <dir>/instances.c
    gcc sdith_probe.c

The FAEST probe includes `check_extracted.inc`; rename
`faest_check_extracted.inc` accordingly, or edit the include. The SDitH
probe includes `extract_extracted.inc` likewise.
