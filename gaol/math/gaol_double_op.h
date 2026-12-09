/*-*-C++-*------------------------------------------------------------------
 * GAOL -- not Just Another Interval Library
 *--------------------------------------------------------------------------
 * Copyright (c) 2001 Swiss Federal Institute of Technology, Switzerland
 * Copyright (c) 2002-2006 Laboratoire d'Informatique de
 *                         Nantes-Atlantique, France
 * Copyright (c) 2026 ENSTA, France
 *
 * By: Frederic Goualard, Jordan NININ
 *--------------------------------------------------------------------------
 * GAOL is a software distributed WITHOUT ANY WARRANTY. Read the associated
 * COPYING.LIB file for information.
 *--------------------------------------------------------------------------*/

/*!
\file   gaol_double_op.h
\brief  The elementary functions rounded downward and upward, with CORE-MATH.

Every elementary function of GAOL is bounded with CORE-MATH
(3rd/math-core, see gaol/math/gaol_core_math.h), on every architecture and with
every compiler (GAOL v5). CORE-MATH's functions are correctly rounded
in the rounding direction in effect, so in the upward rounding GAOL computes
in:

- the value at a bound IS the upper bound, with nothing to add;
- the lower bound is the double below it, which is the tightest one unless
the exact value is a double, and the operations of the intervals
(gaol/core/) give those exactly (log(1) = 0, sin(0) = 0,
asin(1) = the bounds of pi/2...).

A header of the sources of GAOL, which the builds do not install and no
installed header includes: the functions *_dn() and *_up() of doubles are
not part of GAOL's interface, whose operations are on intervals (GAOL v5).
The roundings of a bound to an integer are at its end.

\author Frederic Goualard, Jordan NININ, then GAOL v5
*/

#ifndef GAOL_DOUBLE_OP_H
#define GAOL_DOUBLE_OP_H

#include <cassert>
#include <cmath>
#include "gaol/gaol_config.h"

/* /fp:strict, which the builds give to the sources of GAOL: Visual C++ and
clang-cl from Clang 16, which defines the same macros of the floating-point
model, define _M_FP_STRICT with it, on x86, x64 and arm64 with Visual Studio
2022 and 2026, and with nothing else (_M_FP_PRECISE by default). Without it,
clang-cl compiles with -fno-rounding-math and -ffp-contract=on, as Visual C++
assumes rounding to nearest. clang-cl before 16 does not tell its model, and is
not checked. Here, in a header of the sources that the ones that compute
include, rather than in gaol/gaol_config.h, which the code using GAOL includes
too (GAOL v5): that code is compiled with the model of its project, /fp:precise
by default, and with the /fp:strict that gaol::gaol and gaol_dep give it
without GAOL_PRESERVE_ROUNDING. gaol/math/gaol_core_math_port.h checks the
sources of CORE-MATH */
#if defined(_MSC_VER) && (!defined(__clang__) || __clang_major__ >= 16) && !defined(_M_FP_STRICT)
#  error "GAOL cannot be compiled by Visual C++ or clang-cl without /fp:strict: they then assume rounding to nearest, and may evaluate or rewrite floating-point operations accordingly, so that the bounds GAOL computes would not be certified"
#endif
#include "gaol/gaol_port.h"
#include "gaol/gaol_fpu.h"
#include "gaol/gaol_common.h"
#include "gaol/math/gaol_core_math.h"

namespace gaol_core {
  
  
  
  /*
  The hyperbolic functions below are those of CORE-MATH (gaol_core_math.h),
  correctly rounded, as the other elementary functions (GAOL v5, issue #1).
  */
  
