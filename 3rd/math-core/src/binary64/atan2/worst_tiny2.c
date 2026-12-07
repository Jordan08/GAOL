// code using the CORE-MATH binary64 atan2 code

#include <stdio.h>
#include <stdlib.h>
#include <omp.h>
#include <mpfr.h>

#include "atan2.c"

static void
print (double yd, double xd, int p)
{
  mpfr_t x, y, z, t;
  int pz;
  mpfr_init2 (x, 53);
  mpfr_init2 (y, 53);
  mpfr_set_d (x, xd, MPFR_RNDN);
  mpfr_set_d (y, yd, MPFR_RNDN);
  mpfr_init2 (z, 1);
  mpfr_init2 (t, p+1);
  for (pz = 3*p;;pz++) {
    mpfr_set_prec (z, pz);
    mpfr_atan2 (z, y, x, MPFR_RNDN);
    mpfr_set (t, z, MPFR_RNDN);
    if (mpfr_cmp (t, z) != 0)
      break;
  }
  // only print if pz>3p
  if (pz > 3*p)
    mpfr_printf ("p=%d y=%a x=%a z=%Ra [%d]\n", p, yd, xd, z, pz);
  mpfr_clear (z);
  mpfr_clear (t);
  mpfr_clear (x);
  mpfr_clear (y);
}

static void
doit_x (double x, int p)
{
  d64u64 y, z;
  for (uint64_t my = 0; my < 1<<(p-1); my++)
    for (uint64_t e = 0; e <= p+1; e++) {
      y.f = 0.5;
      y.u += my << (53-p);
      y.u -= e << 52;
      z.f = cr_atan2 (y.f, x);
      // check if the 2p-1 bits after the round bit are identical
      // the round bit is bit 52-p in z thus we have to check 2p-1 bits
      // starting at 53-3p
      int s = (53-3*p >= 0) ? 53-3*p : 0;
      z.u >>= s;
      int t = 52-p-s; // bits to test
      uint64_t mask = (1ul<<t)-1;
      z.u &= mask;
      if (z.u == 0 || z.u == mask)
        print (y.f, x, p);
  }
}

static void
doit (int p)
{
#pragma omp parallel for
  for (uint64_t mx = 0; mx < 1<<(p-1); mx++) {
    d64u64 x = {.f = 0.5};
    // in precision p, ulp(x) corresponds to bit 53-p
    x.u += mx << (53-p);
    doit_x (x.f, p);
  }
}

int
main (int argc, char *argv[])
{
  int p = atoi (argv[1]);
  doit (p);
}
