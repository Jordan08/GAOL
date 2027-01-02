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
  \brief  The functions of the marked intervals (GAOL v5)

  Each computes the bare function on the interval parts, then the mark of the
  result, with the rules of the mark (gaol/core/gaol_marked_interval.h): from
  the marks of the inputs and from what the function finds of itself over the
  interval parts, its domain and the continuity of the point function (Table
  9.1, Table 10.5). The domain and the continuity are tested on the bounds
  compared as bounds (gaol_detail::bound_less()...), which no mode that
  flushes the subnormals to zero changes: the mark is computed outside the
  window of the upward direction, where these modes are in effect.

  Each is written once, for all the marked intervals: a template of gaol_core
  over marked_interval<D, I, M>, which takes a marked interval or a class
  derived from one, and D, one of them, is the type of the result. A type that
  only converts to a marked interval is not taken, and nothing is deduced from
  braces, which leave the call to the bare function, so that sqrt({x}) of a
  decorated x does not compile. The bare functions, of gaol_core too, are
  found for the interval parts by their type.

  Being templates over a base, they have no address that a pointer to a
  function of D takes, and a function template of the program of the same
  name, which takes D as it is, is preferred to them: the choice made on
  2026-12-29 over one declaration per function and per class, which keeps both
  (doc/using.md tells the programs).
*/

#ifndef GAOL_MARKED_FUNCTIONS_H
#define GAOL_MARKED_FUNCTIONS_H

#include <cstdint>

#include "gaol/core/gaol_interval_core.h"
#include "gaol/core/gaol_marked_interval.h"

namespace gaol_detail {

  // What a function finds of itself over the interval parts of its inputs:
  // continuous over them, but not at a bound of one, defined but not
  // continuous, or inputs that leave its domain
  enum class local_property { continuous, jumps_at_bound, discontinuous, outside_domain, no_value };

  // The result r of a function that is p over its inputs, of mark m
  template <class D>
  GAOL_INLINE D property_result(typename D::mark_type m, local_property p, const typename D::interval_type& r)
  {
    if (p == local_property::continuous) {
      return continuous_result<D>(m, r);
    }
    if (p == local_property::jumps_at_bound) {
      return make_marked<D>(r, D::mark_rules::jumps_at_bound(m));
    }
    if (p == local_property::discontinuous) {
      return make_marked<D>(r, D::mark_rules::discontinuous(m));
    }
    if (p == local_property::no_value) {
      return make_marked<D>(r, D::mark_rules::no_value(m));
    }
    return make_marked<D>(r, D::mark_rules::outside_domain(m));
  }

  // p, or no_value where an input is empty: nothing is outside the domain
  GAOL_INLINE local_property or_no_value(local_property p, const gaol_core::interval& x)
  {
    return (p == local_property::outside_domain && x.is_empty()) ? local_property::no_value : p;
  }

  GAOL_INLINE local_property or_no_value(local_property p, const gaol_core::interval& x, const gaol_core::interval& y)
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
  template <class D, class Bare>
  GAOL_INLINE D partial_after_test(typename D::mark_type m, domain_test inside, Bare bare)
  {
    const typename D::interval_type r = bare();
    return partial_result<D>(m, inside, r);
  }

  // Whether the double x is an integer, on its bits, which no flush to zero
  // changes (GAOL v5): +-0, any double of 2^52 or more in magnitude, and those
  // between 1 and 2^52 whose fraction bits below the binary point are zero
  GAOL_INLINE bool integral(double x)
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
  GAOL_INLINE bool jump_at_n(const gaol_core::interval& x, double n)
  {
    return bound_equal(x.left(), n) || bound_equal(x.right(), n);
  }

  GAOL_INLINE bool jump_at_nonzero_n(const gaol_core::interval& x, double n)
  {
    return (bound_bits(n) << 1) != 0 && jump_at_n(x, n);
  }

  GAOL_INLINE bool jump_at_zero(const gaol_core::interval&, double n)
  {
    return (bound_bits(n) << 1) == 0;
  }

