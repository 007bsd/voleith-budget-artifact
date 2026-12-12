# Checked and not affected

Section 5 and Table 2 of the paper. Every round-1 signature that ends in a
hashed challenge with soundness slack was checked: the VOLE-in-the-head,
QuickSilver and MPC-in-the-head designs.

| # | Candidate or sets | Reason |
|---|---|---|
| 1 | Tins (sign-29) | Its challenge space is tau(mu-1) + omega = 138 / 268 / 523 bits against 128 / 256 / 512 under its (2/N)^tau rule |
| 2 | Qing Luan (sign-20) | CROSS-like: no polynomial check at the hashed point and no grinding term |
| 3 | TRINE (sign-30) | Its Fiat-Shamir challenge space is at or above lambda; used as a control |
| 4 | 160-bit sets of ReSolveD-alpha, Lynxer, Galas and SYDO; the Chinith `-ti` sets; Sigurd-128 | b = 160 against the 128-bit NGCC target, so the cost is 2^157.4 to 2^159 |

The 160-bit sets show the mechanism from the other side. A challenge wider
than the target absorbs log2 d without any rule; the term matters where
designers set the field size equal to the level. These sets appear in
[../data/sets.csv](../data/sets.csv) with `below_hash_calls = 0`.
