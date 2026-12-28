/*-*-C++-*------------------------------------------------------------------
 * GAOL -- not Just Another Interval Library
 *--------------------------------------------------------------------------
 * Copyright (c) 2026 ENSTA, France
 *
 * By: Jordan NININ (created 2026-12-23)
 *--------------------------------------------------------------------------
 * GAOL is a software distributed WITHOUT ANY WARRANTY. Read the associated
 * COPYING.LIB file for information.
 *--------------------------------------------------------------------------*/

/*!
  \file   gaol_decorated.cpp
  \brief  The decorated operations of IEEE 1788-2015 that are not in the
  header (GAOL v5)

  The functions are those of the marked intervals
  (gaol/core/gaol_marked_functions.h), with the rules of the decorations
  (gaol_detail::decoration_mark): the min rule of 11.6 over the decorations of the
  inputs and the strongest local decoration. Here are what is of the
  decorations alone: the constructors, setDec, the operators with a double,
  whose value that is no finite number gives NaI, and == and !=.
*/

#include <ostream>

#include "gaol/gaol_interval.h"
#include "gaol/core/gaol_decorated.h"
#include "gaol/core/gaol_marked_functions.h"
#include "gaol/parser/gaol_parser.h"

namespace gaol_detail {

  void signal_interval_part_of_nai()
  {
    signal_exception(gaol_core::interval_exception::IntvlPartOfNaI);
  }

  const char* decoration_name(gaol_core::decoration d)
  {
    switch (d) {
    case gaol_core::decoration::com: return "com";
    case gaol_core::decoration::dac: return "dac";
    case gaol_core::decoration::def: return "def";
    case gaol_core::decoration::trv: return "trv";
    case gaol_core::decoration::ill: break;
    }
    return "ill";
  }

  std::string decoration_suffix(gaol_core::decoration d)
  {
    return std::string("_") + decoration_name(d);
  }

} // namespace gaol_detail

namespace {

  using gaol_core::decoration;
  using gaol_core::decorated_interval;
  using gaol_core::interval;
  using gaol_detail::bound_bits;
  using gaol_detail::dec_min;
  using gaol_detail::dec_without_zero;
  using gaol_detail::inside_or_no_value;
  using gaol_detail::mark_of;
  using gaol_detail::make_decorated;
  using gaol_detail::part;
  using gaol_detail::marked::partial_after_test;

  // A function defined and continuous everywhere, of result r
  decorated_interval continuous(decoration d, const interval& r)
  {
    return gaol_detail::continuous_result<decorated_interval>(d, r);
  }

} // namespace

namespace gaol_core {

  std::ostream& operator<<(std::ostream& os, decoration d)
  {
    return os << gaol_detail::decoration_name(d);
  }

  decorated_interval::decorated_interval(double l, double u)
    : marked_interval(interval::emptyset(), decoration::ill)
  {
    if (gaol_detail::valid_bounds(l, u)) {
      *this = new_dec(interval(l, u, gaol_detail::silent));
    } else {
      gaol_detail::signal_exception(interval_exception::UndefinedOperation);
    }
  }

  decorated_interval::decorated_interval(double d)
    : marked_interval(interval::emptyset(), decoration::ill)
  {
    if (gaol_detail::dec_parameter(d)) {
      *this = make_decorated(interval(d, gaol_detail::silent), decoration::com);
    } else {
      gaol_detail::signal_exception(interval_exception::UndefinedOperation);
    }
  }

  // The operators with a double, an exact parameter [d]_com
  decorated_interval operator+(const decorated_interval& x, double d)
  {
    return gaol_detail::dec_parameter(d) ? continuous(mark_of(x), part(x) + d) : nai();
  }

  decorated_interval operator+(double d, const decorated_interval& x)
  {
    return x + d;
  }

  decorated_interval operator-(const decorated_interval& x, double d)
  {
    return gaol_detail::dec_parameter(d) ? continuous(mark_of(x), part(x) - d) : nai();
  }

  decorated_interval operator-(double d, const decorated_interval& x)
  {
    return gaol_detail::dec_parameter(d) ? continuous(mark_of(x), d - part(x)) : nai();
  }

  decorated_interval operator*(const decorated_interval& x, double d)
  {
    return gaol_detail::dec_parameter(d) ? continuous(mark_of(x), part(x) * d) : nai();
  }

  decorated_interval operator*(double d, const decorated_interval& x)
  {
    return x * d;
  }

  decorated_interval operator/(const decorated_interval& x, double d)
  {
    if (!gaol_detail::dec_parameter(d) || x.is_nai()) {
      return nai();
    }
    if ((bound_bits(d) << 1) == 0) {
      // x / 0: no value at all (GAOL v5), the empty set by the bare quotient,
      // which checks its operand; iota but for an empty x
      const decoration m = mark_of(x);
      return make_decorated(part(x) / d, part(x).is_empty() ? gaol_detail::decoration_mark::no_value(m)
                                                           : gaol_detail::decoration_mark::outside_domain(m));
    }
    return continuous(mark_of(x), part(x) / d);
  }

  decorated_interval operator/(double d, const decorated_interval& x)
  {
    if (!gaol_detail::dec_parameter(d)) {
      return nai();
    }
    return partial_after_test<decorated_interval>(mark_of(x), inside_or_no_value(dec_without_zero(part(x)), part(x)),
                                                   [&] { return d / part(x); });
  }

