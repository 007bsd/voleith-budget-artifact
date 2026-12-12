# Challenge budgets of VOLE-in-the-head signatures

Artifact for the paper "Where the log2 d Goes: Soundness Claims, Work Claims
and the Challenge Budgets of VOLE-in-the-Head Signatures" by Bhabani Sankar
Das (Cryptology ePrint Archive, Paper 2026/XXXX).

**In one paragraph.** A VOLE-in-the-head signature ends with a Fiat-Shamir
challenge that does two jobs: it selects the opened commitments, and it is
the point where the verifier evaluates a degree-d polynomial check. A prover
with a false witness can choose its proof so that the check passes at d
challenge values of its choice, so each hash query succeeds with probability
d / 2^b when the verifier enforces b challenge bits; the paper proves that
no forger does better. FAEST sets b = lambda and accepts the loss because a
hash call costs more than one evaluation of its one-way function. That is a
work claim. Seven signature candidates in the NGCC programme end up with
b = lambda. Six of them state or prove a soundness bound, and b = lambda
contradicts a soundness bound in every cost model; the seventh (Chinith)
prices the term in gates. Counted in hash calls, as the independent
ngcc.dev evaluation counts, 40 of the 55 parameter sets fall 1 to 2.58 bits
below target (30 of 41 without Chinith).

## Results at a glance

Each ID links to its evidence card, which gives the rule, the degree, the
cost and who ran what.

