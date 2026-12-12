#!/usr/bin/env python3
"""SIGB-04 independent check (stdlib only, own GF(2^16) arithmetic, no shipped code).
Scaled model of ReSolveD-alpha's final QuickSilver/Fiat-Shamir step: chall3 is m bits, the top w must be zero
(grinding), Delta = chall3 as a field element, verifier recomputes a0 = q(Delta) + a1*Delta with deg q = 2.
Exhaustively counts accepting Delta for a key-free prover with an invalid witness (E != 0) after root planting,
versus a degree-1 control and a SYDO-style budget with +log2(d) extra bits."""
import random, math
M, POLY = 16, 0x1002B            # GF(2^16), x^16+x^5+x^3+x+1 (irreducible)
def mul(a, b):
    r = 0
    while b:
        if b & 1: r ^= a
        b >>= 1; a <<= 1
        if a >> M: a ^= POLY
    return r
def count_accepting(E, e1, e0, a1, a0, w):
    adm = range(0, 1 << (M - w))     # top w bits zero
    return sum(1 for D in adm if (mul(E, mul(D, D)) ^ mul(e1, D) ^ e0 ^ mul(a1, D)) == a0)
rng = random.Random(2026_12_11)
for w in (0, 4, 6):
    tot2 = tot1 = trials = 0; mx2 = 0
    for _ in range(40):
        E = rng.randrange(1, 1 << M); e1, e0 = rng.randrange(1 << M), rng.randrange(1 << M)
        z1, z2 = rng.sample(range(1 << (M - w)), 2)
        a1 = mul(E, z1 ^ z2) ^ e1; a0 = mul(E, mul(z1, z2)) ^ e0
        c2 = count_accepting(E, e1, e0, a1, a0, w); tot2 += c2; mx2 = max(mx2, c2)
        # control: best degree-1 prover (E = 0) can make at most 1 Delta accept
        la1 = e1 ^ 1; la0 = e0 ^ z1
        tot1 += count_accepting(0, e1, e0, la1, la0, w); trials += 1
    print(f"w={w}: planted degree-2 -> accepting Delta per instance avg {tot2/trials:.2f} (max {mx2}); degree-1 control avg {tot1/trials:.2f}"
          f" | per-hash success = 2^-w * n/2^(m-w) = {tot2/trials:.0f}/2^{M} -> work 2^{M - math.log2(tot2/trials):.0f} vs 2^{M} target")
# full-size arithmetic from the shipped constants (Reference parameters.h; confirmed by harness.c on the shipped code)
SETS = {'160s':(160,14,6),'160f':(160,21,8),'256s':(256,22,12),'256f':(256,35,8),
        '384s':(384,34,10),'384f':(384,53,9),'512s':(512,46,6),'512f':(512,72,8)}
TARGET = {160:128, 256:256, 384:384, 512:512}
d = 2
print("set | lambda | Delta bits (lambda-w) | w | per-hash success | forgery hash calls | NGCC target | gap | SYDO rule sum_k+w >= lambda+log2 d")
for n, (lam, tau, w) in SETS.items():
    k = (lam - w)//tau + 1; t1 = (lam - w) % tau; bits = t1*k + (tau - t1)*(k - 1)
    work = lam - math.log2(d)                    # 2^-w * d/2^(lam-w) = d/2^lam
    print(f"{n} | {lam} | {bits} | {w} | 2^-{work:.0f} | 2^{work:.0f} | {TARGET[lam]} | {'%d bit' % (TARGET[lam]-work) if work < TARGET[lam] else 'none'} | {bits + w} >= {lam + 1}: {bits + w >= lam + 1}")
# candidate's own unit (spec Sec. 5.2): 2^lambda symmetric ops of lambda^2.3 bit-ops each; one chall3 trial = 1 Keccak-f[1600]
print("gate model (spec Sec. 5.2 unit, Keccak-f[1600] taken as 2^17.5..2^19 bit-ops per trial):")
for lam in (256, 384, 512):
    tgt = lam + 2.3*math.log2(lam)
    print(f"  {lam}: forgery 2^{lam-1+17.5:.1f}..2^{lam-1+19:.1f} vs target 2^{tgt:.1f}")
