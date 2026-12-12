/* E1F-03 observable: the Galas degree-3 QuickSilver identity has three prover-plantable roots in Delta.
 * Single translation unit: includes the unmodified ngcc/SIG_AlgorithmInstance.c (for keygen and the witness builder).
 * Evaluates ONLY galas_qs_verify at chosen Delta, with Q_j = V_j xor Delta_j*u (what VOLE.Reconstruct yields), and
 * compares its qs_check output with the planted hashed value. No hashing, grinding or signature. */
#include "../ngcc/SIG_AlgorithmInstance.c"
#include <stdio.h>
static uint64_t st = 0x2545F4914F6CDD1DULL;
static uint64_t nxt(void) { st += 0x9e3779b97f4a7c15ULL; uint64_t z = st;
  z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ULL; z = (z ^ (z >> 27)) * 0x94d049bb133111ebULL; return z ^ (z >> 31); }
static void rnd(uint8_t* p, size_t n) { for (size_t i = 0; i < n; i++) p[i] = (uint8_t)nxt(); }
static const galas_paramset_t* PS; static gf_ctx C; static unsigned LAMBDA, LBY, WB, EB, W;
static uint8_t **V, **Q, *U, pkx[64], pky[64], ch2[512];
static void adm(uint8_t* D) { rnd(D, LBY); for (unsigned b = LAMBDA - W; b < LAMBDA; b++) D[b/8] &= (uint8_t)~(1u << (b%8)); }
static int verify_at(uint8_t* chk, const uint8_t* proof, const uint8_t* d, const uint8_t* D) {
  for (unsigned j = 0; j < LAMBDA; j++) for (unsigned b = 0; b < EB; b++) Q[j][b] = V[j][b] ^ (((D[j/8] >> (j%8)) & 1) ? U[b] : 0);
  return galas_qs_verify(chk, proof, Q, d, D, ch2, pkx, pky, PS);
}
typedef gf_limb_t E[GF_LIMBS(512)];
static void ld(E o, const uint8_t* b) { gf_from_bytes(&C, o, b); }
static void mul(E o, const E a, const E b) { gf_mul(&C, o, a, b); }
static void add(E o, const E a, const E b) { gf_add(&C, o, a, b); }
static void det3(E o, E m[3][3]) { /* char 2: det = sum of the 6 products */
  E t, s, acc; gf_zero(&C, acc);
  int p[6][3] = {{0,1,2},{0,2,1},{1,0,2},{1,2,0},{2,0,1},{2,1,0}};
  for (int k = 0; k < 6; k++) { mul(t, m[0][p[k][0]], m[1][p[k][1]]); mul(s, t, m[2][p[k][2]]); add(acc, acc, s); }
  gf_copy(&C, o, acc);
}
int main(void) {
  PS = active_ps(); LAMBDA = PS->p.lambda; LBY = LAMBDA / 8; WB = witness_bytes(LAMBDA); EB = ell_hat_bytes(LAMBDA); W = PS->p.w_grind;
  gf_init(&C, LAMBDA); const galas_owf_params* P = galas_owf_params_for(LAMBDA);
  printf("%s: lambda=%u tau=%u w_grind=%u, d_QS=3, qs_proof=%u bytes\n", GALAS_INSTANCE_NAME, LAMBDA, PS->p.tau, W, qs_proof_bytes(LAMBDA));
  unsigned char pk[128], sk[128]; unsigned long long pl, sl;
  if (sig_keygen(pk, &pl, sk, &sl) != 0) { puts("keygen failed"); return 2; }
  memcpy(pkx, PK_INPUT(pk), LBY); memcpy(pky, PK_OUTPUT(pk, LBY), LBY);
  uint8_t *wreal = calloc(1, WB), *wfake = malloc(WB), *d = malloc(WB), *uw = malloc(EB);
  build_galas_witness(wreal, &C, P, pkx, SK_KEY(sk, LBY));
  rnd(wfake, WB);
  U = malloc(EB); rnd(U, EB); V = malloc(LAMBDA * sizeof(uint8_t*)); Q = malloc(LAMBDA * sizeof(uint8_t*));
  for (unsigned j = 0; j < LAMBDA; j++) { V[j] = malloc(EB); Q[j] = malloc(EB); rnd(V[j], EB); }
  rnd(ch2, challenge2_bytes(LAMBDA));
  uint8_t proof[128], chk_h[64], chk[64], D[64]; int ok = 1;
  /* control 1: honest witness, honest proof -> verifier qs_check equals prover qs_check at every Delta */
  memcpy(uw, U, EB); memcpy(uw, wreal, WB);
  if (galas_qs_prove(proof, chk_h, uw, V, ch2, pkx, pky, PS) != 0) { puts("prove failed"); return 2; }
  for (unsigned i = 0; i < WB; i++) d[i] = wreal[i] ^ U[i];
  int hon = 0; for (int t = 0; t < 32; t++) { adm(D); verify_at(chk, proof, d, D); hon += !memcmp(chk, chk_h, LBY); }
  printf("control honest witness: identity holds at %d/32 random admissible Delta\n", hon); ok &= hon == 32;
  /* false witness (random bytes) */
  for (unsigned i = 0; i < WB; i++) d[i] = wfake[i] ^ U[i];
  int fk = 0; for (int t = 0; t < 32; t++) { adm(D); verify_at(chk, proof, d, D); fk += !memcmp(chk, chk_h, LBY); }
  printf("control false witness with the honest proof: identity holds at %d/32 random Delta\n", fk); ok &= fk == 0;
  /* black-box planting: check(D; p0,p1) = h(D) + p0*alpha(D) + p1*beta(D); solve p0*alpha_i + p1*beta_i + c = h_i, i=1..3 */
  uint8_t z[3][64], one[64] = {1}, zero[128] = {0}, pr[128];
  E M[3][3], H[3], Mx[3][3], dt, di, sol[3];
  for (int i = 0; i < 3; i++) {
    uint8_t h0[64], ha[64], hb[64]; adm(z[i]);
    memset(pr, 0, sizeof pr); verify_at(h0, pr, d, z[i]);
    memset(pr, 0, sizeof pr); memcpy(pr, one, LBY); verify_at(ha, pr, d, z[i]);
    memset(pr, 0, sizeof pr); memcpy(pr + LBY, one, LBY); verify_at(hb, pr, d, z[i]);
    E e0, ea, eb; ld(e0, h0); ld(ea, ha); ld(eb, hb);
    add(M[i][0], ea, e0); add(M[i][1], eb, e0); ld(M[i][2], one); gf_copy(&C, H[i], e0);
  }
  det3(dt, M); if (gf_is_zero(&C, dt)) { puts("singular system"); return 2; } gf_inv(&C, di, dt);
  for (int c = 0; c < 3; c++) {
    for (int r = 0; r < 3; r++) for (int k = 0; k < 3; k++) gf_copy(&C, Mx[r][k], k == c ? H[r] : M[r][k]);
    E dc; det3(dc, Mx); mul(sol[c], dc, di);
  }
  uint8_t cstar[64]; memset(pr, 0, sizeof pr); gf_to_bytes(&C, pr, sol[0]); gf_to_bytes(&C, pr + LBY, sol[1]); gf_to_bytes(&C, cstar, sol[2]);
  int r[3]; for (int i = 0; i < 3; i++) { verify_at(chk, pr, d, z[i]); r[i] = !memcmp(chk, cstar, LBY); }
  printf("planted roots: identity holds at z1=%d z2=%d z3=%d\n", r[0], r[1], r[2]); fflush(stdout);
  int other = 0; const int N = 256;
  for (int t = 0; t < N; t++) { adm(D); verify_at(chk, pr, d, D); other += !memcmp(chk, cstar, LBY); }
  printf("planted (qs_proof, qs_check*) for a false witness: identity holds at z1=%d z2=%d z3=%d, at %d/%d other admissible Delta\n",
         r[0], r[1], r[2], other, N);
  ok &= r[0] && r[1] && r[2] && other == 0;
  printf("RESULT: %s\n", ok ? "three accepting Delta values for a false witness (d=3)" : "UNEXPECTED");
  return ok ? 0 : 1;
}
