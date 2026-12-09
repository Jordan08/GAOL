/*-*-C++-*------------------------------------------------------------------
 * GAOL -- not Just Another Interval Library
 *--------------------------------------------------------------------------
 * Tests of GAOL v5: the bounds of the elementary functions against
 * CORE-MATH itself.
 *
 * GAOL bounds every elementary function with CORE-MATH (gaol/math/gaol_core_math.h),
 * which is correctly rounded in the rounding direction in effect. The tightest
 * bounds of f at a double x are therefore the values CORE-MATH gives in the
 * downward and the upward rounding, which this test computes by setting the
 * direction itself, independently of GAOL:
 *
 *   tightest(f, x) = [ RD(f(x)), RU(f(x)) ]
 *
 * Computing in the upward direction it keeps, GAOL takes RU(f(x)) as the upper
 * bound, and the double below it as the lower one, which is RD(f(x)) unless
 * f(x) is a double: so GAOL's bounds have to enclose the tightest ones, and to
 * be within one double of them below and equal above. Where the operations of
 * the intervals (gaol/core/) give the exact value themselves (log(1) = 0,
 * sin(0) = 0, the bounds of pi/2 at asin(1)...), they are the tightest ones.
 *
 * Each function is tried on the values at the ends of its domain and next to
 * them, on the values GAOL treats apart, on the powers of two and their
 * neighbours, on the subnormals, and on random doubles of every magnitude.
 *
 * First, the test checks the fma() and round() of the C library, which
 * CORE-MATH and GAOL call, against values computed apart: where they are
 * wrong, so are the bounds, whatever the platform. Where the fma() and the
 * round() are those of mingw-w64's own math library (GAOL_MINGW_OWN_MATH), which
 * are wrong, and Cygwin's fma(), GAOL calls gaol_round() of
 * gaol/math/gaol_round.h, and gaol_fma_upward() and gaol_fma() of
 * gaol/math/gaol_fma.h where the build has no fused multiply-add instruction
 * (GAOL_SOFT_FMA; gaol_fma_upward() in CORE-MATH and in the operations of GAOL,
 * which compute upward, gaol_fma() for gaol::gaol_fma()), which the test
 * checks there, and on every platform, apart from the C library. Where that
 * library's fma() is mingw-w64's own on a 64-bit ARM processor, which GAOL does
 * not replace with a function of its own (it is the instruction fmadd, which
 * the objects of the library show: .github/scripts/check-arm64-fma.sh), the
 * test calls it as a function and compares it with the exact values of
 * tests/fma_values.py in the four directions.
 *--------------------------------------------------------------------------
 * Copyright (c) 2026 ENSTA, France
 *
 * By: Jordan NININ (created 2026-09-20)
 *--------------------------------------------------------------------------
 * GAOL is a software distributed WITHOUT ANY WARRANTY. Read the associated
 * COPYING.LIB file for information.
 *--------------------------------------------------------------------------*/

#include "gaol_tests.h"
#include "gaol/math/gaol_core_math.h"
#include "gaol/math/gaol_ldexp.h"
#include "gaol/math/gaol_fma.h"
#include "gaol/math/gaol_round.h"

#include "fma_values.h"

#include <climits>
#include <cstring>
#include <functional>
#include <random>

// The control register of the SSE instructions, where flush-to-zero is set
#if defined(__SSE2__) || defined(_M_X64) || (defined(_M_IX86_FP) && _M_IX86_FP >= 2)
#  include <xmmintrin.h>
#  define GAOL_TESTS_HAVE_MXCSR 1
#endif

// FPSR and FPCR of 64-bit ARM processors, read and written directly: the
// exception flags are in the first, the controls in the second. The functions
// of <fenv.h> of mingw-w64 from before March 2025 take FPCR for both
// (gaol/math/gaol_core_math_port.h), which is why the flags of CORE-MATH are
// read here in FPSR (GAOL v5)
#if (defined(__aarch64__) && (defined(__GNUC__) || defined(__clang__))) || GAOL_TESTS_FPCR_MSVC
#  define GAOL_TESTS_HAVE_FPSR 1
#endif

/*
  What the sources of CORE-MATH get for __builtin_round() from
  gaol/math/gaol_core_math_port.h, which they take with `-include`, and these
  tests do not: the same lines, so that the tests below call it as the sources
  do, with the same GAOL_MINGW_OWN_MATH, which gaol/gaol_mingw_own_math.h
  defines once for the header and for gaol/gaol_config.h. Visual C++ has no
  __builtin_round() (the header gives it round()).
*/
#if GAOL_MINGW_OWN_MATH
#include "gaol/math/gaol_round.h"
#define __builtin_round(x) gaol_round(x)
#endif /* mingw-w64 whose round() is its own */

/*
  The same for __builtin_fma(), where the library's fma() is wrong and the
  build has no instruction, or where GAOL_FMA_FORCE_SOFTWARE says so: the
  test is that of GAOL_SOFT_FMA (gaol/gaol_config.h), which the C sources do not
  include and this one repeats (with the same GAOL_MINGW_OWN_MATH), the next
  lines checking that this copy agrees with GAOL_SOFT_FMA. They do not read the
  header: a change made there alone goes unseen by these tests (see
  gaol/gaol_config.h), and is to be made here too, as for __builtin_round()
  above.
*/
#if (defined(GAOL_FMA_FORCE_SOFTWARE) && GAOL_FMA_FORCE_SOFTWARE \
     && (!defined(_MSC_VER) || defined(__clang__))) \
    || ((GAOL_MINGW_OWN_MATH || defined(__CYGWIN__)) && !defined(__FMA__) \
        && (defined(__x86_64__) || defined(__i386__))) \
    || ((defined(__i386__) || defined(_M_IX86)) && !defined(__x86_64__) \
        && !defined(__SSE2_MATH__) && !(defined(_M_IX86_FP) && _M_IX86_FP >= 2))
#define GAOL_TESTS_PORT_HAS_SOFT_FMA 1
#define __builtin_fma(x, y, z) gaol_fma_upward((x), (y), (z))
#else
#define GAOL_TESTS_PORT_HAS_SOFT_FMA 0
#endif /* a library whose fma() is wrong, and no instruction */

#if GAOL_TESTS_PORT_HAS_SOFT_FMA != GAOL_SOFT_FMA
#  error "the test of the __builtin_fma() of gaol/math/gaol_core_math_port.h is not the one of GAOL_SOFT_FMA in gaol/gaol_config.h"
#endif

// An expression as the text it expands to
#define GAOL_TEST_TEXT_OF_2(x) #x
#define GAOL_TEST_TEXT_OF(x) GAOL_TEST_TEXT_OF_2(x)

// Where fma_reference() (tests/gaol_tests.h) is a reference for gaol_fma(): the
// instruction, or the C library's where that is right, with GAOL_SOFT_FMA or
// without it (GAOL_FMA_FORCE_SOFTWARE, on a machine that has the instruction or
// a library that is right), and not where the build has neither
#if defined(__FMA__) || defined(__ARM_FEATURE_FMA) || defined(__aarch64__) \
    || !(GAOL_MINGW_OWN_MATH || defined(__CYGWIN__))
#  define GAOL_TESTS_FMA_IS_TRUSTED 1
#else
#  define GAOL_TESTS_FMA_IS_TRUSTED 0
#endif

// Where the test calls the fma() of the C library as a function and checks it
// against the exact values of tests/fma_values.py: the toolchains whose own
// math library has an fma() that GAOL does not replace, mingw-w64 before version
// 12 for 64-bit ARM (the instruction fmadd, which is what __builtin_fma() is
// there, and what std::fma calls without optimization). Defining
// GAOL_TESTS_CHECK_LIBRARY_FMA to 1 asks for the test anywhere, which is how it
// is shown to fail on an fma() that is not fused (GAOL v5)
#if !defined(GAOL_TESTS_CHECK_LIBRARY_FMA)
#  if GAOL_MINGW_OWN_MATH && !defined(__x86_64__) && !defined(__i386__)
#    define GAOL_TESTS_CHECK_LIBRARY_FMA 1
#  else
#    define GAOL_TESTS_CHECK_LIBRARY_FMA 0
#  endif
#endif

using namespace gaol;
using namespace gaol_tests;

namespace
{
  // The number of doubles from a to b, saturated
  int doubles_between(double a, double b)
  {
    if (a == b) {
      return 0;
    }
    int n = 0;
    double x = a;
    while (x < b && n < 1000) {
      x = next_float(x);
      ++n;
    }
    return n;
  }

  std::string show(double x)
  {
    char b[64];
    std::snprintf(b, sizeof b, "%a", x);
    return b;
  }

  // The values every function is tried on
  std::vector<double> arguments()
  {
    std::vector<double> v;
    const double specials[] = {
      0.0, -0.0, 1.0, -1.0, 2.0, -2.0, 0.5, -0.5, 3.0, 10.0, 100.0,
      0x1p-1074, -0x1p-1074, 0x1p-1022, 0x0.fffffffffffffp-1022, // subnormals
      0x1.fffffffffffffp+1023, -0x1.fffffffffffffp+1023,         // MAX
      0x1.921fb54442d18p+0, 0x1.921fb54442d19p+0,                // around pi/2
      0x1.5bf0a8b145769p+1, 0x1.2cd9fc44eb982p+0,                // e, ...
      0x1p+52, 0x1p+53, 0x1p-52, 0x1p-53, 4503599627370495.0,    // 2^52 - 1
      20.0, -20.0, 711.0, -711.0, 710.0, 0x1.62e42fefa39efp+9,
    };
    for (double d : specials) {
      v.push_back(d);
    }
    // the powers of two and their neighbours, over the whole range
    for (int k = -1070; k <= 1020; k += 7) {
      const double p = std::ldexp(1.0, k);
      v.push_back(p);
      v.push_back(next_float(p));
      v.push_back(previous_float(p));
      v.push_back(-p);
    }
    // random doubles of every magnitude
    std::mt19937_64 gen(20260920u);
    for (int i = 0; i < 4000; ++i) {
      const uint64_t u = gen();
      double x;
      std::memcpy(&x, &u, sizeof x);
      if (std::isfinite(x)) {
        v.push_back(x);
      }
    }
    // random doubles of moderate magnitude, where the functions are usually used
    for (int i = 0; i < 4000; ++i) {
      const double x = (double)(int64_t)(gen() % 2000001 - 1000000) / 1000.0;
      v.push_back(x);
    }
    return v;
  }

  // The tightest bounds of f at x: CORE-MATH in the two directed roundings,
  // computed apart from GAOL
  void tightest(double (*f)(double), double x, double& lo, double& hi)
  {
#if GAOL_SOFT_FMA
    // CORE-MATH computes with gaol_fma_upward() there, which is right in the
    // upward direction only (the one GAOL calls it in): the downward value is
    // not computed, lo is hi, and compare() checks the lower bound with that
    std::fesetround(FE_UPWARD);
    hi = f(x);
    lo = hi;
#else
    std::fesetround(FE_DOWNWARD);
    lo = f(x);
    std::fesetround(FE_UPWARD);
    hi = f(x);
#endif
  }

  /*
    CORE-MATH, where GAOL_SOFT_FMA says that the build computes the fma() itself,
    computes with gaol_fma_upward(), which is right in the upward direction alone,
    the one GAOL runs in and the only one GAOL calls CORE-MATH in. The tests that
    call it in another direction (the four roundings of the hard cases, the
    exception flags, the lower bound as the value rounded downward) do not run
    there, or compare the lower bound with the value rounded upward, which it is
    or is the double below: the builds with the instruction, or a library fma()
    that is right, run them all, and gaol_fma() is checked in the four directions
    above.
  */
  inline bool direction_is_usable(int fenv_direction)
  {
    return GAOL_SOFT_FMA == 0 || fenv_direction == FE_UPWARD;
  }

  // f(x) rounded downward by CORE-MATH, or where it cannot be (see above) rounded upward, which the lower bound
  // GAOL gives is or is the double below (lower_is())
  double cm_down(double (*f)(double), double x)
  {
#if GAOL_SOFT_FMA
    std::fesetround(FE_UPWARD);
    return f(x);
#else
    std::fesetround(FE_DOWNWARD);
    const double v = f(x);
    std::fesetround(FE_UPWARD);
    return v;
#endif
  }

  // Whether the lower bound got is the one CORE-MATH gives rounded downward, lo, or where that is rounded
  // upward (cm_down()), lo or the double below it
  bool lower_is(double got, double lo)
  {
#if GAOL_SOFT_FMA
    return got == lo || got == previous_float(lo);
#else
    return got == lo;
#endif
  }

  /* GAOL's bounds of an interval [x,x] against the tightest ones. A bound that
     is not finite, and an empty result, are left to the tests of
     tests/elementary.cpp: here only the values inside the domain are compared. */
  void compare(const std::string& name, double (*cr)(double),
               const std::function<interval(const interval&)>& gaol_f,
               const std::vector<double>& values)
  {
    for (double x : values) {
      double lo, hi;
      tightest(cr, x, lo, hi);
      std::fesetround(FE_UPWARD);
      if (!std::isfinite(lo) || !std::isfinite(hi)) {
        continue; // outside the domain, or an infinite value
      }
      const interval got = evaluate(name, [&] { return gaol_f(interval(x, x)); },
                                    [&] { return name + "(" + show(x) + ")"; });
      if (got.is_empty()) {
        check(name + ": not empty inside the domain", false,
              [&] { return name + "(" + show(x) + ")"; });
        continue;
      }
#if GAOL_SOFT_FMA
      /* Only the upper bound is CORE-MATH's, in the upward direction: it is
         the upper bound of GAOL, and the lower one is it, or the double below
         it, which the builds with the instruction check against the value
         rounded downward. */
      check(name + ": the upper bound is the value rounded upward, the lower one is it or the double below",
            got.right() == hi && (got.left() == hi || got.left() == previous_float(hi)),
            [&] {
              return name + "(" + show(x) + ") = [" + show(got.left()) + ", " + show(got.right())
                   + "] with the value rounded upward " + show(hi);
            });
#else
      check(name + ": encloses the tightest bounds",
            got.left() <= lo && got.right() >= hi,
            [&] {
              return name + "(" + show(x) + ") = [" + show(got.left()) + ", " + show(got.right())
                   + "] rather than [" + show(lo) + ", " + show(hi) + "]";
            });
      /* The upper bound is the value rounded upward, and the lower one the
         double below the value rounded upward: at most one double below the
         tightest lower bound, and never below more. */
      check_distance(name, doubles_between(got.left(), lo), 1,
                     [&] {
                       return name + "(" + show(x) + ") = [" + show(got.left()) + ", ...] rather than ["
                            + show(lo) + ", ...]";
                     });
      check_distance(name, doubles_between(hi, got.right()), 0,
                     [&] {
                       return name + "(" + show(x) + ") = [..., " + show(got.right()) + "] rather than [..., "
                            + show(hi) + "]";
                     });
#endif
    }
  }

  struct Known { double x, value; };

  // The nearest integer, halfway values away from zero, written out, with what
  // a wrong round() gets wrong: the value expected (GAOL v5)
  const Known known_rounds[] = {
    {0x1.fffffffffffffp-2, 0.0}, {-0x1.fffffffffffffp-2, -0.0},
    {0.5, 1.0}, {-0.5, -1.0}, {0x1.0000000000001p-1, 1.0}, {-0x1.0000000000001p-1, -1.0},
    {0.3, 0.0}, {-0.3, -0.0}, {0x1.fffffffffffffp-1, 1.0}, {-0x1.fffffffffffffp-1, -1.0},
    {0.0, 0.0}, {-0.0, -0.0}, {0x1p-1074, 0.0}, {-0x1p-1074, -0.0},
    {0x0.fffffffffffffp-1022, 0.0}, {-0x0.fffffffffffffp-1022, -0.0},
    {1.0, 1.0}, {-1.0, -1.0}, {0x1.fffffffffffffp+0, 2.0}, {0x1.0000000000001p+0, 1.0},
    {1.5, 2.0}, {-1.5, -2.0}, {0x1.7ffffffffffffp+0, 1.0}, {-0x1.7ffffffffffffp+0, -1.0},
    {2.5, 3.0}, {-2.5, -3.0}, {3.5, 4.0}, {-3.5, -4.0}, {0.5 + 0x1p+10, 0x1p+10 + 1.0},
    {0x1p+51 + 0.5, 0x1p+51 + 1.0}, {-(0x1p+51 + 0.5), -(0x1p+51 + 1.0)},
    {0x1p+51, 0x1p+51}, {0x1.fffffffffffffp+51, 0x1p+52}, // 2^52 - 1/2
    {-0x1.fffffffffffffp+51, -0x1p+52},
    {0x1p+52, 0x1p+52}, {0x1p+52 + 1.0, 0x1p+52 + 1.0}, {0x1p+53, 0x1p+53},
    {0x1.fffffffffffffp+1023, 0x1.fffffffffffffp+1023},
    {-0x1.fffffffffffffp+1023, -0x1.fffffffffffffp+1023},
    {GAOL_INFINITY, GAOL_INFINITY}, {-GAOL_INFINITY, -GAOL_INFINITY},
  };

  // round(x) as GAOL computes it: gaol_round() where the round() of the C library
  // is mingw-w64's own and wrong, that of the C library elsewhere (GAOL v5)
  double round_as_gaol(double x)
  {
#if GAOL_MINGW_OWN_MATH
    return gaol_round(x);
#else
    return std::round(x);
#endif
  }

  /*
    The fma() and round() of the C library, which CORE-MATH and GAOL call.

    CORE-MATH computes with __builtin_fma(), one instruction where the
    compiler has the fused multiply-add instructions (GAOL_FMA) and a call to
    fma() otherwise, as fma_once() is in the exact products of
    gaol/core/gaol_interval_core.cpp: the functions and the bounds are right only if
    that fma() is correctly rounded, in the four rounding directions. The test
    calls __builtin_fma() too (fma_as_gaol(), tests/gaol_tests.h), so that it
    checks the instruction where there is one. round() is
    roundTiesToAway (round_ties_to_away() of gaol/core/gaol_interval_core.h, and pow of
    CORE-MATH), which does not depend on the rounding direction.

    round() is the one GAOL calls: that of the C library, and gaol_round() where
    the C library's is mingw-w64's own (GAOL_MINGW_OWN_MATH, which
    round_as_gaol() follows), the one the next function checks apart.

    The fma() of mingw-w64's own math library (see gaol/gaol_config.h) adds
    the products of the halves of x and y to z with four roundings. That of
    mingw-w64 11 for x86-64, under wine, got wrong the three error-free
    products fma(a, b, -a*b) below, on which double-double arithmetic is
    built, the next two triples in every direction, and x + x*2^-54, what
    cr_tan() gives for a tiny x, rounded upward to two doubles above x (the
    MinGW-w64 GCC 11 to 13 of Chocolatey gave wrong bounds so); its round() of
    +-0x1.fffffffffffffp-2 was +-1 in every direction but upward. The fma()
    of mingw-w64 11 for 32-bit x86, computed in extended precision, passes
    these checks, though not correctly rounded everywhere (see
    gaol/gaol_config.h), and so does its round(). The expected values were
    computed with exact rational arithmetic, and checked with mpmath.
  */
  void c_library_fma_and_round()
  {
    const int directions[] = {FE_TONEAREST, FE_UPWARD, FE_DOWNWARD, FE_TOWARDZERO};
    const char* const names[] = {"to nearest", "upward", "downward", "toward zero"};

    struct Triple { double a, b, c; double rounded[4]; }; // in the order of directions
    const Triple triples[] = {
      {0x1.eb7817f86ead9p+10, -0x1.69a347dd2966bp+16, 0x1.5b22e89dbe07ap+27,
       {0x1.f617413fd629ap-27, 0x1.f617413fd629ap-27, 0x1.f617413fd629ap-27, 0x1.f617413fd629ap-27}},
      {-0x1.541e25d0dba6bp+12, 0x1.b7bb54e687499p+0, 0x1.241c4ad579bbbp+13,
       {-0x1.c4af65649cbe6p-41, -0x1.c4af65649cbe6p-41, -0x1.c4af65649cbe6p-41, -0x1.c4af65649cbe6p-41}},
      {-0x1.12a265e560f2bp-14, -0x1.fb5204d248917p+18, -0x1.101fce7f05914p+5,
       {0x1.d89f131cabfbap-49, 0x1.d89f131cabfbap-49, 0x1.d89f131cabfbap-49, 0x1.d89f131cabfbap-49}},
      {-0x1.5db89d6bd603fp+1, -0x1.c75e3f76eee27p+3, 0x1.cb29218b1d2c3p-19,
       {0x1.3709f1eed8b4ep+5, 0x1.3709f1eed8b4ep+5, 0x1.3709f1eed8b4dp+5, 0x1.3709f1eed8b4dp+5}},
      {-0x1.4c7fec7446f29p+0, 0x1.debe6f4813504p-10, -0x1.741bfc46048bep-40,
       {-0x1.36e71980bfe61p-9, -0x1.36e71980bfe61p-9, -0x1.36e71980bfe62p-9, -0x1.36e71980bfe61p-9}},
      {0x1.56e1fc2f8f359p-997, 0x1p-54, 0x1.56e1fc2f8f359p-997,
       {0x1.56e1fc2f8f359p-997, 0x1.56e1fc2f8f35ap-997, 0x1.56e1fc2f8f359p-997, 0x1.56e1fc2f8f359p-997}},
    };
    for (const Triple& t : triples) {
      for (int d = 0; d < 4; ++d) {
        // read at run time, so that the compiler does not compute the fma, and
        // kept by rnd_keep() before the direction changes back (see
        // tests/arithmetic.cpp)
        volatile double a = t.a, b = t.b, c = t.c;
        std::fesetround(directions[d]);
        const double got = gaol_core::rnd_keep(fma_as_gaol(a, b, c));
        std::fesetround(FE_UPWARD);
        check("the fma() of the C library: correctly rounded", got == t.rounded[d],
              [&] {
                return "fma(" + show(t.a) + ", " + show(t.b) + ", " + show(t.c) + ") rounded "
                     + names[d] + " = " + show(got) + " rather than " + show(t.rounded[d]);
              });
      }
    }

    struct Rounded { double x, value; };
    const Rounded values[] = {
      {0x1.fffffffffffffp-2, 0.0}, {-0x1.fffffffffffffp-2, -0.0},
      {0.5, 1.0}, {-0.5, -1.0}, {2.5, 3.0}, {-2.5, -3.0},
      {0x1.fffffffffffffp+51, 0x1p+52}, // 2^52 - 1/2
    };
    for (const Rounded& v : values) {
      for (int d = 0; d < 4; ++d) {
        volatile double x = v.x;
        std::fesetround(directions[d]);
        const double got = gaol_core::rnd_keep(round_as_gaol(x));
        std::fesetround(FE_UPWARD);
        check("the round() of the C library: the same in every rounding direction", got == v.value,
              [&] {
                return "round(" + show(v.x) + ") rounding " + names[d] + " = " + show(got)
                     + " rather than " + show(v.value);
              });
      }
    }
  }

  bool same_bits(double a, double b)
  {
    return std::memcmp(&a, &b, sizeof a) == 0;
  }

  /*
    gaol_round() of gaol/math/gaol_round.h, which GAOL calls where the round()
    of the C library is that of mingw-w64 (GAOL_MINGW_OWN_MATH): the nearest
    integer, halfway values away from zero, exactly, and the sign of a zero
    kept, whatever the rounding direction. It is checked on every platform, with
    the doubles round() of mingw-w64 gets wrong, 0x1.fffffffffffffp-2 and its
    opposite (1 or -1 rather than 0 or -0 in every direction but upward), the
    halfway values, the doubles next to them and to the integers, the subnormal
    numbers, the limit of 2^52 where every double is an integer, the infinities
    and the NaN, then at random doubles of every magnitude and at random
    multiples of 1/2 and of their neighbours, against reference_round_away().
  */
  void gaol_round_of_the_bits()
  {
    const int directions[] = {FE_TONEAREST, FE_UPWARD, FE_DOWNWARD, FE_TOWARDZERO};
    const char* const names[] = {"to nearest", "upward", "downward", "toward zero"};

    for (const Known& k : known_rounds) {
      for (int d = 0; d < 4; ++d) {
        volatile double x = k.x;
        std::fesetround(directions[d]);
        const double got = gaol_core::rnd_keep(gaol_round(x));
        std::fesetround(FE_UPWARD);
        check("gaol_round(): the nearest integer, halfway values away from zero",
              same_bits(got, k.value),
              [&] {
                return "gaol_round(" + show(k.x) + ") rounding " + names[d] + " = " + show(got)
                     + " rather than " + show(k.value);
              });
      }
    }
    {
      volatile double nan_value = GAOL_NAN;
      const double got = gaol_round(nan_value);
      check("gaol_round(): a NaN stays one", got != got, [] { return std::string("gaol_round(NaN)"); });
    }

    // against the reference: every double next to a halfway value or to an
    // integer of the first magnitudes, then random ones
    std::vector<double> v;
    for (int k = -4000; k <= 4000; ++k) {
      const double h = k / 2.0;
      v.push_back(h);
      v.push_back(previous_float(h));
      v.push_back(next_float(h));
    }
    for (int e = -1074; e <= 1023; ++e) { // each power of two and the doubles around it
      const double p = std::ldexp(1.0, e);
      v.push_back(p);
      v.push_back(-p);
      v.push_back(previous_float(p));
      v.push_back(-previous_float(p));
      v.push_back(next_float(p));
      v.push_back(-next_float(p));
    }
    std::mt19937_64 gen(20261118u);
    for (int i = 0; i < 200000; ++i) {
      const std::uint64_t u = gen();
      double x;
      std::memcpy(&x, &u, sizeof x);
      if (std::isfinite(x)) {
        v.push_back(x);
      }
    }
    for (int i = 0; i < 200000; ++i) {
      // a multiple of 2^-k below 2^52, a halfway value for k = 1 and often one
      // double next to it
      const int k = static_cast<int>(gen() % 4);
      const double x = static_cast<double>(static_cast<std::int64_t>(gen() % 2000001) - 1000000)
                     / static_cast<double>(1 << k);
      v.push_back(x);
      v.push_back(next_float(x));
    }
    std::size_t index = 0;
    for (double x : v) {
      // the four directions at one argument in 50, and the direction in effect at the others
      const bool all = (index++ % 50) == 0;
      for (int d = 0; d < (all ? 4 : 1); ++d) {
        volatile double xv = x;
        std::fesetround(directions[d]);
        const double got = gaol_core::rnd_keep(gaol_round(xv));
        std::fesetround(FE_UPWARD);
        const double want = reference_round_away(x);
        check("gaol_round(): the nearest integer, as the reference, whatever the direction",
              same_bits(got, want),
              [&] {
                return "gaol_round(" + show(x) + ") rounding " + names[d] + " = " + show(got)
                     + " rather than " + show(want);
              });
      }
    }
  }

