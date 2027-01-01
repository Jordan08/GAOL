/*-*-C++-*------------------------------------------------------------------
 * GAOL -- not Just Another Interval Library
 *--------------------------------------------------------------------------
 * The operations of IEEE 1788-2015 under their own names: gaol_ieee1788.
 *
 * GAOL names its operations its own way: the reverse function coshRev(c, x) of
 * the standard is acosh_rel(c, x) here, mulRev(b, c, x) is div_rel(c, b, x),
 * with its arguments in another order, and roundTiesToEven(x) is
 * round_ties_to_even(x). This namespace gives each operation of the standard
 * that GAOL provides the name the standard gives it, with its arguments in the
 * order the standard puts them, so that a reader of the standard finds it
 * without looking for its translation. Each one forwards to the operation of
 * GAOL, which the comment above it names.
 *
 * The namespace is not in gaol, and it holds GAOL's type interval as well: a
 * program that adds
 *
 *   using namespace gaol_ieee1788;
 *
 * uses GAOL under the names of the standard, without naming gaol: a program
 * opens one of the two namespaces, not both. The type interval and GAOL's
 * functions are in gaol_core (gaol/core/gaol_interval_core.h), the only namespace where
 * argument-dependent lookup looks for a call sin(x) on an interval, so that
 * it finds neither gaol's functions nor these. The functions of GAOL that
 * have the name and the meaning the standard gives them (sin, exp, sqrt,
 * min...) are brought in by using-declarations of those of gaol_core, which
 * name the functions argument-dependent lookup finds too, and so are the
 * operators of intervals (+, -, *, /, %, & and |) and the operator<< writing
 * an interval. The expressions are not in this namespace, nor in gaol (GAOL
 * v5): a program reads a string with textToInterval().
 *
 * Where the standard and GAOL differ, these functions follow the standard:
 *   - pow(x, y) and pow(x, p) are the pow of Table 9.1, defined for x > 0, and
 *     for x = 0 when y > 0, [p] being the exponent for a number p, an int
 *     included: the power with an integer exponent is pown(x, p) in the
 *     standard. gaol::pow takes that integer power for an integer exponent,
 *     which is defined for x < 0 too, beyond the ints as well (GAOL v5).
 *     Neither pow is in gaol_core: each namespace has its own;
 *   - inf(x) and sup(x) are +oo and -oo for the empty set (Table 10.2), where
 *     GAOL's bounds are NaN, and inf returns -0 for a lower bound 0 (12.12.8);
 *   - isMember(m, x) is false for an infinite m (10.6.3);
 *   - textToInterval and exactToInterval read the names of the functions of
 *     the standard (pown, rootn, sinPi, cancelMinus, convexHull...), where
 *     gaol::textToInterval reads those of GAOL, and return the empty set for
 *     a string that is no interval literal (12.1.3), where GAOL throws; both
 *     signal UndefinedOperation then (GAOL v5).
 *
 * The exceptions of the standard (12.1.3) are signalled to the handler the
 * thread installs, set_exception_handler(), which every namespace shares
 * (GAOL v5): UndefinedOperation where a constructor or a reading fails,
 * PossiblyUndefinedOperation where the order of the bounds of a literal
 * cannot be decided, InvalidOperand for an object that holds no interval
 * where the thread asks for it (set_invalid_operand_mode(), 14.3); see
 * interval_exception in gaol/core/gaol_interval_core.h.
 *
 * The decorated intervals (Clause 11) are those of gaol/core/gaol_decorated.h,
 * under the names of the standard below (GAOL v5), the decorated
 * textToInterval being textToDecoratedInterval. The total intervals of GAOL,
 * an interval and iota (gaol/core/gaol_iota.h), which is not in the standard,
 * take the same names (GAOL v5). The operations of the standard GAOL does not
 * provide are listed at the end of this file.
 *--------------------------------------------------------------------------
 * Copyright (c) 2026 ENSTA, France
 *
 * By: Jordan NININ (created 2026-09-21)
 *--------------------------------------------------------------------------
 * GAOL is a software distributed WITHOUT ANY WARRANTY. Read the associated
 * COPYING.LIB file for information.
 *--------------------------------------------------------------------------*/

#ifndef GAOL_IEEE1788_H
#define GAOL_IEEE1788_H

#include <cmath>
#include <exception>
#include <stdexcept>
#include <string>
#include <utility>

#include "gaol/gaol_common.h"
#include "gaol/gaol_interval.h"
#include "gaol/gaol_version.h"
#include "gaol/parser/gaol_parser.h"

namespace gaol_ieee1788 {
  
  //! The interval of GAOL, the type of the operations below
  using ::gaol_core::interval;
  //! The 16 states of overlap(), under the names of Table 10.7 (GAOL v5)
  using ::gaol_core::overlapping_state;
  //! The exceptions of 12.1.3, signalled to the handler of the thread, and the InvalidOperand mode of 14.3 (GAOL v5)
  using ::gaol_core::interval_exception;
  using ::gaol_core::exception_handler;
  using ::gaol_core::set_exception_handler;
  using ::gaol_core::get_exception_handler;
  using ::gaol_core::set_invalid_operand_mode;
  using ::gaol_core::get_invalid_operand_mode;
  
  //! The version of the library (gaol/gaol_version.h)
  using ::gaol_core::version_major;
  using ::gaol_core::version_minor;
  using ::gaol_core::version_micro;
  using ::gaol_core::version;
  
  //! pi_dn, pi_up, half_pi_dn and half_pi_up: those of gaol, the same objects (GAOL v5)
  using ::gaol_core::pi_dn;
  using ::gaol_core::pi_up;
  using ::gaol_core::half_pi_dn;
  using ::gaol_core::half_pi_up;
  
  /* Each function below calls the operation of GAOL by its full name,
  ::gaol_core::f: inside this namespace an unqualified f would be the
  function of the same name defined here, and call itself. */
  
  // ----------------------------------------------------------------------
  // Interval constants (10.5.2) and constructors (10.5.8, 12.12.7)
  // ----------------------------------------------------------------------
  
  //! empty(): interval::emptyset()
  GAOL_NODISCARD inline interval empty() { return interval::emptyset(); }
  //! entire(): interval::universe()
  GAOL_NODISCARD inline interval entire() { return interval::universe(); }
  
  //! numsToInterval(l, u): interval(l, u), the empty set for l > u, l = +oo, u = -oo or a NaN, which signals UndefinedOperation (12.12.7, GAOL v5)
  GAOL_NODISCARD inline interval numsToInterval(double l, double u) { return interval(l, u); }
  //! numsToInterval(l, u) with an integer bound: interval(l, u), which contains the integers given, and signals UndefinedOperation for l > u (GAOL v5)
  template <class A, class B, ::gaol_detail::if_exact_bounds<A, B> = 0>
  GAOL_NODISCARD inline interval numsToInterval(A l, B u) { return interval(l, u); }
  //! centeredForm(m, r): interval::centered_form(m, r), the interval of midpoint m and radius r, each bound rounded outward, UndefinedOperation for no interval; not in the standard (GAOL v5)
  GAOL_NODISCARD inline interval centeredForm(double m, double r) { return interval::centered_form(m, r); }
  
  /*!
  textToInterval(s): the interval s writes, read with the names of the
  functions of IEEE 1788-2015 (pown, rootn, sinPi, logp1, cancelMinus,
  intersection...), where gaol::textToInterval() reads those of GAOL (GAOL
  v5); the empty set for a string that is no interval (12.12.7), a wrong call
  or a NUL character included, where GAOL throws, and with or without
  exceptions. Throws std::bad_alloc when memory runs out. It signals one
  exception of the standard at most (12.12.7, GAOL v5): UndefinedOperation for
  a string that is no interval, or that holds a literal that is none, as
  "[2, 1]" or "[+inf]" anywhere in it; otherwise PossiblyUndefinedOperation for
  a literal [l, u] whose order it cannot decide (case (b), see the end of this
  file), with the interval it gives then. The value of an expression that is
  the empty set, as "sqrt(-1)" or "[empty]", is no failure. The handler is
  called outside the catch of this function, and may throw.
  */
  GAOL_NODISCARD extern GAOL_PUBLIC interval textToInterval(const std::string& s);
  
  /*!
  textToInterval(s) for a C string (GAOL v5): the same, except for a null
  pointer, which is no string and throws std::invalid_argument as
  gaol::textToInterval() does, after the signal of UndefinedOperation, where a
  string that is no interval gives the empty set. A null pointer given to the overload of std::string builds a
  std::string from it, which the standard leaves undefined. Without
  exceptions, a message and abort() then, as for any error of GAOL.
  */
  GAOL_NODISCARD extern GAOL_PUBLIC interval textToInterval(const char* s);

  // ----------------------------------------------------------------------
  // Forward elementary functions (Table 9.1)
  // ----------------------------------------------------------------------
  
  /*!
  The operators of GAOL on intervals, +, -, *, / and % (relational division),
  & (intersection), | (hull), and == and != (the equality of sets, equal(x, y)
  and its negation) (GAOL v5): those of gaol_core, which argument-dependent
  lookup finds on an interval too. They are named here as well so that
  gaol_ieee1788::operator+ and the others exist, the unary - being a member of
  interval. operator<< is below.
  */
  using ::gaol_core::operator+;
  using ::gaol_core::operator-;
  using ::gaol_core::operator*;
  using ::gaol_core::operator/;
  using ::gaol_core::operator%;
  using ::gaol_core::operator&;
  using ::gaol_core::operator|;
  using ::gaol_core::operator==;
  using ::gaol_core::operator!=;

  //! neg(x): -x
  GAOL_NODISCARD inline interval neg(const interval& x) { return -x; }
  //! add(x, y): x + y
  GAOL_NODISCARD inline interval add(const interval& x, const interval& y) { return x + y; }
  //! sub(x, y): x - y
  GAOL_NODISCARD inline interval sub(const interval& x, const interval& y) { return x - y; }
  //! mul(x, y): x * y
  GAOL_NODISCARD inline interval mul(const interval& x, const interval& y) { return x * y; }
  //! div(x, y): x / y
  GAOL_NODISCARD inline interval div(const interval& x, const interval& y) { return x / y; }
  //! recip(x): inverse(x)
  GAOL_NODISCARD inline interval recip(const interval& x) { return ::gaol_core::inverse(x); }
  //! sqr(x), sqrt(x), fma(x, y, z): the functions of GAOL
  using ::gaol_core::sqr;
  using ::gaol_core::sqrt;
  using ::gaol_core::fma;
  //! gaol_fma(a, b, c): a*b + c of three doubles, rounded once, the instruction where there is one and
  //! right, GAOL's own computation where there is not (GAOL v5)
  using ::gaol_core::gaol_fma;
  
  /*!
  pown(x, p): gaol_pown_ll(x, p), x^p for an int p, defined for x < 0 too. The
  standard's power with an integer exponent: its p is an integer, not an
  interval (Table 9.1, footnote b), and pow has no such exponent.
  */
  GAOL_NODISCARD inline interval pown(const interval& x, int p) { return ::gaol_core::gaol_pown_ll(x, p); }
  /*!
  pown(x, p) for an integer p of another type (GAOL v5), as gaol::pow(x, p):
  an unsigned p beyond the ints was converted to a negative int, a long one
  cut to an int, and the power of one beyond the unsigned ints was [-oo, +oo]
  for a nonempty x
  */
  template <class T, ::gaol_detail::if_integer<T> = 0>
  GAOL_NODISCARD inline interval pown(const interval& x, T p) { return ::gaol_detail::integer_power(x, p); }
  /*!
  pown(x, p) with a floating-point p does not compile (GAOL v5): p was cut to
  an int, and pown([3], 2.5) was [9]. pow(x, p) is the power with a real
  exponent. The same holds for rootn() and pownRev() below. They are deleted
  templates and not overloads of a double, next to which an enumeration of
  underlying type long or unsigned would be an ambiguous order
  */
  template <class T, ::gaol_detail::if_floating<T> = 0>
  interval pown(const interval& x, T p) = delete;
  /*
    pown(x, p) for an unscoped enumeration, the integer it promotes to (GAOL
    v5): the overload of an int cut that of a long long one, and pown([-2], q)
    was [4] for q = 2^32 + 2. The same holds for rootn() and pownRev() below.
  */
  template <class T, ::gaol_detail::if_unscoped_enum<T> = 0>
  GAOL_NODISCARD inline interval pown(const interval& x, T p) { return pown(x, +static_cast<typename std::underlying_type<T>::type>(p)); }
  