  /*
  The bounds of the functions below, computed in the rounding direction in
  effect. CORE-MATH is correctly rounded in that direction, so the value at
  a bound rounded upward is the upper bound itself, and the double below it
  the lower bound: nothing is added, and the direction is never switched
  (GAOL v5).
  
  The functions of namespace nearest are for code setting the direction to
  nearest itself, which no operation of GAOL does today: there the value is
  rounded to nearest, and moved one double outward to enclose the exact one.
  */
  namespace nearest {
    GAOL_INLINE double nthroot_dn(double d, double e) { return previous_float(gaol_cr_pow(d, e)); }
    GAOL_INLINE double nthroot_up(double d, double e) { return next_float(gaol_cr_pow(d, e)); }
    GAOL_INLINE double atan2_dn(double y, double x) { return previous_float(gaol_cr_atan2(y, x)); }
    GAOL_INLINE double atan2_up(double y, double x) { return next_float(gaol_cr_atan2(y, x)); }
    GAOL_INLINE double exp_dn(double d) { return previous_float(gaol_cr_exp(d)); }
    GAOL_INLINE double exp_up(double d) { return next_float(gaol_cr_exp(d)); }
    GAOL_INLINE double log_dn(double d) { return previous_float(gaol_cr_log(d)); }
    GAOL_INLINE double log_up(double d) { return next_float(gaol_cr_log(d)); }
    GAOL_INLINE double sin_dn(double d) { return previous_float(gaol_cr_sin(d)); }
    GAOL_INLINE double sin_up(double d) { return next_float(gaol_cr_sin(d)); }
    GAOL_INLINE double cos_dn(double d) { return previous_float(gaol_cr_cos(d)); }
    GAOL_INLINE double cos_up(double d) { return next_float(gaol_cr_cos(d)); }
    GAOL_INLINE double tan_dn(double d) { return previous_float(gaol_cr_tan(d)); }
    GAOL_INLINE double tan_up(double d) { return next_float(gaol_cr_tan(d)); }
    GAOL_INLINE double asin_dn(double d) { return previous_float(gaol_cr_asin(d)); }
    GAOL_INLINE double asin_up(double d) { return next_float(gaol_cr_asin(d)); }
    GAOL_INLINE double acos_dn(double d) { return previous_float(gaol_cr_acos(d)); }
    GAOL_INLINE double acos_up(double d) { return next_float(gaol_cr_acos(d)); }
    GAOL_INLINE double atan_dn(double d) { return previous_float(gaol_cr_atan(d)); }
    GAOL_INLINE double atan_up(double d) { return next_float(gaol_cr_atan(d)); }
    GAOL_INLINE double sinh_dn(double d) { return previous_float(gaol_cr_sinh(d)); }
    GAOL_INLINE double sinh_up(double d) { return next_float(gaol_cr_sinh(d)); }
    GAOL_INLINE double cosh_dn(double d) { return previous_float(gaol_cr_cosh(d)); }
    GAOL_INLINE double cosh_up(double d) { return next_float(gaol_cr_cosh(d)); }
    GAOL_INLINE double tanh_dn(double d) { return previous_float(gaol_cr_tanh(d)); }
    GAOL_INLINE double tanh_up(double d) { return next_float(gaol_cr_tanh(d)); }
    GAOL_INLINE double asinh_dn(double d) { return previous_float(gaol_cr_asinh(d)); }
    GAOL_INLINE double asinh_up(double d) { return next_float(gaol_cr_asinh(d)); }
    GAOL_INLINE double acosh_dn(double d) { return previous_float(gaol_cr_acosh(d)); }
    GAOL_INLINE double acosh_up(double d) { return next_float(gaol_cr_acosh(d)); }
    GAOL_INLINE double atanh_dn(double d) { return previous_float(gaol_cr_atanh(d)); }
    GAOL_INLINE double atanh_up(double d) { return next_float(gaol_cr_atanh(d)); }
  } // namespace nearest
  