  // __builtin_round(x) as the sources of CORE-MATH call it: the builtin of the
  // compiler, and gaol_round() where gaol/math/gaol_core_math_port.h replaces
  // it (the copy of its lines, the macro defined at the top of this file).
  // Visual C++ has no such builtin: the header gives it round()
  double core_math_round(double x)
  {
#if defined(__GNUC__) || defined(__clang__)
    return __builtin_round(x);
#else
    return std::round(x);
#endif
  }

  /*
    The __builtin_round() of the sources of CORE-MATH, with the copy of the
    lines of gaol/math/gaol_core_math_port.h that replace it where the round()
    of the C library is that of mingw-w64 (GAOL v5), which the check of the
    expansion below compares with GAOL_MINGW_OWN_MATH, and not the header
    itself. The sources call it in two ways.
    The roundeven_finite() of thirteen of them (exp.c, sin.c...), where the
    processor has neither AVX nor SSE4.1 nor ARMv8, takes round(x) for any x
    and corrects the halfway values: the test calls it at the values where a
    wrong round() fails, the doubles next to 1/2, and at those of the table
    above, whatever the rounding direction. pow.c calls it once, in the
    exactness test of the powers: for an odd integer m, s = round(sqrt(m)),
    and m is a square if s * s == m: the test calls it so, at the odd squares
    and at the odd integers two from them, which are no squares, whatever the
    rounding direction (m < 2^53, where s * s is exact); there the argument is
    at least 1 and a wrong round() is exact.
  */
  void builtin_round_of_core_math()
  {
    const int directions[] = {FE_TONEAREST, FE_UPWARD, FE_DOWNWARD, FE_TOWARDZERO};
    const char* const names[] = {"to nearest", "upward", "downward", "toward zero"};

    // the macro is gaol_round() exactly where GAOL_MINGW_OWN_MATH says so: what
    // __builtin_round(0.5) expands to, written as text
    const std::string expansion = GAOL_TEST_TEXT_OF(__builtin_round(0.5));
    check("__builtin_round(): gaol_round() where GAOL_MINGW_OWN_MATH is 1, and only there",
          (GAOL_MINGW_OWN_MATH != 0) == (expansion.compare(0, 10, "gaol_round") == 0),
          [&] { return "__builtin_round(0.5) expands to " + expansion; });

    for (const Known& k : known_rounds) {
      for (int d = 0; d < 4; ++d) {
        volatile double x = k.x;
        std::fesetround(directions[d]);
        const double got = gaol_core::rnd_keep(core_math_round(x));
        std::fesetround(FE_UPWARD);
        check("__builtin_round(): the nearest integer, halfway values away from zero",
              std::memcmp(&got, &k.value, sizeof got) == 0,
              [&] {
                return "__builtin_round(" + show(k.x) + ") rounding " + names[d] + " = " + show(got)
                     + " rather than " + show(k.value);
              });
      }
    }

    // the exactness test of pow.c
    std::vector<std::uint64_t> roots;
    for (std::uint64_t k = 1; k < 4000; k += 2) {
      roots.push_back(k);
    }
    std::mt19937_64 gen(20261118u);
    for (int i = 0; i < 4000; ++i) {
      roots.push_back((gen() % 94906265u) | 1u); // odd, below 2^26.5: k * k < 2^53
    }
    for (std::uint64_t k : roots) {
      const std::uint64_t squares[] = {k * k, k * k + 2, k * k - 2}; // odd; the last two are no squares
      for (int c = 0; c < 3; ++c) {
        if (c == 2 && k < 3) {
          continue; // 1 - 2 is no integer of the set
        }
        const std::uint64_t m = squares[c];
        for (int d = 0; d < 4; ++d) {
          volatile double dm = static_cast<double>(m);
          std::fesetround(directions[d]);
          const double s = gaol_core::rnd_keep(core_math_round(std::sqrt(dm)));
          std::fesetround(FE_UPWARD);
          const bool is_square = (s * s == static_cast<double>(m));
          check("__builtin_round(): the exactness test of pow.c, whatever the direction",
                is_square == (c == 0),
                [&] {
                  return "m = " + std::to_string(m) + ", s = " + show(s) + " rounding " + names[d];
                });
        }
      }
    }
  }

  /*
    The error of the product a*b, p being a*b rounded to nearest: a*b - p, which
    is a double. Computed by the splitting of Veltkamp and the products of the
    halves of Dekker, in doubles rounded to nearest, with no fma and no
    overflow or underflow (the factors are between 2^-300 and 2^300): the exact
    value of fma(a, b, -p), which gaol_fma() has to give in every direction.
  */
  double product_error(double a, double b, double p)
  {
    const double ta = 134217729.0 * a; // 2^27 + 1
    const double ah = ta - (ta - a);
    const double al = a - ah;
    const double tb = 134217729.0 * b;
    const double bh = tb - (tb - b);
    const double bl = b - bh;
    return ((ah * bh - p) + ah * bl + al * bh) + al * bl;
  }

  // A double of exponent e in [lo, hi], random sign and significand: a normal
  // one from -1022 to 1023, and below a subnormal one in [2^e, 2^(e+1)), of
  // e + 1075 significant bits, down to 2^-1074 (GAOL v5: the biased exponent of
  // an e below -1023 spilled into the sign, and -1074 to -1040 gave negative
  // doubles of exponent 974 to 1008)
  double random_double(std::mt19937_64& gen, int lo, int hi)
  {
    if (lo < -1074 || hi > 1023 || lo > hi) {
      std::fprintf(stderr, "random_double: the exponents from %d to %d are not within -1074 to 1023\n", lo, hi);
      std::abort();
    }
    // The exponent, the sign, then the significand, drawn one at a time: the
    // order in which the operands of an expression are evaluated is
    // unspecified, so that two calls of gen() in one could draw other doubles
    // with another compiler (GCC 15, Clang 18 and 21 took the sign first)
    const int exponent = lo + static_cast<int>(gen() % static_cast<std::uint64_t>(hi - lo + 1));
    const std::uint64_t sign = gen() & 1;
    std::uint64_t u;
    if (exponent >= -1022) {
      const std::uint64_t e = static_cast<std::uint64_t>(exponent + 1023);
      u = (sign << 63) | (e << 52) | (gen() & 0x000fffffffffffffull);
    } else {
      const std::uint64_t top = static_cast<std::uint64_t>(1) << (exponent + 1074);
      u = (sign << 63) | top | (gen() & (top - 1));
    }
    double x;
    std::memcpy(&x, &u, sizeof x);
    return x;
  }

  // a, up to a few units of its last place away, in either direction
  [[maybe_unused]] double near_double(std::mt19937_64& gen, double a)
  {
    double x = a;
    for (int k = static_cast<int>(gen() % 4); k > 0; --k) {
      x = (gen() & 1) ? next_float(x) : previous_float(x);
    }
    return x;
  }

  const int fma_in_effect[] = {FE_TONEAREST, FE_UPWARD, FE_DOWNWARD, FE_TOWARDZERO};
  const int fma_directed[] = {GAOL_FMA_TO_NEAREST, GAOL_FMA_UPWARD, GAOL_FMA_DOWNWARD, GAOL_FMA_TOWARD_ZERO};
  const char* const fma_names[] = {"to nearest", "upward", "downward", "toward zero"};

  // gaol_fma() in the direction in effect d, and gaol_fma_directed() in the direction d
  // given, of a*b + c, compared with the value expected (the same bits: a zero
  // has its sign, a NaN is compared with the NaN of the expectation)
  void check_gaol_fma(const std::string& what, double a, double b, double c, int d, double want)
  {
    const bool nan = want != want;
    const double given = gaol_fma_directed(a, b, c, fma_directed[d]);
    check(what + ": in the direction given",
          nan ? given != given : same_bits(given, want),
          [&] {
            return "gaol_fma_directed(" + show(a) + ", " + show(b) + ", " + show(c) + ") rounding "
                 + fma_names[d] + " = " + show(given) + " rather than " + show(want);
          });
    // read at run time, as the fma of the C library above
    volatile double va = a, vb = b, vc = c;
    std::fesetround(fma_in_effect[d]);
    const double got = gaol_core::rnd_keep(::gaol_fma(va, vb, vc));
    std::fesetround(FE_UPWARD);
    check(what + ": in the direction in effect",
          nan ? got != got : same_bits(got, want),
          [&] {
            return "gaol_fma(" + show(a) + ", " + show(b) + ", " + show(c) + ") rounding "
                 + fma_names[d] + " = " + show(got) + " rather than " + show(want);
          });
  }

#if GAOL_TESTS_CHECK_LIBRARY_FMA
  /*
    The fma() of the C library, called as a function, against the exact values
    of tests/fma_values.py (a*b + c rounded once, in each of the four
    directions): where it is the fused multiply-add instruction it gives
    them all, and where it computes a product and then a sum, each rounded, as
    the fma() of mingw-w64 does for 32-bit ARM and x86, it fails the error-free
    products, the halfway cases and the cancellations. The function is read
    through a pointer at run time, so that the compiler can neither replace the
    call with the instruction, as it does for __builtin_fma() and for std::fma
    with optimization, nor compute the value: it is the fma() that std::fma calls
    without optimization, and that code linked with GAOL may call.
  */
  void c_library_fma_function()
  {
    double (*volatile library_fma)(double, double, double) =
      static_cast<double (*)(double, double, double)>(std::fma);
    for (const FmaValue& t : fma_values) {
      for (int d = 0; d < 4; ++d) {
        volatile double a = t.a, b = t.b, c = t.c;
        std::fesetround(fma_in_effect[d]);
        const double got = gaol_core::rnd_keep(library_fma(a, b, c));
        std::fesetround(FE_UPWARD);
        const bool nan = t.rounded[d] != t.rounded[d];
        check("the fma() of the C library, called as a function: the exact value in the direction in effect",
              nan ? got != got : same_bits(got, t.rounded[d]),
              [&] {
                return "fma(" + show(t.a) + ", " + show(t.b) + ", " + show(t.c) + ") rounding "
                     + fma_names[d] + " = " + show(got) + " rather than " + show(t.rounded[d]);
              });
      }
    }
  }
#endif

  /*
    gaol_fma() of gaol/math/gaol_fma.h, which gaol::gaol_fma() calls where the
    fma() of the C library is wrong and the build has no fused multiply-add
    instruction (GAOL_SOFT_FMA of gaol/gaol_config.h), the operations of GAOL
    and CORE-MATH calling gaol_fma_upward(): a*b + c rounded once, in the four
    rounding directions, with integers. It is checked on every platform,
    whether GAOL calls it or not, and apart from the C library:

    - against the triples of tests/fma_values.py, whose results are
      computed exactly with rational numbers: products and sums that cancel, the
      error of a product, halfway cases of both parities and the doubles next
      to them, a product far below c and above it at every distance, the
      subnormal range, the edge of the overflow;
    - against the error of a product, which the products of the halves of Dekker
      give with no fma: fma(a, b, -rn(a*b)) is that error, exactly, whatever
      the direction;
    - the zeros of every sign, the infinities and the NaN written out;
    - where the platform has the instruction, or a C library whose fma() is
      right (also with GAOL_FMA_FORCE_SOFTWARE; not where the build has
      neither, and gaol/math/gaol_fma.h is what GAOL calls), against it, at 200000 triples of every magnitude, near cancellations, in
      the subnormal range and at the edge of the overflow.
  */
  void gaol_fma_of_integers()
  {
    for (const FmaValue& t : fma_values) {
      for (int d = 0; d < 4; ++d) {
        check_gaol_fma("gaol_fma(): the exact value", t.a, t.b, t.c, d, t.rounded[d]);
      }
    }

    std::mt19937_64 gen(20261118u);
    {
      RoundingToNearest nearest;
      for (int i = 0; i < 20000; ++i) {
        const double a = random_double(gen, -300, 300);
        const double b = random_double(gen, -300, 300);
        const double p = a * b;
        const double error = product_error(a, b, p);
        for (int d = 0; d < 4; ++d) {
          const double given = gaol_fma_directed(a, b, -p, fma_directed[d]);
          check("gaol_fma(): the error of a product, as Dekker's",
                same_bits(given, error) || (given == 0.0 && error == 0.0),
                [&] {
                  return "gaol_fma_directed(" + show(a) + ", " + show(b) + ", " + show(-p) + ") rounding "
                       + fma_names[d] + " = " + show(given) + " rather than " + show(error);
                });
        }
      }
    }

    // inf is the infinity of gaol_tests (a local one hides it: C4459 of Visual C++)
    const double largest = 0x1.fffffffffffffp+1023;
    const double tiny = 0x1p-1074;
    struct Special { double a, b, c; double rounded[4]; };
    const Special specials[] = {
      // the sign of a zero
      {0.0, 1.0, 0.0, {0.0, 0.0, 0.0, 0.0}},
      {-0.0, 1.0, 0.0, {0.0, 0.0, -0.0, 0.0}},
      {-0.0, 1.0, -0.0, {-0.0, -0.0, -0.0, -0.0}},
      {0.0, -1.0, -0.0, {-0.0, -0.0, -0.0, -0.0}},
      {-0.0, -1.0, -0.0, {0.0, 0.0, -0.0, 0.0}},
      {0.0, 5.0, 3.0, {3.0, 3.0, 3.0, 3.0}},
      {5.0, -0.0, -tiny, {-tiny, -tiny, -tiny, -tiny}},
      {1.0, 1.0, -1.0, {0.0, 0.0, -0.0, 0.0}},
      {-1.5, 2.0, 3.0, {0.0, 0.0, -0.0, 0.0}},
      // underflow to a zero or to the least number, by the direction and the sign
      {tiny, tiny, 0.0, {0.0, tiny, 0.0, 0.0}},
      {-tiny, tiny, 0.0, {-0.0, -0.0, -tiny, -0.0}},
      {tiny, 0.5, 0.0, {0.0, tiny, 0.0, 0.0}},
      {tiny, 0.75, 0.0, {tiny, tiny, 0.0, 0.0}},
      // an overflow of the product that c brings back, exactly
      {largest, 2.0, -largest, {largest, largest, largest, largest}},
      {-largest, 2.0, largest, {-largest, -largest, -largest, -largest}},
      // an overflow, by the direction and the sign
      {largest, 2.0, 0.0, {inf, inf, largest, largest}},
      {-largest, 2.0, 0.0, {-inf, -largest, -inf, -largest}},
      // the infinities, and c alone infinite with a product that overflows
      {inf, 2.0, 1.0, {inf, inf, inf, inf}},
      {-inf, 2.0, 1.0, {-inf, -inf, -inf, -inf}},
      {2.0, inf, -largest, {inf, inf, inf, inf}},
      {1.0, 1.0, inf, {inf, inf, inf, inf}},
      {1.0, 1.0, -inf, {-inf, -inf, -inf, -inf}},
      {largest, 2.0, -inf, {-inf, -inf, -inf, -inf}},
      {-largest, 2.0, inf, {inf, inf, inf, inf}},
      {0.0, 1.0, inf, {inf, inf, inf, inf}},
      {inf, 1.0, inf, {inf, inf, inf, inf}},
      // the invalid operations and the NaN
      {inf, 0.0, 1.0, {GAOL_NAN, GAOL_NAN, GAOL_NAN, GAOL_NAN}},
      {0.0, -inf, 1.0, {GAOL_NAN, GAOL_NAN, GAOL_NAN, GAOL_NAN}},
      {inf, 1.0, -inf, {GAOL_NAN, GAOL_NAN, GAOL_NAN, GAOL_NAN}},
      {-inf, 1.0, inf, {GAOL_NAN, GAOL_NAN, GAOL_NAN, GAOL_NAN}},
      {GAOL_NAN, 1.0, 1.0, {GAOL_NAN, GAOL_NAN, GAOL_NAN, GAOL_NAN}},
      {1.0, GAOL_NAN, 1.0, {GAOL_NAN, GAOL_NAN, GAOL_NAN, GAOL_NAN}},
      {1.0, 1.0, GAOL_NAN, {GAOL_NAN, GAOL_NAN, GAOL_NAN, GAOL_NAN}},
      {largest, 2.0, GAOL_NAN, {GAOL_NAN, GAOL_NAN, GAOL_NAN, GAOL_NAN}},
    };
    for (const Special& t : specials) {
      for (int d = 0; d < 4; ++d) {
        check_gaol_fma("gaol_fma(): zeros, infinities, NaN and overflows", t.a, t.b, t.c, d, t.rounded[d]);
      }
    }

#if GAOL_TESTS_FMA_IS_TRUSTED
    for (int i = 0; i < 200000; ++i) {
      double a, b, c;
      switch (i % 9) {
        case 0: // any double
          a = random_double(gen, -1022, 1023);
          b = random_double(gen, -1022, 1023);
          c = random_double(gen, -1022, 1023);
          break;
        case 1: // magnitudes near one: the sum has bits of both
          a = random_double(gen, -30, 30);
          b = random_double(gen, -30, 30);
          c = random_double(gen, -60, 60);
          break;
        case 2: // cancellation: c within a few units of -a*b
          a = random_double(gen, -300, 300);
          b = random_double(gen, -300, 300);
          c = near_double(gen, -(a * b));
          break;
        case 3: // and the same sign, a sum of nearly equal numbers
          a = random_double(gen, -300, 300);
          b = random_double(gen, -300, 300);
          c = near_double(gen, a * b);
          break;
        case 4: // the subnormal range, the product and c
          a = random_double(gen, -540, -480);
          b = random_double(gen, -600, -540);
          c = random_double(gen, -1074, -1040);
          break;
        case 5: // the edge of the overflow, c bringing the sum back or not
          a = random_double(gen, 500, 520);
          b = random_double(gen, 500, 520);
          c = (gen() & 1) ? -(a * b) : random_double(gen, 900, 1023);
          break;
        case 6: // operands of a few bits: exact sums, and halfway cases
          a = std::ldexp(static_cast<double>(gen() % 1048576), -static_cast<int>(gen() % 30));
          b = std::ldexp(static_cast<double>(gen() % 1048576), -static_cast<int>(gen() % 30));
          c = std::ldexp(static_cast<double>(gen() % 1048576), -static_cast<int>(gen() % 60)) * ((gen() & 1) ? 1.0 : -1.0);
          break;
        case 7: { // significands of a few bits set or cleared, at every gap of 140 bits
          static const double significands[] = {1.0, 1.0 + 0x1p-52, 2.0 - 0x1p-52, 1.5, 1.0 + 0x1p-26,
                                                2.0 - 0x1p-26, 1.0 + 0x1p-51, 1.75};
          const auto pick = [&gen] { return significands[gen() % 8] * ((gen() & 1) ? 1.0 : -1.0); };
          const int gap = static_cast<int>(gen() % 281) - 140;
          a = pick();
          b = std::ldexp(pick(), static_cast<int>(gen() % 7) - 3);
          c = std::ldexp(pick(), 7 + gap);
          break;
        }
        default: { // the exponents of the product and of c, up to 130 bits apart
          const int e = static_cast<int>(gen() % 261) - 130;
          a = random_double(gen, -2, 2);
          b = random_double(gen, -2, 2);
          c = random_double(gen, e - 1, e + 1);
          break;
        }
      }
      for (int d = 0; d < 4; ++d) {
        volatile double va = a, vb = b, vc = c;
        std::fesetround(fma_in_effect[d]);
        const double want = gaol_core::rnd_keep(fma_reference(va, vb, vc));
        std::fesetround(FE_UPWARD);
        const double given = gaol_fma_directed(a, b, c, fma_directed[d]);
        check("gaol_fma(): as the instruction, at random",
              (want != want) ? given != given : same_bits(given, want),
              [&] {
                return "gaol_fma_directed(" + show(a) + ", " + show(b) + ", " + show(c) + ") rounding "
                     + fma_names[d] + " = " + show(given) + " rather than " + show(want);
              });
      }
    }
#endif
  }