  /*!
  pow(x, y): the pow of IEEE 1788-2015 (Table 9.1), on the part of x in
  [0, +oo], 0^y having a value only for y > 0. gaol_pow_hybrid(x, y) is the
  hull of that pow and of pown, which it takes for the integers of y: it is
  that pow on x >= 0 but at 0^0, which is 1 for pown and has no value for pow
  (gaol::pow([0], [0, 1]) is [0, 1], this pow gives [0]), and for a degenerate
  integer exponent [n], for which it takes pown alone, and has the negative
  bases with the integers of an exponent that holds some (#400, GAOL v5:
  [-oo, +oo] beyond the ints). x^n is
  monotone in x >= 0, so that its
  bounds there are its tightest bounds at the bounds of x: CORE-MATH's pow,
  the limits 0 and +oo at x = 0 and x = +oo, and 1 at x = 1 (GAOL v5):
  pow([2, 3], [1e10]) is [DBL_MAX, +oo],
  pow([0.5, 0.9], [1e10]) is [0, 2^-1074], and pow([1], [-1e12]) is [1].
  Calls pow_standard() (GAOL v5), which takes the bounds at doubles for an
  integer exponent beyond the ints in the library: they are not part of
  GAOL's interface (gaol/math/gaol_double_op.h).
  */
  GAOL_NODISCARD inline interval pow(const interval& x, const interval& y) { return ::gaol_core::pow_standard(x, y); }
  /*!
  pow(x, p): pow(x, [p]), the pow of the standard for a double as
  exponent. An integer exponent has its own, pow(x, interval(p)), interval(p)
  containing an integer that is no double (GAOL v5); pow(x, 2) is pow(x,
  [2]), not the integer power pown(x, 2): pow([-4, -1], 2) is the empty set
  here, and [1, 16] in gaol.
  */
  GAOL_NODISCARD inline interval pow(const interval& x, double p) { return pow(x, interval(p, ::gaol_detail::silent)); }
  template <class T, ::gaol_detail::if_exact_number<T> = 0>
  GAOL_NODISCARD inline interval pow(const interval& x, T p)
  {
    // One that is a double, an infinity or a NaN gives what the double gives
    return ::gaol_detail::integer_is_double(p) ? gaol_ieee1788::pow(x, ::gaol_detail::double_of_integer(p))
                                               : gaol_ieee1788::pow(x, interval(p));
  }
  
  //! exp(x), exp2(x), exp10(x), log(x), log2(x), log10(x): the functions of GAOL
  using ::gaol_core::exp;
  using ::gaol_core::exp2;
  using ::gaol_core::exp10;
  using ::gaol_core::log;
  using ::gaol_core::log2;
  using ::gaol_core::log10;
  
  //! The trigonometric and hyperbolic functions: the functions of GAOL, atan2(y, x) included
  using ::gaol_core::sin;
  using ::gaol_core::cos;
  using ::gaol_core::tan;
  using ::gaol_core::asin;
  using ::gaol_core::acos;
  using ::gaol_core::atan;
  using ::gaol_core::atan2;
  using ::gaol_core::sinh;
  using ::gaol_core::cosh;
  using ::gaol_core::tanh;
  using ::gaol_core::asinh;
  using ::gaol_core::acosh;
  using ::gaol_core::atanh;
  
  //! The integer functions: sign, ceil, floor and trunc of GAOL
  using ::gaol_core::sign;
  using ::gaol_core::ceil;
  using ::gaol_core::floor;
  using ::gaol_core::trunc;
  //! roundTiesToEven(x): round_ties_to_even(x)
  GAOL_NODISCARD inline interval roundTiesToEven(const interval& x) { return ::gaol_core::round_ties_to_even(x); }
  //! roundTiesToAway(x): round_ties_to_away(x)
  GAOL_NODISCARD inline interval roundTiesToAway(const interval& x) { return ::gaol_core::round_ties_to_away(x); }
  
  //! The absmax functions: abs, min and max of GAOL
  using ::gaol_core::abs;
  using ::gaol_core::min;
  using ::gaol_core::max;
  
  // ----------------------------------------------------------------------
  // Recommended forward functions (Table 10.5)
  // ----------------------------------------------------------------------
  
  //! rootn(x, q): nth_root(x, q), q may be negative
  GAOL_NODISCARD inline interval rootn(const interval& x, int q) { return ::gaol_core::nth_root(x, q); }
  //! rootn(x, q) for an integer q of another type: nth_root(x, q) (GAOL v5)
  template <class T, ::gaol_detail::if_integer<T> = 0>
  GAOL_NODISCARD inline interval rootn(const interval& x, T q) { return ::gaol_core::nth_root(x, q); }
  //! rootn(x, q) with a floating-point q does not compile (GAOL v5), as pown()
  template <class T, ::gaol_detail::if_floating<T> = 0>
  interval rootn(const interval& x, T q) = delete;
  //! rootn(x, q) for an unscoped enumeration, as pown()
  template <class T, ::gaol_detail::if_unscoped_enum<T> = 0>
  GAOL_NODISCARD inline interval rootn(const interval& x, T q) { return rootn(x, +static_cast<typename std::underlying_type<T>::type>(q)); }
  //! expm1, exp2m1, exp10m1, log2p1, log10p1, hypot and compoundm1: the functions of GAOL
  using ::gaol_core::compoundm1;
  using ::gaol_core::expm1;
  using ::gaol_core::exp2m1;
  using ::gaol_core::exp10m1;
  using ::gaol_core::log2p1;
  using ::gaol_core::log10p1;
  using ::gaol_core::hypot;
  //! logp1(x): log1p(x), the name of C
  GAOL_NODISCARD inline interval logp1(const interval& x) { return ::gaol_core::log1p(x); }
  //! rSqrt(x): rsqrt(x)
  GAOL_NODISCARD inline interval rSqrt(const interval& x) { return ::gaol_core::rsqrt(x); }
  //! sinPi(x), cosPi(x), tanPi(x), asinPi(x), acosPi(x), atanPi(x), atan2Pi(y, x):
  //! sinpi(x), cospi(x), tanpi(x), asinpi(x), acospi(x), atanpi(x), atan2pi(y, x)
  GAOL_NODISCARD inline interval sinPi(const interval& x) { return ::gaol_core::sinpi(x); }
  GAOL_NODISCARD inline interval cosPi(const interval& x) { return ::gaol_core::cospi(x); }
  GAOL_NODISCARD inline interval tanPi(const interval& x) { return ::gaol_core::tanpi(x); }
  GAOL_NODISCARD inline interval asinPi(const interval& x) { return ::gaol_core::asinpi(x); }
  GAOL_NODISCARD inline interval acosPi(const interval& x) { return ::gaol_core::acospi(x); }
  GAOL_NODISCARD inline interval atanPi(const interval& x) { return ::gaol_core::atanpi(x); }
  GAOL_NODISCARD inline interval atan2Pi(const interval& y, const interval& x) { return ::gaol_core::atan2pi(y, x); }
  
  // ----------------------------------------------------------------------
  // Reverse functions (Table 10.1): the last argument x is optional and
  // [-oo, +oo] when absent (10.5.4). The reverses that the standard does not
  // have are further down, after those of the decorated intervals
  // ----------------------------------------------------------------------
  
  //! sqrRev(c, x): sqrt_rel(c, x)
  GAOL_NODISCARD inline interval sqrRev(const interval& c, const interval& x) { return ::gaol_core::sqrt_rel(c, x); }
  GAOL_NODISCARD inline interval sqrRev(const interval& c) { return ::gaol_core::sqrt_rel(c, interval::universe()); }
  //! absRev(c, x): invabs_rel(c, x)
  GAOL_NODISCARD inline interval absRev(const interval& c, const interval& x) { return ::gaol_core::invabs_rel(c, x); }
  GAOL_NODISCARD inline interval absRev(const interval& c) { return ::gaol_core::invabs_rel(c, interval::universe()); }
  
  /*!
  pownRev(c, x, p): nth_root_rel(c, p, x), for every integer p (GAOL v5: p <= 0
  was not provided, and threw std::domain_error). For p = 0 it is x where 1 is
  in c and the empty set elsewhere, and for p < 0 the hull of the x != 0 with
  x^p in c, c being cut at 0 (see nth_root_rel(const interval&, int, const
  interval&)).
  */
  GAOL_NODISCARD inline interval pownRev(const interval& c, const interval& x, int p)
  {
    return ::gaol_core::nth_root_rel(c, p, x);
  }
  GAOL_NODISCARD inline interval pownRev(const interval& c, int p) { return pownRev(c, interval::universe(), p); }
  /*!
  pownRev(c, x, p) for an integer p of another type (GAOL v5): an unsigned
  p beyond the ints was converted to a negative int, and threw. For a p
  within the ints or the unsigned ints, nth_root_rel(c, p, x); beyond them,
  the hull of the parts of x in the roots of order p of c and, for an even p,
  in their opposites (nth_root(c, p)), which every x with x^p in c is in
  (nth_root_rel(const interval&, T, const interval&))
  */
  template <class T, ::gaol_detail::if_integer<T> = 0>
  GAOL_NODISCARD inline interval pownRev(const interval& c, const interval& x, T p)
  {
    return ::gaol_core::nth_root_rel(c, p, x);
  }
  template <class T, ::gaol_detail::if_integer<T> = 0>
  GAOL_NODISCARD inline interval pownRev(const interval& c, T p) { return pownRev(c, interval::universe(), p); }
  //! pownRev(c, x, p) with a floating-point p does not compile (GAOL v5), as pown()
  template <class T, ::gaol_detail::if_floating<T> = 0>
  interval pownRev(const interval& c, const interval& x, T p) = delete;
  template <class T, ::gaol_detail::if_floating<T> = 0>
  interval pownRev(const interval& c, T p) = delete;
  //! pownRev(c, x, p) and pownRev(c, p) for an unscoped enumeration, as pown()
  template <class T, ::gaol_detail::if_unscoped_enum<T> = 0>
  GAOL_NODISCARD inline interval pownRev(const interval& c, const interval& x, T p) { return pownRev(c, x, +static_cast<typename std::underlying_type<T>::type>(p)); }
  template <class T, ::gaol_detail::if_unscoped_enum<T> = 0>
  GAOL_NODISCARD inline interval pownRev(const interval& c, T p) { return pownRev(c, +static_cast<typename std::underlying_type<T>::type>(p)); }
  
  //! sinRev(c, x), cosRev(c, x), tanRev(c, x): asin_rel(c, x), acos_rel(c, x), atan_rel(c, x)
  GAOL_NODISCARD inline interval sinRev(const interval& c, const interval& x) { return ::gaol_core::asin_rel(c, x); }
  GAOL_NODISCARD inline interval sinRev(const interval& c) { return ::gaol_core::asin_rel(c, interval::universe()); }
  GAOL_NODISCARD inline interval cosRev(const interval& c, const interval& x) { return ::gaol_core::acos_rel(c, x); }
  GAOL_NODISCARD inline interval cosRev(const interval& c) { return ::gaol_core::acos_rel(c, interval::universe()); }
  GAOL_NODISCARD inline interval tanRev(const interval& c, const interval& x) { return ::gaol_core::atan_rel(c, x); }
  GAOL_NODISCARD inline interval tanRev(const interval& c) { return ::gaol_core::atan_rel(c, interval::universe()); }
  //! coshRev(c, x): acosh_rel(c, x)
  GAOL_NODISCARD inline interval coshRev(const interval& c, const interval& x) { return ::gaol_core::acosh_rel(c, x); }
  GAOL_NODISCARD inline interval coshRev(const interval& c) { return ::gaol_core::acosh_rel(c, interval::universe()); }
  //! sinhRev(c, x), tanhRev(c, x): asinh_rel(c, x), atanh_rel(c, x); not in
  //! Table 10.1, sinh and tanh being one-to-one, but named after coshRev
  GAOL_NODISCARD inline interval sinhRev(const interval& c, const interval& x) { return ::gaol_core::asinh_rel(c, x); }
  GAOL_NODISCARD inline interval sinhRev(const interval& c) { return ::gaol_core::asinh_rel(c, interval::universe()); }
  GAOL_NODISCARD inline interval tanhRev(const interval& c, const interval& x) { return ::gaol_core::atanh_rel(c, x); }
  GAOL_NODISCARD inline interval tanhRev(const interval& c) { return ::gaol_core::atanh_rel(c, interval::universe()); }
  //! mulRev(b, c, x): div_rel(c, b, x), the arguments in another order
  GAOL_NODISCARD inline interval mulRev(const interval& b, const interval& c, const interval& x)
  {
    return ::gaol_core::div_rel(c, b, x);
  }
  GAOL_NODISCARD inline interval mulRev(const interval& b, const interval& c)
  {
    return ::gaol_core::div_rel(c, b, interval::universe());
  }
  /*!
    powRev1(b, c, x): pow_standard_rel(c, b, x), the hull of the x of x with
    x^y in c for some y of b; powRev2(a, c, x): pow_standard_exponent_rel(c, a,
    x), the hull of the y of x with a^y in c for some a of a (GAOL v5). Both
    reverse pow(x, y) of this namespace, the pow of the standard (Table 9.1),
    which has no negative base: they are not pow_rel() and pow_exponent_rel() of
    gaol, which reverse the hybrid gaol::pow, negative bases included (#400)
  */
  GAOL_NODISCARD inline interval powRev1(const interval& b, const interval& c, const interval& x)
  {
    return ::gaol_core::pow_standard_rel(c, b, x);
  }
  GAOL_NODISCARD inline interval powRev1(const interval& b, const interval& c)
  {
    return ::gaol_core::pow_standard_rel(c, b, interval::universe());
  }
  GAOL_NODISCARD inline interval powRev2(const interval& a, const interval& c, const interval& x)
  {
    return ::gaol_core::pow_standard_exponent_rel(c, a, x);
  }
  GAOL_NODISCARD inline interval powRev2(const interval& a, const interval& c)
  {
    return ::gaol_core::pow_standard_exponent_rel(c, a, interval::universe());
  }
  /*!
    atan2Rev1(x, c, y): atan2_rel_y(c, x, y), the hull of the y in y with
    atan2(y, x) in c for some x in x; atan2Rev2(y, c, x): atan2_rel_x(c, y, x),
    the hull of the x in x with atan2(y, x) in c for some y in y.
  */
  GAOL_NODISCARD inline interval atan2Rev1(const interval& x, const interval& c, const interval& y)
  {
    return ::gaol_core::atan2_rel_y(c, x, y);
  }
  GAOL_NODISCARD inline interval atan2Rev1(const interval& x, const interval& c)
  {
    return ::gaol_core::atan2_rel_y(c, x, interval::universe());
  }
  GAOL_NODISCARD inline interval atan2Rev2(const interval& y, const interval& c, const interval& x)
  {
    return ::gaol_core::atan2_rel_x(c, y, x);
  }
  GAOL_NODISCARD inline interval atan2Rev2(const interval& y, const interval& c)
  {
    return ::gaol_core::atan2_rel_x(c, y, interval::universe());
  }
  
