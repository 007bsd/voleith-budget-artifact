#!/usr/bin/env python3
"""Challenge budget vs. polynomial-check degree for the NGCC round-1 VOLE-in-the-head
signatures. Python 3 standard library only.
`python3 budget.py` prints Parts 1-3; `python3 budget.py --csv` prints one row per set.

Part 1: per parameter set, the bits that decide the final Fiat-Shamir challenge
        (Sum k decoded index bits + w_grind checked zero bits), the degree d of the
        check evaluated at that challenge, and the resulting generic forgery cost
        2^(Sum k + w) / d in final-challenge hash calls, against the NGCC target.
Part 2: the same cost when one trial costs c units of the level's own unit:
        the shortfall disappears once log2(c) >= log2(d) - margin.
Part 3: toy check over GF(65537): a degree-d identity whose d lower coefficients
        the prover fixes before the challenge accepts exactly the d planted values.

Target = the NGCC target as the ngcc.dev evaluation applies it (GreatWall-192 sets: 128).
Parameter values are the shipped constants of the frozen round-1 packages
(ngcc-harness, commit 3fbf5a27), as listed in the ngcc.dev entries cited in the
paper. SYDO is entered with its enforced challenge size (sign-28-1).
"""
import math, random

def sumk(lam, tau, w):
    """FAEST band rule: lam - w index bits split into tau instances of k or k-1 bits."""
    total = lam - w
    k1, t1 = total // tau + 1, total % tau
    return t1 * k1 + (tau - t1) * (k1 - 1)

FAEST_BANDS = {  # name: [(set, lambda, tau, w_grind, d, claim)]
    'sign-21 ReSolveD-alpha': [('160s',160,14,6,2,128), ('160f',160,21,8,2,128), ('256s',256,22,12,2,256),
                               ('256f',256,35,8,2,256), ('384s',384,34,10,2,384), ('384f',384,53,9,2,384),
                               ('512s',512,46,6,2,512), ('512f',512,72,8,2,512)],
    'sign-14 Lynxer':         [('160s',160,14,6,2,128), ('160f',160,21,8,2,128), ('256s',256,22,12,2,256),
                               ('256f',256,35,8,2,256), ('384s',384,34,10,2,384), ('384f',384,53,9,2,384),
                               ('512s',512,46,6,2,512), ('512f',512,72,8,2,512)],
    'sign-12 Galas':          [('160S',160,14,7,3,128), ('160F',160,20,8,3,128), ('256S',256,21,7,3,256),
                               ('256F',256,35,12,3,256), ('384S',384,32,6,3,384), ('384F',384,48,6,3,384),
                               ('512S',512,42,8,3,512), ('512F',512,64,6,3,512)],
    'sign-13 GreatWall':      [('128s',128,11,7,2,128), ('128f',128,16,8,2,128), ('192s',192,16,8,2,128),
                               ('192f',192,24,8,2,128), ('256s',256,22,6,2,256), ('256f',256,32,7,2,256),
                               ('512s',512,44,0,2,512), ('512f',512,64,0,2,512)],
    'sign-05 Chinith':        [('SM4th-d3-128s-lo',128,11,7,3,128), ('SM4th-d3-128f-lo',128,16,8,3,128),
                               ('SM4th-EM-d2-128s-lo',128,11,7,2,128), ('SM4th-EM-d2-128f-lo',128,16,8,2,128),
                               ('SM4th-d3-128s-ti',160,14,7,3,128), ('SM4th-d3-128f-ti',160,21,8,3,128),
                               ('SM4th-EM-d2-128s-ti',160,14,7,2,128), ('SM4th-EM-d2-128f-ti',160,21,8,2,128),
                               ('uBlockith-d3-256s',256,22,6,3,256), ('uBlockith-d3-256f',256,32,8,3,256),
                               ('uBlockith-EM-d3-256s',256,22,6,3,256), ('uBlockith-EM-d3-256f',256,32,8,3,256),
                               ('Vistrutith-d3-512s',512,44,5,3,512), ('Vistrutith-d3-512f',512,64,8,3,512)],
}
# Challenge bits given directly: (set, challenge bits actually enforced, d, claim)
DIRECT = {
    # SYDO: specification requires tau*log2(N) - log2 d + w >= lambda with d = 4 and takes equality;
    # the code enforces lambda bits in total (two fewer grinding bits), sign-28-1.
    'sign-28 SYDO': [('160s',160,4,128), ('160f',160,4,128), ('256s',256,4,256), ('256f',256,4,256),
                     ('512s',512,4,512), ('512f',512,4,512)],
    # Sigurd: regularity identity of degree B = 6 in Delta in F_{2^(iota*tau)}, rule iota*tau >= lambda,
    # Table 2 takes iota*tau = 160/256/512; B planted roots (sign-24-8).
    'sign-24 Sigurd (regularity)': [('128',160,6,128), ('256',256,6,256), ('512',512,6,512)],
}