  /*
    gaol_fma_upward() of gaol/math/gaol_fma.h, which GAOL calls where
    GAOL_SOFT_FMA says so, and its three fast paths (x86-64 with a 128-bit
    integer), in the upward direction, the only one it is right in:

    - against the triples of tests/fma_values.py, upward;
    - on triples of the kinds the fast paths are for and of their edges, against
      gaol_fma_directed(), the general path, which the tests above compare with
      exact values and with the instruction, and where the platform has the
      instruction (GAOL_TESTS_FMA_IS_TRUSTED), against it too:
        the error of a product, c = -(a*b rounded upward by the processor), and
          the values next to it, which the first path takes or leaves,
        c above the product by 2^3 to 2^143, with the halfway cases of products
          of a few bits (powers of two) and sums that carry or borrow out of the
          53 bits,
        anything, the zeros, the infinities and the NaN included,
        c near the ends of its exponent range, and a*b near those of the window
          of the paths (the exponent of the product from -900 to 1000),
        products of a few bits, exact, and c of the same size or just above,
        c of the size of the product or below it down to 80 binades, and the
          near cancellations, which the third path takes;
    - the fast paths are taken by most of the triples that are theirs: a bug that
      sends every call to the general path would pass the comparisons.
  */
  void gaol_fma_upward_fast_paths()
  {
    std::fesetround(FE_UPWARD);
    for (const FmaValue& t : fma_values) {
      volatile double a = t.a, b = t.b, c = t.c;
      const double got = gaol_core::rnd_keep(gaol_fma_upward(a, b, c));
      const double want = t.rounded[1]; // upward
      check("gaol_fma_upward(): the exact value, upward",
            (want != want) ? got != got : same_bits(got, want),
            [&] {
              return "gaol_fma_upward(" + show(t.a) + ", " + show(t.b) + ", " + show(t.c) + ") = "
                   + show(got) + " rather than " + show(want);
            });
    }

    std::mt19937_64 gen(20261119u);
    const auto mantissa = [&gen]() -> std::uint64_t {
      switch (gen() % 10) {
        case 4: return 0;
        case 5: return 0xfffffffffffffull;
        case 6: { const int k = 1 + static_cast<int>(gen() % 30); return (gen() >> (64 - k)) << (52 - k); }
        case 7: return 1;
        case 8: return 0x8000000000000ull;
        case 9: return 0x7ffffffffffffull;
        default: return gen() & 0xfffffffffffffull;
      }
    };
    const auto make = [](int field, std::uint64_t m, int sign) {
      const std::uint64_t u = (static_cast<std::uint64_t>(sign) << 63) | (static_cast<std::uint64_t>(field) << 52) | m;
      double x;
      std::memcpy(&x, &u, sizeof x);
      return x;
    };
    const auto range = [&gen](int lo, int hi) {
      return lo + static_cast<int>(gen() % static_cast<std::uint64_t>(hi - lo + 1));
    };
    const auto clamp_field = [](int f) { return f < 1 ? 1 : (f > 2046 ? 2046 : f); };
    const auto sign = [&gen]() { return static_cast<int>(gen() & 1); };
    // the exponent fields of a and b: mostly where the product is in the window of the fast paths, sometimes
    // at its edges, sometimes anywhere
    const auto fields = [&](int& fa, int& fb) {
      switch (gen() % 10) {
        case 0: fa = range(1, 2046); fb = range(1, 2046); break;
        case 1: {
          const int edge = (gen() & 1) ? -900 : 1000;
          fa = range(1, 2046);
          fb = clamp_field(2046 + edge - fa + range(-2, 2));
          break;
        }
        case 2: fa = (gen() & 1) ? range(1, 3) : range(2044, 2046); fb = range(1, 2046); break;
        default: fa = range(1023 - 440, 1023 + 490); fb = clamp_field(2046 - fa + range(-800, 800)); break;
      }
    };

    struct Kind {
      const char* name;
      long calls;
      long fast;
      long percent_fast; // the share of the calls that the fast paths have to take, at least
    };
    Kind kinds[] = {{"the error of a product", 0, 0, 70}, {"c above the product", 0, 0, 85},
                    {"anything", 0, 0, 0}, {"c near the ends of its range", 0, 0, 0},
                    {"products of a few bits", 0, 0, 80}, {"c near and below the product", 0, 0, 60}};
    const auto compare_triple = [&](Kind& kind, double a, double b, double c) {
      const double general = gaol_fma_directed(a, b, c, GAOL_FMA_UPWARD);
      const double got = gaol_fma_upward(a, b, c);
      ++kind.calls;
      const auto same = [](double x, double y) { return (x != x) ? y != y : same_bits(x, y); };
      check(std::string("gaol_fma_upward(): as the general path, ") + kind.name, same(got, general),
            [&] {
              return "gaol_fma_upward(" + show(a) + ", " + show(b) + ", " + show(c) + ") = " + show(got)
                   + " rather than " + show(general);
            });
#if GAOL_FMA_FAST
      double r;
      if (gaol_fma_fast_upward(a, b, c, &r)) {
        ++kind.fast;
        check(std::string("gaol_fma_fast_upward(): as the general path, ") + kind.name, same(r, general),
              [&] {
                return "gaol_fma_fast_upward(" + show(a) + ", " + show(b) + ", " + show(c) + ") = " + show(r)
                     + " rather than " + show(general);
              });
      }
#endif
#if GAOL_TESTS_FMA_IS_TRUSTED
      volatile double va = a, vb = b, vc = c;
      const double instruction = gaol_core::rnd_keep(fma_reference(va, vb, vc));
      check(std::string("gaol_fma_upward(): as the instruction, ") + kind.name, same(got, instruction),
            [&] {
              return "gaol_fma_upward(" + show(a) + ", " + show(b) + ", " + show(c) + ") = " + show(got)
                   + " rather than " + show(instruction);
            });
#endif
    };

    for (int i = 0; i < 150000; ++i) {
      { // the error of a product, c = -p, and values next to -p
        int fa, fb;
        fields(fa, fb);
        const double a = make(fa, mantissa(), sign()), b = make(fb, mantissa(), sign());
        volatile double p = a * b; // rounded upward by the processor
        double c = -static_cast<double>(p);
        const unsigned k = static_cast<unsigned>(gen() % 100);
        if (k < 4) {
          c = next_float(c);
        } else if (k < 8) {
          c = previous_float(c);
        }
        compare_triple(kinds[0], a, b, c);
      }
      { // c above the product by 2^(k + 3), k from -3 to 140
        int fa, fb;
        fields(fa, fb);
        const bool powers_of_two = gen() % 8 == 0;
        const double a = make(fa, powers_of_two ? 0 : mantissa(), sign());
        const double b = make(fb, powers_of_two ? 0 : mantissa(), sign());
        int k;
        switch (gen() % 10) {
          case 0: k = range(-3, 3); break;
          case 1: k = range(4, 8); break;
          case 2: case 3: k = range(45, 56); break; // the halfway cases of products of a few bits
          case 4: k = range(100, 140); break;
          default: k = range(9, 100); break;
        }
        const int fc = fa + fb - 2046 + 3 + k + 1023;
        if (fc >= 1 && fc <= 2046) {
          compare_triple(kinds[1], a, b, make(fc, mantissa(), sign()));
        }
      }
      { // anything, the zeros, the infinities and the NaN now and then
        const auto field = [&]() {
          const unsigned k = static_cast<unsigned>(gen() % 40);
          return k < 2 ? 0 : (k == 2 ? 2047 : range(1, 2046));
        };
        compare_triple(kinds[2], make(field(), mantissa(), sign()), make(field(), mantissa(), sign()),
                       make(field(), mantissa(), sign()));
      }
      { // c near the ends of its exponent range, the product just below it
        const int fc = (gen() & 1) ? range(2040, 2046) : range(1, 6);
        const int fa = range(1, 2046);
        const int fb = clamp_field(fc - 1023 - 3 + 2046 - fa + range(-3, 2));
        compare_triple(kinds[3], make(fa, mantissa(), sign()), make(fb, mantissa(), sign()),
                       make(fc, mantissa(), sign()));
      }
      { // a and b of a few bits, the product exact, c of the same size or just above
        const int fa = range(1023 - 200, 1023 + 200), fb = range(1023 - 200, 1023 + 200);
        const int ka = static_cast<int>(gen() % 26), kb = static_cast<int>(gen() % 26);
        const std::uint64_t ma = ka ? (gen() >> (64 - ka)) << (52 - ka) : 0;
        const std::uint64_t mb = kb ? (gen() >> (64 - kb)) << (52 - kb) : 0;
        const int fc = clamp_field(fa + fb - 2046 + 1023 + range(-2, 60));
        compare_triple(kinds[4], make(fa, ma, sign()), make(fb, mb, sign()),
                       make(fc, (gen() & 1) ? mantissa() : (gen() & 1), sign()));
      }
      { // c of the size of the product or below it, down to 80 binades, and the near cancellations
        int fa, fb;
        fields(fa, fb);
        const double a = make(fa, mantissa(), sign()), b = make(fb, mantissa(), sign());
        volatile double p = a * b; // rounded upward by the processor
        double c;
        switch (gen() % 5) {
          case 0:
          case 1: {
            c = (gen() & 1) ? -static_cast<double>(p) : static_cast<double>(p);
            for (int j = static_cast<int>(gen() % 4); j > 0; --j) {
              c = (gen() & 1) ? next_float(c) : previous_float(c);
            }
            break;
          }
          default: {
            const int fc = fa + fb - 2046 + 1023 + range(-80, 5);
            c = (fc >= 1 && fc <= 2046) ? make(fc, mantissa(), sign()) : -static_cast<double>(p);
            break;
          }
        }
        compare_triple(kinds[5], a, b, c);
      }
    }
#if GAOL_FMA_FAST
    for (const Kind& kind : kinds) {
      check(std::string("gaol_fma_fast_upward(): taken by most of the triples that are its, ") + kind.name,
            kind.fast * 100 >= kind.calls * kind.percent_fast,
            [&] {
              return std::to_string(kind.fast) + " of " + std::to_string(kind.calls) + " calls, "
                   + std::to_string(kind.percent_fast) + " % at least";
            });
    }
#endif
  }

  /*
    gaol_fma() of gaol/core/gaol_interval_core.h, the function of three doubles
    that a program calls, in gaol and in gaol_ieee1788 (GAOL v5): a*b + c
    rounded once in the direction in effect, the same on every platform
    whichever fma() the C library has and whether the code has the instruction or
    not (an asm statement of the instruction where the library has it, compiled by
    GCC and Clang; elsewhere fma_exact() of the library, which the inline one of
    GAOL 5.0 called without -mfma: the instruction where the library has it, the
    fma() of the C library where that is right and GAOL's own computation where
    it is not): at the triples of tests/fma_values.py in the four
    directions, and, against gaol_fma_directed() of gaol/math/gaol_fma.h, the
    function that is right in the four directions whatever the platform, at 40 000
    random triples, the errors of products among them, in each direction.
  */
  void gaol_fma_exported()
  {
    const auto same = [](double x, double y) { return (x != x) ? y != y : same_bits(x, y); };
    for (const FmaValue& t : fma_values) {
      for (int d = 0; d < 4; ++d) {
        volatile double a = t.a, b = t.b, c = t.c;
        std::fesetround(fma_in_effect[d]);
        const double in_gaol = gaol_core::rnd_keep(gaol::gaol_fma(a, b, c));
        const double in_ieee1788 = gaol_core::rnd_keep(gaol_ieee1788::gaol_fma(a, b, c));
        const double out_of_line = gaol_core::rnd_keep(gaol_core::fma_exact(a, b, c));
        std::fesetround(FE_UPWARD);
        const auto message = [&](const char* name, double got) {
          return std::string(name) + "(" + show(t.a) + ", " + show(t.b) + ", " + show(t.c) + ") rounding "
               + fma_names[d] + " = " + show(got) + " rather than " + show(t.rounded[d]);
        };
        check("gaol::gaol_fma(): the exact value, in the direction in effect", same(in_gaol, t.rounded[d]),
              [&] { return message("gaol::gaol_fma", in_gaol); });
        check("gaol_ieee1788::gaol_fma(): the exact value, in the direction in effect",
              same(in_ieee1788, t.rounded[d]), [&] { return message("gaol_ieee1788::gaol_fma", in_ieee1788); });
        check("gaol_core::fma_exact(): the exact value, in the direction in effect",
              same(out_of_line, t.rounded[d]), [&] { return message("gaol_core::fma_exact", out_of_line); });
      }
    }
    std::mt19937_64 gen(20261120u);
    for (int i = 0; i < 10000; ++i) {
      const double a = random_double(gen, -300, 300);
      const double b = random_double(gen, -300, 300);
      for (int d = 0; d < 4; ++d) {
        double c;
        if (i % 2 == 0) {
          c = random_double(gen, -600, 600);
        } else {
          // the error of the product in the direction d: c = -rounded(a*b)
          volatile double va = a, vb = b;
          std::fesetround(fma_in_effect[d]);
          const double p = gaol_core::rnd_keep(va * vb);
          std::fesetround(FE_UPWARD);
          c = -p;
        }
        const double want = ::gaol_fma_directed(a, b, c, fma_directed[d]);
        volatile double va = a, vb = b, vc = c;
        std::fesetround(fma_in_effect[d]);
        const double got = gaol_core::rnd_keep(gaol::gaol_fma(va, vb, vc));
        std::fesetround(FE_UPWARD);
        check("gaol::gaol_fma(): as the function right in the four directions, at random", same(got, want),
              [&] {
                return "gaol::gaol_fma(" + show(a) + ", " + show(b) + ", " + show(c) + ") rounding "
                     + fma_names[d] + " = " + show(got) + " rather than " + show(want);
              });
      }
    }
  }

  // __builtin_fma(x, y, z) as the sources of CORE-MATH call it, with the copy
  // of the lines of gaol/math/gaol_core_math_port.h that replace it where
  // GAOL_SOFT_FMA says so (the macro defined at the top of this file):
  // gaol_fma() exactly there
  void builtin_fma_of_core_math()
  {
    const std::string expansion = GAOL_TEST_TEXT_OF(__builtin_fma(1.0, 2.0, 3.0));
    check("__builtin_fma(): gaol_fma_upward() where GAOL_SOFT_FMA is 1, and only there",
          (GAOL_SOFT_FMA != 0) == (expansion.compare(0, 16, "gaol_fma_upward(") == 0),
          [&] { return "__builtin_fma(1.0, 2.0, 3.0) expands to " + expansion; });
    // fma_as_gaol() is the general gaol_fma() there, right in every direction, which the tests
    // use as a reference; what GAOL calls, gaol_fma_upward(), is right in the upward direction
    volatile double x = 1.0 + 0x1p-30, y = 1.0 - 0x1p-30, z = -1.0;
    check("the fma() GAOL calls: fma(1 + 2^-30, 1 - 2^-30, -1) is -2^-60, not 0",
          same_bits(fma_as_gaol(x, y, z), -0x1p-60), [] { return std::string("fma(1 + 2^-30, 1 - 2^-30, -1)"); });
  }

  /*
    x * 2^n rounded once in the direction d, computed from the bits of x with
    integers, without ldexp(): x = M 2^F with 2^52 <= M < 2^53, the result
    being exact for -1074 <= F <= 971, beyond the largest double above, and
    on the grid of the subnormals, 2^-1074, below. x is finite and not 0.
  */
  double ldexp_reference(double x, int n, int d)
  {
    std::uint64_t u;
    std::memcpy(&u, &x, sizeof u);
    const bool negative = (u >> 63) != 0;
    const std::uint64_t biased = (u >> 52) & 0x7ff;
    std::uint64_t m = u & 0x000fffffffffffffull;
    std::int64_t f;
    if (biased == 0) {
      f = -1074;
    } else {
      m |= 0x0010000000000000ull;
      f = static_cast<std::int64_t>(biased) - 1075;
    }
    while (m < 0x0010000000000000ull) {
      m <<= 1;
      --f;
    }
    f += n;
    const bool away = (d == FE_UPWARD && !negative) || (d == FE_DOWNWARD && negative);
    std::uint64_t r;
    if (f > 971) {
      // beyond the largest double: +-oo to nearest and away from 0, the
      // largest double toward 0
      r = (d == FE_TONEAREST || away) ? 0x7ff0000000000000ull : 0x7fefffffffffffffull;
    } else if (f >= -1074) {
      r = (static_cast<std::uint64_t>(f + 1075) << 52) | (m - 0x0010000000000000ull);
    } else {
      // q 2^-1074 and a rest below 2^-1074, whose bits, a subnormal or the
      // least normal double for q = 2^52, are q itself
      const std::int64_t s = -1074 - f;
      const std::uint64_t q = s >= 64 ? 0 : m >> s;
      const std::uint64_t rest = s >= 64 ? m : m & ((std::uint64_t(1) << s) - 1);
      bool up = rest != 0 && away;
      if (d == FE_TONEAREST && rest != 0 && s <= 53) {
        const std::uint64_t half = std::uint64_t(1) << (s - 1);
        up = rest > half || (rest == half && (q & 1) != 0);
      }
      r = q + (up ? 1 : 0);
    }
    r |= negative ? 0x8000000000000000ull : 0;
    double v;
    std::memcpy(&v, &r, sizeof v);
    return v;
  }

  /*
    The ldexp() CORE-MATH rounds the subnormal values of erfc with (GAOL v5):
    gaol_ldexp() of gaol/math/gaol_ldexp.h, which
    gaol/math/gaol_core_math_port.h gives it with every compiler, the ldexp() of
    the C library not rounding in the direction in effect everywhere (with the
    UCRT of Windows, erfc(0x1.a8b12fc6e4892p+4) was the double below its value,
    rounding upward, and the one of macOS missed up to 22 of these checks). It
    has to give x * 2^n rounded once in the four directions, computed apart from
    the bits of x: at the halfway points between two subnormals,
    next to the least subnormal and to the least normal double, where a
    result first rounded and then scaled is rounded twice, across the whole
    range of the exponents, beyond the largest double, and at random pairs.
  */
  void ldexp_of_core_math()
  {
    const int directions[] = {FE_TONEAREST, FE_UPWARD, FE_DOWNWARD, FE_TOWARDZERO};
    const char* const names[] = {"to nearest", "upward", "downward", "toward zero"};
    struct Pair { double x; int n; };
    std::vector<Pair> pairs;
    const double odd[] = {1.0, 3.0, 5.0, 0x1.fffffffffffffp+52, 0x1.0000000000001p+0, 0x1.8p+0, 0x1.fffffffffffffp+0};
    for (double x : odd) {
      for (int n : {-1078, -1077, -1076, -1075, -1074, -1073, -1060, -1023, -1022, -1021, -1127, -1128, -1129}) {
        pairs.push_back({x, n});
        pairs.push_back({-x, n});
      }
    }
    const double tiny[] = {0x1p-1074, 0x1.8p-1073, 0x0.fffffffffffffp-1022, 0x1p-1022, 0x1.0000000000001p-1022};
    for (double x : tiny) {
      for (int n : {-60, -54, -53, -52, -2, -1, 0, 1, 52, 53, 54, 1000, 2000, 2097, 2098, 2100}) {
        pairs.push_back({x, n});
        pairs.push_back({-x, n});
      }
    }
    const double huge[] = {0x1.fffffffffffffp+1023, 0x1p+1023, 1.0};
    for (double x : huge) {
      for (int n : {-2098, -2097, -2046, -2045, -1997, -1996, -1, 0, 1, 1023, 1024, 2046, 3000, 100000, -100000, INT_MAX, INT_MIN}) {
        pairs.push_back({x, n});
        pairs.push_back({-x, n});
      }
    }
    std::mt19937_64 gen(20261011u);
    for (int i = 0; i < 20000; ++i) {
      std::uint64_t u = gen() & 0x7fefffffffffffffull;
      double x;
      std::memcpy(&x, &u, sizeof x);
      if (x == 0.0) {
        continue;
      }
      const int e = static_cast<int>((u >> 52) & 0x7ff) - 1023;
      // results around the subnormals for three pairs in four, of any
      // magnitude for the fourth
      const int n = (i % 4 != 0) ? -1022 - e - static_cast<int>(gen() % 64) + 4 : static_cast<int>(gen() % 4400) - 2200;
      pairs.push_back({(gen() & 1) ? -x : x, n});
    }

    for (const Pair& p : pairs) {
      for (int d = 0; d < 4; ++d) {
        volatile double x = p.x;
        volatile int n = p.n;
        std::fesetround(directions[d]);
        const double got = gaol_core::rnd_keep(gaol_ldexp(x, n));
        std::fesetround(FE_UPWARD);
        const double expected = ldexp_reference(p.x, p.n, directions[d]);
        check("gaol_ldexp(): x * 2^n rounded once, in the direction in effect",
              std::memcmp(&got, &expected, sizeof got) == 0,
              [&] {
                return "gaol_ldexp(" + show(p.x) + ", " + std::to_string(p.n) + ") rounding " + names[d] + " = "
                     + show(got) + " rather than " + show(expected);
              });
      }
    }
    for (double x : {0.0, -0.0, inf, -inf}) {
      volatile double vx = x;
      const double got = gaol_ldexp(vx, -2000);
      check("gaol_ldexp(): 0 and the infinities unchanged", std::memcmp(&got, &x, sizeof got) == 0,
            [&] { return show(x) + " gives " + show(got); });
    }
  }

#if defined(GAOL_TESTS_HAVE_FPSR)
  unsigned long long fpsr_read()
  {
#  if GAOL_TESTS_FPCR_MSVC
    return static_cast<unsigned long long>(_ReadStatusReg(ARM64_FPSR));
#  else
    unsigned long long fpsr;
    __asm__ __volatile__ ("mrs %0, fpsr" : "=r" (fpsr));
    return fpsr;
#  endif
  }

  void fpsr_write(unsigned long long fpsr)
  {
#  if GAOL_TESTS_FPCR_MSVC
    _ReadWriteBarrier();
    _WriteStatusReg(ARM64_FPSR, static_cast<__int64>(fpsr));
    _ReadWriteBarrier();
#  else
    __asm__ __volatile__ ("msr fpsr, %0" : : "r" (fpsr) : "memory");
#  endif
  }

  unsigned long long fpcr_read()
  {
#  if GAOL_TESTS_FPCR_MSVC
    return static_cast<unsigned long long>(_ReadStatusReg(ARM64_FPCR));
#  else
    unsigned long long fpcr;
    __asm__ __volatile__ ("mrs %0, fpcr" : "=r" (fpcr));
    return fpcr;
#  endif
  }

  void fpcr_write(unsigned long long fpcr)
  {
#  if GAOL_TESTS_FPCR_MSVC
    _ReadWriteBarrier();
    _WriteStatusReg(ARM64_FPCR, static_cast<__int64>(fpcr));
    _ReadWriteBarrier();
#  else
    __asm__ __volatile__ ("msr fpcr, %0" : : "r" (fpcr) : "memory");
#  endif
  }

  // The bits of FPSR of the FE_* flags in excepts: IOC, DZC, OFC, UFC and
  // IXC, bits 0 to 4 (the values of FE_* differ between the C libraries)
  unsigned int fpsr_flags(int excepts)
  {
    return ((excepts & FE_INVALID) ? 0x01u : 0u) | ((excepts & FE_DIVBYZERO) ? 0x02u : 0u)
         | ((excepts & FE_OVERFLOW) ? 0x04u : 0u) | ((excepts & FE_UNDERFLOW) ? 0x08u : 0u)
         | ((excepts & FE_INEXACT) ? 0x10u : 0u);
  }
#endif

  // Clears the exception flags, in FPSR too on 64-bit ARM
  void clear_exception_flags()
  {
    std::feclearexcept(FE_ALL_EXCEPT);
#if defined(GAOL_TESTS_HAVE_FPSR)
    fpsr_write(fpsr_read() & ~0x9full); // IOC DZC OFC UFC IXC and IDC
#endif
  }

  // Whether the inexact flag is raised: PE of MXCSR on x86, IXC of FPSR on
  // 64-bit ARM, through <cfenv> elsewhere
  bool inexact_raised()
  {
#if defined(GAOL_TESTS_HAVE_MXCSR)
    return (_mm_getcsr() & 0x20u) != 0;
#elif defined(GAOL_TESTS_HAVE_FPSR)
    return (fpsr_read() & 0x10u) != 0;
#else
    return std::fetestexcept(FE_INEXACT) != 0;
#endif
  }

  // Whether the overflow flag is raised: OE of MXCSR on x86, OFC of FPSR on
  // 64-bit ARM, through <cfenv> elsewhere
  bool overflow_raised()
  {
#if defined(GAOL_TESTS_HAVE_MXCSR)
    return (_mm_getcsr() & 0x8u) != 0;
#elif defined(GAOL_TESTS_HAVE_FPSR)
    return (fpsr_read() & 0x4u) != 0;
#else
    return std::fetestexcept(FE_OVERFLOW) != 0;
#endif
  }

#if !GAOL_PRESERVE_ROUNDING
  /* gaol::init(), which the static object of gaol_common.h runs before
     main(), sets the default environment, which clears the flags, then the
     rounding direction upward, and checks it with 1 + 2^-60, whose inexact
     flag it sets back as it found it: the flags are still clear at the start
     of main(). With the fegetexceptflag() and fesetexceptflag() of mingw-w64
     from before March 2025, which take FPCR for the flags, inexact stayed
     raised in FPSR on 64-bit ARM; init() reads and writes FPSR there. With
     GAOL_PRESERVE_ROUNDING, init() does not clear the flags, and where
     round_upward_if_needed() of gaol/gaol_fpu.h probes the processor with
     1 + (2^-1060 + 0), it leaves inexact raised, and denormal on x86 (x86-64
     without the fused multiply-add instruction or with the FPU intervals:
     MXCSR 0x1fa2 after it; 64-bit ARM with the FPU intervals), as the
     operations of those builds do: the check does not apply there (GAOL v5). */
  void init_leaves_inexact_clear(bool inexact_at_main)
  {
    check("gaol::init(), run before main(), leaves the inexact flag clear", !inexact_at_main,
          [] { return std::string("the inexact flag was raised at the start of main()"); });
  }
#endif

  /* pow_rel() proves its candidates with powers computed by
     pow_up_without_overflow_exception() of gaol/core/gaol_interval_internal.h,
     which computes a power whose binary logarithm is within 10^-9 of 1024
     with the exceptions masked, and gives the program back its flags: for c
     next to the largest double and y in {-2, 2, 3, 7, 37}, the candidate powers
     beyond the doubles are computed there, and none is computed elsewhere,
     so that no overflow flag is raised after pow_rel() (a masked section
     that did not give the flags back left it raised in 12 of these 15 cases,
     simulated on x86). With the feholdexcept() and fesetenv()
     of mingw-w64 from before March 2025, which take FPCR for the flags, it
     stayed raised in FPSR on 64-bit ARM; GAOL writes FPCR and FPSR there
     (GAOL v5). */
  void pow_masked_section_leaves_no_overflow_flag()
  {
    const double next_to_the_largest[] = {0x1.fffffffffffffp+1023, 0x1.ffffffffffffep+1023, 0x1.fffffffffffp+1023};
    for (const double c : next_to_the_largest) {
      for (const double y : {2.0, 3.0, 7.0, 37.0, -2.0}) {
        std::fesetround(FE_UPWARD);
        clear_exception_flags();
        const interval z = gaol_core::rnd_keep(pow_rel(interval(c), interval(y), interval::universe()));
        const bool overflow = overflow_raised();
        check("pow_rel() of a power next to the largest double: no overflow flag after it",
              !z.is_empty() && !overflow,
              [&] { return "c = " + show(c) + ", y = " + show(y) + ": " + hex(z) + (overflow ? ", overflow raised" : ""); });
      }
    }
  }

#if defined(GAOL_TESTS_HAVE_FPSR)
  std::string hex_bits(unsigned long long bits)
  {
    char b[32];
    std::snprintf(b, sizeof b, "%#llx", bits);
    return b;
  }