  // ----------------------------------------------------------------------
  // Cancellative addition and subtraction (10.5.6), set operations (10.5.7)
  // ----------------------------------------------------------------------
  
  //! cancelMinus(x, y), cancelPlus(x, y): cancel_minus(x, y), cancel_plus(x, y)
  GAOL_NODISCARD inline interval cancelMinus(const interval& x, const interval& y) { return ::gaol_core::cancel_minus(x, y); }
  GAOL_NODISCARD inline interval cancelPlus(const interval& x, const interval& y) { return ::gaol_core::cancel_plus(x, y); }
  //! intersection(x, y): x & y
  GAOL_NODISCARD inline interval intersection(const interval& x, const interval& y) { return x & y; }
  //! convexHull(x, y): x | y
  GAOL_NODISCARD inline interval convexHull(const interval& x, const interval& y) { return x | y; }
  
  // ----------------------------------------------------------------------
  // Numeric functions of intervals (Table 10.2, 12.12.8)
  // ----------------------------------------------------------------------
  
  /*!
  inf(x): left(); +oo for the empty set, and -0 for a lower bound 0. The
  bound is compared with 0 as the relations compare it, whatever the modes
  that flush the subnormals to zero: under denormals-are-zero, inf() of
  [2^-1074, 1] was -0, and sup() of [-1, 2^-1074] +0, below the interval
  (GAOL v5)
  */
  GAOL_NODISCARD inline double inf(const interval& x)
  {
    if (::gaol_detail::invalid_operand(x)) {
      return std::numeric_limits<double>::quiet_NaN();
    }
    if (x.is_empty()) {
      return GAOL_INFINITY;
    }
    return ::gaol_detail::bound_equal(x.left(), 0.0) ? -0.0 : x.left();
  }
  //! sup(x): right(); -oo for the empty set, and +0 for an upper bound 0
  GAOL_NODISCARD inline double sup(const interval& x)
  {
    if (::gaol_detail::invalid_operand(x)) {
      return std::numeric_limits<double>::quiet_NaN();
    }
    if (x.is_empty()) {
      return -GAOL_INFINITY;
    }
    return ::gaol_detail::bound_equal(x.right(), 0.0) ? 0.0 : x.right();
  }
  //! mid(x): midpoint(); NaN for the empty set, 0 for [-oo, +oo]
  GAOL_NODISCARD inline double mid(const interval& x)
  {
    GAOL_RETURN_IF_WATCHED(::gaol_detail::watched_number(&interval::midpoint, x))
    return x.midpoint();
  }
  //! wid(x): width(); NaN for the empty set
  GAOL_NODISCARD inline double wid(const interval& x)
  {
    GAOL_RETURN_IF_WATCHED(::gaol_detail::watched_number(&interval::width, x))
    return x.width();
  }
  //! rad(x): rad(); NaN for the empty set, +oo for an unbounded interval
  GAOL_NODISCARD inline double rad(const interval& x)
  {
    GAOL_RETURN_IF_WATCHED(::gaol_detail::watched_number(&interval::rad, x))
    return x.rad();
  }
  //! mag(x), mig(x): mag(), mig(); NaN for the empty set
  GAOL_NODISCARD inline double mag(const interval& x)
  {
    GAOL_RETURN_IF_WATCHED(::gaol_detail::watched_number(&interval::mag, x))
    return x.mag();
  }
  GAOL_NODISCARD inline double mig(const interval& x)
  {
    GAOL_RETURN_IF_WATCHED(::gaol_detail::watched_number(&interval::mig, x))
    return x.mig();
  }
  //! midRad(x, m, r): mid_rad(m, r), mid and rad at once (10.5.9)
  inline void midRad(const interval& x, double& m, double& r)
  {
    if (::gaol_detail::invalid_operand(x)) {
      m = r = std::numeric_limits<double>::quiet_NaN();
      return;
    }
    x.mid_rad(m, r);
  }
  
  // ----------------------------------------------------------------------
  // Boolean functions of intervals (10.5.10, Tables 10.3 and 10.4; 10.6.3)
  // ----------------------------------------------------------------------
  
  GAOL_NODISCARD inline bool isEmpty(const interval& x)
  {
    GAOL_RETURN_IF_WATCHED(::gaol_detail::watched_predicate(&interval::is_empty, x))
    return x.is_empty();
  }
  GAOL_NODISCARD inline bool isEntire(const interval& x)
  {
    GAOL_RETURN_IF_WATCHED(::gaol_detail::watched_predicate(&interval::is_entire, x))
    return x.is_entire();
  }
  //! equal(a, b): a.set_eq(b)
  GAOL_NODISCARD inline bool equal(const interval& a, const interval& b)
  {
    GAOL_RETURN_IF_WATCHED(::gaol_detail::watched_relation(&interval::set_eq, a, b))
    return a.set_eq(b);
  }
  //! subset(a, b): a.set_leq(b), a in b
  GAOL_NODISCARD inline bool subset(const interval& a, const interval& b)
  {
    GAOL_RETURN_IF_WATCHED(::gaol_detail::watched_relation(&interval::set_leq, a, b))
    return a.set_leq(b);
  }
  //! less(a, b), strictLess(a, b): a.less(b), a.strictly_less(b)
  GAOL_NODISCARD inline bool less(const interval& a, const interval& b)
  {
    GAOL_RETURN_IF_WATCHED(::gaol_detail::watched_relation(&interval::less, a, b))
    return a.less(b);
  }
  GAOL_NODISCARD inline bool strictLess(const interval& a, const interval& b)
  {
    GAOL_RETURN_IF_WATCHED(::gaol_detail::watched_relation(&interval::strictly_less, a, b))
    return a.strictly_less(b);
  }
  //! precedes(a, b), strictPrecedes(a, b): a.certainly_leq(b), a.certainly_le(b)
  GAOL_NODISCARD inline bool precedes(const interval& a, const interval& b)
  {
    GAOL_RETURN_IF_WATCHED(::gaol_detail::watched_relation(&interval::certainly_leq, a, b))
    return a.certainly_leq(b);
  }
  GAOL_NODISCARD inline bool strictPrecedes(const interval& a, const interval& b)
  {
    GAOL_RETURN_IF_WATCHED(::gaol_detail::watched_relation(&interval::certainly_le, a, b))
    return a.certainly_le(b);
  }
  //! interior(a, b): a.set_le(b), a interior to b
  GAOL_NODISCARD inline bool interior(const interval& a, const interval& b)
  {
    GAOL_RETURN_IF_WATCHED(::gaol_detail::watched_relation(&interval::set_le, a, b))
    return a.set_le(b);
  }
  //! disjoint(a, b): a.set_disjoint(b)
  GAOL_NODISCARD inline bool disjoint(const interval& a, const interval& b)
  {
    GAOL_RETURN_IF_WATCHED(::gaol_detail::watched_relation(&interval::set_disjoint, a, b))
    return a.set_disjoint(b);
  }
  //! isCommonInterval(x): is_common_interval(), nonempty and bounded
  GAOL_NODISCARD inline bool isCommonInterval(const interval& x)
  {
    GAOL_RETURN_IF_WATCHED(::gaol_detail::watched_predicate(&interval::is_common_interval, x))
    return x.is_common_interval();
  }
  //! isSingleton(x): is_a_double()
  GAOL_NODISCARD inline bool isSingleton(const interval& x)
  {
    GAOL_RETURN_IF_WATCHED(::gaol_detail::watched_predicate(&interval::is_a_double, x))
    return x.is_a_double();
  }
  //! isMember(m, x): set_contains(m), false for an infinite or NaN m
  GAOL_NODISCARD inline bool isMember(double m, const interval& x)
  {
    return !::gaol_detail::invalid_operand(x) && std::isfinite(m) && x.set_contains(m);
  }
  //! isMember(n, x) for an integer or long double n: set_contains(n), n compared as the number it is, false for an infinite or NaN one (GAOL v5)
  template <class T, ::gaol_detail::if_exact_number<T> = 0>
  GAOL_NODISCARD inline bool isMember(T n, const interval& x)
  {
    return !::gaol_detail::invalid_operand(x) && std::isfinite(static_cast<long double>(n)) && x.set_contains(n);
  }
  
  // ----------------------------------------------------------------------
  // Extended interval comparisons (10.6.4)
  // ----------------------------------------------------------------------

  /*!
  overlap(a, b): a.overlap(b), the state of Table 10.7 that a and b are in,
  one of the 16 values of overlapping_state, in the order of the table
  (bothEmpty is 0 and after is 15, GAOL v5). With the three states of an empty
  interval, it tells which of the 13 states of Allen the nonempty intervals
  are in, from their bounds: a point interval on a bound of the other is
  starts, finishes, finishedBy, startedBy or equals, never meets or metBy.
  The note of 10.6.4 makes the state s the 16-bit pattern 0x8000 >> s
  (bothEmpty is the leftmost bit), and disjoint(a, b) the pattern of
  overlap(a, b) meeting disjointMask = 0xF001: bothEmpty, firstEmpty,
  secondEmpty, before or after.
  */
  GAOL_NODISCARD inline overlapping_state overlap(const interval& a, const interval& b)
  {
    // An object that holds no interval, the InvalidOperand mode of the thread
    // being on: the state of two empty sets (GAOL v5)
    return ::gaol_detail::invalid_operand(a, b) ? overlapping_state::bothEmpty : a.overlap(b);
  }

  // ----------------------------------------------------------------------
  // Input and output (Clause 13)
  // ----------------------------------------------------------------------
  
  //! operator<<(out, x): the output of an interval in the current output format of GAOL, which is not intervalToText(), and the name of an overlapping_state (GAOL v5)
  using ::gaol_core::operator<<;
  
  /*!
  intervalToText(x): the bounds of x rounded outward, "[l, r]", "[a]" for a
  point interval whose double the digits write exactly, as "[4]" or "[0]",
  and "[empty]" for the empty set, with the digits of interval::precision()
  (16 unless the program sets another) and a decimal point. It is an
  interval literal of the standard (12.11), which textToInterval() reads
  back as an interval containing x (13.3), and as x itself for "[a]",
  whatever the global output format and the locale of the program: it is
  not what operator<< writes in the current format, which may not be a
  literal (the width format).
  */
  GAOL_NODISCARD extern GAOL_PUBLIC std::string intervalToText(const interval& x);
  
  /*!
  intervalToExact(x): exact_string(x), what operator<< writes in
  interval_format::hexa, whose bounds in the hexadecimal-significand form
  exactToInterval() reads back as the same doubles (13.4), a zero bound but
  for its sign: it is written 0x0p+0, the zero of 13.4.1, and read back as
  +0. A point interval is written "[a]", and a zero one "[0x0p+0]", read
  back as the same set.
  It leaves the global output format alone: switching it to hexa and back
  left it in hexa if the output threw, and showed it to the other threads
  meanwhile.
  */
  GAOL_NODISCARD inline std::string intervalToExact(const interval& x) { return ::gaol_core::exact_string(x); }
  
  //! exactToInterval(s): textToInterval(s), with its exceptions (13.4)
  GAOL_NODISCARD inline interval exactToInterval(const std::string& s) { return textToInterval(s); }
  //! exactToInterval(s) for a C string: textToInterval(s), which throws std::invalid_argument for a null pointer (GAOL v5)
  GAOL_NODISCARD inline interval exactToInterval(const char* s) { return textToInterval(s); }
  
