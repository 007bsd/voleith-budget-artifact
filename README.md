# voleith-budget-artifact

Reproduction material for the paper *The Missing log2 d: Challenge Budgets of
VOLE-in-the-Head Signatures and the Accounting of Security Levels*
(Bhabani Sankar Das, 2026).

A prover with a false witness can plant d accepting values of the final
Fiat-Shamir challenge in a degree-d QuickSilver check, so a forgery costs
2^b / d hash calls when the verifier checks b challenge bits. The NGCC round-1
candidates listed below set b = lambda.

## budget.py

Python 3 standard library only:

    python3 budget.py

The output is recorded in `budget_output.txt`. It has four parts:

- Part 1: per parameter set (55 sets, 7 candidates), the checked challenge bits b,
  the degree d, log2 of the forgery cost and the shortfall against the NGCC target.
- Part 1b: the number of sets below target when counting hash calls (40 of 55),
  against mean key search (20) and with each trial charged c = d units (0).
- Part 2: the per-trial cost c that closes the shortfall.
- Part 3: a toy check over GF(65537). With planted coefficients exactly the d
  chosen values are accepted, for d in {2, 3, 4, 6}.

Parameter values are the shipped constants of the frozen round-1 packages in
[ngcc-harness](https://github.com/ngcc-dev/ngcc-harness), commit `3fbf5a27`.

## harness/

These root-planting checks run against the submitted reference code. Each one
evaluates only the verifier's post-hash identity at chosen challenge values. No
hash search, grinding or signature is involved, so the 2^(lambda-1) forgery
itself is not run.

The output files are the recorded runs and are kept verbatim. "T3" in their
RESULT lines is our working label for the planted-root prediction, Observation 1
in the paper.

| Directory | Candidate | Recorded result |
|---|---|---|
| `lynxer/` | Lynxer-256s (sign-14) | False witness, planted: accepted at both chosen values, 0/4096 others. Honest prover output for the false witness: 0/64. |
| `galas/` | Galas-256S (sign-12) | Planted: accepted at all three chosen values, 0/256 others. |
| `greatwall/` | GreatWall 128s, 256s, 512s (sign-13) | Planted: accepted at both chosen values, 0/4096 others (0/256 at 512s). A one-root negative control is included. |
| `resolved/` | ReSolveD-alpha, all 8 sets (sign-21) | Planted: accepted at both roots, 0/200000 random admissible values. A degree-1 control accepts one value only. |

### Building

The original build scripts were not kept. What follows describes what each
harness links. These steps have not been re-tested as written.

- `lynxer/qs_roots_lynxer256s.c`: compile together with the unmodified sources
  of `sign-14/Implementations/Reference_Implementation/Lynxer-256s` (all `.c`
  files except the KAT driver), using `-DXOF_PSEUDO` (the submission default)
  and `-I` pointing at that directory.
- `galas/qs_roots_galas.c`: a single translation unit that `#include`s
  `../ngcc/SIG_AlgorithmInstance.c` of the Galas-256S reference set. Place it in
  a sibling directory of that set's `ngcc/` folder and compile it with the
  set's other sources.
- `greatwall/qs_roots_greatwall.c`: compile with the unmodified reference
  sources of one GreatWall parameter set (its `config.h` fixes lambda and
  w_grind). A plain OS randomness source can stand in for the DRNG wrapper,
  which this path never calls. For 512s use `-DNOTHER=256`, because
  bit-serial GF(2^512) is slow. `gf_check.py <lambda> < qs_roots_<set>_output.txt`
  is an independent pure-Python check that the printed g(Delta) samples lie on
  a quadratic with a nonzero leading coefficient.
- `resolved/harness.c`: compile per set with
  `-DPID=RESOLVED_ALPHA_256S -DBITS=256 -I<set dir>`, linking the set's
  `fields.c`, `instances.c` and `utils.c`. It includes `extracted.h`, which
  holds verbatim copies of the `static` functions `quicksilver_degree` and
  `check_challenge_3` from that set's `voleith_impl.c` (lines 18 and 258 at the
  commit above). `repro_scaled.py` is an independent exhaustive model over
  GF(2^16), and needs no build.

## Related reproducers

The ngcc.dev evaluation's own scripts for Sigurd and Chinith are in
ngcc-harness: `sign-24/reproduce_regularity_planting.sh` and
`sign-05/reproduce_chall3_degree.sh`.

## Disclosure

The NGCC evaluation is public by design, and the findings here are recorded on
ngcc.dev (entries sign-28-1, 24-8, 21-9, 14-9, 12-9, 13-9 and 05-9). This
material was prepared with AI assistance (Anthropic's Claude) and checked by
the author.