  /* CORE-MATH raises some exceptions with feraiseexcept(), among them the
     invalid one for asinpi of |x| > 1, rsqrt of x < 0 and pow of a negative
     number to a non-integer power, and the divide-by-zero one for pow of a
     zero to a negative power: the four cases here. On 64-bit ARM the flag
     goes to FPSR, and FPCR, which holds the controls, is left as it is. With
     mingw-w64 from before March 2025, feraiseexcept() wrote the flag into
     FPCR, where the invalid one is FIZ (bit 0, from Armv8.7 on), which reads
     the subnormal operands as zeros, and the divide-by-zero one AH (bit 1),
     and FPSR stayed clear: the reference of asinpi at a subnormal computed
     after asinpi of a value above 1 was the subnormal itself, on some runners
     (GAOL v5) */
  void exceptions_of_core_math_in_fpsr()
  {
    // One call per case: GCC 12.2 for aarch64 misread loops over local tables
    // of structures. f: 0 for asinpi, 1 for rsqrt, 2 for pow
    const auto raising = [](const char* name, int f, double x0, double y0, unsigned int flag) {
      const unsigned long long fpcr = fpcr_read(), fpsr = fpsr_read();
      fpsr_write(fpsr & ~0x9full);
      volatile double x = x0, y = y0;
      volatile double r = gaol_core::rnd_keep(f == 0 ? gaol_cr_asinpi(x)
                                              : f == 1 ? gaol_cr_rsqrt(x) : gaol_cr_pow(x, y));
      (void) r;
      const unsigned long long fpcr_after = fpcr_read(), fpsr_after = fpsr_read();
      fpcr_write(fpcr);
      fpsr_write(fpsr);
      check("CORE-MATH raises its exceptions in FPSR, and leaves FPCR as it is",
            (fpsr_after & flag) != 0 && fpcr_after == fpcr,
            [&] {
              return std::string(name) + ": FPCR " + hex_bits(fpcr) + " before, " + hex_bits(fpcr_after)
                   + " after; the flags of FPSR " + hex_bits(fpsr_after & 0x9fu) + " after, "
                   + hex_bits(flag) + " expected";
            });
    };
    raising("asinpi(2)", 0, 2.0, 0.0, 0x01u);
    raising("rsqrt(-1)", 1, -1.0, 0.0, 0x01u);
    raising("pow(-2, 0.5)", 2, -2.0, 0.5, 0x01u);
    raising("pow(0, -1)", 2, 0.0, -1.0, 0x02u);
  }
#endif

  /*
    Exact results of CORE-MATH's hypot and pow raise no exception flag, in the
    four rounding directions (GAOL v5). Both keep the flags around their work
    with fegetexceptflag() and fesetexceptflag(), which
    gaol/math/gaol_core_math_port.h writes on MXCSR on a 32-bit x86 Windows:
    taking the FE_* values of the UCRT and of mingw-w64 from 13 on for the bits
    of MXCSR, it restored other flags than these, and left inexact raised after
    hypot(3, 4) (simulated on Linux with the values of the UCRT). On x86 the
    flags read are those of MXCSR, where the doubles are computed, not those of
    the x87 unit, which a C library may use; on 64-bit ARM, those of FPSR,
    which the functions of <fenv.h> of mingw-w64 from before March 2025 do not
    read, and which the port header writes there: with them, hypot and pow left
    inexact raised in FPSR, restoring it in FPCR. CORE-MATH restores the flags
    only where its own test finds the result exact, which it does not everywhere:
    cbrt(27) left inexact raised with MinGW-w64 for 32-bit x86, and pow(2,
    -1074) on 32-bit ARM: CORE-MATH rounds them right, but does not promise to
    raise no flag for them, and they are not among the cases.
  */
  void exact_results_raise_no_flag()
  {
    const int directions[] = {FE_TONEAREST, FE_UPWARD, FE_DOWNWARD, FE_TOWARDZERO};
    const char* const names[] = {"to nearest", "upward", "downward", "toward zero"};
    struct Exact { const char* name; int f; double x, y, value; };
    const Exact cases[] = {
      {"hypot(3, 4)", 0, 3.0, 4.0, 5.0},
      {"hypot(5, 12)", 0, 5.0, 12.0, 13.0},
      {"hypot(2^-1074, 0)", 0, 0x1p-1074, 0.0, 0x1p-1074},
      {"pow(9, 0.5)", 1, 9.0, 0.5, 3.0},
      {"pow(3, 7)", 1, 3.0, 7.0, 2187.0},
      {"pow(1.5, 3)", 1, 1.5, 3.0, 3.375},
      {"pow(1.125, 5)", 1, 1.125, 5.0, 1.802032470703125},
    };
    for (const Exact& c : cases) {
      for (int d = 0; d < 4; ++d) {
        volatile double x = c.x, y = c.y;
        std::fesetround(directions[d]);
        clear_exception_flags();
        const double r = gaol_core::rnd_keep(c.f == 0 ? gaol_cr_hypot(x, y) : gaol_cr_pow(x, y));
#if defined(GAOL_TESTS_HAVE_MXCSR)
        const unsigned int raised = _mm_getcsr() & 0x3du; // IE ZE OE UE PE, not DE
#elif defined(GAOL_TESTS_HAVE_FPSR)
        const unsigned int raised = static_cast<unsigned int>(fpsr_read()) & fpsr_flags(FE_ALL_EXCEPT);
#else
        const unsigned int raised = static_cast<unsigned int>(std::fetestexcept(FE_ALL_EXCEPT));
#endif
        std::fesetround(FE_UPWARD);
        check("CORE-MATH's hypot and pow: an exact result, and no exception flag",
              r == c.value && raised == 0,
              [&] {
                return std::string(c.name) + " rounding " + names[d] + " = " + show(r) + ", flags "
                     + std::to_string(raised) + " raised";
              });
      }
    }
  }

  /*
    pow at the corners where the base is 0 or +oo or the exponent infinite
    raises neither the divide-by-zero nor the invalid-operation exception, in
    the four rounding directions (GAOL v5): its bounds there are the limits of
    x^y, which no call of CORE-MATH computes, where exp(y*log(x)) took log(0),
    and CORE-MATH's pow(+0, n) for n < 0, with the divide-by-zero exception.
    The flags read are those of MXCSR on x86 and of FPSR on 64-bit ARM, as
    above.
  */
  void pow_limits_raise_no_flag()
  {
    const int directions[] = {FE_TONEAREST, FE_UPWARD, FE_DOWNWARD, FE_TOWARDZERO};
    const char* const names[] = {"to nearest", "upward", "downward", "toward zero"};
    struct Box { const char* name; interval x, y; };
    const Box boxes[] = {
      {"[0, 2]^[-1.5, -0.5]", interval(0.0, 2.0), interval(-1.5, -0.5)},
      {"[0, 1]^[-oo, 0]", interval(0.0, 1.0), interval(-inf, 0.0)},
      {"[-0, 1]^[-1, 1]", interval(-0.0, 1.0), interval(-1.0, 1.0)},
      {"[0, 0.5]^[-1e10]", interval(0.0, 0.5), interval(-1e10)},
      {"[2, +oo]^[-1.5, -0.5]", interval(2.0, inf), interval(-1.5, -0.5)},
      {"[0, +oo]^[-oo, +oo]", interval(0.0, inf), interval(-inf, inf)},
    };
    for (const Box& b : boxes) {
      for (int d = 0; d < 4; ++d) {
        std::fesetround(directions[d]);
        clear_exception_flags();
        const interval r = gaol_core::rnd_keep(gaol_ieee1788::pow(b.x, b.y));
#if defined(GAOL_TESTS_HAVE_MXCSR)
        const unsigned int raised = _mm_getcsr() & 0x5u; // IE and ZE
#elif defined(GAOL_TESTS_HAVE_FPSR)
        const unsigned int raised = static_cast<unsigned int>(fpsr_read()) & fpsr_flags(FE_DIVBYZERO | FE_INVALID);
#else
        const unsigned int raised = static_cast<unsigned int>(std::fetestexcept(FE_DIVBYZERO | FE_INVALID));
#endif
        std::fesetround(FE_UPWARD);
        check("pow at the limits: neither divide-by-zero nor invalid operation", !r.is_empty() && raised == 0,
              [&] {
                return std::string(b.name) + " rounding " + names[d] + " = " + hex(r) + ", flags "
                     + std::to_string(raised) + " raised";
              });
      }
    }
  }

  /*
    pow of a result next to the largest double raises no invalid-operation
    exception, in the four rounding directions (GAOL v5). For y*log(x) from
    709.78263 to 709.78267 (a power next to
    1.7975e308), the first phase of CORE-MATH's pow scaled its approximation
    of exp(y*log(x)) by 2^1024, an infinity, and computed Inf - Inf before the
    second phase rounded the power right: the exception was raised, and
    stopped a program that had enabled it (the rounding_direction test runs
    pow in that state). The exponents of the base 2 that did so go from
    1024 - 2^-13 to 1024 - 2^-13.9, which 1001 exponents 2^-24 apart cover
    with their margins. The first of them are 2^-43 apart, the limit being
    RHO2 of pow.c, a constant that depends on the rounding of a product: the
    first exponents to raise it were 0x1.fffffc00002c9p+9 to 0x1.fffffc00002ccp+9,
    according to the rounding direction, and a RHO2 one double too high
    leaves the exception raised for them, which 128 consecutive exponents from
    0x1.fffffc00002a0p+9 tell. The flags read are those of MXCSR on x86 and of
    FPSR on 64-bit ARM, as above. The bounds of the powers below are the two
    doubles around the power, computed with mpmath at 6000 bits apart from
    CORE-MATH and from GAOL, and so is the nearer of the two: CORE-MATH's
    values in each direction have to be them, for a negative base with an odd
    exponent too.
  */
  void pow_near_overflow_raises_no_flag()
  {
    const int directions[] = {FE_TONEAREST, FE_UPWARD, FE_DOWNWARD, FE_TOWARDZERO};
    const char* const names[] = {"to nearest", "upward", "downward", "toward zero"};
    // The invalid-operation flag raised by the call, read in MXCSR on x86 and
    // in FPSR on 64-bit ARM
    const auto power_raising_invalid = [&](int d, double x0, double y0, double& r) {
      volatile double x = x0, y = y0;
      std::fesetround(directions[d]);
      clear_exception_flags();
      r = gaol_core::rnd_keep(gaol_cr_pow(x, y));
#if defined(GAOL_TESTS_HAVE_MXCSR)
      const bool raised = (_mm_getcsr() & 0x1u) != 0; // IE
#elif defined(GAOL_TESTS_HAVE_FPSR)
      const bool raised = (fpsr_read() & 0x1u) != 0; // IOC
#else
      const bool raised = std::fetestexcept(FE_INVALID) != 0;
#endif
      std::fesetround(FE_UPWARD);
      return raised;
    };
    for (int d = 0; d < 4; ++d) {
      // 1001 exponents 2^-24 apart, then 128 consecutive doubles next to the first ones to raise the exception
      int raising = 0, tried = 0;
      double first = 0.0;
      const auto try_exponent = [&](double y) {
        double r;
        ++tried;
        if (power_raising_invalid(d, 2.0, y, r) || !std::isfinite(r)) {
          first = raising == 0 ? y : first;
          ++raising;
        }
      };
      for (int i = 0; i <= 1000; ++i) {
        try_exponent((1024.0 - 0x1p-13) + i*0x1p-24);
      }
      double y = 0x1.fffffc00002a0p+9;
      for (int i = 0; i < 128; ++i) {
        try_exponent(y);
        y = std::nextafter(y, 2048.0);
      }
      check("pow next to the largest double: no invalid-operation exception, and a finite result", raising == 0,
            [&] {
              return std::string("2^y for the exponents next to 1024 - 2^-13, rounding ") + names[d] + ": "
                   + std::to_string(raising) + " of " + std::to_string(tried) + ", the first for y = " + show(first);
            });
    }
    struct Case { const char* name; double x, y, lower, upper, nearest; };
    const Case cases[] = {
      {"2^1023.9999", 2.0, 1023.9999, 0x1.fff6ea43bd988p+1023, 0x1.fff6ea43bd989p+1023, 0x1.fff6ea43bd988p+1023},
      {"0.5^-1023.9999", 0.5, -1023.9999, 0x1.fff6ea43bd988p+1023, 0x1.fff6ea43bd989p+1023, 0x1.fff6ea43bd988p+1023},
      {"3^646.07201", 3.0, 646.07201, 0x1.fff7b2a20d545p+1023, 0x1.fff7b2a20d546p+1023, 0x1.fff7b2a20d545p+1023},
      {"10^308.254688", 10.0, 308.254688, 0x1.fff7aebc2d4d2p+1023, 0x1.fff7aebc2d4d3p+1023, 0x1.fff7aebc2d4d3p+1023},
      {"b^3000000001, b = 0x1.000003f82a1fp+0", 0x1.000003f82a1fp+0, 3000000001.0,
       0x1.fff7155c90a68p+1023, 0x1.fff7155c90a69p+1023, 0x1.fff7155c90a68p+1023},
      {"(-b)^3000000001", -0x1.000003f82a1fp+0, 3000000001.0,
       -0x1.fff7155c90a69p+1023, -0x1.fff7155c90a68p+1023, -0x1.fff7155c90a68p+1023},
    };
    for (const Case& c : cases) {
      for (int d = 0; d < 4; ++d) {
        double r;
        const bool raised = power_raising_invalid(d, c.x, c.y, r);
        // The power is no double: downward and upward round to the lower and the upper bound, toward zero to
        // the one nearer 0, and to nearest to the nearer of the two
        double expected = c.nearest;
        if (directions[d] == FE_DOWNWARD) {
          expected = c.lower;
        } else if (directions[d] == FE_UPWARD) {
          expected = c.upper;
        } else if (directions[d] == FE_TOWARDZERO) {
          expected = c.lower > 0.0 ? c.lower : c.upper;
        }
        check("pow next to the largest double: the power rounded in each direction, and no invalid-operation exception",
              !raised && r == expected,
              [&] {
                return std::string(c.name) + " rounding " + names[d] + " = " + show(r) + ", not " + show(expected)
                     + (raised ? ", invalid operation raised" : "");
              });
      }
    }
  }

  /*
    pow of an exact power of two with a huge exponent, and of powers that
    overflow or underflow by far or that fall just above 2^-1075 (GAOL v5; the
    sources of CORE-MATH of 30 November 2026, upstream commits 75519465,
    6ab02d67, 457b0640 and 4531625f, on reports of Olawale Titiloye).
    - exact_pow() of pow.c, for a base +-2^E, converted E*y to an int64_t, which
      is undefined beyond 2^63: the vendored pow before that import returned 1
      for 2^265 to the power 0x1.5b5e5d4dad97fp+1015, and
      pow([2^265], [0x1.5b5e5d4dad97fp+1015]) was [0x1.fffffffffffffp-1, 1],
      which does not enclose the power, beyond the largest double;
    - the third path of pow shifted by a negative count in qint_toi(), where
      x^y overflows or underflows by far, and by 64 places in
      subnormalize_qint(), where x^y is just above 2^-1075 (the exponent
      -1075): pow to nearest returned 0, not 2^-1074, for the six last calls.
    The calls of rounded_pow() give x, y and x^y rounded to nearest, upward,
    downward and toward zero, which mpmath computes with 3000 bits, the powers
    beyond the doubles as the largest double or an infinity, those below as 0 or
    the smallest subnormal. Their x and y are inputs that upstream added to
    pow.wc for these defects, and powers of two next to the limits where
    exact_pow() decides: 2^1024 and 2^-1075, which no double reaches, and the
    powers next to them. tests/tools/pow/beyond_values.py recomputes the values.
  */
  void pow_beyond_the_doubles()
  {
    const int directions[] = {FE_TONEAREST, FE_UPWARD, FE_DOWNWARD, FE_TOWARDZERO};
    const char* const names[] = {"to nearest", "upward", "downward", "toward zero"};
    const double max_double = 0x1.fffffffffffffp+1023;
    const double tiny = 0x1p-1074;
    // One call per case: GCC 12.2 for aarch64 misread loops over local tables
    // of structures. value: x^y to nearest, upward, downward and toward zero
    const auto rounded_pow = [&](double x0, double y0, const double (&value)[4]) {
      for (int d = 0; d < 4; ++d) {
        if (!direction_is_usable(directions[d])) {
          continue;
        }
        volatile double x = x0, y = y0;
        std::fesetround(directions[d]);
        const double r = gaol_core::rnd_keep(gaol_cr_pow(x, y));
        std::fesetround(FE_UPWARD);
        check("pow of an exact power of two with a huge exponent, and beyond the doubles: the four roundings",
              r == value[d] && std::signbit(r) == std::signbit(value[d]),
              [&] {
                return "pow(" + show(x0) + ", " + show(y0) + ") rounding " + names[d] + " = " + show(r) + ", not "
                     + show(value[d]);
              });
      }
    };
    rounded_pow(0x1p+265, 0x1.5b5e5d4dad97fp+1015, {inf, inf, max_double, max_double});
    rounded_pow(0x1p+265, -0x1.5b5e5d4dad97fp+1015, {0.0, tiny, 0.0, 0.0});
    rounded_pow(0x1p-1060, -0x1.5b5e5d4dad97fp+1014, {inf, inf, max_double, max_double});
    rounded_pow(0x1p-1060, 0x1.5b5e5d4dad97fp+1014, {0.0, tiny, 0.0, 0.0});
    rounded_pow(-0x1p+265, 0x1.5b5e5d4dad97fp+1015, {inf, inf, max_double, max_double});
    rounded_pow(0x1p+778, 0x1.dbe6a5e409b2ep+1014, {inf, inf, max_double, max_double});
    rounded_pow(0x1p-1011, -0x1.1127428849747p+1014, {inf, inf, max_double, max_double});
    rounded_pow(0x1p+256, 0x1p+2, {inf, inf, max_double, max_double});
    rounded_pow(0x1p+255, 0x1p+2, {0x1p+1020, 0x1p+1020, 0x1p+1020, 0x1p+1020});
    rounded_pow(0x1p-269, 0x1p+2, {0.0, tiny, 0.0, 0.0});
    rounded_pow(0x1p-215, 0x1.4p+2, {0.0, tiny, 0.0, 0.0});
    rounded_pow(-0x1p-269, 0x1.4p+2, {-0.0, -0.0, -tiny, -0.0});
    rounded_pow(-0x1p+256, 0x1.4p+2, {-inf, -max_double, -inf, -max_double});
    rounded_pow(0x1.fb1d1af0700c8p+0, 0x1.644633534dacbp+1023, {inf, inf, max_double, max_double});
    rounded_pow(0x1.0658d24e574cep-55, 0x1.38eda50658a72p+4, {tiny, tiny, 0.0, 0.0});
    rounded_pow(0x1.24ca38b2adf03p+63, -0x1.102dceb381305p+4, {tiny, tiny, 0.0, 0.0});
    rounded_pow(0x1.34d3b1bd97a75p-2, 0x1.36cfafb6a7d83p+9, {tiny, tiny, 0.0, 0.0});
    rounded_pow(0x1.ce211011f3268p-64, 0x1.10606cf3218bbp+4, {tiny, tiny, 0.0, 0.0});
    rounded_pow(0x1.164b8cff77d8cp+2, -0x1.faf6701d08b6cp+8, {tiny, tiny, 0.0, 0.0});
    rounded_pow(0x1.3f5a74a06b22cp+9, -0x1.cd6c2389b113cp+6, {tiny, tiny, 0.0, 0.0});
    // The enclosures: beyond the largest double, and below the smallest subnormal
    const interval over = pow(interval(0x1p+265), interval(0x1.5b5e5d4dad97fp+1015));
    check("pow([2^265], [0x1.5b5e5d4dad97fp+1015]) is [the largest double, +oo]",
          over.left() == max_double && over.right() == inf, [&] { return hex(over); });
    const interval under = pow(interval(0x1p+265), interval(-0x1.5b5e5d4dad97fp+1015));
    check("pow([2^265], [-0x1.5b5e5d4dad97fp+1015]) is [0, the smallest subnormal]",
          under.left() == 0.0 && under.right() == tiny, [&] { return hex(under); });
    const interval small = pow(interval(0x1p-1060), interval(-0x1.5b5e5d4dad97fp+1014));
    check("pow([2^-1060], [-0x1.5b5e5d4dad97fp+1014]) is [the largest double, +oo]",
          small.left() == max_double && small.right() == inf, [&] { return hex(small); });
  }

  void elementary_functions()
  {
    const std::vector<double> v = arguments();

    compare("exp", gaol_cr_exp, [](const interval& x) { return exp(x); }, v);
    compare("log", gaol_cr_log, [](const interval& x) { return log(x); }, v);
    compare("sin", gaol_cr_sin, [](const interval& x) { return sin(x); }, v);
    compare("cos", gaol_cr_cos, [](const interval& x) { return cos(x); }, v);
    compare("tan", gaol_cr_tan, [](const interval& x) { return tan(x); }, v);
    compare("asin", gaol_cr_asin, [](const interval& x) { return asin(x); }, v);
    compare("acos", gaol_cr_acos, [](const interval& x) { return acos(x); }, v);
    compare("atan", gaol_cr_atan, [](const interval& x) { return atan(x); }, v);
    compare("sinh", gaol_cr_sinh, [](const interval& x) { return sinh(x); }, v);
    compare("cosh", gaol_cr_cosh, [](const interval& x) { return cosh(x); }, v);
    compare("tanh", gaol_cr_tanh, [](const interval& x) { return tanh(x); }, v);
    compare("asinh", gaol_cr_asinh, [](const interval& x) { return asinh(x); }, v);
    compare("acosh", gaol_cr_acosh, [](const interval& x) { return acosh(x); }, v);
    compare("atanh", gaol_cr_atanh, [](const interval& x) { return atanh(x); }, v);
    // The exponentials and the logarithms in base 2 and 10, which IEEE
    // 1788-2015 requires (Table 9.1, GAOL v5)
    compare("exp2", gaol_cr_exp2, [](const interval& x) { return exp2(x); }, v);
    compare("exp10", gaol_cr_exp10, [](const interval& x) { return exp10(x); }, v);
    compare("log2", gaol_cr_log2, [](const interval& x) { return log2(x); }, v);
    compare("log10", gaol_cr_log10, [](const interval& x) { return log10(x); }, v);
    // The forward functions IEEE 1788-2015 recommends (Table 10.5, GAOL v5)
    compare("expm1", gaol_cr_expm1, [](const interval& x) { return expm1(x); }, v);
    compare("exp2m1", gaol_cr_exp2m1, [](const interval& x) { return exp2m1(x); }, v);
    compare("exp10m1", gaol_cr_exp10m1, [](const interval& x) { return exp10m1(x); }, v);
    compare("sinpi", gaol_cr_sinpi, [](const interval& x) { return sinpi(x); }, v);
    compare("cospi", gaol_cr_cospi, [](const interval& x) { return cospi(x); }, v);
    compare("tanpi", gaol_cr_tanpi, [](const interval& x) { return tanpi(x); }, v);
    compare("atanpi", gaol_cr_atanpi, [](const interval& x) { return atanpi(x); }, v);
    compare("acospi", gaol_cr_acospi, [](const interval& x) { return acospi(x); }, v);
    compare("log1p", gaol_cr_log1p, [](const interval& x) { return log1p(x); }, v);
    compare("log2p1", gaol_cr_log2p1, [](const interval& x) { return log2p1(x); }, v);
    compare("log10p1", gaol_cr_log10p1, [](const interval& x) { return log10p1(x); }, v);
    compare("rsqrt", gaol_cr_rsqrt, [](const interval& x) { return rsqrt(x); }, v);
    compare("asinpi", gaol_cr_asinpi, [](const interval& x) { return asinpi(x); }, v);
    // The error function and its complement, which IEEE 1788-2015 does not
    // name (GAOL v5)
    compare("erf", gaol_cr_erf, [](const interval& x) { return erf(x); }, v);
    compare("erfc", gaol_cr_erfc, [](const interval& x) { return erfc(x); }, v);
  }

