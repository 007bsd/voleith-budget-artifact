// Enforced-challenge probe, SDitH round 3. extract_kappabit_uint_inline is extracted verbatim from
// src/ggm.c; the decode call (kappa, k*kappa) and the grind call (w, kappa*tau) are the shipped call
// sites (ggm.c:151, sdith_prng.c:584/607). Cipher sets: mask_w as in sdith_prng.c:336 on c0^c1.
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#define __always_inline static inline
#include "extract_extracted.inc"
struct P { const char* n; unsigned lambda, kappa, tau, w, d_log2; int cipher; };
int main(void) {
  struct P ps[] = {
    {"cat1_short",128,11,11,9,2,0},{"cat3_short",192,11,17,7,2,0},{"cat5_short",256,11,23,5,2,0},
    {"cat1_fast",128,7,18,4,2,0},{"cat3_fast",192,7,27,5,2,0},{"cat5_fast",256,7,36,6,2,0},
    {"cat1_short_cipherpow",128,11,11,9,2,1},{"cat3_short_cipherpow",192,11,17,7,2,1},{"cat5_short_cipherpow",256,11,23,5,2,1},
    {"cat1_fast_cipherpow",128,7,17,11,2,1},{"cat3_fast_cipherpow",192,7,26,12,2,1},{"cat5_fast_cipherpow",256,7,36,6,2,1}};
  printf("set,lambda,kappa,tau,w,decoded,forced,overlap,free_in_xof_output,enforced,units_per_trial,note\n");
  for (unsigned s = 0; s < 12; s++) {
    struct P p = ps[s]; unsigned kt = p.kappa * p.tau;
    unsigned outbits = p.cipher ? ((kt + 7) / 8) * 8 : ((kt + p.w + 7) / 8) * 8;
    unsigned dec = 0, forced = 0, both = 0, freeb = 0;
    for (unsigned j = 0; j < outbits; j++) {
      uint64_t buf[8] = {0}; buf[j / 64] = UINT64_C(1) << (j % 64);
      int isdec = 0;
      for (unsigned k = 0; k < p.tau; k++) if (extract_kappabit_uint_inline(p.kappa, k * p.kappa, buf)) isdec = 1;
      int isf = p.cipher ? 0 : (extract_kappabit_uint_inline(p.w, kt, buf) != 0);
      dec += isdec; forced += isf; both += isdec && isf; freeb += !isdec && !isf;
    }
    if (p.cipher) { uint64_t mask_w = (UINT64_C(1) << (p.w - 1)) - 1; forced = __builtin_popcountll(mask_w); }
    printf("%s,%u,%u,%u,%u,%u,%u,%u,%u,%u,%s,%s\n", p.n, p.lambda, p.kappa, p.tau, p.w, dec, forced, both, freeb,
           dec + forced - both, p.cipher ? "2 cipher" : "1 XOF",
           p.cipher ? "w-1 bits on c0^c1, 2 cipher calls per trial (as spec; public SDitH-6)" : "tau*kappa+w");
  }
  return 0;
}