  // Whether a bound of x is where the roundings to the nearest integer jump to
  // or from the integer n, n - 1/2 or n + 1/2. In the library, its sums being
  // of the doubles: no inline function of the headers computes with the
  // rounding direction (tests/tools/asm-order/check_inline.py)
  GAOL_PUBLIC bool jump_at_half(const gaol_core::interval& x, double n);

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
  template <class D, bool (*jump)(const gaol_core::interval&, double)>
  GAOL_INLINE D stepwise_result(typename D::mark_type m, const typename D::interval_type& x, const typename D::interval_type& r)
  {
    if (!bound_equal(r.left(), r.right())) {
      return make_marked<D>(r, D::mark_rules::discontinuous(m));
    }
    if (jump(x, r.left())) {
      return make_marked<D>(r, D::mark_rules::jumps_at_bound(m));
    }
    return continuous_result<D>(m, r);
  }

  // The domains several functions share, on the bounds compared as bounds: x
  // holds positive numbers only, numbers above -1 only, or lies in [-1, 1]
  GAOL_INLINE bool dec_positive(const gaol_core::interval& x) { return bound_greater(x.left(), 0.0); }
  GAOL_INLINE bool dec_above_minus_one(const gaol_core::interval& x) { return bound_greater(x.left(), -1.0); }
  GAOL_INLINE bool dec_within_unit(const gaol_core::interval& x)
  {
    return bound_greater_equal(x.left(), -1.0) && bound_less_equal(x.right(), 1.0);
  }

  // x^e, pown of Table 9.1: defined everywhere for e >= 0, where x does not
  // hold 0 for e < 0
  GAOL_INLINE local_property pown_property(const gaol_core::interval& x, long long e)
  {
    return (e >= 0 || dec_without_zero(x)) ? local_property::continuous : local_property::outside_domain;
  }

  // Whether x and y lie in the domain of the pow of Table 9.1, defined for
  // x > 0, and for x = 0 where y > 0, and continuous there (footnote c)
  GAOL_INLINE bool standard_pow_inside(const gaol_core::interval& x, const gaol_core::interval& y)
  {
    return bound_greater(x.left(), 0.0) || (bound_greater_equal(x.left(), 0.0) && bound_greater(y.left(), 0.0));
  }

  /*
    What h(x, n) is over x for the point integer exponent n, h being GAOL's
    pow below: what the integer power x^n is, but where n = 0 and x holds 0,
    where h is not continuous at (0, 0), though its restriction to x by n = 0
    is (h(x, 0) = 1): as for ceil([1.1, 2])
  */
  GAOL_INLINE local_property hybrid_integer_property(const gaol_core::interval& x, double n)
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
  GAOL_INLINE local_property hybrid_property(const gaol_core::interval& a, const gaol_core::interval& b)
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
  GAOL_INLINE local_property atan2_property(const gaol_core::interval& y, const gaol_core::interval& x)
  {
    if (y.set_contains(0.0) && x.set_contains(0.0)) {
      return local_property::outside_domain;
    }
    if (y.set_contains(0.0) && bound_less(x.left(), 0.0)) {
      return bound_less(y.left(), 0.0) ? local_property::discontinuous : local_property::jumps_at_bound;
    }
    return local_property::continuous;
  }

} // namespace gaol_detail

namespace gaol_core {

  /*
    The functions of Table 9.1 and of Table 10.5 that GAOL has, under GAOL's
    names (GAOL v5): the interval part is the result of the bare function, the
    mark what the rules of the mark say (for a decoration, the min rule of 11.6
    with the strongest local decoration, 12.12.2)
  */

  template <class D, class I, class M>
  GAOL_NODISCARD GAOL_MARKED_BODY D inverse(const marked_interval<D, I, M>& x)
  {
    const I& a = gaol_detail::part(x);
    return gaol_detail::partial_after_test<D>(gaol_detail::mark_of(x), gaol_detail::inside_or_no_value(gaol_detail::dec_without_zero(a), a),
                                              [&] { return inverse(a); });
  }

  template <class D, class I, class M>
  GAOL_NODISCARD GAOL_MARKED_BODY D sqr(const marked_interval<D, I, M>& x)
  {
    return gaol_detail::continuous_result<D>(gaol_detail::mark_of(x), sqr(gaol_detail::part(x)));
  }