  /* CORE-MATH gives the same value whatever the rounding direction it is called
     in, when that value is exact: the directed roundings of an exact result are
     that result. This checks the values GAOL relies on being exact. */
  void exact_values()
  {
    struct Case { const char* name; double (*f)(double); double x; double value; };
    const Case cases[] = {
      {"exp(0)", gaol_cr_exp, 0.0, 1.0},
      {"log(1)", gaol_cr_log, 1.0, 0.0},
      {"sin(0)", gaol_cr_sin, 0.0, 0.0},
      {"cos(0)", gaol_cr_cos, 0.0, 1.0},
      {"tan(0)", gaol_cr_tan, 0.0, 0.0},
      {"asin(0)", gaol_cr_asin, 0.0, 0.0},
      {"acos(1)", gaol_cr_acos, 1.0, 0.0},
      {"atan(0)", gaol_cr_atan, 0.0, 0.0},
      {"sinh(0)", gaol_cr_sinh, 0.0, 0.0},
      {"cosh(0)", gaol_cr_cosh, 0.0, 1.0},
      {"tanh(0)", gaol_cr_tanh, 0.0, 0.0},
      {"asinh(0)", gaol_cr_asinh, 0.0, 0.0},
      {"acosh(1)", gaol_cr_acosh, 1.0, 0.0},
      {"atanh(0)", gaol_cr_atanh, 0.0, 0.0},
      {"exp2(0)", gaol_cr_exp2, 0.0, 1.0},
      {"exp2(3)", gaol_cr_exp2, 3.0, 8.0},
      {"exp2(-1)", gaol_cr_exp2, -1.0, 0.5},
      {"exp2(1023)", gaol_cr_exp2, 1023.0, 0x1p1023},
      {"exp10(0)", gaol_cr_exp10, 0.0, 1.0},
      {"exp10(2)", gaol_cr_exp10, 2.0, 100.0},
      {"exp10(22)", gaol_cr_exp10, 22.0, 1e22},
      {"log2(1)", gaol_cr_log2, 1.0, 0.0},
      {"log2(8)", gaol_cr_log2, 8.0, 3.0},
      {"log2(0.25)", gaol_cr_log2, 0.25, -2.0},
      {"log10(1)", gaol_cr_log10, 1.0, 0.0},
      {"log10(100)", gaol_cr_log10, 100.0, 2.0},
      {"log10(1e22)", gaol_cr_log10, 1e22, 22.0},
      {"log1p(0)", gaol_cr_log1p, 0.0, 0.0},
      {"log2p1(1)", gaol_cr_log2p1, 1.0, 1.0},
      {"log2p1(-1/2)", gaol_cr_log2p1, -0.5, -1.0},
      {"log2p1(2^53 - 1)", gaol_cr_log2p1, 9007199254740991.0, 53.0},
      {"log10p1(9)", gaol_cr_log10p1, 9.0, 1.0},
      {"log10p1(10^15 - 1)", gaol_cr_log10p1, 999999999999999.0, 15.0},
      {"rsqrt(4)", gaol_cr_rsqrt, 4.0, 0.5},
      {"rsqrt(2^-1074)", gaol_cr_rsqrt, 0x1p-1074, 0x1p537},
      {"asinpi(1)", gaol_cr_asinpi, 1.0, 0.5},
      {"asinpi(-1)", gaol_cr_asinpi, -1.0, -0.5},
      {"erf(0)", gaol_cr_erf, 0.0, 0.0},
      {"erf(+oo)", gaol_cr_erf, GAOL_INFINITY, 1.0},
      {"erf(-oo)", gaol_cr_erf, -GAOL_INFINITY, -1.0},
      {"erfc(0)", gaol_cr_erfc, 0.0, 1.0},
      {"erfc(+oo)", gaol_cr_erfc, GAOL_INFINITY, 0.0},
      {"erfc(-oo)", gaol_cr_erfc, -GAOL_INFINITY, 2.0},
    };
    for (const Case& c : cases) {
      double lo, hi;
      tightest(c.f, c.x, lo, hi);
      std::fesetround(FE_UPWARD);
      check(std::string("CORE-MATH is exact at ") + c.name,
            lo == c.value && hi == c.value,
            [&] { return std::string(c.name) + " = [" + show(lo) + ", " + show(hi) + "]"; });
    }
  }

  /* pow and atan2 take two arguments: the same comparison, on pairs. */
  void two_arguments()
  {
    std::mt19937_64 gen(20260921u);
    const double bases[] = {0.5, 1.5, 2.0, 3.0, 10.0, 0.125, 7.25, 1e10, 1e-10};
    const double exponents[] = {0.0, 1.0, 2.0, 3.0, -1.0, -2.0, 0.5, -0.5, 1.0 / 3.0, 12.0, -7.5};
    for (double b : bases) {
      for (double e : exponents) {
#if GAOL_SOFT_FMA
        std::fesetround(FE_UPWARD);
        const double hi = gaol_cr_pow(b, e);
        const double lo = hi; // the value rounded downward is not computed (see direction_is_usable())
#else
        std::fesetround(FE_DOWNWARD);
        const double lo = gaol_cr_pow(b, e);
        std::fesetround(FE_UPWARD);
        const double hi = gaol_cr_pow(b, e);
#endif
        if (!std::isfinite(lo) || !std::isfinite(hi)) {
          continue;
        }
        const interval got = evaluate("pow", [&] { return pow(interval(b, b), interval(e, e)); },
                                      [&] { return "pow(" + show(b) + ", " + show(e) + ")"; });
        check("pow: encloses the tightest bounds",
              !got.is_empty() && got.left() <= lo && got.right() >= hi,
              [&] {
                return "pow(" + show(b) + ", " + show(e) + ") = [" + show(got.left()) + ", "
                     + show(got.right()) + "] rather than [" + show(lo) + ", " + show(hi) + "]";
              });
      }
    }
    for (int i = 0; i < 2000; ++i) {
      const double y = (double)(int64_t)(gen() % 200001 - 100000) / 100.0;
      const double x = (double)(int64_t)(gen() % 200001 - 100000) / 100.0;
      if (x == 0.0 && y == 0.0) {
        continue;
      }
#if GAOL_SOFT_FMA
      std::fesetround(FE_UPWARD);
      const double hi = gaol_cr_atan2(y, x);
      const double lo = hi; // the value rounded downward is not computed (see direction_is_usable())
#else
      std::fesetround(FE_DOWNWARD);
      const double lo = gaol_cr_atan2(y, x);
      std::fesetround(FE_UPWARD);
      const double hi = gaol_cr_atan2(y, x);
#endif
      const interval got = evaluate("atan2", [&] { return atan2(interval(y, y), interval(x, x)); },
                                    [&] { return "atan2(" + show(y) + ", " + show(x) + ")"; });
      check("atan2: encloses the tightest bounds",
            !got.is_empty() && got.left() <= lo && got.right() >= hi,
            [&] {
              return "atan2(" + show(y) + ", " + show(x) + ") = [" + show(got.left()) + ", "
                   + show(got.right()) + "] rather than [" + show(lo) + ", " + show(hi) + "]";
            });
    }
  }

  // |x| = m 2^e, m an odd integer, for a finite x other than 0
  void odd_times_power_of_two(double x, std::uint64_t& m, std::int64_t& e)
  {
    int ex;
    const double f = std::frexp(std::fabs(x), &ex); // |x| = f 2^ex, 1/2 <= f < 1
    m = static_cast<std::uint64_t>(std::ldexp(f, 53)); // exact
    e = static_cast<std::int64_t>(ex) - 53;
    while (m % 2 == 0) {
      m /= 2;
      ++e;
    }
  }

  // The integer c whose 2^k-th power is m, or 0 where there is none, for an odd m < 2^53 and k >= 1: the
  // largest c with c^(2^k) <= m, by a search over the integers
  std::uint64_t integer_root(std::uint64_t m, int k)
  {
    const auto at_most_m = [&](std::uint64_t c) { // c^(2^k) <= m
      std::uint64_t p = c;
      for (int i = 0; i < k; ++i) {
        if (p > 0xffffffffu || p*p > m) {
          return false;
        }
        p *= p;
      }
      return p <= m;
    };
    std::uint64_t lo = 1, hi = static_cast<std::uint64_t>(1) << 27; // c^2 <= m < 2^53
    while (lo < hi) {
      const std::uint64_t mid = lo + (hi - lo + 1)/2;
      if (at_most_m(mid)) {
        lo = mid;
      } else {
        hi = mid - 1;
      }
    }
    std::uint64_t p = lo;
    for (int i = 0; i < k; ++i) {
      p *= p;
    }
    return (p == m) ? lo : 0;
  }

  // n 2^e
  Dyadic scaled(const Natural& n, long e)
  {
    Dyadic d;
    d.sign = 1;
    d.m = n;
    d.e = e;
    return d;
  }

  /* What x^y is, for a finite x > 0 other than 1 and a finite y other than 0:
     the reference of pow_exact_at_corners(), computed apart from GAOL, whose
     pow_is_double() decides with square roots and products of doubles, and
     from CORE-MATH, with integers and the exact arithmetic of gaol_tests.h.
     x = m 2^e and y = a 2^q, m and a odd integers.
     - q >= 0, y an integer: x^y = m^y 2^(e y), rational.
     - q < 0, k = -q: a and 2^k are coprime, and x^y is rational where x is the
       2^k-th power of a rational, which is c 2^f with c odd, x being dyadic:
       m = c^(2^k), e = f 2^k, and x^y = c^a 2^(f a); irrational otherwise,
       2^(e a/2^k) being so where 2^k does not divide e. As |e| <= 1074, k <= 10
       for m = 1, and as 3 <= c, 3^(2^k) <= m < 2^53, k <= 5 for m >= 3.
     A rational x^y, c^A 2^s, is a double where A > 0, c^A < 2^53, s >= -1074
     and c^A 2^s < 2^1024, and the midpoint of two doubles where c^A has 54
     bits. Its value is kept where c^|A| < 2^200: beyond, which A > 200 gives,
     x^y is known to be neither a double nor a midpoint. A value beyond 2^1100,
     or below 2^-1100, is taken as 2^1100 or 2^-1100, which round to the same
     doubles.
     An irrational x^y, y = A/2^k, is the 2^k-th root of the rational x^A,
     which is kept where k <= 6, m^|A| < 2^400 and |e A| <= 2^18: a double
     d > 0 is above x^y where d^(2^k), exact, is above x^A, and no double is
     x^y. These are the square roots of pow.c for y = 0.5, and the other
     roots its first phase rounds. */
  struct Power
  {
    enum Kind { irrational, rational, beyond } kind = irrational; // beyond: rational, c^|A| >= 2^200
    bool is_double = false;
    Exact value;
    int root = 0; // irrational, and x^y = radicand^(1/2^root) where root > 0
    Exact radicand;
    std::string text; // c^A 2^s, or (m^A 2^s)^(1/2^k)
  };

  // Where x^y is irrational, y = A/2^k, k = -q, x = m 2^e: x^y = (x^A)^(1/2^k), x^A = m^A 2^(e A)
  void root_of_rational(Power& r, std::uint64_t m, std::int64_t e, std::int64_t q, std::int64_t A)
  {
    const std::int64_t k = -q, magnitude = (A < 0) ? -A : A, limit = static_cast<std::int64_t>(1) << 18;
    if (k > 6 || magnitude > limit || (e < 0 ? -e : e)*magnitude > limit) {
      return;
    }
    const Natural bound = Natural(1u).shifted_left(400);
    Natural p(1u); // m^|A|
    for (std::int64_t i = 0; m != 1 && i < magnitude; ++i) {
      p = p*Natural(m);
      if (compare(p, bound) >= 0) {
        return;
      }
    }
    const std::int64_t s = e*A;
    r.root = static_cast<int>(k);
    r.radicand = (A > 0) ? exact(scaled(p, static_cast<long>(s)))
                         : quotient(scaled(Natural(1u), static_cast<long>(s)), scaled(p, 0));
    r.text = "(" + (m == 1 ? std::string() : std::to_string(m) + "^" + std::to_string(A) + " ") + "2^"
           + std::to_string(s) + ")^(1/" + std::to_string(static_cast<std::int64_t>(1) << k) + ")";
  }

  Power power_of(double x, double y)
  {
    Power r;
    std::uint64_t m, a;
    std::int64_t e, q;
    odd_times_power_of_two(x, m, e);
    odd_times_power_of_two(y, a, q);
    std::uint64_t c = m;
    std::int64_t f = e;
    if (q < 0) {
      const std::int64_t k = -q, signed_a = (y < 0.0) ? -static_cast<std::int64_t>(a) : static_cast<std::int64_t>(a);
      if (k > (m == 1 ? 10 : 5) || e % (static_cast<std::int64_t>(1) << k) != 0) {
        root_of_rational(r, m, e, q, signed_a);
        return r;
      }
      if (m != 1) {
        c = integer_root(m, static_cast<int>(k));
        if (c == 0) {
          root_of_rational(r, m, e, q, signed_a);
          return r;
        }
      }
      f = e/(static_cast<std::int64_t>(1) << k);
    }
    // x^y = c^A 2^(f A), A = a for q < 0 and y for q >= 0
    const double magnitude = (q < 0) ? static_cast<double>(a) : std::fabs(y);
    const int sign = (y < 0.0) ? -1 : 1;
    const double limit = (c == 1) ? 2097152.0 : 200.0; // |f A| >= 2^21 for c = 1, c^|A| >= 3^201 for c >= 3
    if (magnitude > limit) {
      if (c != 1) {
        r.kind = Power::beyond;
        r.text = std::to_string(c) + "^" + (sign < 0 ? "-" : "") + "A, A > 200";
        return r;
      }
      r.kind = Power::rational;
      const bool above = (f > 0) == (sign > 0);
      r.value = exact(scaled(Natural(1u), above ? 1100 : -1100));
      r.text = std::string("2^") + (above ? "" : "-") + "s, s > 2^21";
      return r;
    }
    const std::int64_t A = sign*static_cast<std::int64_t>(magnitude), s = f*A;
    Natural p(1u); // c^|A|
    std::uint64_t small = 1; // c^|A| while it is below 2^53, 0 beyond
    for (std::int64_t i = 0; c != 1 && i < (A < 0 ? -A : A); ++i) {
      p = p*Natural(c);
      small = (small != 0 && small <= ((static_cast<std::uint64_t>(1) << 53) - 1)/c) ? small*c : 0;
    }
    if (compare(p, Natural(1u).shifted_left(200)) >= 0) {
      r.kind = Power::beyond;
      r.text = std::to_string(c) + "^" + std::to_string(A) + " 2^" + std::to_string(s);
      return r;
    }
    r.kind = Power::rational;
    r.text = (c == 1 ? "" : std::to_string(c) + "^" + std::to_string(A) + " ") + "2^" + std::to_string(s);
    if (s > 1300 || s < -1300) { // c^|A| < 2^200: x^y beyond 2^1100, or below 2^-1100
      r.value = exact(scaled(Natural(1u), (s > 0) ? 1100 : -1100));
      return r;
    }
    if (A > 0 || c == 1) {
      int bits = 0;
      while (small >> bits != 0) {
        ++bits;
      }
      r.is_double = small != 0 && s >= -1074 && s + bits <= 1024;
      r.value = exact(scaled(p, static_cast<long>(s)));
    } else {
      r.value = quotient(scaled(Natural(1u), static_cast<long>(s)), scaled(p, 0));
    }
    return r;
  }

  // The sign of d - x^y, d being a double, infinite or not, where power_of() knows x^y: rational, or the
  // 2^k-th root of a rational
  int compare_with(double d, const Power& power)
  {
    if (power.kind == Power::rational) {
      return compare(d, power.value);
    }
    if (!(d > 0.0)) {
      return -1;
    }
    if (d == inf) {
      return 1;
    }
    Dyadic t = dyadic(d); // d^(2^k)
    for (int i = 0; i < power.root; ++i) {
      t = t*t;
    }
    return compare(exact(t), power.radicand);
  }

  /* The bounds of pow(x, y) at the corners of a box, where x^y is a double
     (GAOL v5). GAOL takes CORE-MATH's value in the upward rounding as the upper
     bound and the double below it as the lower one, unless x^y is a double,
     which is then the lower bound: pow([4], 0.5) was [2 - 2^-52, 2]. x^y is a
     double for x = 2^p and y = t/p, t an integer of [-1074, 1023], and for
     x = c^(2^k) 2^(f 2^k), c odd, and y = a/2^k, a > 0, where c^a < 2^53 and
     c^a 2^(f a) is within the doubles; for no other pair, however near. The
     pairs below are those, at the edges of the doubles too (subnormal bases
     and powers, 2^-1074, f a from -1077 to -1074, the largest powers and the
     first beyond, 3^33 and 3^34), the integers from 2 to 100 to the powers
     a/2^k, k <= 3 (the roots of the squares and of the fourth powers, 81^(3/4)
     among them, and 17, 33..., 1 modulo 8 but no squares), midpoints between
     two doubles, c^a odd of 54 bits, whose power is small enough for
     CORE-MATH to compute it exactly (3^34 2^-1020, 459^6 2^-1032, 197^7 2^-1008
     and 2^-1015, 29^11 2^-1045), the neighbours of each (the double above and
     below x, then y), a power of two whose product p*y rounds to an integer
     without being one (8 to the double nearest 1/3, whose 3y is 1 - 2^-54, and
     to the double above), and random pairs.

     The bounds have to be the tightest ones: the lower bound RD(x^y) at every
     pair, which is x^y where it is a double, and the upper one RU(x^y). Where
     x^y is rational, the reference is x^y itself, which power_of() computes
     exactly, apart from GAOL and from CORE-MATH; where it is the 2^k-th root
     of a rational, y = A/2^k with k <= 6, the doubles are compared with it
     exactly too, d^(2^k) with x^A. CORE-MATH's values in the two directed
     roundings have to be its roundings too. Elsewhere, x^y irrational with
     more digits in y, or rational of too many digits, it is neither a double
     nor the midpoint of two, and the reference is CORE-MATH's values downward
     and upward, which have to be two neighbouring doubles. Wherever x^y is no
     double, GAOL's bounds have to differ, which needs no reference. So a
     fault of CORE-MATH is told apart from one of GAOL's bounds: on 32-bit
     ARM, CORE-MATH rounded to nearest in every direction the midpoints it
     computes exactly (see exact_pow() in
     3rd/math-core/src/binary64/pow/pow.c), and GAOL's upper bound, its value
     upward, was below x^y there; compiled by Visual C++, CORE-MATH returned
     -0 rounding downward where x^y is between 2^-1075 and about 2^-947; and
     on a 32-bit x86 Windows, with Visual C++ and with MinGW-w64 at -O0, the
     square root it takes for y = 0.5 was rounded to nearest in every
     direction, and GAOL's upper bound of pow([x], [0.5]) was below the root
     at subnormal x (see gaol/math/gaol_core_math_port.h). A reference taken
     from CORE-MATH alone took the first and the last for faults of the lower
     bound, or checked no bound.

     The box [x] x [y] is degenerate, and pow takes pown for an integer y: the
     box is then [y, next(y)] or [prev(y), y], the one whose lower bound is at
     y, and the other for the upper bound. The pairs are made in the rounding to
     nearest, whatever the direction the tests before left. */
  void pow_exact_at_corners()
  {
    std::vector<std::pair<double, double>> pairs;
    const auto add = [&](double x, double y) {
      pairs.push_back({x, y});
      pairs.push_back({next_float(x), y});
      pairs.push_back({previous_float(x), y});
      pairs.push_back({x, next_float(y)});
      pairs.push_back({x, previous_float(y)});
    };
    std::fesetround(FE_TONEAREST);
    // Powers of two: 2^p to the power t/p, t around the ends of the range of doubles
    for (int p : {-1074, -1073, -1023, -1022, -538, -537, -100, -3, -2, -1, 1, 2, 3, 10, 511, 512, 1000, 1023}) {
      const double x = std::ldexp(1.0, p);
      for (int t : {-1075, -1074, -1073, -1022, -100, -3, -1, 1, 2, 3, 100, 1023, 1024}) {
        add(x, (double)t / (double)p);
      }
      for (double y : {0.5, 0.25, 1.5, 2.0, 3.0, 33.0, -0.5, -1.0, -2.0, 0x1.5555555555555p-2, 0x1.5555555555556p-2}) {
        add(x, y);
      }
    }
    // c^(2^k) 2^(f 2^k) to the powers a/2^k. c^a is below 2^53 up to a = 33 for c = 3
    // (3^33 = 5559060566555523), and above it for a = 34. f = -537 and -358 give subnormal bases and
    // powers, 3 2^-537 = (9 2^-1074)^(1/2) and 27 2^-1074 = (9 2^-716)^(3/2) among them, f = -538, -359 and
    // -215 the exponents f a = -1076, -1077 and -1075 just below the least double, and f = 340 a power
    // beyond the largest double whose exponent f a is not: (9 2^680)^(3/2) = 27 2^1020
    struct Corner
    {
      int c, f, k, a;
    };
    std::vector<Corner> corners;
    for (int k = 0; k <= 6; ++k) {
      for (int c : {3, 5, 7, 9, 15, 255, 257, 65537, 67108865}) {
        for (int f : {-538, -537, -359, -358, -215, -30, -1, 0, 1, 20, 340}) {
          for (int a : {1, 2, 3, 5, 7, 9, 31, 32, 33, 34, -1, -3}) {
            if (k == 0 || a % 2 != 0) {
              corners.push_back({c, f, k, a});
            }
          }
        }
      }
    }
    // Midpoints that CORE-MATH computes exactly, (3 2^-30)^34 among those above
    corners.push_back({459, -172, 0, 6});
    corners.push_back({197, -144, 0, 7});
    corners.push_back({197, -145, 1, 7});
    corners.push_back({29, -95, 2, 11});
    for (const Corner& corner : corners) {
      double m = corner.c;
      for (int i = 0; i < corner.k; ++i) {
        m *= m; // c^(2^k), exact below 2^53
      }
      if (m < 9007199254740992.0) {
        add(std::ldexp(m, corner.f*(1 << corner.k)), (double)corner.a/std::ldexp(1.0, corner.k));
      }
    }
    // The integers from 2 to 100 to the powers a/2^k, k <= 3
    for (int x = 2; x <= 100; ++x) {
      for (int k = 0; k <= 3; ++k) {
        for (int a = -3; a <= 34; ++a) {
          if (a != 0 && (k == 0 || a % 2 != 0)) {
            add((double)x, (double)a/(double)(1 << k));
          }
        }
      }
    }
    // Random pairs, drawn one number at a time, the same whatever the order in which a compiler evaluates
    // the arguments of a function
    std::mt19937_64 gen(20260929u);
    for (int i = 0; i < 4000; ++i) {
      const double significand = 1.0 + (double)(gen() >> 11)/9007199254740992.0;
      const int exponent = (int)(gen() % 200) - 100;
      const double numerator = (double)((int)(gen() % 2049) - 1024);
      const int k = (int)(gen() % 6);
      add(std::ldexp(significand, exponent), numerator/(double)(1 << k));
    }
    int doubles = 0, rationals = 0, roots = 0;
    for (const std::pair<double, double>& pair : pairs) {
      const double x = pair.first, y = pair.second;
      if (!(x > 0.0) || x == 1.0 || y == 0.0 || !std::isfinite(x) || !std::isfinite(y)) {
        continue;
      }
      std::fesetround(FE_TONEAREST);
      const Power power = power_of(x, y);
#if GAOL_SOFT_FMA
      // the value rounded downward is not computed (see direction_is_usable()): where x^y is no double it is
      // the double below the one rounded upward, which is where lo is used
      std::fesetround(FE_UPWARD);
      const double hi = gaol_cr_pow(x, y);
      const double lo = previous_double(hi);
#else
      std::fesetround(FE_DOWNWARD);
      const double lo = gaol_cr_pow(x, y);
      std::fesetround(FE_UPWARD);
      const double hi = gaol_cr_pow(x, y);
#endif
      const auto describe = [&] { return "pow(" + show(x) + ", " + show(y) + ")"; };
      const bool rational = power.kind == Power::rational, known = rational || power.root > 0;
      const auto power_text = [&] {
        return std::string(", x^y being ") + (power.text.empty() ? "irrational" : power.text);
      };
      // Where x^y is known: whether d <= x^y, and whether d >= x^y
      const auto at_most = [&](double d) { return compare_with(d, power) <= 0; };
      const auto at_least = [&](double d) { return compare_with(d, power) >= 0; };
      // CORE-MATH's values: x^y rounded where it is known exactly, two neighbouring doubles elsewhere,
      // x^y being then no double
      bool reference = true;
      if (known) {
        rationals += rational;
        roots += !rational;
        doubles += power.is_double;
        check(rational ? "pow: CORE-MATH's pow is x^y rounded downward and upward where x^y is rational"
                       : "pow: CORE-MATH's pow is x^y rounded downward and upward where x^y is a 2^k-th root, k <= 6",
              (GAOL_SOFT_FMA || (at_most(lo) && !at_most(next_double(lo)))) && at_least(hi) && !at_least(previous_double(hi)),
              [&] { return describe() + " is " + show(lo) + " downward and " + show(hi) + " upward" + power_text(); });
      } else {
        reference = !std::signbit(lo) && hi == next_double(lo);
        check("pow: CORE-MATH's pow downward and upward are neighbouring doubles where x^y is not known exactly",
              reference,
              [&] { return describe() + " is " + show(lo) + " downward and " + show(hi) + " upward" + power_text(); });
      }
      const bool integer = std::floor(y) == y;
      const interval at_lower = !integer ? interval(y, y) : (x > 1.0 ? interval(y, next_float(y)) : interval(previous_float(y), y));
      const interval at_upper = !integer ? interval(y, y) : (x > 1.0 ? interval(previous_float(y), y) : interval(y, next_float(y)));
      const interval got = evaluate("pow", [&] { return pow(interval(x, x), at_lower); }, describe);
      const interval got_upper = !integer ? got : evaluate("pow", [&] { return pow(interval(x, x), at_upper); }, describe);
      const double l = got.is_empty() ? inf : got.left(), u = got_upper.is_empty() ? -inf : got_upper.right();
      if (!integer && !power.is_double) {
        check("pow: the bounds differ where x^y is not a double", l < u,
              [&] { return describe() + " is [" + show(l) + ", " + show(u) + "]" + power_text(); });
      }
      if (!known && !reference) {
        continue; // no reference
      }
      const auto lower = [&] {
        return describe() + " has the lower bound " + show(l) + (known ? power_text() : " rather than " + show(lo));
      };
      const auto upper = [&] {
        return describe() + " has the upper bound " + show(u) + (known ? power_text() : " rather than " + show(hi));
      };
      const bool lower_sound = known ? at_most(l) : l <= lo;
      const bool upper_sound = known ? at_least(u) : u >= hi;
      check("pow: the lower bound is at most x^y", lower_sound, lower);
      check(power.is_double ? "pow: the lower bound is x^y where it is a double"
                            : "pow: the lower bound is the tightest one where x^y is not a double",
            lower_sound && (known ? !at_most(next_double(l)) : l == lo), lower);
      check("pow: the upper bound is at least x^y", upper_sound, upper);
      check("pow: the upper bound is the tightest one",
            upper_sound && (known ? !at_least(previous_double(u)) : u == hi), upper);
    }
    check("pow: powers that are doubles among the pairs", doubles >= 3000,
          [&] { return std::to_string(doubles) + " of them"; });
    check("pow: powers known exactly among the pairs", rationals >= 8000,
          [&] { return std::to_string(rationals) + " of them"; });
    check("pow: powers known as 2^k-th roots among the pairs", roots >= 1000,
          [&] { return std::to_string(roots) + " of them"; });
  }