  /*!
    mulRevToPair(b, c): the two-output division of IEEE 1788-2015 (10.5.5)
    (GAOL v5). The set {x : b'x = c' for some b' of b and c' of c} is empty,
    one interval, or two, on either side of 0, where 0 is strictly inside b
    and not in c: c / [b', 0] and c / [0, b'']. The result is the pair (u, v)
    of the standard, of the closures of the parts: (empty, empty), (u, empty)
    for one part, and for two parts the lower one first, u < v (they share 0
    where both reach it, at the infinite bounds of b or where a quotient
    underflows: see below). Each part is div_rel(c, ., entire()), the
    tightest enclosure of its set.
  */
  GAOL_NODISCARD inline std::pair<interval, interval> mulRevToPair(const interval& b, const interval& c)
  {
    if (::gaol_detail::invalid_operand(b, c) || b.is_empty() || c.is_empty()) {
      return std::make_pair(interval::emptyset(), interval::emptyset());
    }
    if (b.set_contains(0.0) && !c.set_contains(0.0)) {
      // b' of either sign: the part of b at most 0, then the part at least 0,
      // either of which may be [0], which gives no x
      const interval below = ::gaol_core::div_rel(c, b & interval(-GAOL_INFINITY, 0.0, ::gaol_detail::silent), interval::universe());
      const interval above = ::gaol_core::div_rel(c, b & interval(0.0, GAOL_INFINITY, ::gaol_detail::silent), interval::universe());
      if (below.is_empty()) {
        return std::make_pair(above, below);
      }
      if (above.is_empty()) {
        return std::make_pair(below, above);
      }
      // Two parts, one in x <= 0, the other in x >= 0, which share 0 where
      // each reaches it, from an infinite bound of b (c / [-oo, 0] is
      // [-oo, 0] for c > 0) or from a finite one whose quotient underflows
      // (c = [2^-1074, 1] and b = [-DBL_MAX, DBL_MAX] give [-oo, 0] and
      // [0, +oo]): the one with the lower bound below the other's comes first
      return below.left() < above.left() ? std::make_pair(below, above) : std::make_pair(above, below);
    }
    return std::make_pair(::gaol_core::div_rel(c, b, interval::universe()), interval::emptyset());
  }

  // ----------------------------------------------------------------------
  // Decorated intervals (Clause 11, 12.12; GAOL v5)
  // ----------------------------------------------------------------------

  /*
    The decorated intervals of gaol/core/gaol_decorated.h: the functions of
    gaol_core named above take them too (exp, sqrt, min...), and those below
    give them the names of the standard. A double is an exact parameter
    (pow(x, 2.5) as pow(x, [2.5]_com)), and one that is no finite number
    gives NaI; an integer p of pow(x, p) is the tightest interval containing
    it, decorated com, and the exponent of pown(x, p) and rootn(x, p) is p
    itself. The decorated constructor d-numsToInterval(l, u) is
    decorated_interval(l, u), the decorated empty() and entire() newDec(empty())
    and newDec(entire()) (12.12.1).

    The functions below that share the name of a bare one are templates whose
    parameter does nothing, so that braces choose the bare one, as those of
    gaol_core: add({1.0, 2.0}, {3.0, 4.0}) is a bare interval (GAOL v5).
  */
  using ::gaol_core::decoration;
  using ::gaol_core::decorated_interval;
  //! The total intervals, an interval and iota, of the section below (GAOL v5)
  using ::gaol_core::total_interval;

  //! newDec(x) of 11.5.1
  GAOL_NODISCARD inline decorated_interval newDec(const interval& x) { return ::gaol_core::new_dec(x); }
  //! setDec(x, d) of 11.5.2, which signals UndefinedOperation for d = ill and returns NaI (GAOL v5)
  GAOL_NODISCARD inline decorated_interval setDec(const interval& x, decoration d) { return ::gaol_core::set_dec(x, d); }
  //! intervalPart(x) of 11.5.2: the empty set and a signal of IntvlPartOfNaI for NaI (12.12.11)
  GAOL_NODISCARD inline interval intervalPart(const decorated_interval& x) { return x.interval_part(); }
  //! decorationPart(x) of 11.5.2
  GAOL_NODISCARD inline decoration decorationPart(const decorated_interval& x) { return x.decoration_part(); }
  //! isNaI(x) of 12.12.9
  GAOL_NODISCARD inline bool isNaI(const decorated_interval& x) { return x.is_nai(); }

  /*!
    d-textToInterval(s) of 12.12.7 (GAOL v5), C++ having no two functions of
    the same name that differ by their result only: y_d for a decorated
    literal (12.11.4), "[1, 2]_com", NaI for "[nai]", and newDec(y) for a text
    that textToInterval(s) reads as y. A literal with _trv or without
    decoration, followed by " U {iota}", is its value with iota, decorated trv.
    NaI for any other, after a signal of UndefinedOperation, one that holds a literal of no interval ("[2, 1]") or a
    decoration that 11.4 forbids ("[empty]_def", "[1, inf]_com") included; com
    is dac where a bounded literal overflows, "[1, 1e400]_com". Blanks may
    stand before the decoration, which 12.11.4 has not. See
    gaol::textToDecoratedInterval(), which reads the names of GAOL where this
    one reads those of the standard.
  */
  GAOL_NODISCARD extern GAOL_PUBLIC decorated_interval textToDecoratedInterval(const std::string& s);
  //! textToDecoratedInterval(s) for a C string: a null pointer, which is no string, gives NaI and signals UndefinedOperation (GAOL v5)
  GAOL_NODISCARD extern GAOL_PUBLIC decorated_interval textToDecoratedInterval(const char* s);
  /*!
    intervalToText(x) of 13.3 for a decorated interval (GAOL v5): the text of
    its interval part followed by its decoration, "[1, 2]_com", and "[nai]"
    for NaI, a decorated literal whose interval contains that of x
  */
  template <int = 0>
  GAOL_NODISCARD inline std::string intervalToText(const decorated_interval& x) { return ::gaol_detail::dec::interval_to_text(x); }
  //! exact_string(x), which exactToDecoratedInterval() reads back as x; not in the standard, whose intervalToExact is of bare intervals (13.4; GAOL v5)
  template <int = 0>
  GAOL_NODISCARD inline std::string intervalToExact(const decorated_interval& x) { return ::gaol_core::exact_string(x); }
  //! textToDecoratedInterval(s), with its signals (GAOL v5)
  GAOL_NODISCARD inline decorated_interval exactToDecoratedInterval(const std::string& s) { return textToDecoratedInterval(s); }
  //! textToDecoratedInterval(s) for a C string (GAOL v5)
  GAOL_NODISCARD inline decorated_interval exactToDecoratedInterval(const char* s) { return textToDecoratedInterval(s); }

  template <int = 0>
  GAOL_NODISCARD inline decorated_interval neg(const decorated_interval& x) { return -x; }
  template <int = 0>
  GAOL_NODISCARD inline decorated_interval add(const decorated_interval& x, const decorated_interval& y) { return x + y; }
  template <int = 0>
  GAOL_NODISCARD inline decorated_interval sub(const decorated_interval& x, const decorated_interval& y) { return x - y; }
  template <int = 0>
  GAOL_NODISCARD inline decorated_interval mul(const decorated_interval& x, const decorated_interval& y) { return x * y; }
  template <int = 0>
  GAOL_NODISCARD inline decorated_interval div(const decorated_interval& x, const decorated_interval& y) { return x / y; }
  template <int = 0>
  GAOL_NODISCARD inline decorated_interval recip(const decorated_interval& x) { return ::gaol_core::inverse(x); }
  template <int = 0>
  GAOL_NODISCARD inline decorated_interval pown(const decorated_interval& x, int p) { return ::gaol_core::gaol_pown_ll(x, p); }
  //! pown(x, p) for an integer p of another type, as for a bare interval
  template <class D, class T, ::gaol_detail::if_decorated<D> = 0, ::gaol_detail::if_integer<T> = 0>
  GAOL_NODISCARD inline decorated_interval pown(const D& operand, T p)
  {
    // Converted here: the functions of the marked intervals take no type that only converts to one
    const decorated_interval& x = operand;
    return ::gaol_core::gaol_pown_ll(x, ::gaol_detail::integer_as_long_long(p));
  }
  //! pown(x, p) with a floating-point p does not compile (GAOL v5), as for a bare interval
  template <class D, class T, ::gaol_detail::if_decorated<D> = 0, ::gaol_detail::if_floating<T> = 0>
  decorated_interval pown(const D& operand, T p) = delete;
  // pown(x, p) for an unscoped enumeration, the integer it promotes to: the
  // overload of an int would cut that of a long long one
  template <class D, class T, ::gaol_detail::if_decorated<D> = 0, ::gaol_detail::if_unscoped_enum<T> = 0>
  GAOL_NODISCARD inline decorated_interval pown(const D& operand, T p) { return pown(operand, +p); }
  template <int = 0>
  GAOL_NODISCARD inline decorated_interval pow(const decorated_interval& x, const decorated_interval& y) { return ::gaol_core::pow_standard(x, y); }
  //! pow(x, p) of a double p, the exact parameter [p]_com, NaI for an infinite p or a NaN
  template <int = 0>
  GAOL_NODISCARD inline decorated_interval pow(const decorated_interval& x, double p)
  {
    return ::gaol_detail::dec_parameter(p) ? ::gaol_core::pow_standard(x, newDec(interval(p, ::gaol_detail::silent))) : ::gaol_core::nai();
  }
  //! pow(x, p) of an integer or long double p, the tightest interval containing p decorated as new_dec() does, as for a bare interval (GAOL v5)
  template <class D, class T, ::gaol_detail::if_decorated<D> = 0, ::gaol_detail::if_exact_number<T> = 0>
  GAOL_NODISCARD inline decorated_interval pow(const D& operand, T p)
  {
    const decorated_interval& x = operand;
    // One that is a double, an infinity or a NaN gives what the double gives
    return ::gaol_detail::integer_is_double(p) ? gaol_ieee1788::pow(x, ::gaol_detail::double_of_integer(p))
                                               : ::gaol_core::pow_standard(x, decorated_interval(p));
  }
  template <int = 0>
  GAOL_NODISCARD inline decorated_interval roundTiesToEven(const decorated_interval& x) { return ::gaol_core::round_ties_to_even(x); }
  template <int = 0>
  GAOL_NODISCARD inline decorated_interval roundTiesToAway(const decorated_interval& x) { return ::gaol_core::round_ties_to_away(x); }
  //! rootn(x, q) for an integer q of any type (see nth_root())
  template <class D, class T, ::gaol_detail::if_decorated<D> = 0, ::gaol_detail::if_integer<T> = 0>
  GAOL_NODISCARD inline decorated_interval rootn(const D& operand, T q)
  {
    const decorated_interval& x = operand;
    return ::gaol_core::nth_root(x, q);
  }
  //! rootn(x, q) for an unscoped enumeration, the integer it promotes to
  template <class D, class T, ::gaol_detail::if_decorated<D> = 0, ::gaol_detail::if_unscoped_enum<T> = 0>
  GAOL_NODISCARD inline decorated_interval rootn(const D& operand, T q) { return rootn(operand, +q); }
  template <int = 0>
  GAOL_NODISCARD inline decorated_interval logp1(const decorated_interval& x) { return ::gaol_core::log1p(x); }
  template <int = 0>
  GAOL_NODISCARD inline decorated_interval rSqrt(const decorated_interval& x) { return ::gaol_core::rsqrt(x); }
  template <int = 0>
  GAOL_NODISCARD inline decorated_interval sinPi(const decorated_interval& x) { return ::gaol_core::sinpi(x); }
  template <int = 0>
  GAOL_NODISCARD inline decorated_interval cosPi(const decorated_interval& x) { return ::gaol_core::cospi(x); }
  template <int = 0>
  GAOL_NODISCARD inline decorated_interval tanPi(const decorated_interval& x) { return ::gaol_core::tanpi(x); }
  template <int = 0>
  GAOL_NODISCARD inline decorated_interval asinPi(const decorated_interval& x) { return ::gaol_core::asinpi(x); }
  template <int = 0>
  GAOL_NODISCARD inline decorated_interval acosPi(const decorated_interval& x) { return ::gaol_core::acospi(x); }
  template <int = 0>
  GAOL_NODISCARD inline decorated_interval atanPi(const decorated_interval& x) { return ::gaol_core::atanpi(x); }
  template <int = 0>
  GAOL_NODISCARD inline decorated_interval atan2Pi(const decorated_interval& y, const decorated_interval& x) { return ::gaol_core::atan2pi(y, x); }

  // The trivial decorated version of a reverse function (12.12.4, 11.7.1):
  // NaI for a NaI input, the bare function on the interval parts decorated trv
  // otherwise
#define GAOL_TRIVIAL_DECORATED(e, d) \
  ((d) == decoration::ill ? ::gaol_core::nai() : ::gaol_detail::make_decorated((e), decoration::trv))
#define GAOL_DECORATED_PART(x) ::gaol_detail::part(x)
#define GAOL_DECORATIONS_MIN(a, b) ::gaol_detail::dec_min((a).decoration_part(), (b).decoration_part())