  template <class D, class I, class M>
  GAOL_NODISCARD GAOL_MARKED_BODY D sqrt(const marked_interval<D, I, M>& x)
  {
    const I& a = gaol_detail::part(x);
    return gaol_detail::partial_after_test<D>(gaol_detail::mark_of(x), gaol_detail::inside_or_no_value(gaol_detail::bound_greater_equal(a.left(), 0.0), a),
                                              [&] { return sqrt(a); });
  }

  template <class D, class I, class M>
  GAOL_NODISCARD GAOL_MARKED_BODY D fma(const marked_interval<D, I, M>& x, const marked_interval<D, I, M>& y,
                                        const marked_interval<D, I, M>& z)
  {
    const typename M::type m = M::join(M::join(gaol_detail::mark_of(x), gaol_detail::mark_of(y)), gaol_detail::mark_of(z));
    return gaol_detail::continuous_result<D>(m, fma(gaol_detail::part(x), gaol_detail::part(y), gaol_detail::part(z)));
  }

  //! x^e, pown of Table 9.1
  template <class D, class I, class M>
  GAOL_NODISCARD GAOL_MARKED_BODY D gaol_pown_ll(const marked_interval<D, I, M>& x, long long e)
  {
    const I& a = gaol_detail::part(x);
    const gaol_detail::local_property p = gaol_detail::or_no_value(gaol_detail::pown_property(a, e), a);
    return gaol_detail::property_result<D>(gaol_detail::mark_of(x), p, gaol_pown_ll(a, e));
  }

  //! pow of Table 9.1, gaol_ieee1788::pow() (pow_standard())
  template <class D, class I, class M>
  GAOL_NODISCARD GAOL_MARKED_BODY D pow_standard(const marked_interval<D, I, M>& x, const marked_interval<D, I, M>& y)
  {
    const I& a = gaol_detail::part(x);
    const I& b = gaol_detail::part(y);
    return gaol_detail::partial_after_test<D>(M::join(gaol_detail::mark_of(x), gaol_detail::mark_of(y)),
                                              gaol_detail::inside_or_no_value(gaol_detail::standard_pow_inside(a, b), a, b),
                                              [&] { return pow_standard(a, b); });
  }

  /*!
    GAOL's pow, gaol::pow(x, y): marked as the function it computes, the
    integer power for a point integer y, the standard pow otherwise, where
    x = 0 and y = 0 has the value 1 of the integer power, so that pow over
    [0, 1] x [0, 1] is defined but not continuous: def (GAOL v5)
  */
  template <class D, class I, class M>
  GAOL_NODISCARD GAOL_MARKED_BODY D gaol_pow_hybrid(const marked_interval<D, I, M>& x, const marked_interval<D, I, M>& y)
  {
    const I& a = gaol_detail::part(x);
    const I& b = gaol_detail::part(y);
    const gaol_detail::local_property p = gaol_detail::or_no_value(gaol_detail::hybrid_property(a, b), a, b);
    return gaol_detail::property_result<D>(M::join(gaol_detail::mark_of(x), gaol_detail::mark_of(y)), p,
                                           gaol_pow_hybrid(a, b));
  }

  //! gaol::pow(x, p) of a double p: the integer power for an integer p, the standard pow otherwise
  template <class D, class I, class M>
  GAOL_NODISCARD GAOL_MARKED_BODY D gaol_pow_real(const marked_interval<D, I, M>& x, double p)
  {
    if (!gaol_detail::dec_parameter(p)) {
      return gaol_detail::no_number_result<D>();
    }
    const I& a = gaol_detail::part(x);
    const gaol_detail::local_property q = gaol_detail::integral(p) ? gaol_detail::hybrid_integer_property(a, p)
      : (gaol_detail::standard_pow_inside(a, I(p, gaol_detail::silent)) ? gaol_detail::local_property::continuous
                                                                         : gaol_detail::local_property::outside_domain);
    return gaol_detail::property_result<D>(gaol_detail::mark_of(x), gaol_detail::or_no_value(q, a), gaol_pow_real(a, p));
  }