  /* pow(x, y) at a tiny exponent with flush-to-zero set (GAOL v5), as a
     program linked with -Ofast has it (crtfastmath.o): 1024 y, of which the
     test of whether x^y is a double makes an integer, is then 0 for
     |y| < 2^-1032, and x^y was taken for x^0 = 1, the lower bound of
     pow([0.5], [2^-1074]), above 0.5^(2^-1074) < 1. x86 only, where MXCSR is,
     and where the processor honours flush-to-zero; the other effects of
     flush-to-zero on GAOL's bounds are not looked at here. */
  void pow_with_flush_to_zero()
  {
#ifdef GAOL_TESTS_HAVE_MXCSR
    const unsigned int flush_to_zero = 0x8000u, saved = _mm_getcsr() & flush_to_zero;
    // Whether the processor flushes 1024 2^-1074 to 0. The product is written to volatile memory before
    // the mode is cleared: GCC and Clang, which do not model MXCSR, might compute it afterwards otherwise
    volatile double least = 0x1p-1074, product;
    _mm_setcsr(_mm_getcsr() | flush_to_zero);
    product = 1024.0*least;
    _mm_setcsr((_mm_getcsr() & ~flush_to_zero) | saved);
    if (product != 0.0) {
      std::printf("Flush-to-zero is not honoured: pow with it is not checked\n");
      return;
    }
    _mm_setcsr(_mm_getcsr() | flush_to_zero);
    const interval point = pow(interval(0.5), interval(0x1p-1074));
    const interval box = pow(interval(0.5, 0.75), interval(0x1p-1074, 0x1p-1070));
    _mm_setcsr((_mm_getcsr() & ~flush_to_zero) | saved);
    check("pow with flush-to-zero: the lower bound is below x^y < 1", !point.is_empty() && point.left() < 1.0,
          [&] { return "pow([0.5], [0x1p-1074]) = " + hex(point); });
    check("pow with flush-to-zero: the lower bound is below x^y < 1", !box.is_empty() && box.left() < 1.0,
          [&] { return "pow([0.5, 0.75], [0x1p-1074, 0x1p-1070]) = " + hex(box); });
#else
    std::printf("No control register of the SSE instructions: pow with flush-to-zero is not checked\n");
#endif
  }

  /* The bounds GAOL gives of the exponentials and the logarithms in base 2 and
     10 where the value is a double: they are that double, not the one below it
     (GAOL v5). Where the value is not a double, the bounds are checked
     against the tightest ones by compare() above. */
  void base_two_and_ten_exact()
  {
    struct Case { const char* name; std::function<interval(double)> f; double x; double value; };
    const Case cases[] = {
      {"exp2", [](double x) { return exp2(interval(x, x)); }, 0.0, 1.0},
      {"exp2", [](double x) { return exp2(interval(x, x)); }, 3.0, 8.0},
      {"exp2", [](double x) { return exp2(interval(x, x)); }, -1.0, 0.5},
      {"exp2", [](double x) { return exp2(interval(x, x)); }, -1074.0, 0x1p-1074},
      {"exp2", [](double x) { return exp2(interval(x, x)); }, 1023.0, 0x1p1023},
      {"exp10", [](double x) { return exp10(interval(x, x)); }, 0.0, 1.0},
      {"exp10", [](double x) { return exp10(interval(x, x)); }, 2.0, 100.0},
      {"exp10", [](double x) { return exp10(interval(x, x)); }, 22.0, 1e22},
      {"log2", [](double x) { return log2(interval(x, x)); }, 1.0, 0.0},
      {"log2", [](double x) { return log2(interval(x, x)); }, 8.0, 3.0},
      {"log2", [](double x) { return log2(interval(x, x)); }, 0.25, -2.0},
      {"log2", [](double x) { return log2(interval(x, x)); }, 0x1p-1074, -1074.0},
      {"log10", [](double x) { return log10(interval(x, x)); }, 1.0, 0.0},
      {"log10", [](double x) { return log10(interval(x, x)); }, 100.0, 2.0},
      {"log10", [](double x) { return log10(interval(x, x)); }, 1e22, 22.0},
    };
    for (const Case& c : cases) {
      const std::string name = std::string(c.name) + ": the value that is a double is a bound";
      const interval got = c.f(c.x);
      check(name, !got.is_empty() && got.left() == c.value && got.right() == c.value,
            [&] {
              return std::string(c.name) + "(" + show(c.x) + ") = ["
                   + (got.is_empty() ? std::string("empty")
                                     : show(got.left()) + ", " + show(got.right()))
                   + "] rather than [" + show(c.value) + "]";
            });
    }
    /* Every power of ten that is a double, 10^0 to 10^22 (the cases above hold
       three of them): exp10_is_exact() and log10_is_exact() of gaol_core
       decide for each one, and a power left out would give a lower bound one
       double below it. The literals 1e0 to 1e22 are exact doubles. */
    static const double powers_of_ten[] = {1e0,  1e1,  1e2,  1e3,  1e4,  1e5,  1e6,  1e7,
                                           1e8,  1e9,  1e10, 1e11, 1e12, 1e13, 1e14, 1e15,
                                           1e16, 1e17, 1e18, 1e19, 1e20, 1e21, 1e22};
    for (int k = 0; k <= 22; ++k) {
      const double n = static_cast<double>(k), p = powers_of_ten[k];
      const interval e = exp10(interval(n, n)), l = log10(interval(p, p));
      check("exp10: 10^k is both bounds, for k from 0 to 22", !e.is_empty() && e.left() == p && e.right() == p,
            [&] {
              return "exp10(" + show(n) + ") = ["
                   + (e.is_empty() ? std::string("empty") : show(e.left()) + ", " + show(e.right()))
                   + "] rather than [" + show(p) + "]";
            });
      check("log10: k is both bounds of the logarithm of 10^k, for k from 0 to 22",
            !l.is_empty() && l.left() == n && l.right() == n,
            [&] {
              return "log10(" + show(p) + ") = ["
                   + (l.is_empty() ? std::string("empty") : show(l.left()) + ", " + show(l.right()))
                   + "] rather than [" + show(n) + "]";
            });
    }
    /* Every power of two that is a double, 2^-1074 to 2^1023, the subnormal
       ones too (the cases above hold five of them): exp2_is_exact() and
       log2_is_exact() decide for each one. The double is made from its bits:
       the exponent field k + 1023 for a normal one, the one bit k + 1074 of
       the significand for a subnormal one. */
    for (int k = -1074; k <= 1023; ++k) {
      const std::uint64_t bits = (k >= -1022) ? static_cast<std::uint64_t>(k + 1023) << 52
                                              : static_cast<std::uint64_t>(1) << (k + 1074);
      double p;
      std::memcpy(&p, &bits, sizeof p);
      const double n = static_cast<double>(k);
      const interval e = exp2(interval(n, n)), l = log2(interval(p, p));
      check("exp2: 2^k is both bounds, for k from -1074 to 1023", !e.is_empty() && e.left() == p && e.right() == p,
            [&] {
              return "exp2(" + show(n) + ") = ["
                   + (e.is_empty() ? std::string("empty") : show(e.left()) + ", " + show(e.right()))
                   + "] rather than [" + show(p) + "]";
            });
      check("log2: k is both bounds of the logarithm of 2^k, for k from -1074 to 1023",
            !l.is_empty() && l.left() == n && l.right() == n,
            [&] {
              return "log2(" + show(p) + ") = ["
                   + (l.is_empty() ? std::string("empty") : show(l.left()) + ", " + show(l.right()))
                   + "] rather than [" + show(n) + "]";
            });
    }
    // The domains of Table 9.1: the logarithms are defined on (0, +oo) only
    check("log2: empty where no number is positive", log2(interval(-4.0, 0.0)).is_empty(),
          [] { return std::string("log2([-4, 0])"); });
    check("log10: empty where no number is positive", log10(interval(-4.0, -1.0)).is_empty(),
          [] { return std::string("log10([-4, -1])"); });
    check("exp2: within [0, +oo]", exp2(interval(-GAOL_INFINITY, 0.0)).left() == 0.0,
          [] { return std::string("exp2([-oo, 0])"); });
    check("exp10: within [0, +oo]", exp10(interval(-GAOL_INFINITY, 0.0)).left() == 0.0,
          [] { return std::string("exp10([-oo, 0])"); });
  }

  /* rootn(x, q) with a negative q, which IEEE 1788-2015 recommends
     (Table 10.5): x^(1/q) = 1/x^(1/|q|), defined on R\{0} for an odd q and on
     (0, +oo) for an even one (GAOL v5). */
  void negative_roots()
  {
    struct Case { const char* what; interval got; interval expected; bool empty; };
    const Case cases[] = {
      {"nth_root([8], -3)", nth_root(interval(8.0, 8.0), -3), interval(0.5, 0.5), false},
      {"nth_root([-8], -3)", nth_root(interval(-8.0, -8.0), -3), interval(-0.5, -0.5), false},
      {"nth_root([16], -4)", nth_root(interval(16.0, 16.0), -4), interval(0.5, 0.5), false},
      {"nth_root([1, 8], -3)", nth_root(interval(1.0, 8.0), -3), interval(0.5, 1.0), false},
      // 0 is outside the domain, and an even root needs a positive number
      {"nth_root([0], -3)", nth_root(interval(0.0, 0.0), -3), interval::emptyset(), true},
      {"nth_root([-4, -1], -4)", nth_root(interval(-4.0, -1.0), -4), interval::emptyset(), true},
      {"nth_root([8], 0)", nth_root(interval(8.0, 8.0), 0), interval::emptyset(), true},
      // an interval holding 0 with an odd q: the hull of the two half-lines
      {"nth_root([-1, 1], -3)", nth_root(interval(-1.0, 1.0), -3), interval::universe(), false},
    };
    for (const Case& c : cases) {
      if (c.empty) {
        check(std::string(c.what) + ": empty", c.got.is_empty(),
              [&] { return std::string(c.what); });
      } else {
        check(std::string(c.what) + ": the expected interval",
              !c.got.is_empty() && c.got.left() == c.expected.left()
                && c.got.right() == c.expected.right(),
              [&] {
                return std::string(c.what) + " = ["
                     + (c.got.is_empty() ? std::string("empty")
                                         : show(c.got.left()) + ", " + show(c.got.right()))
                     + "] rather than [" + show(c.expected.left()) + ", "
                     + show(c.expected.right()) + "]";
              });
      }
    }
    /* A positive q gives what nth_root(x, unsigned) gives, and a negative one
       its inverse: checked over the doubles of a range. The reference of a
       negative q is GAOL's own inverse() of the root, so that this checks the
       consistency of the two, and fixes the implementation (a negative order
       that gave bounds tighter than the inverse of the root would fail). The
       tightest bounds of the roots of a negative order, computed apart with
       mpmath, are those of roots_of_tiny_numbers() in tests/arithmetic.cpp, for
       x below 2^-1020 */
    for (int k = 1; k <= 2000; ++k) {
      const double x = (double)k / 8.0;
      for (int q : {2, 3, 5, 7}) {
        const interval up = nth_root(interval(x, x), q);
        const interval dn = nth_root(interval(x, x), -q);
        const interval inv = inverse(up);
        check("nth_root: a negative exponent inverts the positive one",
              dn.left() == inv.left() && dn.right() == inv.right(),
              [&] {
                return "nth_root(" + show(x) + ", " + std::to_string(-q) + ")";
              });
        check("nth_root: an int exponent agrees with the unsigned one",
              up.left() == nth_root(interval(x, x), (unsigned int)q).left()
                && up.right() == nth_root(interval(x, x), (unsigned int)q).right(),
              [&] {
                return "nth_root(" + show(x) + ", " + std::to_string(q) + ")";
              });
      }
    }
    /* The orders INT_MIN, whose opposite is no int, and INT_MIN + 1: |q| is
       taken without a signed negation (GAOL v5: -static_cast<long>(q)
       overflowed where a long has 32 bits, with Visual C++, MinGW-w64 and on
       32-bit Linux). 2^31 is even, 2^31 - 1 odd. */
    for (const double x : {0.5, 1.0, 2.0, 3.0, 1e300, -2.0}) {
      for (const int q : {INT_MIN, INT_MIN + 1}) {
        const unsigned int n = (q == INT_MIN) ? 2147483648u : 2147483647u;
        const interval dn = nth_root(interval(x, x), q);
        const interval inv = inverse(nth_root(interval(x, x), n));
        check("nth_root: the order INT_MIN or INT_MIN + 1 inverts the root of order 2^31 or 2^31 - 1",
              dn.is_empty() == inv.is_empty()
                && (dn.is_empty() || (dn.left() == inv.left() && dn.right() == inv.right())),
              [&] {
                return "nth_root(" + show(x) + ", " + std::to_string(q) + ")";
              });
      }
    }
    check("nth_root([1], INT_MIN) = [1]",
          nth_root(interval(1.0, 1.0), INT_MIN).left() == 1.0
            && nth_root(interval(1.0, 1.0), INT_MIN).right() == 1.0,
          [] { return std::string("nth_root([1], INT_MIN)"); });
    check("nth_root([-2, -1], INT_MIN): empty, the order being even",
          nth_root(interval(-2.0, -1.0), INT_MIN).is_empty(),
          [] { return std::string("nth_root([-2, -1], INT_MIN)"); });
    check("nth_root([-2], INT_MIN + 1) < 0, the order being odd",
          nth_root(interval(-2.0, -2.0), INT_MIN + 1).right() < 0.0,
          [] { return std::string("nth_root([-2], INT_MIN + 1)"); });
  }

  /*
    The forward functions IEEE 1788-2015 recommends (Table 10.5) over
    intervals (GAOL v5). They are claimed the tightest, so each result has to
    equal the hull of the image computed here apart from GAOL: for the
    monotonic ones the values at the bounds, rounded outward by CORE-MATH in
    the two directed roundings; for sinpi, cospi and tanpi the values at the
    bounds and at every multiple of 1/2 within, enumerated one by one, where
    the extrema and the poles are.
  */
  void recommended_intervals()
  {
    std::uint64_t state = 0x9e3779b97f4a7c15ULL;
    const auto next = [&] {
      state ^= state << 13; state ^= state >> 7; state ^= state << 17;
      return state;
    };
    const auto uniform = [&](double lo, double hi) {
      return lo + (hi - lo) * (static_cast<double>(next() >> 11) * 0x1p-53);
    };
    const auto rd = [](double (*f)(double), double x) { return cm_down(f, x); };
    const auto ru = [](double (*f)(double), double x) {
      std::fesetround(FE_UPWARD);
      return f(x);
    };
    // a pole of tan(pi*x): 2x an odd integer
    const auto is_pole = [](double x) {
      return 2.0 * x == std::floor(2.0 * x) && std::fmod(std::fabs(2.0 * x), 2.0) == 1.0;
    };

    struct Periodic { const char *name; double (*cr)(double);
                      interval (*g)(const interval&); bool tan; };
    const Periodic periodic[] = {
      {"sinpi", gaol_cr_sinpi, sinpi, false},
      {"cospi", gaol_cr_cospi, cospi, false},
      {"tanpi", gaol_cr_tanpi, tanpi, true},
    };
    for (const Periodic& p : periodic) {
      for (int i = 0; i < 20025; ++i) {
        // the last 25 intervals are the points -6, -5.5, ... 6, among them the
        // poles of tanpi (odd multiples of 1/2), where tanpi has no value
        const bool point = i >= 20000;
        const double a = uniform(-6.0, 6.0);
        // every eighth interval starts on a multiple of 1/2
        const double l = point ? (i - 20012) / 2.0 : ((i % 8 == 0) ? std::floor(2.0 * a) / 2.0 : a);
        const double width = uniform(0.0, 2.6);
        const double r = point ? l : l + width;
        std::fesetround(FE_UPWARD);
        const interval got = p.g(interval(l, r));
        if (p.tan && l == r && is_pole(l)) {
          check("tanpi over a pole alone: the empty set", got.is_empty(),
                [&] { return "tanpi([" + show(l) + "]) = [" + show(got.left()) + ", " + show(got.right()) + "]"; });
          continue;
        }
        double lo = GAOL_INFINITY, hi = -GAOL_INFINITY;
        bool pole_in = false;
        double h = std::ceil(2.0 * l) / 2.0;
        while (h <= r) {
          if (p.tan) {
            pole_in = pole_in || (h > l && h < r && is_pole(h));
          } else {
            lo = std::min(lo, rd(p.cr, h));
            hi = std::max(hi, ru(p.cr, h));
          }
          h += 0.5;
        }
        if (p.tan) {
          const bool pl = is_pole(l), pr = is_pole(r);
          if (pole_in || (pl && pr)) {
            lo = -GAOL_INFINITY;
            hi = GAOL_INFINITY;
          } else {
            lo = pl ? -GAOL_INFINITY : rd(p.cr, l);
            hi = pr ? GAOL_INFINITY : ru(p.cr, r);
          }
        } else {
          lo = std::min(lo, std::min(rd(p.cr, l), rd(p.cr, r)));
          hi = std::max(hi, std::max(ru(p.cr, l), ru(p.cr, r)));
        }
        std::fesetround(FE_UPWARD);
        check(std::string(p.name) + " over an interval: the tightest bounds",
              lower_is(got.left(), lo) && got.right() == hi,
              [&] {
                return std::string(p.name) + "([" + show(l) + ", " + show(r) + "]) = ["
                     + show(got.left()) + ", " + show(got.right()) + "] rather than ["
                     + show(lo) + ", " + show(hi) + "]";
              });
      }
    }

    // The values given apart: the exact ones, the extrema and the poles at a
    // bound, the infinite bounds, the domain of acospi, and beyond 2^61
    struct Case { const char *what; interval got; double lo, hi; bool empty; };
    const Case cases[] = {
      {"sinpi([1e17]) = 0, where sin(pi*x) gave [-1, 1]", sinpi(interval(1e17)), 0.0, 0.0, false},
      {"sinpi([1/2]) = 1", sinpi(interval(0.5)), 1.0, 1.0, false},
      {"cospi([1]) = -1", cospi(interval(1.0)), -1.0, -1.0, false},
      {"tanpi([1/4]) = 1", tanpi(interval(0.25)), 1.0, 1.0, false},
      {"atanpi([1]) = 1/4", atanpi(interval(1.0)), 0.25, 0.25, false},
      {"acospi([0]) = 1/2", acospi(interval(0.0)), 0.5, 0.5, false},
      {"exp2m1([10]) = 1023", exp2m1(interval(10.0)), 1023.0, 1023.0, false},
      {"exp10m1([3]) = 999", exp10m1(interval(3.0)), 999.0, 999.0, false},
      {"expm1([0]) = 0", expm1(interval(0.0)), 0.0, 0.0, false},
      {"sinpi([0, 1]) = [0, 1]", sinpi(interval(0.0, 1.0)), 0.0, 1.0, false},
      {"tanpi([0.4, 0.6]): a pole within", tanpi(interval(0.4, 0.6)), -inf, inf, false},
      {"tanpi([1/2]): a pole alone, no value", tanpi(interval(0.5)), 0.0, 0.0, true},
      {"expm1([-oo, 0]) = [-1, 0]", expm1(interval(-inf, 0.0)), -1.0, 0.0, false},
      {"atanpi(entire) = [-1/2, 1/2]", atanpi(interval::universe()), -0.5, 0.5, false},
      {"sinpi(entire) = [-1, 1]", sinpi(interval::universe()), -1.0, 1.0, false},
      {"acospi([2, 3]): outside the domain", acospi(interval(2.0, 3.0)), 0.0, 0.0, true},
      {"acospi([-5, 5]) = [0, 1]", acospi(interval(-5.0, 5.0)), 0.0, 1.0, false},
      {"sinpi(empty)", sinpi(interval::emptyset()), 0.0, 0.0, true},
      {"cospi([2^62]) = 1", cospi(interval(4611686018427387904.0)), 1.0, 1.0, false},
      {"sinpi([2^62, 2^62 + 1024]) = [-1, 1]",
       sinpi(interval(4611686018427387904.0, 4611686018427388928.0)), -1.0, 1.0, false},
    };
    for (const Case& c : cases) {
      if (c.empty) {
        check(std::string(c.what), c.got.is_empty(), [&] { return hex(c.got); });
      } else {
        check(std::string(c.what), !c.got.is_empty() && c.got.left() == c.lo && c.got.right() == c.hi,
              [&] { return hex(c.got); });
      }
    }
  }
  /*
    The forward functions of Table 10.5 claimed the tightest (GAOL v5), over
    intervals: each result has to be the hull of the image, computed here
    apart from GAOL with CORE-MATH in the two directed roundings -- for the
    monotonic ones the values at the bounds of the part of the interval
    inside the domain, for hypot the values at the points of the box nearest
    to the origin and farthest from it, and for atan2pi the values at the
    corners of the box. The bounds are drawn among the points where the value
    is a double (2^k - 1 for log2p1, 10^k - 1 for log10p1, 4^k for rsqrt,
    Pythagorean triples for hypot, the diagonals for atan2pi...) and their
    neighbours, where a lower bound taken as the value itself is right only if
    the value is exact: an exactness wrongly claimed gives a bound above the
    tightest one, which then no longer encloses the image, and one missed
    gives a bound a double below it.
  */
  /* sin at arguments that take the accurate path of CORE-MATH's sin.c in the
     upward rounding GAOL computes in, where the rewrite of upstream commit
     6b84457 computes with the 128-bit integer throughout (sin_large_accurate(),
     reduce_large_acc(), mhUU(), u128_tod()), ported to gaol_u128
     (3rd/README.md): from 2^-16 to 1, from 1 to 2^31, beyond 2^31, and next to
     multiples of pi. The values are those of the upstream sources, compiled
     unchanged, in the four roundings: the jobs of the continuous integration
     that compute with the two 64-bit halves (GAOL_U128_EMULATION, Visual C++,
     the 32-bit targets) have to find them too. */
  void sin_accurate_path()
  {
    struct Value { double x, rn, ru, rd, rz; };
    const Value values[] = {
      {-0x1.d14d4430c32b6p-14, -0x1.d14d4420c006dp-14, -0x1.d14d4420c006cp-14, -0x1.d14d4420c006dp-14, -0x1.d14d4420c006cp-14},
      {-0x1.336ec93771f1dp-13, -0x1.336ec924f89e7p-13, -0x1.336ec924f89e7p-13, -0x1.336ec924f89e8p-13, -0x1.336ec924f89e7p-13},
      {0x1.10c145535098fp-13, 0x1.10c1454669ea5p-13, 0x1.10c1454669ea5p-13, 0x1.10c1454669ea4p-13, 0x1.10c1454669ea4p-13},
      {0x1.c4fbc1a4b3a65p-15, 0x1.c4fbc1a1021e6p-15, 0x1.c4fbc1a1021e7p-15, 0x1.c4fbc1a1021e6p-15, 0x1.c4fbc1a1021e6p-15},
      {-0x1.a170e03c7f1d6p+11, 0x1.d73f6254f437fp-7, 0x1.d73f6254f438p-7, 0x1.d73f6254f437fp-7, 0x1.d73f6254f437fp-7},
      {0x1.9ebef1d961064p+17, -0x1.b95c6468b2531p-3, -0x1.b95c6468b253p-3, -0x1.b95c6468b2531p-3, -0x1.b95c6468b253p-3},
      {-0x1.90a5f260af55dp+4, 0x1.7939da374bb67p-4, 0x1.7939da374bb68p-4, 0x1.7939da374bb67p-4, 0x1.7939da374bb67p-4},
      {0x1.4fe39e39fcc5p+20, -0x1.c2c850d185ec3p-1, -0x1.c2c850d185ec2p-1, -0x1.c2c850d185ec3p-1, -0x1.c2c850d185ec2p-1},
      {0x1.9a43dc47106fep+22, 0x1.845645bb8a558p-7, 0x1.845645bb8a559p-7, 0x1.845645bb8a558p-7, 0x1.845645bb8a558p-7},
      {-0x1.3c4c1127c58c2p+759, 0x1.4f9030064a64cp-12, 0x1.4f9030064a64dp-12, 0x1.4f9030064a64cp-12, 0x1.4f9030064a64cp-12},
      {-0x1.a099d37b49741p+931, 0x1.618390d7c05e5p-10, 0x1.618390d7c05e6p-10, 0x1.618390d7c05e5p-10, 0x1.618390d7c05e5p-10},
      {-0x1.40fde94b6f696p+889, 0x1.73d23c7e5ee47p-8, 0x1.73d23c7e5ee48p-8, 0x1.73d23c7e5ee47p-8, 0x1.73d23c7e5ee47p-8},
      {-0x1.e0e52ffbecd8ap+141, 0x1.6a2a2880dbf25p-5, 0x1.6a2a2880dbf25p-5, 0x1.6a2a2880dbf24p-5, 0x1.6a2a2880dbf24p-5},
      {0x1.62a76058c6aadp+764, 0x1.25ae24b86d4fcp-3, 0x1.25ae24b86d4fcp-3, 0x1.25ae24b86d4fbp-3, 0x1.25ae24b86d4fbp-3},
      {-0x1.0f92923c41b34p+627, -0x1.e1a4679a65e86p-1, -0x1.e1a4679a65e86p-1, -0x1.e1a4679a65e87p-1, -0x1.e1a4679a65e86p-1},
      {0x1.f6150c5c955eep+538, 0x1.3269779299746p-6, 0x1.3269779299746p-6, 0x1.3269779299745p-6, 0x1.3269779299745p-6},
      // next to multiples of pi
      {0x1.f00e7f249eb5ap+33, 0x1.c029885e3124ap-21, 0x1.c029885e3124bp-21, 0x1.c029885e3124ap-21, 0x1.c029885e3124ap-21},
      {0x1.51481f216a9b2p+42, 0x1.3bb9e1309d4eep-13, 0x1.3bb9e1309d4efp-13, 0x1.3bb9e1309d4eep-13, 0x1.3bb9e1309d4eep-13},
      {0x1.17ba50afa4cfp+35, 0x1.0ed85ce5ce86cp-20, 0x1.0ed85ce5ce86dp-20, 0x1.0ed85ce5ce86cp-20, 0x1.0ed85ce5ce86cp-20},
    };
    const int directions[] = {FE_TONEAREST, FE_UPWARD, FE_DOWNWARD, FE_TOWARDZERO};
    for (const Value& e : values) {
      const double want[4] = {e.rn, e.ru, e.rd, e.rz};
      double v[4];
      for (int d = 0; d < 4; ++d) {
        if (!direction_is_usable(directions[d])) {
          v[d] = want[d]; // not computed (see direction_is_usable())
          continue;
        }
        std::fesetround(directions[d]);
        v[d] = gaol_cr_sin(e.x);
      }
      std::fesetround(FE_UPWARD);
      check("sin on its accurate path: the values of the upstream sources in the four roundings",
            v[0] == want[0] && v[1] == want[1] && v[2] == want[2] && v[3] == want[3],
            [&] {
              return "sin(" + show(e.x) + ") = " + show(v[0]) + ", " + show(v[1]) + ", " + show(v[2]) + ", "
                   + show(v[3]) + " rather than " + show(want[0]) + ", " + show(want[1]) + ", "
                   + show(want[2]) + ", " + show(want[3]);
            });
      const interval got = sin(interval(e.x));
      check("sin on its accurate path: the tightest bounds",
            !got.is_empty() && got.left() == e.rd && got.right() == e.ru,
            [&] { return "sin([" + show(e.x) + "]) = " + hex(got); });
    }
  }

