/*-*-C++-*------------------------------------------------------------------
 * GAOL -- not Just Another Interval Library
 *--------------------------------------------------------------------------
 * Copyright (c) 2026 ENSTA, France
 *
 * By: Jordan NININ (created 2026-12-27)
 *--------------------------------------------------------------------------
 * GAOL is a software distributed WITHOUT ANY WARRANTY. Read the associated
 * COPYING.LIB file for information.
 *--------------------------------------------------------------------------*/

/*!
  \file   gaol_marked_functions.h
  \brief  The functions of the marked intervals (GAOL v5), not installed

  Each computes the bare function on the interval parts, then the mark of the
  result, with the rules of the mark (gaol/core/gaol_marked_interval.h): from
  the marks of the inputs and from what the function finds of itself over the
  interval parts, its domain and the continuity of the point function (Table
  9.1, Table 10.5). The domain and the continuity are tested on the bounds
  compared as bounds (gaol_detail::bound_less()...), which no mode that
  flushes the subnormals to zero changes: the mark is computed outside the
  window of the upward direction, where these modes are in effect.

  The second template parameter of each, D::mark_rules, leaves the bare
  intervals out: the bare functions, of gaol_core, are found for the interval
  parts by their type.
*/

#ifndef GAOL_MARKED_FUNCTIONS_H
#define GAOL_MARKED_FUNCTIONS_H

#include <cstdint>

#include "gaol/gaol_interval.h"
#include "gaol/core/gaol_marked_interval.h"

namespace gaol_detail {
namespace marked {

  // What a function finds of itself over the interval parts of its inputs:
  // continuous over them, but not at a bound of one, defined but not
  // continuous, or inputs that leave its domain
  enum class local_property { continuous, jumps_at_bound, discontinuous, outside_domain, no_value };

  // The result r of a function that is p over its inputs, of mark m
  template <class D, class = typename D::mark_rules>
  inline D result_of(typename D::mark_type m, local_property p, const typename D::interval_type& r)
  {
    switch (p) {
    case local_property::continuous: return continuous_result<D>(m, r);
    case local_property::jumps_at_bound: return make_marked<D>(r, D::mark_rules::jumps_at_bound(m));
    case local_property::discontinuous: return make_marked<D>(r, D::mark_rules::discontinuous(m));
    case local_property::no_value: return make_marked<D>(r, D::mark_rules::no_value(m));
    case local_property::outside_domain: break;
    }
    return make_marked<D>(r, D::mark_rules::outside_domain(m));
  }

  // p, or no_value where an input is empty: nothing is outside the domain
  inline local_property or_no_value(local_property p, const gaol_core::interval& x)
  {
    return (p == local_property::outside_domain && x.is_empty()) ? local_property::no_value : p;
  }

  inline local_property or_no_value(local_property p, const gaol_core::interval& x, const gaol_core::interval& y)
  {
    return or_no_value(or_no_value(p, x), y);
  }

  /*
    partial_result(), the bare function computed by bare() after the test of
    the domain, inside, which the caller computes in its call: in the
    direction and the modes of the program, which the bare function may change
    (it clears the modes that flush the subnormals to zero and leaves them so
    without GAOL_PRESERVE_ROUNDING), so that the test of the domain on the
    bounds as bounds, which these modes do not change, is the one that
    matters, whatever the order a compiler gives the arguments
  */
  template <class D, class Bare, class = typename D::mark_rules>
  inline D partial_after_test(typename D::mark_type m, domain_test inside, Bare bare)
  {
    const typename D::interval_type r = bare();
    return partial_result<D>(m, inside, r);
  }

  // An operation that is no interval extension of a point function (11.7.1),
  // of result r, and NaI for a NaI input
  template <class D, class = typename D::mark_rules>
  inline D relational_result(typename D::mark_type m, const typename D::interval_type& r)
  {
    return D::mark_rules::invalid(m) ? make_marked<D>(D::interval_type::emptyset(), m)
                                     : make_marked<D>(r, D::mark_rules::not_point_function(m));
  }