  /*
    rootn of Table 10.5, for an integer q of any type: defined everywhere for
    an odd q > 0, on [0, +oo] for an even one, where x does not hold 0 for an
    odd q < 0, on (0, +oo] for an even one; nth_root(x, 0) has no value, as
    GAOL's nth_root(x, 0) is empty
  */
  template <class D, class I, class M, class T, gaol_detail::if_integer<T> = 0>
  GAOL_NODISCARD GAOL_MARKED_BODY D nth_root(const marked_interval<D, I, M>& x, T q)
  {
    const I& a = gaol_detail::part(x);
    const typename M::type m = gaol_detail::mark_of(x);
    if (q == 0) {
      // The empty set, by the bare function, which checks its operand
      return M::invalid(m) ? gaol_detail::make_marked<D>(I::emptyset(), m)
                           : gaol_detail::make_marked<D>(nth_root(a, q), a.is_empty() ? M::no_value(m) : M::outside_domain(m));
    }
    const bool odd = (q % 2) != 0;
    const bool inside = !gaol_detail::integer_is_negative(q) ? (odd || gaol_detail::bound_greater_equal(a.left(), 0.0))
                        : (odd ? gaol_detail::dec_without_zero(a) : gaol_detail::dec_positive(a));
    const I r = nth_root(a, q);
    return gaol_detail::partial_result<D>(m, gaol_detail::inside_or_no_value(inside, a), r);
  }

  template <class D, class I, class M, class T, gaol_detail::if_unscoped_enum<T> = 0>
  GAOL_NODISCARD GAOL_MARKED_BODY D nth_root(const marked_interval<D, I, M>& x, T q)
  { return nth_root(x, +static_cast<typename std::underlying_type<T>::type>(q)); }

  // The exponentials, defined and continuous everywhere
  template <class D, class I, class M>
  GAOL_NODISCARD GAOL_MARKED_BODY D exp(const marked_interval<D, I, M>& x)
  {
    return gaol_detail::continuous_result<D>(gaol_detail::mark_of(x), exp(gaol_detail::part(x)));
  }

  template <class D, class I, class M>
  GAOL_NODISCARD GAOL_MARKED_BODY D exp2(const marked_interval<D, I, M>& x)
  {
    return gaol_detail::continuous_result<D>(gaol_detail::mark_of(x), exp2(gaol_detail::part(x)));
  }

  template <class D, class I, class M>
  GAOL_NODISCARD GAOL_MARKED_BODY D exp10(const marked_interval<D, I, M>& x)
  {
    return gaol_detail::continuous_result<D>(gaol_detail::mark_of(x), exp10(gaol_detail::part(x)));
  }

  template <class D, class I, class M>
  GAOL_NODISCARD GAOL_MARKED_BODY D expm1(const marked_interval<D, I, M>& x)
  {
    return gaol_detail::continuous_result<D>(gaol_detail::mark_of(x), expm1(gaol_detail::part(x)));
  }

  template <class D, class I, class M>
  GAOL_NODISCARD GAOL_MARKED_BODY D exp2m1(const marked_interval<D, I, M>& x)
  {
    return gaol_detail::continuous_result<D>(gaol_detail::mark_of(x), exp2m1(gaol_detail::part(x)));
  }

  template <class D, class I, class M>
  GAOL_NODISCARD GAOL_MARKED_BODY D exp10m1(const marked_interval<D, I, M>& x)
  {
    return gaol_detail::continuous_result<D>(gaol_detail::mark_of(x), exp10m1(gaol_detail::part(x)));
  }

  // The logarithms, defined for x > 0, and for x > -1 those of 1 + x
  template <class D, class I, class M>
  GAOL_NODISCARD GAOL_MARKED_BODY D log(const marked_interval<D, I, M>& x)
  {
    const I& a = gaol_detail::part(x);
    return gaol_detail::partial_after_test<D>(gaol_detail::mark_of(x), gaol_detail::inside_or_no_value(gaol_detail::dec_positive(a), a), [&] { return log(a); });
  }

  template <class D, class I, class M>
  GAOL_NODISCARD GAOL_MARKED_BODY D log2(const marked_interval<D, I, M>& x)
  {
    const I& a = gaol_detail::part(x);
    return gaol_detail::partial_after_test<D>(gaol_detail::mark_of(x), gaol_detail::inside_or_no_value(gaol_detail::dec_positive(a), a), [&] { return log2(a); });
  }