  /* cos at arguments that take the accurate path of CORE-MATH's cos.c in the
     upward rounding GAOL computes in, cos_large_accurate(): like that of sin.c
     it computes with the 128-bit integer throughout, and it is ported to
     gaol_u128 the same way (3rd/README.md). The arguments are drawn to reach
     its branches: the reduction of the argument rounding k up or not, the index
     i1 of t1 = i1 pi/64 below, equal to and above 32, the three ways of
     combining cos(z) cos(r) and sin(z) sin(r) (their sum, their difference, and
     their difference changing the sign, next to an odd multiple of pi/2), every
     range of exponents of the table of 1/(2 pi) beyond 2^31 (since the
     fast path of its own that cos.c has for |x| >= 2^31, cr_cos_large(), 0.8 %
     of those arguments take the accurate path: the ones kept do), and the four
     arguments whose cosine has 72 to 88 identical bits after the rounding bit,
     which exceptions() rounds apart. The values are the roundings of cos(x)
     computed apart, with mpmath at 4000 bits (tests/tools/cos/), and are also
     those of the upstream sources compiled unchanged, in the four roundings:
     the jobs of the continuous integration that compute with the two 64-bit
     halves (GAOL_U128_EMULATION, Visual C++, the 32-bit targets) have to find
     them too. */
  void cos_accurate_path()
  {
    struct Value { double x, rn, ru, rd, rz; };
    const Value values[] = {
      // from 2^-16: no word of 1/(2 pi) above the first (i = -1 in reduce_large_acc())
      {-0x1.6b763ff6553dp-16, 0x1.fffffffdfbf77p-1, 0x1.fffffffdfbf77p-1, 0x1.fffffffdfbf76p-1, 0x1.fffffffdfbf76p-1},
      {-0x1.d0939914c083bp-16, 0x1.fffffffcb4e8ap-1, 0x1.fffffffcb4e8ap-1, 0x1.fffffffcb4e89p-1, 0x1.fffffffcb4e89p-1},
      // from 2^-12 to 2^-10
      {-0x1.ed467fcfbf543p-11, 0x1.fffff1261da3ap-1, 0x1.fffff1261da3ap-1, 0x1.fffff1261da39p-1, 0x1.fffff1261da39p-1},
      {-0x1.b0b7cc158e23bp-12, 0x1.fffffd24932bfp-1, 0x1.fffffd24932bfp-1, 0x1.fffffd24932bep-1, 0x1.fffffd24932bep-1},
      // from 1 to 2^31, the reduction of the argument to k/2^13 + r
      {0x1.2ee37e0264e18p+30, -0x1.7523f0fa318aap-22, -0x1.7523f0fa318aap-22, -0x1.7523f0fa318abp-22, -0x1.7523f0fa318aap-22},
      {0x1.67368339fa044p+30, 0x1.a24c91b1961f7p-22, 0x1.a24c91b1961f8p-22, 0x1.a24c91b1961f7p-22, 0x1.a24c91b1961f7p-22},
      {0x1.f03e4200e3f87p+15, -0x1.7c853b2672a94p-1, -0x1.7c853b2672a93p-1, -0x1.7c853b2672a94p-1, -0x1.7c853b2672a93p-1},
      {0x1.f56f67b49f99fp+13, 0x1.e91eec03e5d8bp-3, 0x1.e91eec03e5d8cp-3, 0x1.e91eec03e5d8bp-3, 0x1.e91eec03e5d8bp-3},
      {-0x1.caf47385fd2abp+27, 0x1p+0, 0x1p+0, 0x1.fffffffffffffp-1, 0x1.fffffffffffffp-1},
      {0x1.6a67464e35629p+24, -0x1.921affb4bcbbap-11, -0x1.921affb4bcbb9p-11, -0x1.921affb4bcbbap-11, -0x1.921affb4bcbb9p-11},
      {-0x1.1e03bee3d4cdap+29, 0x1.fa8547a082722p-23, 0x1.fa8547a082723p-23, 0x1.fa8547a082722p-23, 0x1.fa8547a082722p-23},
      {-0x1.48c0377826f2fp+29, -0x1.aea45d32e2a5p-23, -0x1.aea45d32e2a4fp-23, -0x1.aea45d32e2a5p-23, -0x1.aea45d32e2a4fp-23},
      {0x1.933ecd5848a44p+0, -0x1.1f17d7d823c8dp-8, -0x1.1f17d7d823c8cp-8, -0x1.1f17d7d823c8dp-8, -0x1.1f17d7d823c8cp-8},
      {-0x1.875395cc1b484p+23, 0x1.921d3c0e6b3f6p-11, 0x1.921d3c0e6b3f6p-11, 0x1.921d3c0e6b3f5p-11, 0x1.921d3c0e6b3f5p-11},
      {-0x1.c350415be31b4p+23, -0x1.949ac08e86bf8p-4, -0x1.949ac08e86bf8p-4, -0x1.949ac08e86bf9p-4, -0x1.949ac08e86bf8p-4},
      {0x1.c9ae2d27ad736p+15, 0x1.e531d024e124p-3, 0x1.e531d024e124p-3, 0x1.e531d024e123fp-3, 0x1.e531d024e123fp-3},
      {-0x1.606bbe0e7784fp+24, 0x1p+0, 0x1p+0, 0x1.fffffffffffffp-1, 0x1.fffffffffffffp-1},
      {-0x1.2ca13bc5d695ep+24, -0x1.46b8b90b945a8p-7, -0x1.46b8b90b945a7p-7, -0x1.46b8b90b945a8p-7, -0x1.46b8b90b945a7p-7},
      {-0x1.79eb9fbf89bf5p+30, 0x1.d2d131b7d6db4p-46, 0x1.d2d131b7d6db4p-46, 0x1.d2d131b7d6db3p-46, 0x1.d2d131b7d6db3p-46},
      {-0x1.90055582be656p+30, -0x1.90121b4bb34a9p-27, -0x1.90121b4bb34a9p-27, -0x1.90121b4bb34aap-27, -0x1.90121b4bb34a9p-27},
      // beyond 2^31, from the first to the last word of the table of 1/(2 pi)
      {0x1.dc4d0f3aec6ccp+51, -0x1.9cc3f54d481f4p-9, -0x1.9cc3f54d481f3p-9, -0x1.9cc3f54d481f4p-9, -0x1.9cc3f54d481f3p-9},
      {-0x1.797fbf6651752p+88, 0x1.d24a990f0b5e3p-2, 0x1.d24a990f0b5e3p-2, 0x1.d24a990f0b5e2p-2, 0x1.d24a990f0b5e2p-2},
      {-0x1.91aa42609cbdp+177, -0x1.6613f8ffca761p-9, -0x1.6613f8ffca761p-9, -0x1.6613f8ffca762p-9, -0x1.6613f8ffca761p-9},
      {-0x1.8113b456ee14fp+225, 0x1.b4d97fdd9b47dp-13, 0x1.b4d97fdd9b47dp-13, 0x1.b4d97fdd9b47cp-13, 0x1.b4d97fdd9b47cp-13},
      {-0x1.f62d050b41ec8p+298, -0x1.fa07152afe447p-10, -0x1.fa07152afe447p-10, -0x1.fa07152afe448p-10, -0x1.fa07152afe447p-10},
      {-0x1.37f23ab16bd13p+368, -0x1.96365aa4d4c18p-4, -0x1.96365aa4d4c17p-4, -0x1.96365aa4d4c18p-4, -0x1.96365aa4d4c17p-4},
      {-0x1.25f7dd646ba4p+407, 0x1.5fe4ce468a95fp-7, 0x1.5fe4ce468a95fp-7, 0x1.5fe4ce468a95ep-7, 0x1.5fe4ce468a95ep-7},
      {-0x1.963cac186460fp+436, -0x1.f523c973f2df7p-10, -0x1.f523c973f2df6p-10, -0x1.f523c973f2df7p-10, -0x1.f523c973f2df6p-10},
      {0x1.28795cd8130e3p+548, -0x1.e521dc6d78facp-5, -0x1.e521dc6d78fabp-5, -0x1.e521dc6d78facp-5, -0x1.e521dc6d78fabp-5},
      {-0x1.9e3639bca607dp+579, 0x1.da26779fa3e43p-3, 0x1.da26779fa3e43p-3, 0x1.da26779fa3e42p-3, 0x1.da26779fa3e42p-3},
      {0x1.4de60997b73a3p+687, -0x1.d7c8581d9a8f3p-13, -0x1.d7c8581d9a8f3p-13, -0x1.d7c8581d9a8f4p-13, -0x1.d7c8581d9a8f3p-13},
      {-0x1.d4d11db3cec28p+709, -0x1.83fa3f76f8217p-8, -0x1.83fa3f76f8216p-8, -0x1.83fa3f76f8217p-8, -0x1.83fa3f76f8216p-8},
      {0x1.d2288529ac504p+756, 0x1.68cb90ec6e52ep-3, 0x1.68cb90ec6e52fp-3, 0x1.68cb90ec6e52ep-3, 0x1.68cb90ec6e52ep-3},
      {-0x1.c98b13a1b94bfp+825, -0x1.49605971d2f07p-5, -0x1.49605971d2f06p-5, -0x1.49605971d2f07p-5, -0x1.49605971d2f06p-5},
      {-0x1.0a70314078c6ap+946, -0x1.577ae798652e9p-6, -0x1.577ae798652e9p-6, -0x1.577ae798652eap-6, -0x1.577ae798652e9p-6},
      {0x1.c6b0479928f3dp+989, -0x1.fd096ce7b6f4ep-5, -0x1.fd096ce7b6f4dp-5, -0x1.fd096ce7b6f4ep-5, -0x1.fd096ce7b6f4dp-5},
      {0x1.9497d4602b3e9p+1020, -0x1.825f0c582601ep-9, -0x1.825f0c582601dp-9, -0x1.825f0c582601ep-9, -0x1.825f0c582601dp-9},
      // the four arguments exceptions() rounds apart, with their two signs (2^-23 to 2^-20: the
      // accurate path in the three directed roundings only)
      {0x1.8000000000009p-23, 0x1.fffffffffff7p-1, 0x1.fffffffffff71p-1, 0x1.fffffffffff7p-1, 0x1.fffffffffff7p-1},
      {-0x1.8000000000009p-23, 0x1.fffffffffff7p-1, 0x1.fffffffffff71p-1, 0x1.fffffffffff7p-1, 0x1.fffffffffff7p-1},
      {0x1.8000000000024p-22, 0x1.ffffffffffdcp-1, 0x1.ffffffffffdc1p-1, 0x1.ffffffffffdcp-1, 0x1.ffffffffffdcp-1},
      {-0x1.8000000000024p-22, 0x1.ffffffffffdcp-1, 0x1.ffffffffffdc1p-1, 0x1.ffffffffffdcp-1, 0x1.ffffffffffdcp-1},
      {0x1.800000000009p-21, 0x1.ffffffffff7p-1, 0x1.ffffffffff701p-1, 0x1.ffffffffff7p-1, 0x1.ffffffffff7p-1},
      {0x1.20000000000f3p-20, 0x1.fffffffffebcp-1, 0x1.fffffffffebc1p-1, 0x1.fffffffffebcp-1, 0x1.fffffffffebcp-1},
      {-0x1.20000000000f3p-20, 0x1.fffffffffebcp-1, 0x1.fffffffffebc1p-1, 0x1.fffffffffebcp-1, 0x1.fffffffffebcp-1},
      {-0x1.800000000009p-21, 0x1.ffffffffff7p-1, 0x1.ffffffffff701p-1, 0x1.ffffffffff7p-1, 0x1.ffffffffff7p-1},
    };
    const int directions[] = {FE_TONEAREST, FE_UPWARD, FE_DOWNWARD, FE_TOWARDZERO};
    for (const Value& e : values) {
      const double want[4] = {e.rn, e.ru, e.rd, e.rz};
      double v[4];
      for (int d = 0; d < 4; ++d) {
        if (!direction_is_usable(directions[d])) {
          v[d] = want[d]; // not computed (see direction_is_usable())
          continue;
        }
        std::fesetround(directions[d]);
        v[d] = gaol_cr_cos(e.x);
      }
      std::fesetround(FE_UPWARD);
      check("cos on its accurate path: the values computed apart in the four roundings",
            v[0] == want[0] && v[1] == want[1] && v[2] == want[2] && v[3] == want[3],
            [&] {
              return "cos(" + show(e.x) + ") = " + show(v[0]) + ", " + show(v[1]) + ", " + show(v[2]) + ", "
                   + show(v[3]) + " rather than " + show(want[0]) + ", " + show(want[1]) + ", "
                   + show(want[2]) + ", " + show(want[3]);
            });
      const interval got = cos(interval(e.x));
      check("cos on its accurate path: the tightest bounds",
            !got.is_empty() && got.left() == e.rd && got.right() == e.ru,
            [&] { return "cos([" + show(e.x) + "]) = " + hex(got); });
    }
  }

  /* cbrt at the seven arguments of wlist in CORE-MATH's cbrt.c, whose cube
     roots are less than 10^-15 ulp above a double: cr_cbrt() rounds them
     apart, away from zero when get_rounding_mode() gives it 2, the upward
     rounding, for a positive x (1, downward, for a negative one). With
     mingw-w64 on x86-64 (MinGW-w64, MSYS2), get_rounding_mode() returned
     FE_UPWARD itself, 0x800, where 0 to 3 are expected, and the upper bound
     of nth_root(x, 3) was below the cube root (3rd/README.md); with clang-cl
     on x86-64 it took the upward and the downward roundings for toward zero
     (see rsqrt_hard_cases()). The roundings are computed apart, with mpmath
     at 2000 bits: below and above are the doubles on each side of the cube
     root of x, the nearest being below. The cube root of x 8^k is that of x
     times 2^k, exactly, and so are its roundings. */
  void cbrt_hard_cases()
  {
    struct Value { double x, below, above; };
    const Value values[] = {
      {0x1.3a9ccd7f022dbp+0, 0x1.1236160ba9b93p+0, 0x1.1236160ba9b94p+0},
      {0x1.7845d2faac6fep+0, 0x1.23115e657e49cp+0, 0x1.23115e657e49dp+0},
      {0x1.d1ef81cbbbe71p+0, 0x1.388fb44cdcf5ap+0, 0x1.388fb44cdcf5bp+0},
      {0x1.0a2014f62987cp+1, 0x1.46bcbf47dc1e8p+0, 0x1.46bcbf47dc1e9p+0},
      {0x1.fe18a044a5501p+1, 0x1.95decfec9c904p+0, 0x1.95decfec9c905p+0},
      {0x1.a6bb8c803147bp+2, 0x1.e05335a6401dep+0, 0x1.e05335a6401dfp+0},
      {0x1.ac8538a031cbdp+2, 0x1.e281d87098de8p+0, 0x1.e281d87098de9p+0},
    };
    const int directions[] = {FE_TONEAREST, FE_UPWARD, FE_DOWNWARD, FE_TOWARDZERO};
    for (const Value& e : values) {
      for (int k : {0, 1, -1, 340, -340}) {
        for (double s : {1.0, -1.0}) {
          const double x = s * std::ldexp(e.x, 3 * k);
          // the roundings to nearest and toward zero are the double nearer to 0
          const double to_zero = s * std::ldexp(e.below, k), away = s * std::ldexp(e.above, k);
          const double lo = (s > 0.0) ? to_zero : away, hi = (s > 0.0) ? away : to_zero;
          const double want[4] = {to_zero, hi, lo, to_zero};
          double v[4];
          for (int d = 0; d < 4; ++d) {
            if (!direction_is_usable(directions[d])) {
              v[d] = want[d]; // not computed (see direction_is_usable())
              continue;
            }
            std::fesetround(directions[d]);
            v[d] = gaol_cr_cbrt(x);
          }
          std::fesetround(FE_UPWARD);
          check("cbrt at the hard cases of cbrt.c: the roundings of the cube root",
                v[0] == want[0] && v[1] == want[1] && v[2] == want[2] && v[3] == want[3],
                [&] {
                  return "cbrt(" + show(x) + ") = " + show(v[0]) + ", " + show(v[1]) + ", " + show(v[2]) + ", "
                       + show(v[3]) + " rather than " + show(want[0]) + ", " + show(want[1]) + ", "
                       + show(want[2]) + ", " + show(want[3]);
                });
          const interval got = nth_root(interval(x), 3u);
          check("nth_root(x, 3) at the hard cases of cbrt.c: the tightest bounds",
                !got.is_empty() && got.left() == lo && got.right() == hi,
                [&] { return "nth_root([" + show(x) + "], 3) = " + hex(got); });
          const interval std_got = gaol_ieee1788::rootn(interval(x), 3);
          check("rootn(x, 3) of gaol_ieee1788 at the hard cases of cbrt.c: the tightest bounds",
                !std_got.is_empty() && std_got.left() == lo && std_got.right() == hi,
                [&] { return "rootn([" + show(x) + "], 3) = " + hex(std_got); });
        }
      }
    }
  }

#if defined(GAOL_TESTS_HAVE_MXCSR) && (defined(__i386__) || defined(__x86_64__) || defined(_M_IX86) || defined(_M_X64))
  /* pow with a subnormal result and cbrt at a hard case, called without GAOL in
     each direction where the x87 unit and the SSE instructions differ as well
     (GAOL v5): the doubles of CORE-MATH are
     rounded by the SSE instructions, and what it rounds by itself follows the
     direction of MXCSR too, whatever fegetround() of the C library reads, which
     is the control word of the x87 unit with glibc and gives -1 with Visual C++
     for x86 when the two differ (gaol/math/gaol_core_math_port.h). The
     operations of GAOL set both units before they call CORE-MATH, which hides
     the difference, so the functions are called here. The powers have a
     fractional part below one half (the roundings to nearest and downward are
     lo), the three rows of subnormal_powers[] of tests/rounding_direction.cpp,
     in multiples of 2^-1074 computed with mpmath; the cube root of
     0x1.3a9ccd7f022dbp+0 is less than 10^-15 ulp above a double (see
     cbrt_hard_cases()), below or above being the double on each side of it. */
  void core_math_follows_mxcsr()
  {
    struct Direction { const char *name; int fenv; unsigned sse; };
    const Direction directions[] = {
      { "upward", FE_UPWARD, _MM_ROUND_UP },
      { "to nearest", FE_TONEAREST, _MM_ROUND_NEAREST },
      { "downward", FE_DOWNWARD, _MM_ROUND_DOWN },
      { "toward zero", FE_TOWARDZERO, _MM_ROUND_TOWARD_ZERO },
      { "upward, and to nearest for SSE", FE_UPWARD, _MM_ROUND_NEAREST },
      { "to nearest, and upward for SSE", FE_TONEAREST, _MM_ROUND_UP },
    };
    struct PowerCase { double x, y; long long lo, hi; };
    const PowerCase powers[] = {
      { 0x1.4a1249ba9b6d5p-1, 0x1.97f9e85175cf7p+10, 1458662373659LL, 1458662373660LL },
      { 0x1.0d00c0deaf87fp-2, 0x1.117ee54c23de1p+9, 567863LL, 567864LL },
      { 0x1.999999999999ap-1, 0x1.a0df226893p+11, 1LL, 2LL },
    };
    const double cbrt_x = 0x1.3a9ccd7f022dbp+0, cbrt_below = 0x1.1236160ba9b93p+0, cbrt_above = 0x1.1236160ba9b94p+0;
    const auto set = [](const Direction& d) {
      std::fesetround(d.fenv);
      _mm_setcsr((_mm_getcsr() & ~static_cast<unsigned int>(_MM_ROUND_MASK)) | d.sse);
    };
    for (const Direction& d : directions) {
      const bool upward = d.sse == static_cast<unsigned>(_MM_ROUND_UP);
      for (const PowerCase& p : powers) {
        set(d);
        const double z = gaol_core::rnd_keep(gaol_cr_pow(p.x, p.y));
        set(directions[0]);
        const double want = static_cast<double>(upward ? p.hi : p.lo) * 0x1p-1074;
        check("pow of CORE-MATH with a subnormal result rounds in the direction of MXCSR", z == want,
              [&] { return std::string("rounding direction ") + d.name + ", x=" + show(p.x) + " y=" + show(p.y) + ": "
                           + show(z) + " rather than " + show(want); });
      }
      set(d);
      const double c = gaol_core::rnd_keep(gaol_cr_cbrt(cbrt_x));
      set(directions[0]);
      const double want_cbrt = upward ? cbrt_above : cbrt_below;
      check("cbrt of CORE-MATH at a hard case rounds in the direction of MXCSR", c == want_cbrt,
            [&] { return std::string("rounding direction ") + d.name + ": " + show(c) + " rather than " + show(want_cbrt); });
    }
    std::fesetround(FE_UPWARD);
  }
#endif

  /* rsqrt at the successors of the powers of 4, x = 4^k (1 + 2^-52), for
     every k where x and 2^-k are normal: 1/sqrt(x) is 2^-k (1 + 2^-52)^(-1/2),
     strictly between 2^-k (1 - 2^-53), the double below 2^-k, and 2^-k, and
     about 1.5 x 2^-53 of an ulp above the first, so that it rounds downward,
     to nearest and toward zero to 2^-k (1 - 2^-53) and upward to 2^-k. The
     fast phase of CORE-MATH's rsqrt cannot round them, and as_rsqrt_refine()
     adds the last ulp when get_rounding_mode() says upward. With clang-cl on
     x86-64, which defines __x86_64__ and _WIN32 but not __WIN32__, that
     function compared the FE_UPWARD of glibc, 0x800, with that of the UCRT,
     0x200, and the upper bound of rsqrt(x) was the double below 1/sqrt(x) at
     every one of them (clang-cl 18, the program run under wine; see
     3rd/README.md). */
  void rsqrt_hard_cases()
  {
    const int directions[] = {FE_TONEAREST, FE_UPWARD, FE_DOWNWARD, FE_TOWARDZERO};
    for (int k = -511; k <= 511; ++k) {
      const double x = std::ldexp(1.0 + 0x1p-52, 2 * k);
      const double below = std::ldexp(1.0 - 0x1p-53, -k), above = std::ldexp(1.0, -k);
      const double want[4] = {below, above, below, below};
      double v[4];
      for (int d = 0; d < 4; ++d) {
        if (!direction_is_usable(directions[d])) {
          v[d] = want[d]; // not computed (see direction_is_usable())
          continue;
        }
        std::fesetround(directions[d]);
        v[d] = gaol_cr_rsqrt(x);
      }
      std::fesetround(FE_UPWARD);
      check("rsqrt at the successors of the powers of 4: the roundings of 1/sqrt(x)",
            v[0] == want[0] && v[1] == want[1] && v[2] == want[2] && v[3] == want[3],
            [&] {
              return "rsqrt(" + show(x) + ") = " + show(v[0]) + ", " + show(v[1]) + ", " + show(v[2]) + ", "
                   + show(v[3]) + " rather than " + show(want[0]) + ", " + show(want[1]) + ", "
                   + show(want[2]) + ", " + show(want[3]);
            });
      const interval got = rsqrt(interval(x));
      check("rsqrt at the successors of the powers of 4: the tightest bounds",
            !got.is_empty() && got.left() == below && got.right() == above,
            [&] { return "rsqrt([" + show(x) + "]) = " + hex(got); });
    }
  }