  // Whether the double x is an integer, on its bits, which no flush to zero
  // changes (GAOL v5): +-0, any double of 2^52 or more in magnitude, and those
  // between 1 and 2^52 whose fraction bits below the binary point are zero
  inline bool integral(double x)
  {
    const std::uint64_t bits = bound_bits(x) & 0x7fffffffffffffffULL;
    const int e = static_cast<int>(bits >> 52);
    if (e >= 1075) {
      return e != 2047;
    }
    if (e < 1023) {
      return bits == 0;
    }
    return (bits & ((std::uint64_t(1) << (1075 - e)) - 1)) == 0;
  }

  /*
    Whether a bound of x is a point of discontinuity of the function, n
    being its single value over x (GAOL v5). The function being constant on
    x, only a bound of x can be one: the integer n itself for floor() and
    ceil() (x lies in [n, n + 1) or in (n - 1, n]), for trunc() where n is
    not 0, and 0 for sign(); n - 1/2 or n + 1/2 for the roundings to an
    integer, which are exact below 2^52 in magnitude, and at 2^52 on the side
    of 0, every double beyond being an integer and no bound a half-integer. One or two comparisons
    of bounds as bounds, which the modes that flush the subnormals to zero
    do not change
  */
  inline bool jump_at_n(const gaol_core::interval& x, double n)
  {
    return bound_equal(x.left(), n) || bound_equal(x.right(), n);
  }

  inline bool jump_at_nonzero_n(const gaol_core::interval& x, double n)
  {
    return (bound_bits(n) << 1) != 0 && jump_at_n(x, n);
  }

  inline bool jump_at_zero(const gaol_core::interval&, double n)
  {
    return (bound_bits(n) << 1) == 0;
  }

  inline bool jump_at_half(const gaol_core::interval& x, double n)
  {
    const std::uint64_t magnitude = bound_bits(n) & 0x7fffffffffffffffULL;
    if (magnitude < 0x4330000000000000ULL) {
      return bound_equal(x.left(), n - 0.5) || bound_equal(x.right(), n + 0.5);
    }
    // n = +-2^52, reached from +-(2^52 - 1/2), a double, where n +- 1/2 beyond
    // is none
    if (magnitude == 0x4330000000000000ULL) {
      return (bound_bits(n) >> 63) == 0 ? bound_equal(x.left(), n - 0.5) : bound_equal(x.right(), n + 0.5);
    }
    return false;
  }

  /*
    A function defined everywhere, monotone and constant between its points
    of discontinuity (sign(), floor(), ceil(), trunc() and the roundings to
    an integer, Table 9.1, footnotes h to j): its restriction to x is
    continuous if and only if it is constant on x, that is r is a single
    number, the bounds of r being exact; it is only defined otherwise.
    Constant on x, it is continuous at each point of x, as com asks (11.2),
    unless a bound of x is a point of discontinuity, which jump tells, as for
    ceil([1.1, 2]) = [2]_dac
  */
  template <class D, bool (*jump)(const gaol_core::interval&, double), class = typename D::mark_rules>
  inline D stepwise_result(typename D::mark_type m, const typename D::interval_type& x, const typename D::interval_type& r)
  {
    if (!bound_equal(r.left(), r.right())) {
      return make_marked<D>(r, D::mark_rules::discontinuous(m));
    }
    if (jump(x, r.left())) {
      return make_marked<D>(r, D::mark_rules::jumps_at_bound(m));
    }
    return continuous_result<D>(m, r);
  }

  // x^e, pown of Table 9.1: defined everywhere for e >= 0, where x does not
  // hold 0 for e < 0
  inline local_property pown_property(const gaol_core::interval& x, long long e)
  {
    return (e >= 0 || dec_without_zero(x)) ? local_property::continuous : local_property::outside_domain;
  }

  // Whether x and y lie in the domain of the pow of Table 9.1, defined for
  // x > 0, and for x = 0 where y > 0, and continuous there (footnote c)
  inline bool standard_pow_inside(const gaol_core::interval& x, const gaol_core::interval& y)
  {
    return bound_greater(x.left(), 0.0) || (bound_greater_equal(x.left(), 0.0) && bound_greater(y.left(), 0.0));
  }