  template <class D, class I, class M>
  GAOL_NODISCARD GAOL_MARKED_BODY D log10(const marked_interval<D, I, M>& x)
  {
    const I& a = gaol_detail::part(x);
    return gaol_detail::partial_after_test<D>(gaol_detail::mark_of(x), gaol_detail::inside_or_no_value(gaol_detail::dec_positive(a), a), [&] { return log10(a); });
  }

  template <class D, class I, class M>
  GAOL_NODISCARD GAOL_MARKED_BODY D log1p(const marked_interval<D, I, M>& x)
  {
    const I& a = gaol_detail::part(x);
    return gaol_detail::partial_after_test<D>(gaol_detail::mark_of(x), gaol_detail::inside_or_no_value(gaol_detail::dec_above_minus_one(a), a),
                                              [&] { return log1p(a); });
  }

  template <class D, class I, class M>
  GAOL_NODISCARD GAOL_MARKED_BODY D log2p1(const marked_interval<D, I, M>& x)
  {
    const I& a = gaol_detail::part(x);
    return gaol_detail::partial_after_test<D>(gaol_detail::mark_of(x), gaol_detail::inside_or_no_value(gaol_detail::dec_above_minus_one(a), a),
                                              [&] { return log2p1(a); });
  }

  template <class D, class I, class M>
  GAOL_NODISCARD GAOL_MARKED_BODY D log10p1(const marked_interval<D, I, M>& x)
  {
    const I& a = gaol_detail::part(x);
    return gaol_detail::partial_after_test<D>(gaol_detail::mark_of(x), gaol_detail::inside_or_no_value(gaol_detail::dec_above_minus_one(a), a),
                                              [&] { return log10p1(a); });
  }

  // (1 + x)^y - 1, defined for x > -1, and for x = -1 where y > 0 (Table 10.5)
  template <class D, class I, class M>
  GAOL_NODISCARD GAOL_MARKED_BODY D compoundm1(const marked_interval<D, I, M>& x, const marked_interval<D, I, M>& y)
  {
    const I& a = gaol_detail::part(x);
    const I& b = gaol_detail::part(y);
    const bool inside = gaol_detail::dec_above_minus_one(a)
      || (gaol_detail::bound_greater_equal(a.left(), -1.0) && gaol_detail::bound_greater(b.left(), 0.0));
    return gaol_detail::partial_after_test<D>(M::join(gaol_detail::mark_of(x), gaol_detail::mark_of(y)),
                                              gaol_detail::inside_or_no_value(inside, a, b), [&] { return compoundm1(a, b); });
  }

  template <class D, class I, class M>
  GAOL_NODISCARD GAOL_MARKED_BODY D sin(const marked_interval<D, I, M>& x)
  {
    return gaol_detail::continuous_result<D>(gaol_detail::mark_of(x), sin(gaol_detail::part(x)));
  }

  template <class D, class I, class M>
  GAOL_NODISCARD GAOL_MARKED_BODY D cos(const marked_interval<D, I, M>& x)
  {
    return gaol_detail::continuous_result<D>(gaol_detail::mark_of(x), cos(gaol_detail::part(x)));
  }

  template <class D, class I, class M>
  GAOL_NODISCARD GAOL_MARKED_BODY D atan(const marked_interval<D, I, M>& x)
  {
    return gaol_detail::continuous_result<D>(gaol_detail::mark_of(x), atan(gaol_detail::part(x)));
  }

  template <class D, class I, class M>
  GAOL_NODISCARD GAOL_MARKED_BODY D sinpi(const marked_interval<D, I, M>& x)
  {
    return gaol_detail::continuous_result<D>(gaol_detail::mark_of(x), sinpi(gaol_detail::part(x)));
  }

  template <class D, class I, class M>
  GAOL_NODISCARD GAOL_MARKED_BODY D cospi(const marked_interval<D, I, M>& x)
  {
    return gaol_detail::continuous_result<D>(gaol_detail::mark_of(x), cospi(gaol_detail::part(x)));
  }

  template <class D, class I, class M>
  GAOL_NODISCARD GAOL_MARKED_BODY D atanpi(const marked_interval<D, I, M>& x)
  {
    return gaol_detail::continuous_result<D>(gaol_detail::mark_of(x), atanpi(gaol_detail::part(x)));
  }