  /*
  Computed in the upward rounding GAOL keeps: the tightest bounds, without
  switching the rounding direction. Those of namespace upward take the
  direction to be upward already, as it is in the functions of intervals
  after GAOL_RND_ENTER(), gaol_ieee1788::pow() included (GAOL v5: functions
  of the same names outside namespace upward checked it again, for the code
  calling them directly, and a function of intervals calling one for each
  bound checked it three times; they are gone with that code, the header no
  longer being installed).
  */
  namespace upward {
    GAOL_INLINE double nthroot_dn(double d, double e) { return previous_float(gaol_cr_pow(d, e)); }
    GAOL_INLINE double nthroot_up(double d, double e) { return gaol_cr_pow(d, e); }
    GAOL_INLINE double atan2_dn(double y, double x) { return previous_float(gaol_cr_atan2(y, x)); }
    GAOL_INLINE double atan2_up(double y, double x) { return gaol_cr_atan2(y, x); }
    GAOL_INLINE double exp_dn(double d) { return previous_float(gaol_cr_exp(d)); }
    GAOL_INLINE double exp_up(double d) { return gaol_cr_exp(d); }
    GAOL_INLINE double log_dn(double d) { return previous_float(gaol_cr_log(d)); }
    GAOL_INLINE double log_up(double d) { return gaol_cr_log(d); }
    GAOL_INLINE double sin_dn(double d) { return previous_float(gaol_cr_sin(d)); }
    GAOL_INLINE double sin_up(double d) { return gaol_cr_sin(d); }
    GAOL_INLINE double cos_dn(double d) { return previous_float(gaol_cr_cos(d)); }
    GAOL_INLINE double cos_up(double d) { return gaol_cr_cos(d); }
    GAOL_INLINE double tan_dn(double d) { return previous_float(gaol_cr_tan(d)); }
    GAOL_INLINE double tan_up(double d) { return gaol_cr_tan(d); }
    GAOL_INLINE double asin_dn(double d) { return previous_float(gaol_cr_asin(d)); }
    GAOL_INLINE double asin_up(double d) { return gaol_cr_asin(d); }
    GAOL_INLINE double acos_dn(double d) { return previous_float(gaol_cr_acos(d)); }
    GAOL_INLINE double acos_up(double d) { return gaol_cr_acos(d); }
    GAOL_INLINE double atan_dn(double d) { return previous_float(gaol_cr_atan(d)); }
    GAOL_INLINE double atan_up(double d) { return gaol_cr_atan(d); }
    GAOL_INLINE double sinh_dn(double d) { return previous_float(gaol_cr_sinh(d)); }
    GAOL_INLINE double sinh_up(double d) { return gaol_cr_sinh(d); }
    GAOL_INLINE double cosh_dn(double d) { return previous_float(gaol_cr_cosh(d)); }
    GAOL_INLINE double cosh_up(double d) { return gaol_cr_cosh(d); }
    GAOL_INLINE double tanh_dn(double d) { return previous_float(gaol_cr_tanh(d)); }
    GAOL_INLINE double tanh_up(double d) { return gaol_cr_tanh(d); }
    GAOL_INLINE double asinh_dn(double d) { return previous_float(gaol_cr_asinh(d)); }
    GAOL_INLINE double asinh_up(double d) { return gaol_cr_asinh(d); }
    GAOL_INLINE double acosh_dn(double d) { return previous_float(gaol_cr_acosh(d)); }
    GAOL_INLINE double acosh_up(double d) { return gaol_cr_acosh(d); }
    GAOL_INLINE double atanh_dn(double d) { return previous_float(gaol_cr_atanh(d)); }
    GAOL_INLINE double atanh_up(double d) { return gaol_cr_atanh(d); }
  } // namespace upward
  
} // namespace gaol_core

namespace gaol_detail {

  /*
    The roundings of a bound to an integer, as without the modes that flush
    the subnormals to zero (GAOL v5). Under
    denormals-are-zero, the instruction that rounds (roundsd on x86) reads a
    subnormal as a zero of its sign, so that the floor of -2^-1074 was -0 and
    the ceil of 2^-1074 +0; and musl's floor() and ceil() return x itself
    where x == 0, which a subnormal is under that mode. A subnormal x, whose
    exponent bits are 0, is therefore rounded from its bits: its floor is -1
    below 0, its ceil 1 above 0, and its other roundings a zero of its sign.
    The other doubles are rounded by the C library: these modes change
    neither them, which are no subnormal, nor their results, which are
    integers or zeros. No comparison of x as a double: GCC vectorizes the
    loops of floor() into signaling comparisons, which raise the
    invalid-operation exception on the NaN bounds of the empty set (see
    GAOL_FPU_SCALAR() in gaol/core/gaol_interval_detail.h). In this header,
    which is not installed, rather than in gaol_port.h (GAOL v5): the code that
    a compiler puts in the place of std::floor() and the others may depend on
    the rounding direction, without -frounding-math (see floor() of
    gaol/core/gaol_interval_core.cpp).
  */
  //! Whether x is subnormal, as its bits tell
  GAOL_INLINE bool bound_is_subnormal(double x)
  {
    const std::uint64_t bits = bound_bits(x);
    return (bits & 0x7ff0000000000000ULL) == 0 && (bits << 1) != 0;
  }

  GAOL_INLINE double bound_floor(double x)
  {
    if (bound_is_subnormal(x)) {
      return std::signbit(x) ? -1.0 : 0.0;
    }
    return std::floor(x);
  }

  GAOL_INLINE double bound_ceil(double x)
  {
    if (bound_is_subnormal(x)) {
      return std::signbit(x) ? -0.0 : 1.0;
    }
    return std::ceil(x);
  }

  GAOL_INLINE double bound_trunc(double x)
  {
    if (bound_is_subnormal(x)) {
      return std::signbit(x) ? -0.0 : 0.0;
    }
    return std::trunc(x);
  }

  //! std::round(), halfway values away from zero
  GAOL_INLINE double bound_round(double x)
  {
    if (bound_is_subnormal(x)) {
      return std::signbit(x) ? -0.0 : 0.0;
    }
    return std::round(x);
  }

} // namespace gaol_detail

#endif /* GAOL_DOUBLE_OP_H */
