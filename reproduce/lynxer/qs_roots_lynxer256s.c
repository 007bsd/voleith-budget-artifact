/* E1F-01 observable: Lynxer-256s QuickSilver acceptance identity has two prover-plantable roots in Delta.
 * Evaluates ONLY the verifier's post-hash identity a0 == lynx_256_verifier(d, Q(Delta), chall_2, Delta, a1)
 * at chosen Delta values, with Q built exactly as VOLE.Reconstruct yields it (Q_j = V_j xor Delta_j * u).
 * No hashing, no grinding, no signature is produced: the 2^255 FS3 search that a forgery needs is not run.
 * Build against the unmodified Lynxer-256s reference sources (see README in this dir). */
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "instances.h"
#include "quicksilver.h"
#include "owf.h"
#include "fields.h"
#include "utils.h"

static uint64_t st = 0x0123456789abcdefULL;
static uint64_t nxt(void) { st += 0x9e3779b97f4a7c15ULL; uint64_t z = st;
  z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ULL; z = (z ^ (z >> 27)) * 0x94d049bb133111ebULL; return z ^ (z >> 31); }
static void rnd(uint8_t* p, size_t n) { for (size_t i = 0; i < n; i++) p[i] = (uint8_t)nxt(); }

#define LAM 256
#define LB 32
#define ELL 768
#define ELLB 96
#define WGR 12
#define ELLHAT (ELL + 2 * LAM + 16)
#define EHB (ELLHAT / 8)

static const sig_paramset_t* P;
static uint8_t owf_in[LB], owf_out[LB], u[EHB], chall2[3 * LB + 8];
static uint8_t* V[LAM]; static uint8_t* Q[LAM];

static void admissible_delta(uint8_t* D) { rnd(D, LB); for (int i = LAM - WGR; i < LAM; i++) ptr_set_bit(D, i, 0); }
static void build_Q(const uint8_t* D) {
  for (int j = 0; j < LAM; j++) for (int b = 0; b < EHB; b++) Q[j][b] = V[j][b] ^ (ptr_get_bit(D, j) ? u[b] : 0);
}
static void verify_at(uint8_t* a0, const uint8_t* d, const uint8_t* D, const uint8_t* a1) {
  build_Q(D); lynx_256_verifier(a0, d, Q, owf_in, owf_out, chall2, D, a1, P);
}
static bf256_t binv(bf256_t a) { bf256_t r = bf256_one(), t = a;
  for (int i = 1; i < 256; i++) { t = bf256_mul(t, t); r = bf256_mul(r, t); } return r; }

int main(void) {
  P = sig_get_paramset(LYNXER_256S);
  printf("Lynxer-256S: csp=%u tau=%u w_grind=%u k=%u tau1=%u => Delta bits=%u, +w=%u, d=2\n", P->csp, P->tau, P->POWLevel,
         P->k, P->tau1, P->tau1 * P->k + (P->tau - P->tau1) * (P->k - 1),
         P->tau1 * P->k + (P->tau - P->tau1) * (P->k - 1) + P->POWLevel);
  for (int j = 0; j < LAM; j++) { V[j] = malloc(EHB); Q[j] = malloc(EHB); rnd(V[j], EHB); }
  uint8_t k_real[LB], k_fake[LB], w_real[ELLB], w_fake[ELLB], d[ELLB], D[LB], a0[LB], a1[LB], a0h[LB], a1h[LB];
  rnd(k_real, LB); rnd(owf_in, LB); owf_256(k_real, owf_in, owf_out);         /* own key pair */
  lynx_extend_witness(w_real, k_real, owf_in, P);
  rnd(k_fake, LB); lynx_extend_witness(w_fake, k_fake, owf_in, P);            /* false witness from public owf_in */
  rnd(u, EHB); rnd(chall2, sizeof chall2);
  int ok = 1;

  /* Control 1: honest witness -> verifier output equals the prover's a0 for every Delta (identity is constant). */
  lynx_256_prover(a0h, a1h, w_real, u + ELLB, V, owf_in, owf_out, chall2, P);
  for (int i = 0; i < ELLB; i++) d[i] = w_real[i] ^ u[i];
  int hon = 0; for (int t = 0; t < 64; t++) { admissible_delta(D); verify_at(a0, d, D, a1h); hon += !memcmp(a0, a0h, LB); }
  printf("control honest witness: identity holds at %d/64 random admissible Delta\n", hon); ok &= (hon == 64);

  /* False witness: the honest prover's (a0,a1) no longer satisfy the identity. */
  lynx_256_prover(a0h, a1h, w_fake, u + ELLB, V, owf_in, owf_out, chall2, P);
  for (int i = 0; i < ELLB; i++) d[i] = w_fake[i] ^ u[i];
  int fk = 0; for (int t = 0; t < 64; t++) { admissible_delta(D); verify_at(a0, d, D, a1h); fk += !memcmp(a0, a0h, LB); }
  printf("control false witness, honest prover output: identity holds at %d/64 random Delta\n", fk); ok &= (fk == 0);

  /* Planting: g(Delta) = verifier output with a1 = 0. Choose z1 != z2 admissible, solve
   * a1 = (g(z1)+g(z2))/(z1+z2), a0* = g(z1) + a1*z1  (characteristic 2). */
  uint8_t z1[LB], z2[LB], g1[LB], g2[LB], zero[LB] = {0}, a0s[LB];
  admissible_delta(z1); admissible_delta(z2);
  verify_at(g1, d, z1, zero); verify_at(g2, d, z2, zero);
  bf256_t A1 = bf256_mul(bf256_add(bf256_load(g1), bf256_load(g2)), binv(bf256_add(bf256_load(z1), bf256_load(z2))));
  bf256_t A0 = bf256_add(bf256_load(g1), bf256_mul(A1, bf256_load(z1)));
  bf256_store(a1, A1); bf256_store(a0s, A0);
  verify_at(a0, d, z1, a1); int r1 = !memcmp(a0, a0s, LB);
  verify_at(a0, d, z2, a1); int r2 = !memcmp(a0, a0s, LB);
  int other = 0; const int N = 4096;
  for (int t = 0; t < N; t++) { admissible_delta(D); verify_at(a0, d, D, a1); other += !memcmp(a0, a0s, LB); }
  printf("planted (a1, a0*) with false witness: identity holds at z1=%d z2=%d, at %d/%d other random admissible Delta\n",
         r1, r2, other, N);
  ok &= r1 && r2 && other == 0;
  /* Third-point check: the identity is genuinely degree 2 (a third planted root is impossible with one free a1). */
  printf("RESULT: %s\n", ok ? "two accepting Delta values for a false witness, as T3 predicts (d=2)" : "UNEXPECTED");
  return ok ? 0 : 1;
}