  /*
    What h(x, n) is over x for the point integer exponent n, h being GAOL's
    pow below: what the integer power x^n is, but where n = 0 and x holds 0,
    where h is not continuous at (0, 0), though its restriction to x by n = 0
    is (h(x, 0) = 1): as for ceil([1.1, 2])
  */
  inline local_property hybrid_integer_property(const gaol_core::interval& x, double n)
  {
    if ((bound_bits(n) << 1) == 0 && x.set_contains(0.0)) {
      return local_property::jumps_at_bound;
    }
    return (bound_greater_equal(n, 0.0) || dec_without_zero(x)) ? local_property::continuous : local_property::outside_domain;
  }

  /*
    GAOL's pow: the function h of gaol_pow_hybrid() (gaol_interval_pow.cpp),
    pown(x, n) where y is an integer n and the standard pow elsewhere, over x
    and y: defined where x > 0, at x = 0 for y > 0 and at (0, 0), where h is
    1 and is not continuous (pown(0, 0) = 1, pow(0, y) = 0 for y > 0), and at
    x < 0 for the integers y alone, which a y that is no point holds with the
    numbers between them
  */
  inline local_property hybrid_property(const gaol_core::interval& a, const gaol_core::interval& b)
  {
    if (!b.is_empty() && bound_equal(b.left(), b.right())) {
      if (integral(b.left())) {
        return hybrid_integer_property(a, b.left());
      }
      return standard_pow_inside(a, b) ? local_property::continuous : local_property::outside_domain;
    }
    if (bound_greater(a.left(), 0.0) || (bound_greater_equal(a.left(), 0.0) && bound_greater(b.left(), 0.0))) {
      return local_property::continuous;
    }
    if (bound_greater_equal(a.left(), 0.0) && bound_greater_equal(b.left(), 0.0)) {
      // a.left() = 0 and b.left() = 0: (0, 0) inside, h defined, not continuous
      return local_property::discontinuous;
    }
    return local_property::outside_domain;
  }

  /*
    atan2(y, x), defined but at (0, 0), and not continuous on the half-line
    y = 0, x < 0 (Table 9.1, footnote f), where it is pi, -pi being its limit
    from below: its restriction to the box is continuous unless the box holds
    a point of the half-line and a point below it, that is y holds 0 and a
    negative number and x a negative number. A box that holds points of the
    half-line, only from above (y = [0, ...]), gives a continuous
    restriction, but atan2 is not continuous at these points, as com asks
    (11.2)
  */
  inline local_property atan2_property(const gaol_core::interval& y, const gaol_core::interval& x)
  {
    if (y.set_contains(0.0) && x.set_contains(0.0)) {
      return local_property::outside_domain;
    }
    if (y.set_contains(0.0) && bound_less(x.left(), 0.0)) {
      return bound_less(y.left(), 0.0) ? local_property::discontinuous : local_property::jumps_at_bound;
    }
    return local_property::continuous;
  }

  template <class D, class = typename D::mark_rules>
  GAOL_MARKED_BODY D inverse(const D& x)
  {
    return partial_after_test<D>(mark_of(x), inside_or_no_value(dec_without_zero(part(x)), part(x)),
                                 [&] { return inverse(part(x)); });
  }

  template <class D, class = typename D::mark_rules>
  GAOL_MARKED_BODY D sqr(const D& x)
  {
    return continuous_result<D>(mark_of(x), sqr(part(x)));
  }

  template <class D, class = typename D::mark_rules>
  GAOL_MARKED_BODY D sqrt(const D& x)
  {
    return partial_after_test<D>(mark_of(x), inside_or_no_value(bound_greater_equal(part(x).left(), 0.0), part(x)),
                                 [&] { return sqrt(part(x)); });
  }

  template <class D, class = typename D::mark_rules>
  GAOL_MARKED_BODY D fma(const D& x, const D& y, const D& z)
  {
    return continuous_result<D>(D::mark_rules::join(D::mark_rules::join(mark_of(x), mark_of(y)), mark_of(z)),
                                fma(part(x), part(y), part(z)));
  }

