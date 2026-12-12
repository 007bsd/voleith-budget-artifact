#!/usr/bin/env python3
"""Independent check (pure Python GF(2^lambda), not GreatWall code): the verifier quantity g(Delta) printed by
qs_roots_greatwall for a false witness is a polynomial of degree EXACTLY 2 in Delta.
Fit the quadratic through 3 samples by Lagrange interpolation, check that it predicts the 4th sample, and that
the leading coefficient E is nonzero (so a linear fit fails). Then the number of roots of
g(Delta) + a~*Delta + b~ is at most 2, and 2 is reachable, i.e. d = 2 per FS3 query.
Usage: gf_check.py <lambda> < qs_roots_output.txt"""
import sys
MOD = {128: (1 << 128) | 0x87, 192: (1 << 192) | 0x87, 256: (1 << 256) | 0x425, 512: (1 << 512) | 0x125}
lam = int(sys.argv[1]); M = MOD[lam]
def mul(a, b):
    r = 0
    while b:
        if b & 1: r ^= a
        b >>= 1; a <<= 1
        if a >> lam: a ^= M
    return r
def inv(a):
    r, t = 1, a
    for _ in range(1, lam): t = mul(t, t); r = mul(r, t)
    return r
le = lambda h: int.from_bytes(bytes.fromhex(h), 'little')
Ds, gs = [], []
for line in sys.stdin:
    p = line.split()
    if len(p) == 2 and p[0] == 'D': Ds.append(le(p[1]))
    if len(p) == 2 and p[0] == 'g': gs.append(le(p[1]))
assert len(Ds) >= 4 and len(Ds) == len(gs)
def lagrange(xs, ys, x):
    s = 0
    for i, (xi, yi) in enumerate(zip(xs, ys)):
        num, den = 1, 1
        for j, xj in enumerate(xs):
            if j != i: num = mul(num, x ^ xj); den = mul(den, xi ^ xj)
        s ^= mul(yi, mul(num, inv(den)))
    return s
x, y = Ds[:3], gs[:3]
pred = lagrange(x, y, Ds[3])
# leading coefficient of the interpolating quadratic = sum y_i / prod_{j!=i}(x_i - x_j)
E = 0
for i in range(3):
    den = 1
    for j in range(3):
        if j != i: den = mul(den, x[i] ^ x[j])
    E ^= mul(y[i], inv(den))
lin = lagrange(Ds[:2], gs[:2], Ds[2])
print('quadratic through 3 samples predicts the 4th:', pred == gs[3])
print('leading coefficient E != 0 (not linear):', E != 0, '| linear fit through 2 predicts the 3rd:', lin == gs[2])
ok = pred == gs[3] and E != 0 and lin != gs[2]
print('INDEPENDENT: degree exactly 2 in Delta' if ok else 'INDEPENDENT: UNEXPECTED')
sys.exit(0 if ok else 1)
