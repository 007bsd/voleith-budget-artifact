# Instances

One card per candidate, in the order of Table 1 of the paper; Section 4 has
the full text. Every card uses the same fields:

- b: the final-challenge bits the verifier checks.
- d: the number of roots a false witness can plant at that challenge.
- Cost: log2 of 2^b / d hash calls, at the 256-bit set.
- Below: the number of sets under the NGCC target when counting hash calls.

The per-set numbers are in [../data/sets.csv](../data/sets.csv). Section
locations are those quoted in the ngcc.dev entry unless marked "ours".

Contents

- Left out of the rule:
  [V3 ReSolveD-alpha](#v3-resolved-alpha-sign-21),
  [V4 Lynxer](#v4-lynxer-sign-14),
  [V5 Galas](#v5-galas-sign-12),
  [V6 GreatWall](#v6-greatwall-sign-13)
- Correct rule, not enforced in code: [V1 SYDO](#v1-sydo-sign-28)
- Auxiliary check of higher degree: [V2 Sigurd](#v2-sigurd-sign-24)
- Accounted in another unit: [V7 Chinith family](#v7-chinith-family-sign-05)

---

### V1 SYDO, sign-28

- **Paper:** Section 4.2
- **Claim type:** soundness, stated (rule with the log2 d term)
- **Loss mode:** correct rule, not enforced in code
- **Rule:** the specification requires tau log2 N - log2 d + w_grind >= lambda
  with d = 4, and takes equality
- **Code:** both implementations decode lambda - w_grind + 2 index bits and check
  only w_grind - 2 grinding bits, so b = lambda
- **b / d / cost:** 256 / 4 / 2^254 (2^510 at 512)
- **Below:** 4 of 6 sets
- **Evidence:** Xiong and Wang. Only 13 of the 60 shipped KATs satisfy the
  specified grinding predicate. Cited from the entry, not re-run here.
- **ngcc.dev entry:** sign-28-1, credited to Xiong and Wang. The SYDO team
  revised its grinding table to match the code and argued for counting bit
  operations per hash. ngcc.dev recorded the response without changing the
  classification of the frozen submission.

### V2 Sigurd, sign-24

- **Paper:** Section 4.3
- **Claim type:** soundness, proved (Lemma 5.2, Theorem 8.2)
- **Loss mode:** auxiliary check of higher degree
- **Rule:** the block-regularity check has degree B = 6 in
  Delta in F_{2^(iota tau)}. Lemma 5.2 gives soundness error (B+1)/2^(iota tau),
  but the parameter rule asks only iota tau >= lambda, and Table 2 takes
  equality at the 256- and 512-bit sets.
- **b / d / cost:** 256 / 6 planted roots / 2^253.42 (2^509.42 at 512).
  Theorem 8.2's own bound, 2^-252.83 and 2^-508.83, also misses the claim.
- **Below:** 2 of 3 sets
- **Evidence:** ngcc.dev ran the forgery with Delta restricted to GF(2^16) in
  copies of the signer and verifier. Both trees accepted, after 12,398 and
  2,625 trials. Script: `sign-24/reproduce_regularity_planting.sh` in
  ngcc-harness.
- **ngcc.dev entry:** sign-24-8, credited to this author (ngcc-harness #174)

### V3 ReSolveD-alpha, sign-21

- **Paper:** Section 4.1
- **Claim type:** soundness, stated (at least 2 lambda_q statistical bits)
- **Loss mode:** left out of the rule
- **Rule:** the FAEST band rule Sum k = lambda - w_grind, with no degree term.
  The decoder reads exactly lambda - w_grind bits and the grinding check reads
  the other w_grind, so no checked bit lies outside Delta.
- **b / d / cost:** 256 / 2 / 2^255
- **Below:** 6 of 8 sets. The 160-bit sets clear the 128-bit NGCC target but
  miss the candidate's own stated 160-bit level by one bit.
- **Evidence:** **run it**, [../reproduce/resolved](../reproduce/resolved/).
  With the shipped field arithmetic, decoder and grinding check of all 8 sets,
  the planted values pass and 0 of 200,000 random admissible challenges do. A
  degree-1 control accepts one value only. An independent exhaustive GF(2^16)
  model gives exactly 2 accepting values per instance.
- **ngcc.dev entry:** sign-21-9, credited to this author (ngcc-harness #175)

### V4 Lynxer, sign-14

- **Paper:** Section 4.1
- **Claim type:** soundness, stated (at least 2 lambda_q statistical bits)
- **Loss mode:** left out of the rule. It ships the same parameter table as
  ReSolveD-alpha.
- **b / d / cost:** 256 / 2 / 2^255
- **Below:** 6 of 8 sets
- **Evidence:** **run it**, [../reproduce/lynxer](../reproduce/lynxer/). In the
  Lynxer-256s reference verifier, a false witness with planted coefficients
  passes at the two chosen challenges and at none of 4096 other admissible
  ones. The honest proof of the same false witness passes at none of 64.
- **ngcc.dev entry:** sign-14-9, Saarinen. The entry notes that the d = 2
  forgery equals mean key-search cost, and that at any budget well below
  2^lambda it succeeds about twice as often.

### V5 Galas, sign-12

- **Paper:** Section 4.1
- **Claim type:** soundness, proved (Sect. 9.7, 3/2^lambda)
- **Loss mode:** left out of the rule. The specification prints the
  3/2^lambda Schwartz-Zippel term (Sect. 9.7, p. 38) without subtracting it
  from the budget.
- **b / d / cost:** 256 / 3 / 2^254.42
- **Below:** 6 of 8 sets
- **Evidence:** **run it**, [../reproduce/galas](../reproduce/galas/). The
  Galas-256S reference verifier accepts exactly the three planted values and
  none of 256 others.
- **ngcc.dev entry:** sign-12-9, Saarinen. Separately, Galas fixes two key bits
  through its constraint C1, so key search costs 2^(lambda-2) (sign-12-8).

### V6 GreatWall, sign-13

- **Paper:** Section 4.1
- **Claim type:** soundness, stated (eps_ks <= 2^-lambda)
- **Loss mode:** left out of the rule. The specification claims knowledge
  soundness eps_ks <= 2^-lambda (Def. 2, p. 54; Section 6.6.3, ours).
- **b / d / cost:** 256 / 2 / 2^255
- **Below:** 6 of 8 sets against the NGCC targets. All eight sets lose one bit,
  and the 192-bit sets fall below their own 192-bit claim; `budget.py` scores
  them against the 128-bit NGCC target.
- **Evidence:** **run it**, [../reproduce/greatwall](../reproduce/greatwall/).
  The 128s, 256s and 512s reference verifiers accept exactly two planted values
  and none of 4096 others (256 at 512s). A one-root negative control and an
  independent pure-Python degree check are included.
- **ngcc.dev entry:** sign-13-9, Saarinen

### V7 Chinith family, sign-05

- **Paper:** Section 4.4
- **Claim type:** work, in gates (2^18 gates per call)
- **Loss mode:** none; the term is kept and priced in gates
- **Rule:** b = lambda_F (the field size), with d = 3 (d = 2 for SM4th-EM). The
  specification states the count, about 2^lambda_F / d trials, normalises it by
  2^18 gates per call and compares the result with 2^lambda (Sect. 9.2.3,
  Table 15, p. 112; ours). At the 128-bit low-field sets that gives 2^144.4
  gates, which by our comparison is above NIST's 2^143 for AES-128.
- **b / d / cost:** 256 / 3 / 2^254.42 (uBlockith). At the 128-bit low-field
  sets: 2^126.4 for d = 3 and 2^127 for d = 2.
- **Below:** 10 of 14 sets. The four `-ti` sets have b = 160.
- **Evidence:** ngcc.dev's script, `sign-05/reproduce_chall3_degree.sh` in
  ngcc-harness. The submitted code does not yet hash a~_0 (a separate
  universal forgery, sign-05-1), so the term applies once that is fixed.
- **ngcc.dev entry:** sign-05-9, Saarinen. It rates the family Critical without
  addressing the gate normalisation.