  template <class D, class = typename D::mark_rules>
  GAOL_MARKED_BODY D gaol_pown_ll(const D& x, long long e)
  {
    const local_property p = or_no_value(pown_property(part(x), e), part(x));
    return result_of<D>(mark_of(x), p, gaol_pown_ll(part(x), e));
  }

  template <class D, class = typename D::mark_rules>
  GAOL_MARKED_BODY D pow_standard(const D& x, const D& y)
  {
    return partial_after_test<D>(D::mark_rules::join(mark_of(x), mark_of(y)), inside_or_no_value(standard_pow_inside(part(x), part(y)), part(x), part(y)),
                                 [&] { return pow_standard(part(x), part(y)); });
  }

  template <class D, class = typename D::mark_rules>
  GAOL_MARKED_BODY D gaol_pow_hybrid(const D& x, const D& y)
  {
    const typename D::interval_type& a = part(x);
    const typename D::interval_type& b = part(y);
    const local_property p = or_no_value(hybrid_property(a, b), a, b);
    return result_of<D>(D::mark_rules::join(mark_of(x), mark_of(y)), p, gaol_pow_hybrid(a, b));
  }

  // For a finite p
  template <class D, class = typename D::mark_rules>
  GAOL_MARKED_BODY D gaol_pow_real(const D& x, double p)
  {
    const local_property q = integral(p) ? hybrid_integer_property(part(x), p)
      : (standard_pow_inside(part(x), typename D::interval_type(p, silent)) ? local_property::continuous : local_property::outside_domain);
    return result_of<D>(mark_of(x), or_no_value(q, part(x)), gaol_pow_real(part(x), p));
  }

  // The exponentials, defined and continuous everywhere
  template <class D, class = typename D::mark_rules>
  GAOL_MARKED_BODY D exp(const D& x)
  {
    return continuous_result<D>(mark_of(x), exp(part(x)));
  }

  template <class D, class = typename D::mark_rules>
  GAOL_MARKED_BODY D exp2(const D& x)
  {
    return continuous_result<D>(mark_of(x), exp2(part(x)));
  }

  template <class D, class = typename D::mark_rules>
  GAOL_MARKED_BODY D exp10(const D& x)
  {
    return continuous_result<D>(mark_of(x), exp10(part(x)));
  }

  template <class D, class = typename D::mark_rules>
  GAOL_MARKED_BODY D expm1(const D& x)
  {
    return continuous_result<D>(mark_of(x), expm1(part(x)));
  }

  template <class D, class = typename D::mark_rules>
  GAOL_MARKED_BODY D exp2m1(const D& x)
  {
    return continuous_result<D>(mark_of(x), exp2m1(part(x)));
  }

  template <class D, class = typename D::mark_rules>
  GAOL_MARKED_BODY D exp10m1(const D& x)
  {
    return continuous_result<D>(mark_of(x), exp10m1(part(x)));
  }

  // The logarithms, defined for x > 0, and for x > -1 those of 1 + x
  template <class D, class = typename D::mark_rules>
  GAOL_MARKED_BODY D log(const D& x)
  {
    return partial_after_test<D>(mark_of(x), inside_or_no_value(bound_greater(part(x).left(), 0.0), part(x)),
                                 [&] { return log(part(x)); });
  }

  template <class D, class = typename D::mark_rules>
  GAOL_MARKED_BODY D log2(const D& x)
  {
    return partial_after_test<D>(mark_of(x), inside_or_no_value(bound_greater(part(x).left(), 0.0), part(x)),
                                 [&] { return log2(part(x)); });
  }

  template <class D, class = typename D::mark_rules>
  GAOL_MARKED_BODY D log10(const D& x)
  {
    return partial_after_test<D>(mark_of(x), inside_or_no_value(bound_greater(part(x).left(), 0.0), part(x)),
                                 [&] { return log10(part(x)); });
  }