| ID | Candidate | Claim type | How the log2 d is lost | d | Cost at 256 | Sets below | ngcc.dev entry | How to check |
|---|---|---|---|---|---|---|---|---|
| [V1](evidence/instances.md#v1-sydo-sign-28) | SYDO (sign-28) | soundness, stated | rule correct, not enforced in code | 4 | 2^254 | 4 of 6 | sign-28-1 | read card |
| [V2](evidence/instances.md#v2-sigurd-sign-24) | Sigurd (sign-24) | soundness, proved | auxiliary check of degree 6 | 6 | 2^253.42 | 2 of 3 | sign-24-8 | read card; ngcc-harness script |
| [V3](evidence/instances.md#v3-resolved-alpha-sign-21) | ReSolveD-alpha (sign-21) | soundness, stated | left out of the rule | 2 | 2^255 | 6 of 8 | sign-21-9 | **run it** |
| [V4](evidence/instances.md#v4-lynxer-sign-14) | Lynxer (sign-14) | soundness, stated | left out of the rule | 2 | 2^255 | 6 of 8 | sign-14-9 | **run it** |
| [V5](evidence/instances.md#v5-galas-sign-12) | Galas (sign-12) | soundness, proved | left out of the rule | 3 | 2^254.42 | 6 of 8 | sign-12-9 | **run it** |
| [V6](evidence/instances.md#v6-greatwall-sign-13) | GreatWall (sign-13) | soundness, stated | left out of the rule | 2 | 2^255 | 6 of 8 | sign-13-9 | **run it** |
| [V7](evidence/instances.md#v7-chinith-family-sign-05) | Chinith family (sign-05) | work, in gates | kept and priced | 3 | 2^254.42 | 10 of 14 | sign-05-9 | read card; ngcc-harness script |
| [4 entries](evidence/immune.md) | Tins, Qing Luan, TRINE, all 160-bit sets | | | | | 0 | | read list |

For a soundness claim the shortfall holds whatever a query costs. For a work
claim it holds exactly when one trial costs less than d steps of the
reference attack; under (t, eps) bit security this does not depend on the
number of queries. Against mean key search, 2^(lambda-1), 20 of 55 sets are
below in hash calls. Most of these candidates already have cheaper breaks
recorded on ngcc.dev, so this shortfall is rarely the binding attack. The
fix b >= lambda + ceil(log2 d_max), proposed in sign-28-1 and sign-05-9,
restores both kinds of claim for this term.

## Reproduce

Needs a C compiler and Python 3. Tested with GCC 13.3, x86-64,
Ubuntu 24.04. From the root of this repository:

    git clone https://github.com/ngcc-dev/ngcc-harness
    git -C ngcc-harness checkout 3fbf5a2788c055b7348c7b4784c60d55b1d69f9a
    sh reproduce/run_all.sh ngcc-harness

The script builds each harness against the unmodified reference code of the
candidate, in a temporary directory outside the checkout. It prints
`PASS <name>` when the output is byte-identical to the recorded
`expected*.txt`, and exits 0 only if everything matched. All runs are
deterministic. Every check except GreatWall-512s was re-run through these
scripts or matched byte for byte before publication; the 512s file is the
recorded run. A full run takes about an hour on one core, most of it spent
in the bit-serial GF(2^512) field code of GreatWall-512s and in Galas.

| Check | Command | Time | Expected |
|---|---|---|---|
| Cost of every set (no build) | `python3 reproduce/budget/budget.py` | < 1 s | [expected.txt](reproduce/budget/expected.txt) |
| ReSolveD-alpha, 8 sets, plus GF(2^16) model | `sh reproduce/resolved/build.sh ngcc-harness` | < 1 min | [expected.txt](reproduce/resolved/expected.txt) |
| Lynxer-256s | `sh reproduce/lynxer/build.sh ngcc-harness` | a few min | [expected.txt](reproduce/lynxer/expected.txt) |
| Galas-256S | `sh reproduce/galas/build.sh ngcc-harness` | about 13 min | [expected.txt](reproduce/galas/expected.txt) |
| GreatWall 128s, 256s, 512s | `sh reproduce/greatwall/build.sh ngcc-harness [128 256 512]` | 1.5 min (128s), about 17 min (256s), longest (512s) | [expected_128s.txt](reproduce/greatwall/expected_128s.txt) |

Each harness evaluates only the verifier's post-hash identity at chosen
challenge values. It runs no hash search, no grinding and produces no
signature, so the 2^(lambda-1) forgery itself is not run. A run passes when
a false witness with planted coefficients is accepted at exactly the d
chosen values and at none of the random admissible ones, and the controls
behave as stated in the evidence card. "T3" in the RESULT lines is our
working label for the planted-root prediction (Observation 1 in the paper).

## What is where

| Paper | File |
|---|---|
| Table 1 and Section 4 (instances) | [evidence/instances.md](evidence/instances.md) |
| Table 2 and Section 5 (not affected) | [evidence/immune.md](evidence/immune.md) |
| Section 6 (the three conventions: 40, 20, 0 of 55) | [data/sets.csv](data/sets.csv), [reproduce/budget/](reproduce/budget/) |
| Section 7 (method, unchecked items) | [evidence/method.md](evidence/method.md) |
| Section 4.1 and Appendix A (code runs) | [reproduce/](reproduce/) |

```
README.md               start here
data/sets.csv           one row per parameter set (55): b, d, cost, target, below under each convention
evidence/               what was read: one card per candidate, the unaffected list, the method
reproduce/              what can be run: budget.py, four harnesses, build.sh, expected outputs
LICENSE                 MIT for code, CC BY 4.0 for data and text
```

`data/sets.csv` is generated by `python3 reproduce/budget/budget.py --csv`.
Its columns are `candidate, set, ngcc_entry, loss_mode, checked_bits_b,
degree_d, log2_cost_hash_calls, ngcc_target_bits, shortfall_bits,
below_hash_calls, below_mean_key_search, below_c_eq_d`. The last three are
0/1 flags whose column sums are 40, 20 and 0.

## Citation

The full write-up is published as
[Cryptology ePrint Archive, Paper 2026/XXXX](https://eprint.iacr.org/2026/XXXX).

```bibtex
@misc{cryptoeprint:2026/XXXX,
      author = {Bhabani Sankar Das},
      title = {Where the $\log_2 d$ Goes: Soundness Claims, Work Claims and the Challenge Budgets of {VOLE}-in-the-Head Signatures},
      howpublished = {Cryptology {ePrint} Archive, Paper 2026/XXXX},
      year = {2026},
      url = {https://eprint.iacr.org/2026/XXXX}
}
```

## AI disclosure

The write-up was prepared with AI writing assistance (Anthropic's Claude),
which was also used to run the literature and code searches and to write
the harnesses under the author's direction. All results and claims were
verified by the author.

## License

Code: MIT. Data and text: CC BY 4.0.