def rows():
    for cand, sets in FAEST_BANDS.items():
        for (n, lam, tau, w, d, claim) in sets:
            yield cand, n, sumk(lam, tau, w) + w, d, claim
    for cand, sets in DIRECT.items():
        for (n, bits, d, claim) in sets:
            yield cand, n, bits, d, claim

ENTRY = {  # candidate: (ngcc.dev entry, how the term is lost, claim type), as in the paper
    'sign-28 SYDO': ('sign-28-1', 'not enforced', 'soundness stated'),
    'sign-24 Sigurd (regularity)': ('sign-24-8', 'auxiliary check', 'soundness proved'),
    'sign-21 ReSolveD-alpha': ('sign-21-9', 'omitted', 'soundness stated'),
    'sign-14 Lynxer': ('sign-14-9', 'omitted', 'soundness stated'),
    'sign-12 Galas': ('sign-12-9', 'omitted', 'soundness proved'),
    'sign-13 GreatWall': ('sign-13-9', 'omitted', 'soundness stated'),
    'sign-05 Chinith': ('sign-05-9', 'priced, kept', 'work'),
}

def csv():
    print('candidate,set,ngcc_entry,loss_mode,claim_type,checked_bits_b,degree_d,log2_cost_hash_calls,'
          'ngcc_target_bits,shortfall_bits,below_hash_calls,below_mean_key_search,below_c_eq_d')
    for cand, n, bits, d, claim in rows():
        cost = bits - math.log2(d)
        e, mode, kind = ENTRY[cand]
        print('%s,%s,%s,"%s",%s,%d,%d,%.2f,%d,%.2f,%d,%d,%d' % (cand, n, e, mode, kind, bits, d, cost, claim,
              max(0.0, claim - cost), cost < claim, cost < claim - 1, bits < claim))

def main():
    print('Part 1: generic forgery cost in final-challenge hash calls')
    print('candidate | set | challenge bits | d | log2 cost | NGCC target | shortfall')
    below = total = 0
    for cand, n, bits, d, claim in rows():
        cost = bits - math.log2(d); total += 1
        short = claim - cost
        below += short > 0
        print('%s | %s | %d | %d | %.2f | %d | %s' % (cand, n, bits, d, cost, claim,
              '%.2f bits' % short if short > 0 else 'none'))
    print('sets below the NGCC target: %d of %d' % (below, total))

    print('\nPart 1b: the same sets under three accounting conventions')
    worst = mean = 0
    for cand, n, bits, d, claim in rows():
        cost = bits - math.log2(d)
        worst += cost < claim                 # level = 2^claim trials, worst case
        mean += cost < claim - 1              # level = mean key search, 2^(claim-1)
    print('worst-case hash calls (level = 2^lambda): %d of %d below' % (worst, total))
    print('mean hash calls (level = mean key search 2^(lambda-1)): %d of %d below' % (mean, total))
    unit = sum(bits < claim for cand, n, bits, d, claim in rows())   # c*2^b/d units with c = d
    print('each trial charged c = d units: %d of %d below (an identity: cost 2^b units, b >= target)' % (unit, total))

    print('\nPart 2: cost per trial c (in units of the level) needed to close the shortfall')
    for d in (2, 3, 4, 6):
        print('d = %d, challenge bits = lambda: closed iff c >= %d (log2 c >= %.2f)' % (d, d, math.log2(d)))

    print('\nPart 3: toy root planting over GF(65537)')
    p, rng = 65537, random.Random(7)
    for d in (2, 3, 4, 6):
        E = rng.randrange(1, p)                      # nonzero leading coefficient (false witness)
        g = [rng.randrange(p) for _ in range(d)]     # lower coefficients fixed by the commitments
        z = rng.sample(range(p), d)                  # roots chosen by the prover
        c = [1]
        for zi in z:                                 # coefficients of prod (X - z_i), low to high
            c = [((c[i - 1] if i else 0) - zi * (c[i] if i < len(c) else 0)) % p for i in range(len(c) + 1)]
        c = [(E * ci) % p for ci in c]
        a = [(c[j] - g[j]) % p for j in range(d)]   # prover's d free coefficients
        acc = [D for D in range(p)
               if (E * pow(D, d, p) + sum((g[j] + a[j]) * pow(D, j, p) for j in range(d))) % p == 0]
        rnd = [D for D in range(p)
               if (E * pow(D, d, p) + sum(g[j] * pow(D, j, p) for j in range(d))) % p == 0]
        print('d = %d: accepting challenges with planted coefficients = %d (planted set matches: %s); '
              'without planting (lower coefficients left as committed) = %d' % (d, len(acc), sorted(acc) == sorted(z), len(rnd)))

if __name__ == '__main__':
    import sys
    csv() if sys.argv[1:] == ['--csv'] else main()
