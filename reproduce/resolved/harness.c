/* SIGB-04 repro harness: links the SHIPPED ReSolveD-alpha reference fields.c / instances.c / utils.c and the
 * shipped static helpers check_challenge_3 + quicksilver_degree (extracted verbatim from voleith_impl.c by build.sh).
 * Build per set: -DPID=RESOLVED_ALPHA_256S -DBITS=256 -I<set dir>.  Prints only deterministic observables. */
#include <stdio.h>
#include <string.h>
#include "instances.h"
#include "utils.h"
#include "fields.h"
#include "extracted.h"
#define CAT_(a,b) a##b
#define CAT(a,b) CAT_(a,b)
#define FT CAT(CAT(bf,BITS),_t)
#define F(op) CAT(CAT(bf,BITS),_##op)
#define NB (BITS/8)
static unsigned long long s = 0x5149434b53494c56ULL;
static unsigned char rnd8(void){ s ^= s<<13; s ^= s>>7; s ^= s<<17; return (unsigned char)(s>>32); }
static void rbytes(unsigned char* b){ for(int i=0;i<NB;i++) b[i]=rnd8(); }
static void admissible(unsigned char* b, unsigned lam, unsigned w){ rbytes(b); for(unsigned i=lam-w;i<lam;i++) ptr_set_bit(b,i,0); }
/* verifier rule (quicksilver.c verifier_BITS last lines): a0 := qtilde(Delta) + a1*Delta, Delta = load(chall3).
 * For any witness, qtilde(Delta) = E*Delta^2 + e1*Delta + e0 with prover-known coefficients (E = 0 iff witness valid). */
static int accepts(FT E, FT e1, FT e0, FT a1, FT a0, const unsigned char* ch3){
  FT D = F(load)(ch3);
  FT qt = F(add)(F(add)(F(mul)(E, F(mul)(D,D)), F(mul)(e1,D)), e0);
  FT ret = F(add)(qt, F(mul)(a1, D));
  unsigned char x[NB], y[NB]; F(store)(x, ret); F(store)(y, a0); return memcmp(x,y,NB)==0;
}
int main(void){
  const sig_paramset_t* p = sig_get_paramset(PID);
  unsigned lam = p->csp, w = p->POWLevel, deg = quicksilver_degree(p);
  unsigned sumk = p->tau1*p->k + p->tau0*(p->k-1);
  /* (1) which chall3 bit positions the shipped decoder consumes and which the shipped grinding check forces to 0 */
  unsigned dec=0, zero=0, both=0, neither=0;
  for (unsigned j=0;j<lam;j++){
    unsigned char c[NB]; memset(c,0,NB); ptr_set_bit(c,j,1);
    uint16_t dch[64]; memset(dch,0,sizeof dch); decode_all_chall_3(dch,c,p);
    int used=0; for(unsigned i=0;i<p->tau;i++) if(dch[i]) used=1;
    int forced = !check_challenge_3(c, lam-w, lam);
    dec+=used; zero+=forced; both+=used&&forced; neither+=(!used&&!forced);
  }
  printf("%s csp=%u tau=%u w=%u k=%u tau1=%u tau0=%u sum_k=%u | decoded_bits=%u forced_zero=%u overlap=%u free=%u | qs_degree=%u\n",
         sig_get_param_name(PID), lam, p->tau, w, p->k, p->tau1, p->tau0, sumk, dec, zero, both, neither, deg);
  /* (2) planting with the shipped GF(2^BITS) arithmetic */
  unsigned char b[NB]; FT E,e1,e0;
  do { rbytes(b); E = F(load)(b);} while(0);
  rbytes(b); e1=F(load)(b); rbytes(b); e0=F(load)(b);
  unsigned char z1[NB], z2[NB], z3[NB]; admissible(z1,lam,w); admissible(z2,lam,w); admissible(z3,lam,w);
  FT Z1=F(load)(z1), Z2=F(load)(z2);
  FT a1 = F(add)(F(mul)(E, F(add)(Z1,Z2)), e1);          /* E(z1+z2) + e1 (char 2) */
  FT a0 = F(add)(F(mul)(E, F(mul)(Z1,Z2)), e0);          /* E z1 z2 + e0          */
  int pz1 = accepts(E,e1,e0,a1,a0,z1), pz2 = accepts(E,e1,e0,a1,a0,z2), pz3 = accepts(E,e1,e0,a1,a0,z3);
  int okz = check_challenge_3(z1,lam-w,lam) && check_challenge_3(z2,lam-w,lam);
  unsigned long neg=0; for(int t=0;t<200000;t++){ unsigned char r[NB]; admissible(r,lam,w); neg+=accepts(E,e1,e0,a1,a0,r); }
  /* negative control: degree-1 (valid witness, E=0): best planting = 1 root; second planted root fails */
  FT zero0 = F(zero)();
  FT b1 = F(add)(F(mul)(e1, zero0), e1); (void)b1;
  /* choose a1 so that (e1+a1) = 1, a0 = e0 + z1 -> unique root z1 */
  unsigned char one[NB]; memset(one,0,NB); one[0]=1; FT ONE=F(load)(one);
  FT la1 = F(add)(e1, ONE), la0 = F(add)(e0, Z1);
  int l1 = accepts(zero0,e1,e0,la1,la0,z1), l2 = accepts(zero0,e1,e0,la1,la0,z2);
  printf("  plant(shipped GF(2^%u)): root z1 accepted=%d root z2 accepted=%d (both pass shipped check_challenge_3=%d) | unplanted z3=%d | random admissible Delta accepted %lu/200000\n",
         BITS, pz1, pz2, okz, pz3, neg);
  printf("  neg-control degree-1 (E=0): planted z1 accepted=%d, second value z2 accepted=%d\n", l1, l2);
  return 0;
}
