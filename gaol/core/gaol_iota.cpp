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
  \file   gaol_iota.cpp
  \brief  The operations of the total intervals that are not in the header
  (GAOL v5)

  The functions are those of the marked intervals
  (gaol/core/gaol_marked_functions.h), with the rules of the flag iota
  (gaol_detail::iota_mark). Here are the operators with a double and == and !=.
*/

#include "gaol/gaol_interval.h"
#include "gaol/core/gaol_marked_functions.h"

namespace {

  using gaol_core::interval;
  using gaol_core::iota_interval;
  using gaol_detail::bound_bits;
  using gaol_detail::dec_without_zero;
  using gaol_detail::inside_or_no_value;
  using gaol_detail::make_marked;
  using gaol_detail::mark_of;
  using gaol_detail::part;

  // A function defined everywhere over x, of result r
  iota_interval continuous(const iota_interval& x, const interval& r)
  {
    return make_marked<iota_interval>(r, mark_of(x));
  }

} // namespace

namespace gaol_core {

  iota_interval operator+(const iota_interval& x, double d)
  {
    return gaol_detail::dec_parameter(d) ? continuous(x, part(x) + d) : iota_interval::only_iota();
  }

  iota_interval operator+(double d, const iota_interval& x)
  {
    return x + d;
  }

  iota_interval operator-(const iota_interval& x, double d)
  {
    return gaol_detail::dec_parameter(d) ? continuous(x, part(x) - d) : iota_interval::only_iota();
  }

  iota_interval operator-(double d, const iota_interval& x)
  {
    return gaol_detail::dec_parameter(d) ? continuous(x, d - part(x)) : iota_interval::only_iota();
  }

  iota_interval operator*(const iota_interval& x, double d)
  {
    return gaol_detail::dec_parameter(d) ? continuous(x, part(x) * d) : iota_interval::only_iota();
  }

  iota_interval operator*(double d, const iota_interval& x)
  {
    return x * d;
  }

  iota_interval operator/(const iota_interval& x, double d)
  {
    if (!gaol_detail::dec_parameter(d)) {
      return iota_interval::only_iota();
    }
    if ((bound_bits(d) << 1) == 0) {
      // x / 0: no value; the empty set by the bare quotient, which checks its operand
      return make_marked<iota_interval>(part(x) / d, mark_of(x) || !part(x).is_empty());
    }
    return continuous(x, part(x) / d);
  }

  iota_interval operator/(double d, const iota_interval& x)
  {
    if (!gaol_detail::dec_parameter(d)) {
      return iota_interval::only_iota();
    }
    return gaol_detail::partial_result<iota_interval>(mark_of(x), inside_or_no_value(dec_without_zero(part(x)), part(x)),
                                                      d / part(x));
  }

  iota_interval operator&(const iota_interval& x, const iota_interval& y)
  {
    return gaol_detail::marked::intersection(x, y);
  }

  iota_interval operator|(const iota_interval& x, const iota_interval& y)
  {
    return gaol_detail::marked::hull(x, y);
  }

  iota_interval operator%(const iota_interval& x, const iota_interval& y)
  {
    return gaol_detail::marked::relational_division(x, y);
  }

  bool operator==(const iota_interval& x, const iota_interval& y)
  {
    return part(x).set_eq(part(y)) && x.has_iota() == y.has_iota();
  }

  bool operator!=(const iota_interval& x, const iota_interval& y)
  {
    return !(x == y);
  }

} // namespace gaol_core

// The functions that the templates of gaol/core/gaol_iota.h call
namespace gaol_detail {
namespace total {

#define GAOL_TOTAL(name) \
  iota_interval name(const iota_interval& x) { return marked::name(x); }
#define GAOL_TOTAL_2(name) \
  iota_interval name(const iota_interval& x, const iota_interval& y) { return marked::name(x, y); }

  GAOL_TOTAL(inverse)
  GAOL_TOTAL(sqr)
  GAOL_TOTAL(sqrt)
  GAOL_TOTAL(exp)
  GAOL_TOTAL(exp2)
  GAOL_TOTAL(exp10)
  GAOL_TOTAL(expm1)
  GAOL_TOTAL(exp2m1)
  GAOL_TOTAL(exp10m1)
  GAOL_TOTAL(log)
  GAOL_TOTAL(log2)
  GAOL_TOTAL(log10)
  GAOL_TOTAL(log1p)
  GAOL_TOTAL(log2p1)
  GAOL_TOTAL(log10p1)
  GAOL_TOTAL(sin)
  GAOL_TOTAL(cos)
  GAOL_TOTAL(tan)
  GAOL_TOTAL(asin)
  GAOL_TOTAL(acos)
  GAOL_TOTAL(atan)
  GAOL_TOTAL(sinpi)
  GAOL_TOTAL(cospi)
  GAOL_TOTAL(tanpi)
  GAOL_TOTAL(asinpi)
  GAOL_TOTAL(acospi)
  GAOL_TOTAL(atanpi)
  GAOL_TOTAL(sinh)
  GAOL_TOTAL(cosh)
  GAOL_TOTAL(tanh)
  GAOL_TOTAL(asinh)
  GAOL_TOTAL(acosh)
  GAOL_TOTAL(atanh)
  GAOL_TOTAL(sign)
  GAOL_TOTAL(ceil)
  GAOL_TOTAL(floor)
  GAOL_TOTAL(trunc)
  GAOL_TOTAL(round_ties_to_even)
  GAOL_TOTAL(round_ties_to_away)
  GAOL_TOTAL(abs)
  GAOL_TOTAL(rsqrt)
  GAOL_TOTAL(erf)
  GAOL_TOTAL(erfc)
  GAOL_TOTAL(integer)

  GAOL_TOTAL_2(pow_standard)
  GAOL_TOTAL_2(gaol_pow_hybrid)
  GAOL_TOTAL_2(compoundm1)
  GAOL_TOTAL_2(atan2)
  GAOL_TOTAL_2(atan2pi)
  GAOL_TOTAL_2(min)
  GAOL_TOTAL_2(max)
  GAOL_TOTAL_2(hypot)
  GAOL_TOTAL_2(cancel_minus)
  GAOL_TOTAL_2(cancel_plus)

#undef GAOL_TOTAL
#undef GAOL_TOTAL_2

  iota_interval fma(const iota_interval& x, const iota_interval& y, const iota_interval& z)
  {
    return marked::fma(x, y, z);
  }

  iota_interval gaol_pown_ll(const iota_interval& x, long long e)
  {
    return marked::gaol_pown_ll(x, e);
  }

  iota_interval gaol_pow_real(const iota_interval& x, double p)
  {
    return dec_parameter(p) ? marked::gaol_pow_real(x, p) : iota_interval::only_iota();
  }

} // namespace total
} // namespace gaol_detail