  template <int = 0>
  GAOL_NODISCARD inline decorated_interval sqrRev(const decorated_interval& c, const decorated_interval& x)
  { return GAOL_TRIVIAL_DECORATED(sqrRev(GAOL_DECORATED_PART(c), GAOL_DECORATED_PART(x)), GAOL_DECORATIONS_MIN(c, x)); }
  template <int = 0>
  GAOL_NODISCARD inline decorated_interval sqrRev(const decorated_interval& c)
  { return GAOL_TRIVIAL_DECORATED(sqrRev(GAOL_DECORATED_PART(c)), c.decoration_part()); }
  template <int = 0>
  GAOL_NODISCARD inline decorated_interval absRev(const decorated_interval& c, const decorated_interval& x)
  { return GAOL_TRIVIAL_DECORATED(absRev(GAOL_DECORATED_PART(c), GAOL_DECORATED_PART(x)), GAOL_DECORATIONS_MIN(c, x)); }
  template <int = 0>
  GAOL_NODISCARD inline decorated_interval absRev(const decorated_interval& c)
  { return GAOL_TRIVIAL_DECORATED(absRev(GAOL_DECORATED_PART(c)), c.decoration_part()); }
  template <int = 0>
  GAOL_NODISCARD inline decorated_interval pownRev(const decorated_interval& c, const decorated_interval& x, int p)
  { return GAOL_TRIVIAL_DECORATED(pownRev(GAOL_DECORATED_PART(c), GAOL_DECORATED_PART(x), p), GAOL_DECORATIONS_MIN(c, x)); }
  template <int = 0>
  GAOL_NODISCARD inline decorated_interval pownRev(const decorated_interval& c, int p)
  { return GAOL_TRIVIAL_DECORATED(pownRev(GAOL_DECORATED_PART(c), p), c.decoration_part()); }
  // pownRev(c, x, p) and pownRev(c, p) for an integer p of another type, as
  // for a bare interval: converted to an int, 2^32 + 3 was 3
  template <class D, class T, ::gaol_detail::if_decorated<D> = 0, ::gaol_detail::if_integer<T> = 0>
  GAOL_NODISCARD inline decorated_interval pownRev(const D& operand, const decorated_interval& x, T p)
  {
    const decorated_interval& c = operand;
    return GAOL_TRIVIAL_DECORATED(pownRev(GAOL_DECORATED_PART(c), GAOL_DECORATED_PART(x), p), GAOL_DECORATIONS_MIN(c, x));
  }
  template <class D, class T, ::gaol_detail::if_decorated<D> = 0, ::gaol_detail::if_integer<T> = 0>
  GAOL_NODISCARD inline decorated_interval pownRev(const D& operand, T p)
  {
    const decorated_interval& c = operand;
    return GAOL_TRIVIAL_DECORATED(pownRev(GAOL_DECORATED_PART(c), p), c.decoration_part());
  }
  // pownRev(c, x, p) and pownRev(c, p) with a floating-point p do not compile
  template <class D, class T, ::gaol_detail::if_decorated<D> = 0, ::gaol_detail::if_floating<T> = 0>
  decorated_interval pownRev(const D& operand, const decorated_interval& x, T p) = delete;
  template <class D, class T, ::gaol_detail::if_decorated<D> = 0, ::gaol_detail::if_floating<T> = 0>
  decorated_interval pownRev(const D& operand, T p) = delete;
  // pownRev(c, x, p) and pownRev(c, p) for an unscoped enumeration, as pown()
  template <class D, class T, ::gaol_detail::if_decorated<D> = 0, ::gaol_detail::if_unscoped_enum<T> = 0>
  GAOL_NODISCARD inline decorated_interval pownRev(const D& operand, const decorated_interval& x, T p) { return pownRev(operand, x, +p); }
  template <class D, class T, ::gaol_detail::if_decorated<D> = 0, ::gaol_detail::if_unscoped_enum<T> = 0>
  GAOL_NODISCARD inline decorated_interval pownRev(const D& operand, T p) { return pownRev(operand, +p); }
  template <int = 0>
  GAOL_NODISCARD inline decorated_interval sinRev(const decorated_interval& c, const decorated_interval& x)
  { return GAOL_TRIVIAL_DECORATED(sinRev(GAOL_DECORATED_PART(c), GAOL_DECORATED_PART(x)), GAOL_DECORATIONS_MIN(c, x)); }
  template <int = 0>
  GAOL_NODISCARD inline decorated_interval sinRev(const decorated_interval& c)
  { return GAOL_TRIVIAL_DECORATED(sinRev(GAOL_DECORATED_PART(c)), c.decoration_part()); }
  template <int = 0>
  GAOL_NODISCARD inline decorated_interval cosRev(const decorated_interval& c, const decorated_interval& x)
  { return GAOL_TRIVIAL_DECORATED(cosRev(GAOL_DECORATED_PART(c), GAOL_DECORATED_PART(x)), GAOL_DECORATIONS_MIN(c, x)); }
  template <int = 0>
  GAOL_NODISCARD inline decorated_interval cosRev(const decorated_interval& c)
  { return GAOL_TRIVIAL_DECORATED(cosRev(GAOL_DECORATED_PART(c)), c.decoration_part()); }
  template <int = 0>
  GAOL_NODISCARD inline decorated_interval tanRev(const decorated_interval& c, const decorated_interval& x)
  { return GAOL_TRIVIAL_DECORATED(tanRev(GAOL_DECORATED_PART(c), GAOL_DECORATED_PART(x)), GAOL_DECORATIONS_MIN(c, x)); }
  template <int = 0>
  GAOL_NODISCARD inline decorated_interval tanRev(const decorated_interval& c)
  { return GAOL_TRIVIAL_DECORATED(tanRev(GAOL_DECORATED_PART(c)), c.decoration_part()); }
  template <int = 0>
  GAOL_NODISCARD inline decorated_interval coshRev(const decorated_interval& c, const decorated_interval& x)
  { return GAOL_TRIVIAL_DECORATED(coshRev(GAOL_DECORATED_PART(c), GAOL_DECORATED_PART(x)), GAOL_DECORATIONS_MIN(c, x)); }
  template <int = 0>
  GAOL_NODISCARD inline decorated_interval coshRev(const decorated_interval& c)
  { return GAOL_TRIVIAL_DECORATED(coshRev(GAOL_DECORATED_PART(c)), c.decoration_part()); }
  template <int = 0>
  GAOL_NODISCARD inline decorated_interval sinhRev(const decorated_interval& c, const decorated_interval& x)
  { return GAOL_TRIVIAL_DECORATED(sinhRev(GAOL_DECORATED_PART(c), GAOL_DECORATED_PART(x)), GAOL_DECORATIONS_MIN(c, x)); }
  template <int = 0>
  GAOL_NODISCARD inline decorated_interval sinhRev(const decorated_interval& c)
  { return GAOL_TRIVIAL_DECORATED(sinhRev(GAOL_DECORATED_PART(c)), c.decoration_part()); }
  template <int = 0>
  GAOL_NODISCARD inline decorated_interval tanhRev(const decorated_interval& c, const decorated_interval& x)
  { return GAOL_TRIVIAL_DECORATED(tanhRev(GAOL_DECORATED_PART(c), GAOL_DECORATED_PART(x)), GAOL_DECORATIONS_MIN(c, x)); }
  template <int = 0>
  GAOL_NODISCARD inline decorated_interval tanhRev(const decorated_interval& c)
  { return GAOL_TRIVIAL_DECORATED(tanhRev(GAOL_DECORATED_PART(c)), c.decoration_part()); }
  template <int = 0>
  GAOL_NODISCARD inline decorated_interval mulRev(const decorated_interval& b, const decorated_interval& c, const decorated_interval& x)
  { return GAOL_TRIVIAL_DECORATED(mulRev(GAOL_DECORATED_PART(b), GAOL_DECORATED_PART(c), GAOL_DECORATED_PART(x)),
                                  ::gaol_detail::dec_min(GAOL_DECORATIONS_MIN(b, c), x.decoration_part())); }
  template <int = 0>
  GAOL_NODISCARD inline decorated_interval mulRev(const decorated_interval& b, const decorated_interval& c)
  { return GAOL_TRIVIAL_DECORATED(mulRev(GAOL_DECORATED_PART(b), GAOL_DECORATED_PART(c)), GAOL_DECORATIONS_MIN(b, c)); }
  template <int = 0>
  GAOL_NODISCARD inline decorated_interval powRev1(const decorated_interval& b, const decorated_interval& c, const decorated_interval& x)
  { return GAOL_TRIVIAL_DECORATED(powRev1(GAOL_DECORATED_PART(b), GAOL_DECORATED_PART(c), GAOL_DECORATED_PART(x)),
                                  ::gaol_detail::dec_min(GAOL_DECORATIONS_MIN(b, c), x.decoration_part())); }
  template <int = 0>
  GAOL_NODISCARD inline decorated_interval powRev1(const decorated_interval& b, const decorated_interval& c)
  { return GAOL_TRIVIAL_DECORATED(powRev1(GAOL_DECORATED_PART(b), GAOL_DECORATED_PART(c)), GAOL_DECORATIONS_MIN(b, c)); }
  template <int = 0>
  GAOL_NODISCARD inline decorated_interval powRev2(const decorated_interval& a, const decorated_interval& c, const decorated_interval& x)
  { return GAOL_TRIVIAL_DECORATED(powRev2(GAOL_DECORATED_PART(a), GAOL_DECORATED_PART(c), GAOL_DECORATED_PART(x)),
                                  ::gaol_detail::dec_min(GAOL_DECORATIONS_MIN(a, c), x.decoration_part())); }
  template <int = 0>
  GAOL_NODISCARD inline decorated_interval powRev2(const decorated_interval& a, const decorated_interval& c)
  { return GAOL_TRIVIAL_DECORATED(powRev2(GAOL_DECORATED_PART(a), GAOL_DECORATED_PART(c)), GAOL_DECORATIONS_MIN(a, c)); }
  template <int = 0>
  GAOL_NODISCARD inline decorated_interval atan2Rev1(const decorated_interval& x, const decorated_interval& c, const decorated_interval& y)
  { return GAOL_TRIVIAL_DECORATED(atan2Rev1(GAOL_DECORATED_PART(x), GAOL_DECORATED_PART(c), GAOL_DECORATED_PART(y)),
                                  ::gaol_detail::dec_min(GAOL_DECORATIONS_MIN(x, c), y.decoration_part())); }
  template <int = 0>
  GAOL_NODISCARD inline decorated_interval atan2Rev1(const decorated_interval& x, const decorated_interval& c)
  { return GAOL_TRIVIAL_DECORATED(atan2Rev1(GAOL_DECORATED_PART(x), GAOL_DECORATED_PART(c)), GAOL_DECORATIONS_MIN(x, c)); }
  template <int = 0>
  GAOL_NODISCARD inline decorated_interval atan2Rev2(const decorated_interval& y, const decorated_interval& c, const decorated_interval& x)
  { return GAOL_TRIVIAL_DECORATED(atan2Rev2(GAOL_DECORATED_PART(y), GAOL_DECORATED_PART(c), GAOL_DECORATED_PART(x)),
                                  ::gaol_detail::dec_min(GAOL_DECORATIONS_MIN(y, c), x.decoration_part())); }
  template <int = 0>
  GAOL_NODISCARD inline decorated_interval atan2Rev2(const decorated_interval& y, const decorated_interval& c)
  { return GAOL_TRIVIAL_DECORATED(atan2Rev2(GAOL_DECORATED_PART(y), GAOL_DECORATED_PART(c)), GAOL_DECORATIONS_MIN(y, c)); }

  /*
    The reverses that the standard does not have, bare and decorated (GAOL v5),
    named as its own: fRev reverses f, and takes the other arguments of f,
    then c, where f must lie, then x, the argument that is contracted, which is
    [-oo, +oo] when absent. fRev1, fRev2 and fRev3 contract the first, the
    second and the third argument of f, as powRev1() and powRev2() do:
      sqrtRev(c, x), expRev(c, x), asinRev(c, x)...: the x of x with sqrt(x),
      exp(x), asin(x) in c;
      addRev(b, c, x): x + b in c; subRev1(b, c, x): x - b in c;
      subRev2(a, c, x): a - x in c; divRev1(b, c, x): x / b in c;
      divRev2(a, c, x): a / x in c; maxRev(b, c, x), minRev(b, c, x),
      hypotRev(b, c, x);
      atan2PiRev1(x, c, y): atan2Pi(y, x) in c, contracting y; atan2PiRev2(y,
      c, x), contracting x;
      compoundm1Rev1(b, c, x): compoundm1(x, b) in c; compoundm1Rev2(a, c, x):
      compoundm1(a, x) in c;
      fmaRev1(b, d, c, x): x b + d in c; fmaRev2(a, d, c, x): a x + d in c;
      fmaRev3(a, b, c, x): a b + x in c;
      rootnRev(c, x, q): rootn(x, q) in c, with q last as for pownRev().
    A decorated one is that of the interval parts, decorated trv, and NaI where
    an argument is NaI, as those of the standard; a total one that of gaol on
    total intervals, x being total_interval() when absent. mulRev(), powRev1(),
    powRev2(), atan2Rev1(), atan2Rev2() and the other reverses of the standard
    are above. The pow of gaol, which takes negative bases with integer
    exponents, is not the pow of the standard, and the standard has no name for
    its reverses: they are pow_rel() and pow_exponent_rel(), in gaol alone
  */
#define GAOL_1788_REVERSE_1(name, rel) \
  GAOL_NODISCARD inline interval name(const interval& c, const interval& x) { return ::gaol_core::rel(c, x); } \
  GAOL_NODISCARD inline interval name(const interval& c) { return ::gaol_core::rel(c, interval::universe()); } \
  template <int = 0> \
  GAOL_NODISCARD inline decorated_interval name(const decorated_interval& c, const decorated_interval& x) \
  { return ::gaol_core::rel(c, x); } \
  template <int = 0> \
  GAOL_NODISCARD inline decorated_interval name(const decorated_interval& c) \
  { return ::gaol_core::rel(c, decorated_interval()); } \
  template <int = 0> \
  GAOL_NODISCARD inline total_interval name(const total_interval& c, const total_interval& x) { return ::gaol_core::rel(c, x); } \
  template <int = 0> \
  GAOL_NODISCARD inline total_interval name(const total_interval& c) { return ::gaol_core::rel(c, total_interval()); }
// The other arguments of f, u and v, then c, and t, which is contracted
#define GAOL_1788_REVERSE_2(name, rel) \
  GAOL_NODISCARD inline interval name(const interval& u, const interval& c, const interval& t) \
  { return ::gaol_core::rel(c, u, t); } \
  GAOL_NODISCARD inline interval name(const interval& u, const interval& c) \
  { return ::gaol_core::rel(c, u, interval::universe()); } \
  template <int = 0> \
  GAOL_NODISCARD inline decorated_interval name(const decorated_interval& u, const decorated_interval& c, \
                                                const decorated_interval& t) \
  { return ::gaol_core::rel(c, u, t); } \
  template <int = 0> \
  GAOL_NODISCARD inline decorated_interval name(const decorated_interval& u, const decorated_interval& c) \
  { return ::gaol_core::rel(c, u, decorated_interval()); } \
  template <int = 0> \
  GAOL_NODISCARD inline total_interval name(const total_interval& u, const total_interval& c, const total_interval& t) \
  { return ::gaol_core::rel(c, u, t); } \
  template <int = 0> \
  GAOL_NODISCARD inline total_interval name(const total_interval& u, const total_interval& c) \
  { return ::gaol_core::rel(c, u, total_interval()); }
#define GAOL_1788_REVERSE_3(name, rel) \
  GAOL_NODISCARD inline interval name(const interval& u, const interval& v, const interval& c, const interval& t) \
  { return ::gaol_core::rel(c, u, v, t); } \
  GAOL_NODISCARD inline interval name(const interval& u, const interval& v, const interval& c) \
  { return ::gaol_core::rel(c, u, v, interval::universe()); } \
  template <int = 0> \
  GAOL_NODISCARD inline decorated_interval name(const decorated_interval& u, const decorated_interval& v, \
                                                const decorated_interval& c, const decorated_interval& t) \
  { return ::gaol_core::rel(c, u, v, t); } \
  template <int = 0> \
  GAOL_NODISCARD inline decorated_interval name(const decorated_interval& u, const decorated_interval& v, \
                                                const decorated_interval& c) \
  { return ::gaol_core::rel(c, u, v, decorated_interval()); } \
  template <int = 0> \
  GAOL_NODISCARD inline total_interval name(const total_interval& u, const total_interval& v, const total_interval& c, \
                                            const total_interval& t) \
  { return ::gaol_core::rel(c, u, v, t); } \
  template <int = 0> \
  GAOL_NODISCARD inline total_interval name(const total_interval& u, const total_interval& v, const total_interval& c) \
  { return ::gaol_core::rel(c, u, v, total_interval()); }