  void recommended_tightest()
  {
    std::mt19937_64 gen(20260921u);
    const auto rd = [](double (*f)(double), double x) { return cm_down(f, x); };
    const auto ru = [](double (*f)(double), double x) {
      std::fesetround(FE_UPWARD);
      return f(x);
    };
    const auto same = [](const interval& got, double lo, double hi) {
      return !got.is_empty() && lower_is(got.left(), lo) && got.right() == hi;
    };

    // The bounds the intervals are drawn from
    std::vector<double> points = {0.0, 1.0, -1.0, 0.5, -0.5, 2.0, 3.0, 0.25, 4.0, -0.75,
                                  inf, -inf, 1e300, -1e300, 0x1p-1074, 0x1p-1022};
    const auto with_neighbours = [&](double x) {
      points.push_back(x);
      points.push_back(next_float(x));
      points.push_back(previous_float(x));
    };
    for (int k = -53; k <= 60; ++k) {
      with_neighbours(std::ldexp(1.0, k) - 1.0); // 2^k - 1: log2p1
    }
    double p10 = 1.0;
    for (int k = 0; k <= 17; ++k, p10 *= 10.0) {
      with_neighbours(p10 - 1.0);                // 10^k - 1: log10p1
    }
    for (int k = -537; k <= 511; k += 3) {
      with_neighbours(std::ldexp(1.0, 2 * k));   // 4^k: rsqrt
    }
    for (int i = 0; i < 300; ++i) {
      points.push_back(std::ldexp(std::uniform_real_distribution<double>(-1.0, 1.0)(gen),
                                  (int)(gen() % 40) - 20));
      points.push_back(std::uniform_real_distribution<double>(-1.0, 1.0)(gen));
    }

    struct Monotonic { const char *name; double (*cr)(double); interval (*g)(const interval&);
                       double lo, hi; bool lo_open, hi_open, decreasing; };
    const Monotonic monotonic[] = {
      {"expm1", gaol_cr_expm1, expm1, -inf, inf, false, false, false},
      {"exp2m1", gaol_cr_exp2m1, exp2m1, -inf, inf, false, false, false},
      {"exp10m1", gaol_cr_exp10m1, exp10m1, -inf, inf, false, false, false},
      {"atanpi", gaol_cr_atanpi, atanpi, -inf, inf, false, false, false},
      {"acospi", gaol_cr_acospi, acospi, -1.0, 1.0, false, false, true},
      {"asinpi", gaol_cr_asinpi, asinpi, -1.0, 1.0, false, false, false},
      {"log1p", gaol_cr_log1p, log1p, -1.0, inf, true, false, false},
      {"log2p1", gaol_cr_log2p1, log2p1, -1.0, inf, true, false, false},
      {"log10p1", gaol_cr_log10p1, log10p1, -1.0, inf, true, false, false},
      {"rsqrt", gaol_cr_rsqrt, rsqrt, 0.0, inf, true, false, true},
    };
    for (const Monotonic& m : monotonic) {
      for (int i = 0; i < 40000; ++i) {
        double l = points[static_cast<std::size_t>(gen() % points.size())], r = points[static_cast<std::size_t>(gen() % points.size())];
        if (i % 4 == 0) {
          r = l; // a single point
        }
        if (l > r) {
          std::swap(l, r);
        }
        if (l == inf || r == -inf) {
          continue;
        }
        std::fesetround(FE_UPWARD);
        const interval got = m.g(interval(l, r));
        // the part of [l, r] in the domain, the open end of which is a limit
        const bool none = r < m.lo || l > m.hi || (m.lo_open && r == m.lo);
        std::string what = std::string(m.name) + "([" + show(l) + ", " + show(r) + "])";
        if (none) {
          check(std::string(m.name) + ": empty outside the domain", got.is_empty(),
                [&] { return what + " = " + hex(got); });
          continue;
        }
        const double a = (l > m.lo) ? l : (m.lo == 0.0 ? 0.0 : m.lo), b = (r < m.hi) ? r : m.hi;
        const double lo = m.decreasing ? rd(m.cr, b) : rd(m.cr, a);
        const double hi = m.decreasing ? ru(m.cr, a) : ru(m.cr, b);
        check(std::string(m.name) + " over an interval: the tightest bounds", same(got, lo, hi),
              [&] { return what + " = " + hex(got) + " rather than [" + show(lo) + ", " + show(hi) + "]"; });
      }
    }

    /* hypot and atan2pi, over boxes whose bounds are drawn among zeros,
       infinities, the legs of Pythagorean triples scaled by powers of two,
       and their neighbours */
    std::vector<double> coords = {0.0, 1.0, -1.0, 3.0, 4.0, -3.0, -4.0, 5.0, 12.0, 0.5, inf, -inf, 1e300};
    // five values per triple from there: its legs a and b, then three neighbours
    const std::size_t first_triple = coords.size(), triples = 400;
    for (std::size_t i = 0; i < triples; ++i) {
      const std::uint64_t n = 1 + gen() % 3000, m = n + 1 + gen() % 3000000;
      const int e = (int)(gen() % 2100) - 1060;
      const double a = std::ldexp((double)(m * m - n * n), e), b = std::ldexp((double)(2 * m * n), e);
      const double sa = (gen() & 1) ? 1.0 : -1.0, sb = (gen() & 1) ? 1.0 : -1.0;
      coords.push_back(sa * a);
      coords.push_back(sb * b);
      coords.push_back(sa * next_float(a));
      coords.push_back(sb * std::ldexp(b, 1)); // the triple broken
      coords.push_back(std::ldexp(std::uniform_real_distribution<double>(-1.0, 1.0)(gen),
                                  (int)(gen() % 60) - 30));
    }
    const auto hypot_rd = [](double x, double y) {
#if GAOL_SOFT_FMA
      std::fesetround(FE_UPWARD);
      return gaol_cr_hypot(x, y); // see cm_down()
#else
      std::fesetround(FE_DOWNWARD);
      const double v = gaol_cr_hypot(x, y);
      std::fesetround(FE_UPWARD);
      return v;
#endif
    };
    const auto hypot_ru = [](double x, double y) {
      std::fesetround(FE_UPWARD);
      return gaol_cr_hypot(x, y);
    };
    const auto atan2pi_rd = [](double y, double x) {
#if GAOL_SOFT_FMA
      std::fesetround(FE_UPWARD);
      return gaol_cr_atan2pi(y, x); // see cm_down()
#else
      std::fesetround(FE_DOWNWARD);
      const double v = gaol_cr_atan2pi(y, x);
      std::fesetround(FE_UPWARD);
      return v;
#endif
    };
    const auto atan2pi_ru = [](double y, double x) {
      std::fesetround(FE_UPWARD);
      return gaol_cr_atan2pi(y, x);
    };
    for (int i = 0; i < 200000; ++i) {
      std::size_t j = static_cast<std::size_t>(gen() % coords.size());
      double x1 = coords[j], y1;
      if (i % 3 == 0) {
        // the two legs of a triple, whose hypot is exact; j ^ 1 read past the
        // end of coords for its last index, and paired no legs, the triples
        // starting at an odd index
        j = first_triple + 5 * (j % triples);
        x1 = coords[j];
        y1 = coords[j + 1];
      } else {
        y1 = coords[static_cast<std::size_t>(gen() % coords.size())];
      }
      double x2 = (i % 2 == 0) ? x1 : coords[static_cast<std::size_t>(gen() % coords.size())];
      double y2 = (i % 5 < 2) ? y1 : coords[static_cast<std::size_t>(gen() % coords.size())];
      if (i % 7 == 0) {
        std::swap(x1, y1); // the Pythagorean pairs both ways
        std::swap(x2, y2);
      }
      const double xl = std::min(x1, x2), xu = std::max(x1, x2);
      const double yl = std::min(y1, y2), yu = std::max(y1, y2);
      if (xl == inf || xu == -inf || yl == inf || yu == -inf) {
        continue;
      }
      std::fesetround(FE_UPWARD);
      const interval X(xl, xu), Y(yl, yu);
      const std::string box = "([" + show(yl) + ", " + show(yu) + "], [" + show(xl) + ", " + show(xu) + "])";

      // hypot: least at the point nearest to the origin, greatest at the farthest
      const double nx = (xl <= 0.0 && xu >= 0.0) ? 0.0 : std::min(std::fabs(xl), std::fabs(xu));
      const double ny = (yl <= 0.0 && yu >= 0.0) ? 0.0 : std::min(std::fabs(yl), std::fabs(yu));
      const double fx = std::max(std::fabs(xl), std::fabs(xu)), fy = std::max(std::fabs(yl), std::fabs(yu));
      const double hlo = hypot_rd(nx, ny), hhi = hypot_ru(fx, fy);
      const interval h = hypot(X, Y);
      check("hypot over a box: the tightest bounds", same(h, hlo, hhi),
            [&] { return "hypot" + box + " = " + hex(h) + " rather than [" + show(hlo) + ", " + show(hhi) + "]"; });

      // atan2pi: the hull of the corners, but where the box crosses the
      // half-line y = 0, x < 0, where the angle jumps from 1 to -1
      const interval t = atan2pi(Y, X);
      if (xl == 0.0 && xu == 0.0 && yl == 0.0 && yu == 0.0) {
        check("atan2pi: empty at the origin alone", t.is_empty(), [&] { return "atan2pi" + box; });
        continue;
      }
      double tlo, thi;
      if (yl < 0.0 && yu >= 0.0 && xl < 0.0) {
        tlo = -1.0;
        thi = 1.0;
      } else {
        tlo = inf;
        thi = -inf;
        const double cy[2] = {yl, yu}, cx[2] = {xl, xu};
        for (double y : cy) {
          for (double x : cx) {
            if (x == 0.0 && y == 0.0) {
              continue; // no angle at the origin
            }
            const double yy = (y == 0.0) ? 0.0 : y; // +0: the angle on y = 0, x < 0 is 1
            tlo = std::min(tlo, atan2pi_rd(yy, x));
            thi = std::max(thi, atan2pi_ru(yy, x));
          }
        }
      }
      check("atan2pi over a box: the tightest bounds", same(t, tlo, thi),
            [&] { return "atan2pi" + box + " = " + hex(t) + " rather than [" + show(tlo) + ", " + show(thi) + "]"; });
    }

    /* asinpi next to +-1 (1 - |x| about 2^-40), where CORE-MATH's accurate
       phase shifted a 64-bit integer by 65 to 69 bits, undefined behaviour
       that UBSan found (3rd/README.md): each of these arguments reaches that
       shift in some rounding direction, the four with (u) in the upward one
       GAOL computes in. The jobs of the continuous integration with the
       sanitizers stop on it, and the bounds have to be the tightest. */
    const double near_one[] = {
      0x1.ffffffffff03bp-1, 0x1.ffffffffff0c7p-1 /* (u) */, 0x1.ffffffffff23p-1 /* (u) */,
      0x1.ffffffffff28bp-1 /* (u) */, 0x1.ffffffffff358p-1, 0x1.ffffffffff7a3p-1,
      0x1.ffffffffff83bp-1, 0x1.ffffffffffaf7p-1, 0x1.ffffffffffc8cp-1 /* (u) */,
      0x1.ffffffffffe8cp-1, 0x1.fffffffffff23p-1,
    };
    const int directions[] = {FE_TONEAREST, FE_UPWARD, FE_DOWNWARD, FE_TOWARDZERO};
    for (double x0 : near_one) {
      for (double x : {x0, -x0}) {
#if GAOL_SOFT_FMA
        // the upward direction alone (see direction_is_usable()): the upper bound is CORE-MATH's, the lower one is
        // it or the double below
        std::fesetround(FE_UPWARD);
        const double upper = gaol_cr_asinpi(x);
        const interval got = asinpi(interval(x));
        check("asinpi next to +-1: the tightest bounds, upward",
              same(got, upper, upper), [&] { return "asinpi(" + show(x) + ") = " + hex(got); });
#else
        double v[4];
        for (int d = 0; d < 4; ++d) {
          std::fesetround(directions[d]);
          v[d] = gaol_cr_asinpi(x);
        }
        std::fesetround(FE_UPWARD);
        const interval got = asinpi(interval(x));
        check("asinpi next to +-1: the tightest bounds, the four roundings consistent",
              same(got, v[2], v[1]) && v[2] <= v[0] && v[0] <= v[1] && (v[3] == v[1] || v[3] == v[2])
              && next_float(v[2]) == v[1],
              [&] { return "asinpi(" + show(x) + ") = " + hex(got); });
#endif
      }
    }

    // The values given apart
    struct Case { const char *what; interval got; double lo, hi; bool empty; };
    const Case cases[] = {
      {"log1p([-1, 0]) = [-oo, 0]", log1p(interval(-1.0, 0.0)), -inf, 0.0, false},
      {"log1p([-1]): no value", log1p(interval(-1.0)), 0.0, 0.0, true},
      {"log2p1([-5, 1]) = [-oo, 1]", log2p1(interval(-5.0, 1.0)), -inf, 1.0, false},
      {"log2p1([2^53 - 1]) = 53", log2p1(interval(9007199254740991.0)), 53.0, 53.0, false},
      {"log10p1([99]) = 2", log10p1(interval(99.0)), 2.0, 2.0, false},
      {"rsqrt([0, 4]) = [1/2, +oo]", rsqrt(interval(0.0, 4.0)), 0.5, inf, false},
      {"rsqrt([-0, 4]) = [1/2, +oo]", rsqrt(interval(-0.0, 4.0)), 0.5, inf, false},
      {"rsqrt([-4, 0]): no value", rsqrt(interval(-4.0, 0.0)), 0.0, 0.0, true},
      {"rsqrt([4, +oo]) = [0, 1/2]", rsqrt(interval(4.0, inf)), 0.0, 0.5, false},
      {"asinpi([-2, 2]) = [-1/2, 1/2]", asinpi(interval(-2.0, 2.0)), -0.5, 0.5, false},
      {"asinpi([2, 3]): outside the domain", asinpi(interval(2.0, 3.0)), 0.0, 0.0, true},
      {"hypot([3], [4]) = 5", hypot(interval(3.0), interval(4.0)), 5.0, 5.0, false},
      {"hypot([-4, 3], [-1, 12]) = [0, 12.64...]", hypot(interval(-4.0, 3.0), interval(-1.0, 12.0)),
       0.0, gaol_cr_hypot(4.0, 12.0), false},
      {"hypot(entire, [1]) = [1, +oo]", hypot(interval::universe(), interval(1.0)), 1.0, inf, false},
      {"atan2pi([1], [-1]) = 3/4", atan2pi(interval(1.0), interval(-1.0)), 0.75, 0.75, false},
      {"atan2pi([0], [-1]) = 1", atan2pi(interval(0.0), interval(-1.0)), 1.0, 1.0, false},
      {"atan2pi([-1, 1], [-1]) = [-1, 1]", atan2pi(interval(-1.0, 1.0), interval(-1.0)), -1.0, 1.0, false},
      {"atan2pi([0], [0]): no value", atan2pi(interval(0.0), interval(0.0)), 0.0, 0.0, true},
    };
    for (const Case& c : cases) {
      if (c.empty) {
        check(std::string(c.what), c.got.is_empty(), [&] { return hex(c.got); });
      } else {
        check(std::string(c.what), same(c.got, c.lo, c.hi), [&] { return hex(c.got); });
      }
    }
  }
}

namespace
{
  /*
    erf and erfc over intervals (GAOL v5), claimed the tightest: each result
    has to be the hull of the image, computed here apart from GAOL with
    CORE-MATH in the two directed roundings, erf being increasing and erfc
    decreasing, so that a bound taken at the wrong end of the interval, or
    rounded the wrong way, fails. The bounds are drawn among 0, the infinities
    and the subnormals, where the values are exact or tiny, the arguments past
    which erf(x) rounds upward to +-1 and erfc(x) is subnormal or below
    2^-1074, those at which CORE-MATH's sources change their method, with
    their neighbours, the powers of two and random doubles. At 0 and at the
    infinities the value is exact, and the lower bound is that value: taken
    for inexact, it would be a double below the tightest one; and a value
    taken for exact where it is not would give a lower bound above the
    image. Then CORE-MATH's values in the four rounding directions at the
    arguments its erfc.c takes from a table, some of the hardest to round,
    have to be consistent with each other, and GAOL's bounds the tightest.
  */
  void error_functions()
  {
    std::mt19937_64 gen(20261006u);
    const auto rd = [](double (*f)(double), double x) { return cm_down(f, x); };
    const auto ru = [](double (*f)(double), double x) {
      std::fesetround(FE_UPWARD);
      return f(x);
    };
    const auto same = [](const interval& got, double lo, double hi) {
      return !got.is_empty() && lower_is(got.left(), lo) && got.right() == hi;
    };

    std::vector<double> points = {0.0, -0.0, inf, -inf, 1e300, -1e300, 0x1.fffffffffffffp+1023, -0x1.fffffffffffffp+1023};
    const auto with_neighbours = [&](double x) {
      for (double y : {x, -x}) {
        points.push_back(y);
        points.push_back(next_float(y));
        points.push_back(previous_float(y));
      }
    };
    const double specials[] = {
      0x1p-1074, 0x1p-1022, 0x1p-61, 0x1p-54, 1e-300, 1e-10,
      0x1.7744f8f74e94ap+2,  // erf(x) rounds upward to 1 beyond, erfc(-x) to 2
      0x1.7afb48dc96626p+2,  // CORE-MATH's erf: +-1 - 2^-54 +-1 beyond
      0x1.c5bf891b4ef6ap-55, 0x1.c5bf891b4ef6ap-54, // CORE-MATH's erfc: 1 - x 2^-54 below
      0x1.a8b12fc6e4892p+4,  // erfc(x) subnormal beyond
      0x1.b369a6244e684p+4,  // erfc(x) below 2^-1074 beyond
      0x1.b39dc41e48bfdp+4,  // CORE-MATH's erfc: 2^-1076 beyond
    };
    for (double x : specials) {
      with_neighbours(x);
    }
    for (int k = -1074; k <= 6; k += 3) {
      with_neighbours(std::ldexp(1.0, k));
    }
    for (int i = 0; i < 300; ++i) {
      points.push_back(std::uniform_real_distribution<double>(-30.0, 30.0)(gen));
      points.push_back(std::ldexp(std::uniform_real_distribution<double>(-1.0, 1.0)(gen), (int)(gen() % 80) - 70));
    }

    struct Monotonic { const char *name; double (*cr)(double); interval (*g)(const interval&); bool decreasing; };
    const Monotonic monotonic[] = {
      {"erf", gaol_cr_erf, erf, false},
      {"erfc", gaol_cr_erfc, erfc, true},
    };
    for (const Monotonic& m : monotonic) {
      for (int i = 0; i < 40000; ++i) {
        double l = points[static_cast<std::size_t>(gen() % points.size())], r = points[static_cast<std::size_t>(gen() % points.size())];
        if (i % 4 == 0) {
          r = l; // a single point
        }
        if (l > r) {
          std::swap(l, r);
        }
        if (l == inf || r == -inf) {
          continue;
        }
        std::fesetround(FE_UPWARD);
        const interval got = m.g(interval(l, r));
        const double lo = m.decreasing ? rd(m.cr, r) : rd(m.cr, l);
        const double hi = m.decreasing ? ru(m.cr, l) : ru(m.cr, r);
        check(std::string(m.name) + " over an interval: the tightest bounds", same(got, lo, hi),
              [&] {
                return std::string(m.name) + "([" + show(l) + ", " + show(r) + "]) = " + hex(got) + " rather than ["
                     + show(lo) + ", " + show(hi) + "]";
              });
      }
    }

    // Arguments of the tables of CORE-MATH's erfc.c (exceptions[] of
    // cr_erfc_accurate() and of erfc_asympt_accurate()), next to 1, between
    // 1.7 and 27.3, and one of a subnormal value
    const double hard[] = {
      -0x1.c5bf891b4ef6bp-54, -0x1.fe777a3eb8d58p-51, -0x1.cea935ba73f4cp-32, -0x1.4a943c917ed26p-12,
      -0x1.d4af8adb90116p-4, -0x1.f9a4a209ca0e4p+0, 0x1.c5bf891b4ef6bp-55, 0x1.fe777a3eb8d58p-52,
      0x1.52b18fe8fbad1p-36, 0x1.cf0ed5959b276p-28, 0x1.b8940788b825dp+0, 0x1.0ca37ce17afa6p+1,
      0x1.76957728f1f31p+1, 0x1.16ffd71e2d8c6p+2, 0x1.651c78cec84f6p+2, 0x1.ef72633933d36p+2,
      0x1.4a42b163f7a7dp+3, 0x1.a631d4bc7f56bp+3, 0x1.1b2588f5d972ep+4, 0x1.391f434b53d18p+4,
      0x1.48de452fb1a15p+4, 0x1.a8f7bfbd15495p+4,
    };
    const int directions[] = {FE_TONEAREST, FE_UPWARD, FE_DOWNWARD, FE_TOWARDZERO};
    for (const Monotonic& m : monotonic) {
      for (double x : hard) {
#if GAOL_SOFT_FMA
        // the upward direction alone (see direction_is_usable())
        std::fesetround(FE_UPWARD);
        const double upper = m.cr(x);
        const interval got = m.g(interval(x));
        check(std::string(m.name) + " at the arguments of erfc.c's tables: the tightest bounds, upward",
              same(got, upper, upper), [&] { return std::string(m.name) + "(" + show(x) + ") = " + hex(got); });
#else
        double v[4];
        for (int d = 0; d < 4; ++d) {
          std::fesetround(directions[d]);
          v[d] = m.cr(x);
        }
        std::fesetround(FE_UPWARD);
        const interval got = m.g(interval(x));
        check(std::string(m.name) + " at the arguments of erfc.c's tables: the tightest bounds, the four roundings consistent",
              same(got, v[2], v[1]) && v[2] <= v[0] && v[0] <= v[1] && (v[3] == v[1] || v[3] == v[2])
              && next_float(v[2]) == v[1],
              [&] { return std::string(m.name) + "(" + show(x) + ") = " + hex(got); });
#endif
      }
    }
  }
}

int main()
{
  // Read first, before anything computes (init_leaves_inexact_clear())
  const bool inexact_at_main = inexact_raised();
  // Each line is written as soon as it is printed: the CI sends this output to
  // a file (the job llvm-mingw) or to the pipe of ctest, which the C library
  // would otherwise write in blocks of 4 KiB, so that a crash would lose the
  // FAILED lines printed just before it (_IOLBF would not do: the C library of
  // Windows takes it for _IOFBF)
  std::setvbuf(stdout, nullptr, _IONBF, 0);
  gaol::init();
  c_library_fma_and_round();
  gaol_round_of_the_bits();
  builtin_round_of_core_math();
  gaol_fma_of_integers();
  gaol_fma_upward_fast_paths();
  gaol_fma_exported();
  builtin_fma_of_core_math();
#if GAOL_TESTS_CHECK_LIBRARY_FMA
  c_library_fma_function();
#endif
  ldexp_of_core_math();
#if defined(GAOL_TESTS_HAVE_FPSR)
  exceptions_of_core_math_in_fpsr();
#endif
#if !GAOL_PRESERVE_ROUNDING
  init_leaves_inexact_clear(inexact_at_main);
#else
  (void) inexact_at_main;
#endif
  pow_masked_section_leaves_no_overflow_flag();
#if !GAOL_SOFT_FMA
  // CORE-MATH and pow in the four rounding directions: see direction_is_usable()
  exact_results_raise_no_flag();
  pow_limits_raise_no_flag();
  pow_near_overflow_raises_no_flag();
#endif
  pow_beyond_the_doubles();
  elementary_functions();
  exact_values();
  two_arguments();
  pow_exact_at_corners();
  pow_with_flush_to_zero();
  base_two_and_ten_exact();
  negative_roots();
  recommended_intervals();
  recommended_tightest();
  sin_accurate_path();
  cos_accurate_path();
  cbrt_hard_cases();
#if defined(GAOL_TESTS_HAVE_MXCSR) && (defined(__i386__) || defined(__x86_64__) || defined(_M_IX86) || defined(_M_X64)) \
    && !GAOL_SOFT_FMA
  core_math_follows_mxcsr();
#endif
  rsqrt_hard_cases();
  error_functions();
  std::fesetround(FE_UPWARD);
  const int status = summary();
  gaol::cleanup();
  return status;
}
