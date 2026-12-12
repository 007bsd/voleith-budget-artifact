# Method

Section 7 of the paper.

The candidates come from the frozen NGCC round-1 packages in
[ngcc-harness](https://github.com/ngcc-dev/ngcc-harness) at commit
`3fbf5a2788c055b7348c7b4784c60d55b1d69f9a`. For each one we read four things:
the parameter rule, the shipped parameter headers, the challenge decoder and
the grinding check. Then we evaluated the cost 2^b / d with
[budget.py](../reproduce/budget/budget.py).

A parameter set is counted as below target when 2^b / d hash calls is less
than 2^lambda, with lambda the NGCC target that the ngcc.dev evaluation applies.
`budget.py` also counts two other conventions: the mean of key search,
2^(lambda-1), and a per-trial cost of c = d units (an identity: no set is
below, by construction). All three are columns of
[../data/sets.csv](../data/sets.csv), with the claim type of each candidate
(soundness stated, soundness proved, or work) as classified in the paper.

## Who ran what

| Result | Run by | Where |
|---|---|---|
| Root planting on Lynxer, Galas, GreatWall and ReSolveD-alpha code | this author | [../reproduce](../reproduce/) |
| Sigurd forgery in GF(2^16) copies of signer and verifier | ngcc.dev | `sign-24/reproduce_regularity_planting.sh` |
| Chinith final-challenge degree | ngcc.dev | `sign-05/reproduce_chall3_degree.sh` |
| SYDO enforced bits and KAT check | Xiong and Wang | ngcc.dev entry sign-28-1 |

No full-size forgery was attempted, since it would take 2^(lambda-1) hash calls.
All costs are random-oracle estimates.

## Search

On 12 December 2026 we searched three sources:

- IACR ePrint, with keyword, candidate-name and author searches over every
  researcher credited on ngcc.dev;
- the ngcc.dev entries;
- the ngcc-harness tracker, up to issue #245.

The fix b >= lambda + ceil(log2 d_max) was already proposed in entries
sign-28-1 and sign-05-9. The paper's contribution is the common mechanism, the
taxonomy, the census and the accounting analysis.

## Not checked

- The leaf-commitment summand of the FAEST bound, tau Q0 2^-lambda (the
  probability that the universal hash fails to make the leaf commitment
  injective), which FAEST v2 Sect. 9.1.3 prices as exhaustive search over
  2^lambda / tau >= 2^(lambda-5) evaluations. It was not evaluated per
  candidate, and the fix above does not cover it.
- Code runs for the GreatWall f-variants and 192-bit sets, the Galas sets other
  than 256S, and the Lynxer sets other than 256s. These differ only in tau and
  w_grind; the identity code is the same file per level, and `budget.py`
  covers them arithmetically.
- The optimized implementations, except a check that the GreatWall and
  ReSolveD-alpha optimized trees use the same challenge budget.
- No full-size forgery was run.