  template <class D, class = typename D::mark_rules>
  GAOL_MARKED_BODY D log1p(const D& x)
  {
    return partial_after_test<D>(mark_of(x), inside_or_no_value(bound_greater(part(x).left(), -1.0), part(x)),
                                 [&] { return log1p(part(x)); });
  }

  template <class D, class = typename D::mark_rules>
  GAOL_MARKED_BODY D log2p1(const D& x)
  {
    return partial_after_test<D>(mark_of(x), inside_or_no_value(bound_greater(part(x).left(), -1.0), part(x)),
                                 [&] { return log2p1(part(x)); });
  }

  template <class D, class = typename D::mark_rules>
  GAOL_MARKED_BODY D log10p1(const D& x)
  {
    return partial_after_test<D>(mark_of(x), inside_or_no_value(bound_greater(part(x).left(), -1.0), part(x)),
                                 [&] { return log10p1(part(x)); });
  }

  // (1 + x)^y - 1, defined for x > -1, and for x = -1 where y > 0 (Table 10.5)
  template <class D, class = typename D::mark_rules>
  GAOL_MARKED_BODY D compoundm1(const D& x, const D& y)
  {
    const typename D::interval_type& a = part(x);
    const typename D::interval_type& b = part(y);
    const bool inside = bound_greater(a.left(), -1.0) || (bound_greater_equal(a.left(), -1.0) && bound_greater(b.left(), 0.0));
    return partial_after_test<D>(D::mark_rules::join(mark_of(x), mark_of(y)), inside_or_no_value(inside, a, b),
                                 [&] { return compoundm1(a, b); });
  }

  template <class D, class = typename D::mark_rules>
  GAOL_MARKED_BODY D sin(const D& x)
  {
    return continuous_result<D>(mark_of(x), sin(part(x)));
  }

  template <class D, class = typename D::mark_rules>
  GAOL_MARKED_BODY D cos(const D& x)
  {
    return continuous_result<D>(mark_of(x), cos(part(x)));
  }

  template <class D, class = typename D::mark_rules>
  GAOL_MARKED_BODY D atan(const D& x)
  {
    return continuous_result<D>(mark_of(x), atan(part(x)));
  }

  template <class D, class = typename D::mark_rules>
  GAOL_MARKED_BODY D sinpi(const D& x)
  {
    return continuous_result<D>(mark_of(x), sinpi(part(x)));
  }

  template <class D, class = typename D::mark_rules>
  GAOL_MARKED_BODY D cospi(const D& x)
  {
    return continuous_result<D>(mark_of(x), cospi(part(x)));
  }

  template <class D, class = typename D::mark_rules>
  GAOL_MARKED_BODY D atanpi(const D& x)
  {
    return continuous_result<D>(mark_of(x), atanpi(part(x)));
  }

  /*
    The tangents, defined but at the poles: GAOL's tan() and tanpi() return a
    bounded nonempty interval for a nonempty x if and only if x lies inside
    the domain (an x that holds a pole and more gives [-oo, +oo], the tangent
    of a double next to a pole is far from overflowing, and tanpi() of a
    point half-integer, a pole, is empty; no double is a pole of tan()), so
    that the result tells it
  */
  template <class D, class = typename D::mark_rules>
  GAOL_MARKED_BODY D tan(const D& x)
  {
    const typename D::interval_type r = tan(part(x));
    return partial_result<D>(mark_of(x), inside_or_no_value(!r.is_empty() && !dec_unbounded(r), part(x)), r);
  }

  template <class D, class = typename D::mark_rules>
  GAOL_MARKED_BODY D tanpi(const D& x)
  {
    const typename D::interval_type r = tanpi(part(x));
    return partial_result<D>(mark_of(x), inside_or_no_value(!r.is_empty() && !dec_unbounded(r), part(x)), r);
  }

  // The inverse sines and cosines, defined on [-1, 1]
  template <class D, class = typename D::mark_rules>
  GAOL_MARKED_BODY D asin(const D& x)
  {
    const typename D::interval_type& a = part(x);
    return partial_after_test<D>(mark_of(x), inside_or_no_value(bound_greater_equal(a.left(), -1.0) && bound_less_equal(a.right(), 1.0), a),
                                 [&] { return asin(a); });
  }