  /*
    The tangents, defined but at the poles: GAOL's tan() and tanpi() return a
    bounded nonempty interval for a nonempty x if and only if x lies inside
    the domain (an x that holds a pole and more gives [-oo, +oo], the tangent
    of a double next to a pole is far from overflowing, and tanpi() of a
    point half-integer, a pole, is empty; no double is a pole of tan()), so
    that the result tells it
  */
  template <class D, class I, class M>
  GAOL_NODISCARD GAOL_MARKED_BODY D tan(const marked_interval<D, I, M>& x)
  {
    const I& a = gaol_detail::part(x);
    const I r = tan(a);
    return gaol_detail::partial_result<D>(gaol_detail::mark_of(x),
                                          gaol_detail::inside_or_no_value(!r.is_empty() && !gaol_detail::dec_unbounded(r), a), r);
  }

  template <class D, class I, class M>
  GAOL_NODISCARD GAOL_MARKED_BODY D tanpi(const marked_interval<D, I, M>& x)
  {
    const I& a = gaol_detail::part(x);
    const I r = tanpi(a);
    return gaol_detail::partial_result<D>(gaol_detail::mark_of(x),
                                          gaol_detail::inside_or_no_value(!r.is_empty() && !gaol_detail::dec_unbounded(r), a), r);
  }

  // The inverse sines and cosines, defined on [-1, 1]
  template <class D, class I, class M>
  GAOL_NODISCARD GAOL_MARKED_BODY D asin(const marked_interval<D, I, M>& x)
  {
    const I& a = gaol_detail::part(x);
    return gaol_detail::partial_after_test<D>(gaol_detail::mark_of(x), gaol_detail::inside_or_no_value(gaol_detail::dec_within_unit(a), a),
                                              [&] { return asin(a); });
  }

  template <class D, class I, class M>
  GAOL_NODISCARD GAOL_MARKED_BODY D acos(const marked_interval<D, I, M>& x)
  {
    const I& a = gaol_detail::part(x);
    return gaol_detail::partial_after_test<D>(gaol_detail::mark_of(x), gaol_detail::inside_or_no_value(gaol_detail::dec_within_unit(a), a),
                                              [&] { return acos(a); });
  }

  template <class D, class I, class M>
  GAOL_NODISCARD GAOL_MARKED_BODY D asinpi(const marked_interval<D, I, M>& x)
  {
    const I& a = gaol_detail::part(x);
    return gaol_detail::partial_after_test<D>(gaol_detail::mark_of(x), gaol_detail::inside_or_no_value(gaol_detail::dec_within_unit(a), a),
                                              [&] { return asinpi(a); });
  }

  template <class D, class I, class M>
  GAOL_NODISCARD GAOL_MARKED_BODY D acospi(const marked_interval<D, I, M>& x)
  {
    const I& a = gaol_detail::part(x);
    return gaol_detail::partial_after_test<D>(gaol_detail::mark_of(x), gaol_detail::inside_or_no_value(gaol_detail::dec_within_unit(a), a),
                                              [&] { return acospi(a); });
  }

  template <class D, class I, class M>
  GAOL_NODISCARD GAOL_MARKED_BODY D atan2(const marked_interval<D, I, M>& y, const marked_interval<D, I, M>& x)
  {
    const I& b = gaol_detail::part(y);
    const I& a = gaol_detail::part(x);
    const I r = atan2(b, a);
    return gaol_detail::property_result<D>(M::join(gaol_detail::mark_of(y), gaol_detail::mark_of(x)),
                                           gaol_detail::or_no_value(gaol_detail::atan2_property(b, a), b, a), r);
  }

  template <class D, class I, class M>
  GAOL_NODISCARD GAOL_MARKED_BODY D atan2pi(const marked_interval<D, I, M>& y, const marked_interval<D, I, M>& x)
  {
    const I& b = gaol_detail::part(y);
    const I& a = gaol_detail::part(x);
    const I r = atan2pi(b, a);
    return gaol_detail::property_result<D>(M::join(gaol_detail::mark_of(y), gaol_detail::mark_of(x)),
                                           gaol_detail::or_no_value(gaol_detail::atan2_property(b, a), b, a), r);
  }