  decorated_interval operator&(const decorated_interval& x, const decorated_interval& y)
  {
    return gaol_detail::marked::intersection(x, y);
  }

  decorated_interval operator|(const decorated_interval& x, const decorated_interval& y)
  {
    return gaol_detail::marked::hull(x, y);
  }

  decorated_interval operator%(const decorated_interval& x, const decorated_interval& y)
  {
    return gaol_detail::marked::relational_division(x, y);
  }

  bool operator==(const decorated_interval& x, const decorated_interval& y)
  {
    return !x.is_nai() && !y.is_nai() && part(x).set_eq(part(y)) && x.has_iota() == y.has_iota();
  }

  bool operator!=(const decorated_interval& x, const decorated_interval& y)
  {
    return !x.is_nai() && !y.is_nai() && !(part(x).set_eq(part(y)) && x.has_iota() == y.has_iota());
  }

} // namespace gaol_core

// The functions that the templates of gaol/core/gaol_decorated.h call: those
// of the marked intervals (gaol/core/gaol_marked_functions.h, GAOL v5)
namespace gaol_detail {
namespace dec {

#define GAOL_DECORATED(name) \
  decorated_interval name(const decorated_interval& x) { return marked::name(x); }
#define GAOL_DECORATED_2(name) \
  decorated_interval name(const decorated_interval& x, const decorated_interval& y) { return marked::name(x, y); }

  decorated_interval set_dec(const gaol_core::interval& x, int e)
  {
    const gaol_core::decoration d = static_cast<gaol_core::decoration>(e);
    if (d == gaol_core::decoration::ill) {
      signal_exception(gaol_core::interval_exception::UndefinedOperation);
      return gaol_core::nai();
    }
    // trv for an object that holds no interval, dac at most for an unbounded one
    const gaol_core::decoration most = invalid_operand(x) ? gaol_core::decoration::trv : new_decoration(x);
    if (most == gaol_core::decoration::trv) {
      return make_decorated(gaol_core::interval::emptyset(), gaol_core::decoration::trv);
    }
    return make_decorated(x, dec_min(d, most));
  }

  GAOL_DECORATED(inverse)
  GAOL_DECORATED(sqr)
  GAOL_DECORATED(sqrt)
  GAOL_DECORATED(exp)
  GAOL_DECORATED(exp2)
  GAOL_DECORATED(exp10)
  GAOL_DECORATED(expm1)
  GAOL_DECORATED(exp2m1)
  GAOL_DECORATED(exp10m1)
  GAOL_DECORATED(log)
  GAOL_DECORATED(log2)
  GAOL_DECORATED(log10)
  GAOL_DECORATED(log1p)
  GAOL_DECORATED(log2p1)
  GAOL_DECORATED(log10p1)
  GAOL_DECORATED(sin)
  GAOL_DECORATED(cos)
  GAOL_DECORATED(tan)
  GAOL_DECORATED(asin)
  GAOL_DECORATED(acos)
  GAOL_DECORATED(atan)
  GAOL_DECORATED(sinpi)
  GAOL_DECORATED(cospi)
  GAOL_DECORATED(tanpi)
  GAOL_DECORATED(asinpi)
  GAOL_DECORATED(acospi)
  GAOL_DECORATED(atanpi)
  GAOL_DECORATED(sinh)
  GAOL_DECORATED(cosh)
  GAOL_DECORATED(tanh)
  GAOL_DECORATED(asinh)
  GAOL_DECORATED(acosh)
  GAOL_DECORATED(atanh)
  GAOL_DECORATED(sign)
  GAOL_DECORATED(ceil)
  GAOL_DECORATED(floor)
  GAOL_DECORATED(trunc)
  GAOL_DECORATED(round_ties_to_even)
  GAOL_DECORATED(round_ties_to_away)
  GAOL_DECORATED(abs)
  GAOL_DECORATED(rsqrt)
  GAOL_DECORATED(erf)
  GAOL_DECORATED(erfc)
  GAOL_DECORATED(integer)

  GAOL_DECORATED_2(pow_standard)
  GAOL_DECORATED_2(gaol_pow_hybrid)
  GAOL_DECORATED_2(compoundm1)
  GAOL_DECORATED_2(atan2)
  GAOL_DECORATED_2(atan2pi)
  GAOL_DECORATED_2(min)
  GAOL_DECORATED_2(max)
  GAOL_DECORATED_2(hypot)
  GAOL_DECORATED_2(cancel_minus)
  GAOL_DECORATED_2(cancel_plus)

#undef GAOL_DECORATED
#undef GAOL_DECORATED_2

  decorated_interval fma(const decorated_interval& x, const decorated_interval& y, const decorated_interval& z)
  {
    return marked::fma(x, y, z);
  }

  decorated_interval gaol_pown_ll(const decorated_interval& x, long long e)
  {
    return marked::gaol_pown_ll(x, e);
  }

  decorated_interval gaol_pow_real(const decorated_interval& x, double p)
  {
    return dec_parameter(p) ? marked::gaol_pow_real(x, p) : gaol_core::nai();
  }

} // namespace dec
} // namespace gaol_detail
