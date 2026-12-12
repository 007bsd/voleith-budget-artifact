/* E1F-04 observable: GreatWall's own QuickSilver acceptance identity (quicksilver_verify, quicksilver.c:114-123)
 * has exactly two prover-plantable roots in Delta for a FALSE witness (degree d = 2).
 *
 * It evaluates ONLY the verifier's post-hash quantity check(Delta) = quicksilver_verify(...) at chosen Delta values,
 * with the verifier MACs built the way VOLE reconstruction yields them (q_i = v_i xor u_i*Delta). No hash, no
 * grinding, no FS3 search, no signature: the 2^(lambda-1) search a forgery needs is NOT run.
 * Links against the unmodified GreatWall reference sources of one parameter set (config.h fixes lambda, w).
 * Also prints g(Delta) samples for an independent GF(2^lambda) degree check (gf_check.py). */
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "config.h"
#include "faest.h"
#include "faest_details.h"
#include "quicksilver.h"
#include "owf_proof.h"
#include "vole_params.h"

#define LB (SECURITY_PARAM / 8)
#define WGR ZERO_BITS_IN_CHALLENGE_3
#ifndef NOTHER
#define NOTHER 4096
#endif

static uint64_t st = 0x0123456789abcdefULL;
static uint64_t nxt(void) { st += 0x9e3779b97f4a7c15ULL; uint64_t z = st;
  z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ULL; z = (z ^ (z >> 27)) * 0x94d049bb133111ebULL; return z ^ (z >> 31); }
static void rnd(void* p, size_t n) { for (size_t i = 0; i < n; i++) ((uint8_t*)p)[i] = (uint8_t)nxt(); }

static public_key PK;
static uint8_t chal2[QUICKSILVER_CHALLENGE_BYTES];
static block_secpar *macsP, *macsV;
static uint8_t U[(QUICKSILVER_ROWS + 7) / 8 + 64];   /* witness bits || lambda mask bits (+ slack for 2-byte loads) */

static int getbit(const uint8_t* p, size_t i) { return (p[i / 8] >> (i % 8)) & 1; }
/* chall3 -> Delta: first lambda - w bits free (Alg. 18), last w bits zero (vector_com.c:660-668) */
static void admissible_delta(uint8_t* D) { rnd(D, LB); for (int i = SECURITY_PARAM - WGR; i < SECURITY_PARAM; i++) D[i / 8] &= ~(1u << (i % 8)); }

static void prove(uint8_t* proof, uint8_t* check) {
  quicksilver_state qs;
  quicksilver_init_prover(&qs, U, macsP, OWF_NUM_CONSTRAINTS, chal2);
  owf_constraints_prover(&qs, &PK);
  quicksilver_prove(&qs, WITNESS_BITS, proof, check);
}
static void verify_at(uint8_t* check, const uint8_t* D, const uint8_t* proof) {
  block_secpar d; memcpy(&d, D, LB);
  for (size_t i = 0; i < QUICKSILVER_ROWS_PADDED; i++)
    macsV[i] = (i < QUICKSILVER_ROWS && getbit(U, i)) ? block_secpar_xor(macsP[i], d) : macsP[i];
  quicksilver_state qs;
  quicksilver_init_verifier(&qs, macsV, OWF_NUM_CONSTRAINTS, d, chal2);
  owf_constraints_verifier(&qs, &PK);
  quicksilver_verify(&qs, WITNESS_BITS, proof, check);
}
static poly_secpar_vec fmul(poly_secpar_vec a, poly_secpar_vec b) { return poly_2secpar_reduce_secpar(poly_secpar_mul(a, b)); }
static poly_secpar_vec finv(poly_secpar_vec a) {  /* a^(2^lambda - 2) = prod_{i=1}^{lambda-1} a^(2^i) */
  poly_secpar_vec r = poly_secpar_set_low32(1), t = a;
  for (int i = 1; i < SECURITY_PARAM; i++) { t = fmul(t, t); r = fmul(r, t); }
  return r;
}
static poly_secpar_vec ld(const uint8_t* p) { return poly_secpar_load_dup(p); }
static void hex(const char* tag, const uint8_t* p) { printf("%s ", tag); for (int i = 0; i < LB; i++) printf("%02x", p[i]); printf("\n"); }