  template <class D, class I, class M>
  GAOL_NODISCARD GAOL_MARKED_BODY D sinh(const marked_interval<D, I, M>& x)
  {
    return gaol_detail::continuous_result<D>(gaol_detail::mark_of(x), sinh(gaol_detail::part(x)));
  }

  template <class D, class I, class M>
  GAOL_NODISCARD GAOL_MARKED_BODY D cosh(const marked_interval<D, I, M>& x)
  {
    return gaol_detail::continuous_result<D>(gaol_detail::mark_of(x), cosh(gaol_detail::part(x)));
  }

  template <class D, class I, class M>
  GAOL_NODISCARD GAOL_MARKED_BODY D tanh(const marked_interval<D, I, M>& x)
  {
    return gaol_detail::continuous_result<D>(gaol_detail::mark_of(x), tanh(gaol_detail::part(x)));
  }

  template <class D, class I, class M>
  GAOL_NODISCARD GAOL_MARKED_BODY D asinh(const marked_interval<D, I, M>& x)
  {
    return gaol_detail::continuous_result<D>(gaol_detail::mark_of(x), asinh(gaol_detail::part(x)));
  }

  template <class D, class I, class M>
  GAOL_NODISCARD GAOL_MARKED_BODY D acosh(const marked_interval<D, I, M>& x)
  {
    const I& a = gaol_detail::part(x);
    return gaol_detail::partial_after_test<D>(gaol_detail::mark_of(x), gaol_detail::inside_or_no_value(gaol_detail::bound_greater_equal(a.left(), 1.0), a),
                                              [&] { return acosh(a); });
  }

  template <class D, class I, class M>
  GAOL_NODISCARD GAOL_MARKED_BODY D atanh(const marked_interval<D, I, M>& x)
  {
    const I& a = gaol_detail::part(x);
    const bool inside = gaol_detail::dec_above_minus_one(a) && gaol_detail::bound_less(a.right(), 1.0);
    return gaol_detail::partial_after_test<D>(gaol_detail::mark_of(x), gaol_detail::inside_or_no_value(inside, a), [&] { return atanh(a); });
  }

  template <class D, class I, class M>
  GAOL_NODISCARD GAOL_MARKED_BODY D sign(const marked_interval<D, I, M>& x)
  {
    const I& a = gaol_detail::part(x);
    return gaol_detail::stepwise_result<D, gaol_detail::jump_at_zero>(gaol_detail::mark_of(x), a, sign(a));
  }

  template <class D, class I, class M>
  GAOL_NODISCARD GAOL_MARKED_BODY D ceil(const marked_interval<D, I, M>& x)
  {
    const I& a = gaol_detail::part(x);
    return gaol_detail::stepwise_result<D, gaol_detail::jump_at_n>(gaol_detail::mark_of(x), a, ceil(a));
  }

  template <class D, class I, class M>
  GAOL_NODISCARD GAOL_MARKED_BODY D floor(const marked_interval<D, I, M>& x)
  {
    const I& a = gaol_detail::part(x);
    return gaol_detail::stepwise_result<D, gaol_detail::jump_at_n>(gaol_detail::mark_of(x), a, floor(a));
  }

  template <class D, class I, class M>
  GAOL_NODISCARD GAOL_MARKED_BODY D trunc(const marked_interval<D, I, M>& x)
  {
    const I& a = gaol_detail::part(x);
    return gaol_detail::stepwise_result<D, gaol_detail::jump_at_nonzero_n>(gaol_detail::mark_of(x), a, trunc(a));
  }

  template <class D, class I, class M>
  GAOL_NODISCARD GAOL_MARKED_BODY D round_ties_to_even(const marked_interval<D, I, M>& x)
  {
    const I& a = gaol_detail::part(x);
    return gaol_detail::stepwise_result<D, gaol_detail::jump_at_half>(gaol_detail::mark_of(x), a, round_ties_to_even(a));
  }