  template <class D, class = typename D::mark_rules>
  GAOL_MARKED_BODY D acos(const D& x)
  {
    const typename D::interval_type& a = part(x);
    return partial_after_test<D>(mark_of(x), inside_or_no_value(bound_greater_equal(a.left(), -1.0) && bound_less_equal(a.right(), 1.0), a),
                                 [&] { return acos(a); });
  }

  template <class D, class = typename D::mark_rules>
  GAOL_MARKED_BODY D asinpi(const D& x)
  {
    const typename D::interval_type& a = part(x);
    return partial_after_test<D>(mark_of(x), inside_or_no_value(bound_greater_equal(a.left(), -1.0) && bound_less_equal(a.right(), 1.0), a),
                                 [&] { return asinpi(a); });
  }

  template <class D, class = typename D::mark_rules>
  GAOL_MARKED_BODY D acospi(const D& x)
  {
    const typename D::interval_type& a = part(x);
    return partial_after_test<D>(mark_of(x), inside_or_no_value(bound_greater_equal(a.left(), -1.0) && bound_less_equal(a.right(), 1.0), a),
                                 [&] { return acospi(a); });
  }

  template <class D, class = typename D::mark_rules>
  GAOL_MARKED_BODY D atan2(const D& y, const D& x)
  {
    const typename D::interval_type r = atan2(part(y), part(x));
    return result_of<D>(D::mark_rules::join(mark_of(y), mark_of(x)), or_no_value(atan2_property(part(y), part(x)), part(y), part(x)), r);
  }

  template <class D, class = typename D::mark_rules>
  GAOL_MARKED_BODY D atan2pi(const D& y, const D& x)
  {
    const typename D::interval_type r = atan2pi(part(y), part(x));
    return result_of<D>(D::mark_rules::join(mark_of(y), mark_of(x)), or_no_value(atan2_property(part(y), part(x)), part(y), part(x)), r);
  }

  template <class D, class = typename D::mark_rules>
  GAOL_MARKED_BODY D sinh(const D& x)
  {
    return continuous_result<D>(mark_of(x), sinh(part(x)));
  }

  template <class D, class = typename D::mark_rules>
  GAOL_MARKED_BODY D cosh(const D& x)
  {
    return continuous_result<D>(mark_of(x), cosh(part(x)));
  }

  template <class D, class = typename D::mark_rules>
  GAOL_MARKED_BODY D tanh(const D& x)
  {
    return continuous_result<D>(mark_of(x), tanh(part(x)));
  }

  template <class D, class = typename D::mark_rules>
  GAOL_MARKED_BODY D asinh(const D& x)
  {
    return continuous_result<D>(mark_of(x), asinh(part(x)));
  }

  template <class D, class = typename D::mark_rules>
  GAOL_MARKED_BODY D acosh(const D& x)
  {
    return partial_after_test<D>(mark_of(x), inside_or_no_value(bound_greater_equal(part(x).left(), 1.0), part(x)),
                                 [&] { return acosh(part(x)); });
  }

  template <class D, class = typename D::mark_rules>
  GAOL_MARKED_BODY D atanh(const D& x)
  {
    const typename D::interval_type& a = part(x);
    return partial_after_test<D>(mark_of(x), inside_or_no_value(bound_greater(a.left(), -1.0) && bound_less(a.right(), 1.0), a),
                                 [&] { return atanh(a); });
  }

  template <class D, class = typename D::mark_rules>
  GAOL_MARKED_BODY D sign(const D& x)
  {
    return stepwise_result<D, jump_at_zero>(mark_of(x), part(x), sign(part(x)));
  }

  template <class D, class = typename D::mark_rules>
  GAOL_MARKED_BODY D ceil(const D& x)
  {
    return stepwise_result<D, jump_at_n>(mark_of(x), part(x), ceil(part(x)));
  }

  template <class D, class = typename D::mark_rules>
  GAOL_MARKED_BODY D floor(const D& x)
  {
    return stepwise_result<D, jump_at_n>(mark_of(x), part(x), floor(part(x)));
  }