  GAOL_1788_REVERSE_1(sqrtRev, sqr_rel)
  GAOL_1788_REVERSE_1(rSqrtRev, rsqrt_rel)
  GAOL_1788_REVERSE_1(recipRev, inverse_rel)
  GAOL_1788_REVERSE_1(expRev, log_rel)
  GAOL_1788_REVERSE_1(exp2Rev, log2_rel)
  GAOL_1788_REVERSE_1(exp10Rev, log10_rel)
  GAOL_1788_REVERSE_1(expm1Rev, log1p_rel)
  GAOL_1788_REVERSE_1(exp2m1Rev, log2p1_rel)
  GAOL_1788_REVERSE_1(exp10m1Rev, log10p1_rel)
  GAOL_1788_REVERSE_1(logRev, exp_rel)
  GAOL_1788_REVERSE_1(log2Rev, exp2_rel)
  GAOL_1788_REVERSE_1(log10Rev, exp10_rel)
  GAOL_1788_REVERSE_1(logp1Rev, expm1_rel)
  GAOL_1788_REVERSE_1(log2p1Rev, exp2m1_rel)
  GAOL_1788_REVERSE_1(log10p1Rev, exp10m1_rel)
  GAOL_1788_REVERSE_1(asinRev, sin_rel)
  GAOL_1788_REVERSE_1(acosRev, cos_rel)
  GAOL_1788_REVERSE_1(atanRev, tan_rel)
  GAOL_1788_REVERSE_1(sinPiRev, asinpi_rel)
  GAOL_1788_REVERSE_1(cosPiRev, acospi_rel)
  GAOL_1788_REVERSE_1(tanPiRev, atanpi_rel)
  GAOL_1788_REVERSE_1(asinPiRev, sinpi_rel)
  GAOL_1788_REVERSE_1(acosPiRev, cospi_rel)
  GAOL_1788_REVERSE_1(atanPiRev, tanpi_rel)
  GAOL_1788_REVERSE_1(asinhRev, sinh_rel)
  GAOL_1788_REVERSE_1(acoshRev, cosh_rel)
  GAOL_1788_REVERSE_1(atanhRev, tanh_rel)
  GAOL_1788_REVERSE_1(signRev, sign_rel)
  GAOL_1788_REVERSE_1(ceilRev, ceil_rel)
  GAOL_1788_REVERSE_1(floorRev, floor_rel)
  GAOL_1788_REVERSE_1(truncRev, trunc_rel)
  GAOL_1788_REVERSE_1(roundTiesToEvenRev, round_ties_to_even_rel)
  GAOL_1788_REVERSE_1(roundTiesToAwayRev, round_ties_to_away_rel)
  GAOL_1788_REVERSE_1(erfRev, erf_rel)
  GAOL_1788_REVERSE_1(erfcRev, erfc_rel)
  GAOL_1788_REVERSE_2(addRev, add_rel)
  GAOL_1788_REVERSE_2(subRev1, sub_rel_x)
  GAOL_1788_REVERSE_2(subRev2, sub_rel_y)
  GAOL_1788_REVERSE_2(divRev1, div_rel_x)
  GAOL_1788_REVERSE_2(divRev2, div_rel_y)
  GAOL_1788_REVERSE_2(maxRev, max_rel)
  GAOL_1788_REVERSE_2(minRev, min_rel)
  GAOL_1788_REVERSE_2(atan2PiRev1, atan2pi_rel_y)
  GAOL_1788_REVERSE_2(atan2PiRev2, atan2pi_rel_x)
  GAOL_1788_REVERSE_2(hypotRev, hypot_rel)
  GAOL_1788_REVERSE_2(compoundm1Rev1, compoundm1_rel)
  GAOL_1788_REVERSE_2(compoundm1Rev2, compoundm1_exponent_rel)
  GAOL_1788_REVERSE_3(fmaRev1, fma_rel)
  GAOL_1788_REVERSE_3(fmaRev2, fma_rel)
  GAOL_1788_REVERSE_3(fmaRev3, fma_addend_rel)
  template <class T, ::gaol_detail::if_integer<T> = 0>
  GAOL_NODISCARD inline interval rootnRev(const interval& c, const interval& x, T q)
  {
    return ::gaol_core::pown_rel(c, q, x);
  }
  template <class T, ::gaol_detail::if_integer<T> = 0>
  GAOL_NODISCARD inline interval rootnRev(const interval& c, T q) { return ::gaol_core::pown_rel(c, q, interval::universe()); }
  // An int order; a floating-point order is
  // refused, as by pown_rel(), by deleted templates and not overloads of a
  // double, next to which an enumeration of underlying type long or unsigned
  // would be an ambiguous order, as for pown()
  GAOL_NODISCARD inline interval rootnRev(const interval& c, const interval& x, int q) { return ::gaol_core::pown_rel(c, q, x); }
  GAOL_NODISCARD inline interval rootnRev(const interval& c, int q) { return ::gaol_core::pown_rel(c, q, interval::universe()); }
  // An unscoped enumeration is the integer it promotes to: the overload of an
  // int would cut that of a long long one. No +q, which an operator+ of the
  // enumeration would take, and this function again
  template <class T, ::gaol_detail::if_unscoped_enum<T> = 0>
  GAOL_NODISCARD inline interval rootnRev(const interval& c, const interval& x, T q)
  { return rootnRev(c, x, +static_cast<typename std::underlying_type<T>::type>(q)); }
  template <class T, ::gaol_detail::if_unscoped_enum<T> = 0>
  GAOL_NODISCARD inline interval rootnRev(const interval& c, T q)
  { return rootnRev(c, +static_cast<typename std::underlying_type<T>::type>(q)); }
  template <class T, ::gaol_detail::if_floating<T> = 0>
  interval rootnRev(const interval& c, const interval& x, T q) = delete;
  template <class T, ::gaol_detail::if_floating<T> = 0>
  interval rootnRev(const interval& c, T q) = delete;
  template <class D, class T, ::gaol_detail::if_decorated<D> = 0, ::gaol_detail::if_integer<T> = 0>
  GAOL_NODISCARD inline decorated_interval rootnRev(const D& c, const decorated_interval& x, T q)
  {
    return ::gaol_core::pown_rel(c, q, x);
  }
  template <class D, class T, ::gaol_detail::if_decorated<D> = 0, ::gaol_detail::if_integer<T> = 0>
  GAOL_NODISCARD inline decorated_interval rootnRev(const D& c, T q) { return ::gaol_core::pown_rel(c, q, decorated_interval()); }
  template <int = 0>
  GAOL_NODISCARD inline decorated_interval rootnRev(const decorated_interval& c, const decorated_interval& x, int q)
  { return ::gaol_core::pown_rel(c, static_cast<long long>(q), x); }
  template <int = 0>
  GAOL_NODISCARD inline decorated_interval rootnRev(const decorated_interval& c, int q)
  { return ::gaol_core::pown_rel(c, static_cast<long long>(q), decorated_interval()); }
  template <class D, class T, ::gaol_detail::if_decorated<D> = 0, ::gaol_detail::if_unscoped_enum<T> = 0>
  GAOL_NODISCARD inline decorated_interval rootnRev(const D& c, const decorated_interval& x, T q)
  { return rootnRev(c, x, +static_cast<typename std::underlying_type<T>::type>(q)); }
  template <class D, class T, ::gaol_detail::if_decorated<D> = 0, ::gaol_detail::if_unscoped_enum<T> = 0>
  GAOL_NODISCARD inline decorated_interval rootnRev(const D& c, T q)
  { return rootnRev(c, +static_cast<typename std::underlying_type<T>::type>(q)); }
  template <class D, class T, ::gaol_detail::if_decorated<D> = 0, ::gaol_detail::if_floating<T> = 0>
  decorated_interval rootnRev(const D& c, const decorated_interval& x, T q) = delete;
  template <class D, class T, ::gaol_detail::if_decorated<D> = 0, ::gaol_detail::if_floating<T> = 0>
  decorated_interval rootnRev(const D& c, T q) = delete;
  template <class D, class T, ::gaol_detail::if_iota<D> = 0, ::gaol_detail::if_integer<T> = 0>
  GAOL_NODISCARD inline total_interval rootnRev(const D& operand, const total_interval& x, T q)
  {
    const total_interval& c = operand;
    return ::gaol_core::pown_rel(c, q, x);
  }
  template <class D, class T, ::gaol_detail::if_iota<D> = 0, ::gaol_detail::if_integer<T> = 0>
  GAOL_NODISCARD inline total_interval rootnRev(const D& operand, T q)
  {
    const total_interval& c = operand;
    return ::gaol_core::pown_rel(c, q, total_interval());
  }
  template <int = 0>
  GAOL_NODISCARD inline total_interval rootnRev(const total_interval& c, const total_interval& x, int q)
  { return ::gaol_core::pown_rel(c, static_cast<long long>(q), x); }
  template <int = 0>
  GAOL_NODISCARD inline total_interval rootnRev(const total_interval& c, int q)
  { return ::gaol_core::pown_rel(c, static_cast<long long>(q), total_interval()); }
  template <class D, class T, ::gaol_detail::if_iota<D> = 0, ::gaol_detail::if_unscoped_enum<T> = 0>
  GAOL_NODISCARD inline total_interval rootnRev(const D& c, const total_interval& x, T q)
  {
    return rootnRev(c, x, +static_cast<typename std::underlying_type<T>::type>(q));
  }
  template <class D, class T, ::gaol_detail::if_iota<D> = 0, ::gaol_detail::if_unscoped_enum<T> = 0>
  GAOL_NODISCARD inline total_interval rootnRev(const D& c, T q)
  { return rootnRev(c, +static_cast<typename std::underlying_type<T>::type>(q)); }
  template <class D, class T, ::gaol_detail::if_iota<D> = 0, ::gaol_detail::if_floating<T> = 0>
  total_interval rootnRev(const D& c, const total_interval& x, T q) = delete;
  template <class D, class T, ::gaol_detail::if_iota<D> = 0, ::gaol_detail::if_floating<T> = 0>
  total_interval rootnRev(const D& c, T q) = delete;

#undef GAOL_1788_REVERSE_1
#undef GAOL_1788_REVERSE_2
#undef GAOL_1788_REVERSE_3

  template <int = 0>
  GAOL_NODISCARD inline decorated_interval cancelMinus(const decorated_interval& x, const decorated_interval& y) { return ::gaol_core::cancel_minus(x, y); }
  template <int = 0>
  GAOL_NODISCARD inline decorated_interval cancelPlus(const decorated_interval& x, const decorated_interval& y) { return ::gaol_core::cancel_plus(x, y); }
  template <int = 0>
  GAOL_NODISCARD inline decorated_interval intersection(const decorated_interval& x, const decorated_interval& y) { return x & y; }
  template <int = 0>
  GAOL_NODISCARD inline decorated_interval convexHull(const decorated_interval& x, const decorated_interval& y) { return x | y; }

