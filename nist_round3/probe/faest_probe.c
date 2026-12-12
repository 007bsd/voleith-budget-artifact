// Enforced-challenge probe, FAEST round 3 reference code (decoder + grinding check as shipped).
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>
#include "instances.h"
#include "utils.h"
#include "check_extracted.inc"   // check_challenge_3, extracted verbatim from faest_impl.c
int main(void) {
  printf("set,lambda,tau,w_grind,decoded,forced,overlap,free,enforced,spec_rule,match\n");
  for (int id = 1; id <= 12; id++) {
    const faest_paramset_t* p = faest_get_paramset((faest_paramid_t)id);
    if (!p) continue;
    unsigned lambda = p->lambda, dec = 0, forced = 0, both = 0, freeb = 0;
    uint8_t z[32] = {0}; uint16_t d0[64], d1[64];
    decode_all_chall_3(d0, z, p);
    for (unsigned j = 0; j < lambda; j++) {
      uint8_t c[32] = {0}; c[j / 8] = (uint8_t)(1u << (j % 8));
      bool ok = decode_all_chall_3(d1, c, p);
      bool isdec = !ok || memcmp(d0, d1, p->tau * sizeof(uint16_t)) != 0;
      bool isforced = !check_challenge_3(c, lambda - p->w_grind, lambda);
      dec += isdec; forced += isforced; both += (isdec && isforced); freeb += (!isdec && !isforced);
    }
    unsigned enforced = dec + forced - both;
    printf("%d,%u,%u,%u,%u,%u,%u,%u,%u,%u,%s\n", id, lambda, p->tau, p->w_grind, dec, forced, both, freeb,
           enforced, lambda, (enforced == lambda && both == 0 && freeb == 0) ? "yes" : "NO");
  }
  return 0;
}