  template <class D, class = typename D::mark_rules>
  GAOL_MARKED_BODY D trunc(const D& x)
  {
    return stepwise_result<D, jump_at_nonzero_n>(mark_of(x), part(x), trunc(part(x)));
  }

  template <class D, class = typename D::mark_rules>
  GAOL_MARKED_BODY D round_ties_to_even(const D& x)
  {
    return stepwise_result<D, jump_at_half>(mark_of(x), part(x), round_ties_to_even(part(x)));
  }

  template <class D, class = typename D::mark_rules>
  GAOL_MARKED_BODY D round_ties_to_away(const D& x)
  {
    return stepwise_result<D, jump_at_half>(mark_of(x), part(x), round_ties_to_away(part(x)));
  }

  template <class D, class = typename D::mark_rules>
  GAOL_MARKED_BODY D abs(const D& x)
  {
    return continuous_result<D>(mark_of(x), abs(part(x)));
  }

  template <class D, class = typename D::mark_rules>
  GAOL_MARKED_BODY D min(const D& x, const D& y)
  {
    return continuous_result<D>(D::mark_rules::join(mark_of(x), mark_of(y)), min(part(x), part(y)));
  }

  template <class D, class = typename D::mark_rules>
  GAOL_MARKED_BODY D max(const D& x, const D& y)
  {
    return continuous_result<D>(D::mark_rules::join(mark_of(x), mark_of(y)), max(part(x), part(y)));
  }

  template <class D, class = typename D::mark_rules>
  GAOL_MARKED_BODY D hypot(const D& x, const D& y)
  {
    return continuous_result<D>(D::mark_rules::join(mark_of(x), mark_of(y)), hypot(part(x), part(y)));
  }

  template <class D, class = typename D::mark_rules>
  GAOL_MARKED_BODY D rsqrt(const D& x)
  {
    return partial_after_test<D>(mark_of(x), inside_or_no_value(bound_greater(part(x).left(), 0.0), part(x)),
                                 [&] { return rsqrt(part(x)); });
  }

  template <class D, class = typename D::mark_rules>
  GAOL_MARKED_BODY D erf(const D& x)
  {
    return continuous_result<D>(mark_of(x), erf(part(x)));
  }

  template <class D, class = typename D::mark_rules>
  GAOL_MARKED_BODY D erfc(const D& x)
  {
    return continuous_result<D>(mark_of(x), erfc(part(x)));
  }

  // The operations that are no interval extensions of point functions
  template <class D, class = typename D::mark_rules>
  GAOL_MARKED_BODY D cancel_minus(const D& x, const D& y)
  {
    return relational_result<D>(D::mark_rules::join(mark_of(x), mark_of(y)), cancel_minus(part(x), part(y)));
  }

  template <class D, class = typename D::mark_rules>
  GAOL_MARKED_BODY D cancel_plus(const D& x, const D& y)
  {
    return relational_result<D>(D::mark_rules::join(mark_of(x), mark_of(y)), cancel_plus(part(x), part(y)));
  }

  template <class D, class = typename D::mark_rules>
  GAOL_MARKED_BODY D intersection(const D& x, const D& y)
  {
    return relational_result<D>(D::mark_rules::meet(mark_of(x), mark_of(y)), part(x) & part(y));
  }

  template <class D, class = typename D::mark_rules>
  GAOL_MARKED_BODY D hull(const D& x, const D& y)
  {
    return relational_result<D>(D::mark_rules::join(mark_of(x), mark_of(y)), part(x) | part(y));
  }

  template <class D, class = typename D::mark_rules>
  GAOL_MARKED_BODY D relational_division(const D& x, const D& y)
  {
    return relational_result<D>(D::mark_rules::join(mark_of(x), mark_of(y)), part(x) % part(y));
  }

  template <class D, class = typename D::mark_rules>
  GAOL_MARKED_BODY D integer(const D& x)
  {
    return relational_result<D>(mark_of(x), integer(part(x)));
  }

} // namespace marked
} // namespace gaol_detail

#endif /* GAOL_MARKED_FUNCTIONS_H */