  /*!
    mulRevToPair(b, c) of decorated intervals (12.12.3): (NaI, NaI) for a NaI
    input; (c / b, Empty_trv), c / b decorated as the division, where b and c
    are nonempty and b does not hold 0; each output trv otherwise. No output
    holds iota, as those of the other reverse functions (GAOL v5)
  */
  template <int = 0>
  GAOL_NODISCARD inline std::pair<decorated_interval, decorated_interval> mulRevToPair(const decorated_interval& b, const decorated_interval& c)
  {
    if (b.is_nai() || c.is_nai()) {
      return std::make_pair(::gaol_core::nai(), ::gaol_core::nai());
    }
    const interval& bb = GAOL_DECORATED_PART(b);
    const interval& cc = GAOL_DECORATED_PART(c);
    const decorated_interval empty_trv = newDec(interval::emptyset());
    if (!bb.is_empty() && !cc.is_empty() && ::gaol_detail::dec_without_zero(bb)) {
      // c / b keeps the iota of b and c, which a reverse function does not
      const decorated_interval q = c / b;
      return std::make_pair(q.has_iota() ? ::gaol_detail::make_decorated(GAOL_DECORATED_PART(q), decoration::trv) : q, empty_trv);
    }
    const std::pair<interval, interval> p = mulRevToPair(bb, cc);
    return std::make_pair(::gaol_detail::make_decorated(p.first, decoration::trv), ::gaol_detail::make_decorated(p.second, decoration::trv));
  }

  // The numeric functions (12.12.8): NaN for NaI, the bare function on the
  // interval part otherwise (11.7.2)
  template <int = 0>
  GAOL_NODISCARD inline double inf(const decorated_interval& x) { return x.is_nai() ? std::numeric_limits<double>::quiet_NaN() : inf(GAOL_DECORATED_PART(x)); }
  template <int = 0>
  GAOL_NODISCARD inline double sup(const decorated_interval& x) { return x.is_nai() ? std::numeric_limits<double>::quiet_NaN() : sup(GAOL_DECORATED_PART(x)); }
  template <int = 0>
  GAOL_NODISCARD inline double mid(const decorated_interval& x) { return x.is_nai() ? std::numeric_limits<double>::quiet_NaN() : mid(GAOL_DECORATED_PART(x)); }
  template <int = 0>
  GAOL_NODISCARD inline double wid(const decorated_interval& x) { return x.is_nai() ? std::numeric_limits<double>::quiet_NaN() : wid(GAOL_DECORATED_PART(x)); }
  template <int = 0>
  GAOL_NODISCARD inline double rad(const decorated_interval& x) { return x.is_nai() ? std::numeric_limits<double>::quiet_NaN() : rad(GAOL_DECORATED_PART(x)); }
  template <int = 0>
  GAOL_NODISCARD inline double mag(const decorated_interval& x) { return x.is_nai() ? std::numeric_limits<double>::quiet_NaN() : mag(GAOL_DECORATED_PART(x)); }
  template <int = 0>
  GAOL_NODISCARD inline double mig(const decorated_interval& x) { return x.is_nai() ? std::numeric_limits<double>::quiet_NaN() : mig(GAOL_DECORATED_PART(x)); }
  template <int = 0>
  inline void midRad(const decorated_interval& x, double& m, double& r)
  {
    if (x.is_nai()) {
      m = r = std::numeric_limits<double>::quiet_NaN();
      return;
    }
    midRad(GAOL_DECORATED_PART(x), m, r);
  }

  // The boolean functions (12.12.9): false for NaI, equal(NaI, NaI)
  // included, the bare function on the interval parts otherwise (11.7.2)
  template <int = 0>
  GAOL_NODISCARD inline bool isEmpty(const decorated_interval& x) { return !x.is_nai() && isEmpty(GAOL_DECORATED_PART(x)); }
  template <int = 0>
  GAOL_NODISCARD inline bool isEntire(const decorated_interval& x) { return !x.is_nai() && isEntire(GAOL_DECORATED_PART(x)); }
  template <int = 0>
  GAOL_NODISCARD inline bool isCommonInterval(const decorated_interval& x) { return !x.is_nai() && isCommonInterval(GAOL_DECORATED_PART(x)); }
  template <int = 0>
  GAOL_NODISCARD inline bool isSingleton(const decorated_interval& x) { return !x.is_nai() && isSingleton(GAOL_DECORATED_PART(x)); }
  template <int = 0>
  GAOL_NODISCARD inline bool isMember(double m, const decorated_interval& x) { return !x.is_nai() && isMember(m, GAOL_DECORATED_PART(x)); }
  //! isMember(n, x) for an integer or long double n, compared as the number it is, as for a bare interval (GAOL v5)
  template <class D, class T, ::gaol_detail::if_decorated<D> = 0, ::gaol_detail::if_exact_number<T> = 0>
  GAOL_NODISCARD inline bool isMember(T n, const D& operand)
  {
    const decorated_interval& x = operand;
    return !x.is_nai() && isMember(n, GAOL_DECORATED_PART(x));
  }
#define GAOL_DECORATED_RELATION(name) \
  template <int = 0> \
  GAOL_NODISCARD inline bool name(const decorated_interval& a, const decorated_interval& b) \
  { return !a.is_nai() && !b.is_nai() && name(GAOL_DECORATED_PART(a), GAOL_DECORATED_PART(b)); }
  GAOL_DECORATED_RELATION(equal)
  GAOL_DECORATED_RELATION(subset)
  GAOL_DECORATED_RELATION(less)
  GAOL_DECORATED_RELATION(strictLess)
  GAOL_DECORATED_RELATION(precedes)
  GAOL_DECORATED_RELATION(strictPrecedes)
  GAOL_DECORATED_RELATION(interior)
  GAOL_DECORATED_RELATION(disjoint)
#undef GAOL_DECORATED_RELATION
  /*
    overlap(a, b) of decorated intervals: the state of the interval parts,
    NaI being the empty set, after one signal of UndefinedOperation where a
    or b is NaI (GAOL v5, decided on 2026-12-24: the standard gives it no
    value, and the state, which is neither a boolean nor a number, has no NaN
    or false to return as 11.7.2 does). The state is read from the emptiness
    of the parts then, without the bare overlap(), which would signal
    InvalidOperand besides for the other operand where the mode asks for it
  */
  template <int = 0>
  GAOL_NODISCARD inline overlapping_state overlap(const decorated_interval& a, const decorated_interval& b)
  {
    if (GAOL_UNLIKELY(a.is_nai() || b.is_nai())) {
      ::gaol_detail::signal_exception(interval_exception::UndefinedOperation);
      return !GAOL_DECORATED_PART(a).is_empty() ? overlapping_state::secondEmpty
             : !GAOL_DECORATED_PART(b).is_empty() ? overlapping_state::firstEmpty : overlapping_state::bothEmpty;
    }
    return overlap(GAOL_DECORATED_PART(a), GAOL_DECORATED_PART(b));
  }

#undef GAOL_TRIVIAL_DECORATED
#undef GAOL_DECORATED_PART
#undef GAOL_DECORATIONS_MIN

  // ----------------------------------------------------------------------
  // Total intervals: an interval and iota (GAOL v5, not in the standard)
  // ----------------------------------------------------------------------

  /*
    The total intervals of gaol/core/gaol_iota.h take the names of this file
    too (GAOL v5, decided on 2027-01-01), as the decorated ones: the functions
    of gaol_core named above take them, and those below give them the names of
    the standard. The operations and the functions compute what those of gaol
    do on total intervals, pow being the pow of Table 9.1. The numeric
    functions and the order relations read the interval part alone, iota being
    no number; equal, subset, interior, disjoint, isEmpty, isEntire,
    isCommonInterval and isSingleton are those of the sets, iota among their
    elements. The reverse functions are those of gaol on total intervals;
    without x, x is total_interval(), [-oo, +oo] without iota, as for a bare
    interval, and no result holds iota then. The constructors and
    exactToInterval give bare intervals.

    Templates, as for the decorated intervals: braces choose the bare function.
  */
  /*!
    textToTotalInterval(s): gaol::textToTotalInterval() with the names of the
    standard (GAOL v5): the interval textToInterval() reads, with iota where
    the same operations on total intervals give it, or an interval literal
    followed by "U {iota}". The empty set, without iota, for any other string, after a signal of UndefinedOperation, as
    textToInterval() gives the empty set
  */
  GAOL_NODISCARD extern GAOL_PUBLIC total_interval textToTotalInterval(const std::string& s);
  //! textToTotalInterval(s) for a C string: a null pointer throws std::invalid_argument, as for textToInterval()
  GAOL_NODISCARD extern GAOL_PUBLIC total_interval textToTotalInterval(const char* s);
  //! intervalToText(x): that of the interval part, followed by " U {iota}" where x holds iota, which textToTotalInterval() reads
  template <int = 0>
  GAOL_NODISCARD inline std::string intervalToText(const total_interval& x) { return ::gaol_detail::total::interval_to_text(x); }
  //! intervalToExact(x): exact_string(x), which textToTotalInterval() reads back as x
  template <int = 0>
  GAOL_NODISCARD inline std::string intervalToExact(const total_interval& x) { return ::gaol_core::exact_string(x); }
  //! intervalPart(x): the interval part of x
  template <int = 0>
  GAOL_NODISCARD inline interval intervalPart(const total_interval& x) { return x.interval_part(); }

  template <int = 0>
  GAOL_NODISCARD inline total_interval neg(const total_interval& x) { return -x; }
  template <int = 0>
  GAOL_NODISCARD inline total_interval add(const total_interval& x, const total_interval& y) { return x + y; }
  template <int = 0>
  GAOL_NODISCARD inline total_interval sub(const total_interval& x, const total_interval& y) { return x - y; }
  template <int = 0>
  GAOL_NODISCARD inline total_interval mul(const total_interval& x, const total_interval& y) { return x * y; }
  template <int = 0>
  GAOL_NODISCARD inline total_interval div(const total_interval& x, const total_interval& y) { return x / y; }
  template <int = 0>
  GAOL_NODISCARD inline total_interval recip(const total_interval& x) { return ::gaol_core::inverse(x); }
  template <int = 0>
  GAOL_NODISCARD inline total_interval pown(const total_interval& x, int p) { return ::gaol_core::gaol_pown_ll(x, p); }
  //! pown(x, p) for an integer p of another type, as for a bare interval
  template <class D, class T, ::gaol_detail::if_iota<D> = 0, ::gaol_detail::if_integer<T> = 0>
  GAOL_NODISCARD inline total_interval pown(const D& operand, T p)
  {
    // Converted here, as for a decorated interval
    const total_interval& x = operand;
    return ::gaol_core::gaol_pown_ll(x, ::gaol_detail::integer_as_long_long(p));
  }
  //! pown(x, p) with a floating-point p does not compile (GAOL v5), as for a bare interval
  template <class D, class T, ::gaol_detail::if_iota<D> = 0, ::gaol_detail::if_floating<T> = 0>
  total_interval pown(const D& operand, T p) = delete;
  // pown(x, p) for an unscoped enumeration, the integer of its underlying type:
  // no +p, which an operator+ of the enumeration would take
  template <class D, class T, ::gaol_detail::if_iota<D> = 0, ::gaol_detail::if_unscoped_enum<T> = 0>
  GAOL_NODISCARD inline total_interval pown(const D& operand, T p)
  {
    return pown(operand, +static_cast<typename std::underlying_type<T>::type>(p));
  }
  template <int = 0>
  GAOL_NODISCARD inline total_interval pow(const total_interval& x, const total_interval& y) { return ::gaol_core::pow_standard(x, y); }
  //! pow(x, p) of a double p, the exact parameter [p], {iota} for an infinite p or a NaN, which is no number
  template <int = 0>
  GAOL_NODISCARD inline total_interval pow(const total_interval& x, double p)
  {
    return ::gaol_detail::dec_parameter(p) ? ::gaol_core::pow_standard(x, total_interval(interval(p, ::gaol_detail::silent)))
                                           : total_interval::only_iota();
  }
  //! pow(x, p) of an integer or long double p, the tightest interval containing p, as for a bare interval (GAOL v5)
  template <class D, class T, ::gaol_detail::if_iota<D> = 0, ::gaol_detail::if_exact_number<T> = 0>
  GAOL_NODISCARD inline total_interval pow(const D& operand, T p)
  {
    const total_interval& x = operand;
    // One that is a double, an infinity or a NaN gives what the double gives
    return ::gaol_detail::integer_is_double(p) ? gaol_ieee1788::pow(x, ::gaol_detail::double_of_integer(p))
                                               : ::gaol_core::pow_standard(x, total_interval(p));
  }
  template <int = 0>
  GAOL_NODISCARD inline total_interval roundTiesToEven(const total_interval& x) { return ::gaol_core::round_ties_to_even(x); }
  template <int = 0>
  GAOL_NODISCARD inline total_interval roundTiesToAway(const total_interval& x) { return ::gaol_core::round_ties_to_away(x); }
  //! rootn(x, q) for an integer q of any type (see nth_root())
  template <class D, class T, ::gaol_detail::if_iota<D> = 0, ::gaol_detail::if_integer<T> = 0>
  GAOL_NODISCARD inline total_interval rootn(const D& operand, T q)
  {
    const total_interval& x = operand;
    return ::gaol_core::nth_root(x, q);
  }
  //! rootn(x, q) for an unscoped enumeration, the integer of its underlying type
  template <class D, class T, ::gaol_detail::if_iota<D> = 0, ::gaol_detail::if_unscoped_enum<T> = 0>
  GAOL_NODISCARD inline total_interval rootn(const D& operand, T q)
  {
    return rootn(operand, +static_cast<typename std::underlying_type<T>::type>(q));
  }
  template <int = 0>
  GAOL_NODISCARD inline total_interval logp1(const total_interval& x) { return ::gaol_core::log1p(x); }
  template <int = 0>
  GAOL_NODISCARD inline total_interval rSqrt(const total_interval& x) { return ::gaol_core::rsqrt(x); }
  template <int = 0>
  GAOL_NODISCARD inline total_interval sinPi(const total_interval& x) { return ::gaol_core::sinpi(x); }
  template <int = 0>
  GAOL_NODISCARD inline total_interval cosPi(const total_interval& x) { return ::gaol_core::cospi(x); }
  template <int = 0>
  GAOL_NODISCARD inline total_interval tanPi(const total_interval& x) { return ::gaol_core::tanpi(x); }
  template <int = 0>
  GAOL_NODISCARD inline total_interval asinPi(const total_interval& x) { return ::gaol_core::asinpi(x); }
  template <int = 0>
  GAOL_NODISCARD inline total_interval acosPi(const total_interval& x) { return ::gaol_core::acospi(x); }
  template <int = 0>
  GAOL_NODISCARD inline total_interval atanPi(const total_interval& x) { return ::gaol_core::atanpi(x); }
  template <int = 0>
  GAOL_NODISCARD inline total_interval atan2Pi(const total_interval& y, const total_interval& x) { return ::gaol_core::atan2pi(y, x); }