  template <class D, class I, class M>
  GAOL_NODISCARD GAOL_MARKED_BODY D round_ties_to_away(const marked_interval<D, I, M>& x)
  {
    const I& a = gaol_detail::part(x);
    return gaol_detail::stepwise_result<D, gaol_detail::jump_at_half>(gaol_detail::mark_of(x), a, round_ties_to_away(a));
  }

  template <class D, class I, class M>
  GAOL_NODISCARD GAOL_MARKED_BODY D abs(const marked_interval<D, I, M>& x)
  {
    return gaol_detail::continuous_result<D>(gaol_detail::mark_of(x), abs(gaol_detail::part(x)));
  }

  /*
    min() and max(): the calls that name gaol::min() or gaol_core::min(); an
    unqualified min() takes the friend of marked_interval, of the same result
  */
  template <class D, class I, class M>
  GAOL_NODISCARD GAOL_MARKED_BODY D min(const marked_interval<D, I, M>& x, const marked_interval<D, I, M>& y)
  {
    return gaol_detail::marked::minimum(static_cast<const D&>(x), static_cast<const D&>(y));
  }

  template <class D, class I, class M>
  GAOL_NODISCARD GAOL_MARKED_BODY D max(const marked_interval<D, I, M>& x, const marked_interval<D, I, M>& y)
  {
    return gaol_detail::marked::maximum(static_cast<const D&>(x), static_cast<const D&>(y));
  }

  template <class D, class I, class M>
  GAOL_NODISCARD GAOL_MARKED_BODY D hypot(const marked_interval<D, I, M>& x, const marked_interval<D, I, M>& y)
  {
    return gaol_detail::continuous_result<D>(M::join(gaol_detail::mark_of(x), gaol_detail::mark_of(y)),
                                             hypot(gaol_detail::part(x), gaol_detail::part(y)));
  }

  template <class D, class I, class M>
  GAOL_NODISCARD GAOL_MARKED_BODY D rsqrt(const marked_interval<D, I, M>& x)
  {
    const I& a = gaol_detail::part(x);
    return gaol_detail::partial_after_test<D>(gaol_detail::mark_of(x), gaol_detail::inside_or_no_value(gaol_detail::dec_positive(a), a), [&] { return rsqrt(a); });
  }

  template <class D, class I, class M>
  GAOL_NODISCARD GAOL_MARKED_BODY D erf(const marked_interval<D, I, M>& x)
  {
    return gaol_detail::continuous_result<D>(gaol_detail::mark_of(x), erf(gaol_detail::part(x)));
  }

  template <class D, class I, class M>
  GAOL_NODISCARD GAOL_MARKED_BODY D erfc(const marked_interval<D, I, M>& x)
  {
    return gaol_detail::continuous_result<D>(gaol_detail::mark_of(x), erfc(gaol_detail::part(x)));
  }

  /*
    The operations that are not interval extensions of point functions,
    decorated trv (11.7.1), NaI for a NaI input: cancel_minus(),
    cancel_plus() and integer(). The intersection, the union and the
    relational division % of GAOL are operators, friends of marked_interval
  */
  template <class D, class I, class M>
  GAOL_NODISCARD GAOL_MARKED_BODY D cancel_minus(const marked_interval<D, I, M>& x, const marked_interval<D, I, M>& y)
  {
    return gaol_detail::marked::relational_result<D>(M::join(gaol_detail::mark_of(x), gaol_detail::mark_of(y)),
                                                     cancel_minus(gaol_detail::part(x), gaol_detail::part(y)));
  }

  template <class D, class I, class M>
  GAOL_NODISCARD GAOL_MARKED_BODY D cancel_plus(const marked_interval<D, I, M>& x, const marked_interval<D, I, M>& y)
  {
    return gaol_detail::marked::relational_result<D>(M::join(gaol_detail::mark_of(x), gaol_detail::mark_of(y)),
                                                     cancel_plus(gaol_detail::part(x), gaol_detail::part(y)));
  }

  template <class D, class I, class M>
  GAOL_NODISCARD GAOL_MARKED_BODY D integer(const marked_interval<D, I, M>& x)
  {
    return gaol_detail::marked::relational_result<D>(gaol_detail::mark_of(x), integer(gaol_detail::part(x)));
  }

} // namespace gaol_core

#endif /* GAOL_MARKED_FUNCTIONS_H */