int main(void) {
  macsP = aligned_alloc(64, QUICKSILVER_ROWS_PADDED * sizeof(block_secpar));
  macsV = aligned_alloc(64, QUICKSILVER_ROWS_PADDED * sizeof(block_secpar));
  printf("GreatWall-%d (w_grind=%d): Delta bits=%d, +w=%d, QS proof=%d B (one coefficient), WITNESS_BITS=%d\n",
         SECURITY_PARAM, WGR, NONZERO_BITS_IN_CHALLENGE_3, NONZERO_BITS_IN_CHALLENGE_3 + WGR, QUICKSILVER_PROOF_BYTES, WITNESS_BITS);

  /* own key pair */
  secret_key sk; uint8_t packed[GREATWALL_SECRET_KEY_BYTES]; int tries = 0;
  do { rnd(packed, sizeof packed); tries++;
       for (int h = 0; h < 2; h++) packed[(h + 1) * GREATWALL_FIELD_BYTES - 1] &= (uint8_t)((1u << (GREATWALL_SECRET_KEY_BITS % 8)) - 1); } while (!faest_unpack_secret_key(&sk, packed) && tries < 1000);
  if (tries >= 1000) { printf("keygen failed\n"); return 2; }
  PK = sk.pk;
  rnd(macsP, QUICKSILVER_ROWS_PADDED * sizeof(block_secpar)); rnd(chal2, sizeof chal2);
  rnd(U, sizeof U); memcpy(U, sk.witness, WITNESS_BITS / 8);       /* honest witness || random mask */

  uint8_t proof[LB], chk[LB], out[LB], D[LB]; int ok = 1;

  /* Control 1 (positive): honest witness -> verifier check equals prover check for every admissible Delta. */
  prove(proof, chk);
  int hon = 0; for (int t = 0; t < 64; t++) { admissible_delta(D); verify_at(out, D, proof); hon += !memcmp(out, chk, LB); }
  printf("control honest witness: identity holds at %d/64 random admissible Delta\n", hon); ok &= (hon == 64);

  /* False witness: a public-key-only prover replaces the witness bits with values it can choose (here random). */
  rnd(U, WITNESS_BITS / 8);
  prove(proof, chk);
  int fk = 0; for (int t = 0; t < 64; t++) { admissible_delta(D); verify_at(out, D, proof); fk += !memcmp(out, chk, LB); }
  printf("control false witness, honest prover output: identity holds at %d/64 random admissible Delta\n", fk); ok &= (fk == 0);

  /* g(Delta) := verifier check with proof = 0. check(Delta, a1) = g(Delta) + a1*Delta (quicksilver.c:120).
   * Plant z1 != z2: a1 = (g(z1)+g(z2))/(z1+z2), b* = g(z1) + a1*z1  (characteristic 2). */
  uint8_t z1[LB], z2[LB], g1[LB], g2[LB], zero[LB] = {0}, a1[LB], bs[LB];
  admissible_delta(z1); admissible_delta(z2);
  verify_at(g1, z1, zero); verify_at(g2, z2, zero);
  poly_secpar_vec A1 = fmul(poly_secpar_add(ld(g1), ld(g2)), finv(poly_secpar_add(ld(z1), ld(z2))));
  poly_secpar_vec B = poly_secpar_add(ld(g1), fmul(A1, ld(z1)));
  poly_secpar_store1(a1, A1); poly_secpar_store1(bs, B);
  verify_at(out, z1, a1); int r1 = !memcmp(out, bs, LB);
  verify_at(out, z2, a1); int r2 = !memcmp(out, bs, LB);
  int other = 0; const int N = NOTHER;
  for (int t = 0; t < N; t++) { admissible_delta(D); verify_at(out, D, a1); other += !memcmp(out, bs, LB); }
  printf("planted (a~, b~*) with false witness: identity holds at z1=%d z2=%d, at %d/%d other random admissible Delta\n",
         r1, r2, other, N);
  ok &= r1 && r2 && other == 0;

  /* Negative control on the planting: one-root plant (proof chosen for z1 only, b* for z1) must not also hit z2. */
  poly_secpar_vec A1n = poly_secpar_add(A1, poly_secpar_set_low32(1));
  uint8_t a1n[LB], bn[LB]; poly_secpar_store1(a1n, A1n); poly_secpar_store1(bn, poly_secpar_add(ld(g1), fmul(A1n, ld(z1))));
  verify_at(out, z1, a1n); int n1 = !memcmp(out, bn, LB);
  verify_at(out, z2, a1n); int n2 = !memcmp(out, bn, LB);
  printf("negative control (perturbed a~, one root): z1=%d z2=%d\n", n1, n2); ok &= n1 && !n2;

  /* samples for the independent degree check: g at 4 Delta values (false witness, proof 0) */
  for (int t = 0; t < 4; t++) { admissible_delta(D); verify_at(out, D, zero); hex("D", D); hex("g", out); }
  printf("RESULT: %s\n", ok ? "two accepting Delta values for a false witness, d=2 (as T3 predicts)" : "UNEXPECTED");
  return ok ? 0 : 1;
}