  template <int = 0>
  GAOL_NODISCARD inline total_interval cancelMinus(const total_interval& x, const total_interval& y) { return ::gaol_core::cancel_minus(x, y); }
  template <int = 0>
  GAOL_NODISCARD inline total_interval cancelPlus(const total_interval& x, const total_interval& y) { return ::gaol_core::cancel_plus(x, y); }
  template <int = 0>
  GAOL_NODISCARD inline total_interval intersection(const total_interval& x, const total_interval& y) { return x & y; }
  template <int = 0>
  GAOL_NODISCARD inline total_interval convexHull(const total_interval& x, const total_interval& y) { return x | y; }

  // The numeric functions: those of the interval part
  template <int = 0>
  GAOL_NODISCARD inline double inf(const total_interval& x) { return inf(::gaol_detail::part(x)); }
  template <int = 0>
  GAOL_NODISCARD inline double sup(const total_interval& x) { return sup(::gaol_detail::part(x)); }
  template <int = 0>
  GAOL_NODISCARD inline double mid(const total_interval& x) { return mid(::gaol_detail::part(x)); }
  template <int = 0>
  GAOL_NODISCARD inline double wid(const total_interval& x) { return wid(::gaol_detail::part(x)); }
  template <int = 0>
  GAOL_NODISCARD inline double rad(const total_interval& x) { return rad(::gaol_detail::part(x)); }
  template <int = 0>
  GAOL_NODISCARD inline double mag(const total_interval& x) { return mag(::gaol_detail::part(x)); }
  template <int = 0>
  GAOL_NODISCARD inline double mig(const total_interval& x) { return mig(::gaol_detail::part(x)); }
  template <int = 0>
  inline void midRad(const total_interval& x, double& m, double& r) { midRad(::gaol_detail::part(x), m, r); }

  // The relations of sets, iota an element beside the numbers, and away from
  // them: a set that holds it is interior to one that holds it too
  template <int = 0>
  GAOL_NODISCARD inline bool isEmpty(const total_interval& x) { return isEmpty(::gaol_detail::part(x)) && !x.has_iota(); }
  template <int = 0>
  GAOL_NODISCARD inline bool isEntire(const total_interval& x) { return isEntire(::gaol_detail::part(x)) && !x.has_iota(); }
  template <int = 0>
  GAOL_NODISCARD inline bool isCommonInterval(const total_interval& x) { return isCommonInterval(::gaol_detail::part(x)) && !x.has_iota(); }
  template <int = 0>
  GAOL_NODISCARD inline bool isSingleton(const total_interval& x) { return isSingleton(::gaol_detail::part(x)) && !x.has_iota(); }
  //! isMember(m, x) of a number m, iota being none
  template <int = 0>
  GAOL_NODISCARD inline bool isMember(double m, const total_interval& x) { return isMember(m, ::gaol_detail::part(x)); }
  template <class D, class T, ::gaol_detail::if_iota<D> = 0, ::gaol_detail::if_exact_number<T> = 0>
  GAOL_NODISCARD inline bool isMember(T n, const D& operand)
  {
    const total_interval& x = operand;
    return isMember(n, ::gaol_detail::part(x));
  }
  //! equal(a, b): a == b
  template <int = 0>
  GAOL_NODISCARD inline bool equal(const total_interval& a, const total_interval& b)
  {
    return equal(::gaol_detail::part(a), ::gaol_detail::part(b)) && a.has_iota() == b.has_iota();
  }
  template <int = 0>
  GAOL_NODISCARD inline bool subset(const total_interval& a, const total_interval& b)
  {
    return subset(::gaol_detail::part(a), ::gaol_detail::part(b)) && (!a.has_iota() || b.has_iota());
  }
  template <int = 0>
  GAOL_NODISCARD inline bool interior(const total_interval& a, const total_interval& b)
  {
    return interior(::gaol_detail::part(a), ::gaol_detail::part(b)) && (!a.has_iota() || b.has_iota());
  }
  template <int = 0>
  GAOL_NODISCARD inline bool disjoint(const total_interval& a, const total_interval& b)
  {
    return disjoint(::gaol_detail::part(a), ::gaol_detail::part(b)) && !(a.has_iota() && b.has_iota());
  }
  // The order relations and overlap() order numbers: the interval parts
#define GAOL_TOTAL_ORDER(name) \
  template <int = 0> \
  GAOL_NODISCARD inline bool name(const total_interval& a, const total_interval& b) \
  { return name(::gaol_detail::part(a), ::gaol_detail::part(b)); }
  GAOL_TOTAL_ORDER(less)
  GAOL_TOTAL_ORDER(strictLess)
  GAOL_TOTAL_ORDER(precedes)
  GAOL_TOTAL_ORDER(strictPrecedes)
#undef GAOL_TOTAL_ORDER
  template <int = 0>
  GAOL_NODISCARD inline overlapping_state overlap(const total_interval& a, const total_interval& b)
  {
    return overlap(::gaol_detail::part(a), ::gaol_detail::part(b));
  }

  // The reverse functions: x last, and total_interval() without it
#define GAOL_TOTAL_REVERSE_1788(name, reverse) \
  template <int = 0> \
  GAOL_NODISCARD inline total_interval name(const total_interval& c, const total_interval& x) \
  { return ::gaol_core::reverse(c, x); } \
  template <int = 0> \
  GAOL_NODISCARD inline total_interval name(const total_interval& c) { return ::gaol_core::reverse(c, total_interval()); }
  GAOL_TOTAL_REVERSE_1788(sqrRev, sqrt_rel)
  GAOL_TOTAL_REVERSE_1788(absRev, invabs_rel)
  GAOL_TOTAL_REVERSE_1788(sinRev, asin_rel)
  GAOL_TOTAL_REVERSE_1788(cosRev, acos_rel)
  GAOL_TOTAL_REVERSE_1788(tanRev, atan_rel)
  GAOL_TOTAL_REVERSE_1788(coshRev, acosh_rel)
  GAOL_TOTAL_REVERSE_1788(sinhRev, asinh_rel)
  GAOL_TOTAL_REVERSE_1788(tanhRev, atanh_rel)
#undef GAOL_TOTAL_REVERSE_1788
  // With another argument b before c: reverse takes (c, b, x), or (c, x, y)
  // for atan2Rev1
#define GAOL_TOTAL_REVERSE_1788_2(name, reverse) \
  template <int = 0> \
  GAOL_NODISCARD inline total_interval name(const total_interval& b, const total_interval& c, const total_interval& x) \
  { return ::gaol_core::reverse(c, b, x); } \
  template <int = 0> \
  GAOL_NODISCARD inline total_interval name(const total_interval& b, const total_interval& c) \
  { return ::gaol_core::reverse(c, b, total_interval()); }
  GAOL_TOTAL_REVERSE_1788_2(mulRev, div_rel)
  GAOL_TOTAL_REVERSE_1788_2(powRev1, pow_standard_rel)
  GAOL_TOTAL_REVERSE_1788_2(powRev2, pow_standard_exponent_rel)
  GAOL_TOTAL_REVERSE_1788_2(atan2Rev1, atan2_rel_y)
  GAOL_TOTAL_REVERSE_1788_2(atan2Rev2, atan2_rel_x)
#undef GAOL_TOTAL_REVERSE_1788_2

  template <int = 0>
  GAOL_NODISCARD inline total_interval pownRev(const total_interval& c, const total_interval& x, int p)
  { return ::gaol_core::nth_root_rel(c, p, x); }
  template <int = 0>
  GAOL_NODISCARD inline total_interval pownRev(const total_interval& c, int p) { return ::gaol_core::nth_root_rel(c, p, total_interval()); }
  //! pownRev(c, x, p) and pownRev(c, p) for an integer p of another type, as for a bare interval
  template <class D, class T, ::gaol_detail::if_iota<D> = 0, ::gaol_detail::if_integer<T> = 0>
  GAOL_NODISCARD inline total_interval pownRev(const D& operand, const total_interval& x, T p)
  {
    const total_interval& c = operand;
    return ::gaol_core::nth_root_rel(c, p, x);
  }
  template <class D, class T, ::gaol_detail::if_iota<D> = 0, ::gaol_detail::if_integer<T> = 0>
  GAOL_NODISCARD inline total_interval pownRev(const D& operand, T p)
  {
    const total_interval& c = operand;
    return ::gaol_core::nth_root_rel(c, p, total_interval());
  }
  // pownRev(c, x, p) and pownRev(c, p) with a floating-point p do not compile
  template <class D, class T, ::gaol_detail::if_iota<D> = 0, ::gaol_detail::if_floating<T> = 0>
  total_interval pownRev(const D& operand, const total_interval& x, T p) = delete;
  template <class D, class T, ::gaol_detail::if_iota<D> = 0, ::gaol_detail::if_floating<T> = 0>
  total_interval pownRev(const D& operand, T p) = delete;
  // pownRev(c, x, p) and pownRev(c, p) for an unscoped enumeration, as pown()
  template <class D, class T, ::gaol_detail::if_iota<D> = 0, ::gaol_detail::if_unscoped_enum<T> = 0>
  GAOL_NODISCARD inline total_interval pownRev(const D& operand, const total_interval& x, T p)
  {
    return pownRev(operand, x, +static_cast<typename std::underlying_type<T>::type>(p));
  }
  template <class D, class T, ::gaol_detail::if_iota<D> = 0, ::gaol_detail::if_unscoped_enum<T> = 0>
  GAOL_NODISCARD inline total_interval pownRev(const D& operand, T p)
  {
    return pownRev(operand, +static_cast<typename std::underlying_type<T>::type>(p));
  }
  /*!
    mulRevToPair(b, c) of total intervals (GAOL v5): where b and c both hold
    iota, every number x is a solution, x * iota being iota, and the pair is
    ([-oo, +oo], empty); otherwise that of the interval parts. No part holds
    iota, as the other reverses without x
  */
  template <int = 0>
  GAOL_NODISCARD inline std::pair<total_interval, total_interval> mulRevToPair(const total_interval& b, const total_interval& c)
  {
    if (b.has_iota() && c.has_iota()) {
      return std::make_pair(total_interval(), total_interval(interval::emptyset()));
    }
    const std::pair<interval, interval> p = mulRevToPair(::gaol_detail::part(b), ::gaol_detail::part(c));
    return std::make_pair(total_interval(p.first), total_interval(p.second));
  }

  /*
    Not provided, GAOL having no such operation:
      - the slope functions (Table 10.6);
      - the reduction operations sum, dot, sumSquare and sumAbs (12.12.12),
        and the exact ones of 12.13.5;
      - the conversion specifier cs of intervalToText (13.3);
      - the signals that 8.1 and 11.3 leave to the implementation (none is
        signalled when an operation makes NaI); IntvlOverflow (7.5.3) never
        arises, the type of GAOL containing the whole line (12.5.1).

    Where textToInterval and exactToInterval cannot tell whether l <= u in a
    literal [l, u], which is case (b) of 12.12.7 (pi and another number
    between the same two doubles, a number far beyond the doubles, bounds
    that are computed, as 1/3 or sqrt(2)), they signal
    PossiblyUndefinedOperation and return the interval from the lower bound
    of l to the upper bound of u (GAOL v5: they signalled nothing). It holds
    [l, u] where l <= u; where l is above u it is a false positive that
    12.12.7 permits, but it may miss l or u when a bound is computed, where
    case (b) asks for an interval that contains both, and exactToInterval
    returns it, where 13.4 asks for the empty set. The decorated readings,
    textToDecoratedInterval and exactToDecoratedInterval, do the same, and
    decorate that interval as any other.
  */
  
} // namespace gaol_ieee1788

#endif /* GAOL_IEEE1788_H */
