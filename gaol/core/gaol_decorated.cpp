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

  Each computes the bare operation on the interval parts, then the
  decoration: the min rule of 11.6 over the decorations of the inputs and the
  strongest local decoration, from the domain and the continuity of the
  point function (Table 9.1, Table 10.5) over the interval parts, tested on
  the bounds compared as bounds (gaol_detail::bound_less()...), which no mode
  that flushes the subnormals to zero changes: the decoration is computed
  outside the window of the upward direction, where these modes are in
  effect.
*/

#include <cstdint>
#include <cstring>
#include <ostream>

#include "gaol/gaol_interval.h"
#include "gaol/core/gaol_decorated.h"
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
  using gaol_detail::bound_equal;
  using gaol_detail::bound_greater;
  using gaol_detail::bound_greater_equal;
  using gaol_detail::bound_less;
  using gaol_detail::bound_less_equal;
  using gaol_detail::dec_continuous;
  using gaol_detail::dec_min;
  using gaol_detail::dec_partial;
  using gaol_detail::dec_without_zero;
  using gaol_detail::make_decorated;
  using gaol_detail::part;

  // A function defined and continuous everywhere, of result r
  decorated_interval continuous(decoration d, const interval& r)
  {
    return make_decorated(r, dec_continuous(d, r));
  }

  // A function of result r whose inputs lie inside its domain where inside,
  // and which is continuous there
  decorated_interval partial(decoration d, bool inside, const interval& r)
  {
    return make_decorated(r, dec_partial(d, inside, r));
  }

  /*
    The same, the bare function computed by bare() after the test of the
    domain, inside, which the caller computes in its call: in the direction
    and the modes of the program, which the bare function may change (it
    clears the modes that flush the subnormals to zero and leaves them so
    without GAOL_PRESERVE_ROUNDING), so that the test of the domain on the
    bounds as bounds, which these modes do not change, is the one that
    matters, whatever the order a compiler gives the arguments
  */
  template <class Bare>
  decorated_interval partial(decoration d, bool inside, Bare bare)
  {
    const interval r = bare();
    return make_decorated(r, dec_partial(d, inside, r));
  }

  // Whether the double x is an integer, on its bits, which no flush to zero
  // changes (GAOL v5): +-0, any double of 2^52 or more in magnitude, and those
  // between 1 and 2^52 whose fraction bits below the binary point are zero
  bool integral(double x)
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
  bool jump_at_n(const interval& x, double n)
  {
    return bound_equal(x.left(), n) || bound_equal(x.right(), n);
  }

  bool jump_at_nonzero_n(const interval& x, double n)
  {
    return (bound_bits(n) << 1) != 0 && jump_at_n(x, n);
  }

  bool jump_at_zero(const interval&, double n)
  {
    return (bound_bits(n) << 1) == 0;
  }

  bool jump_at_half(const interval& x, double n)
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
    number, the bounds of r being exact; it is def otherwise. Constant on x,
    it is continuous at each point of x, as com asks (11.2), unless a bound
    of x is a point of discontinuity, which jump tells: dac then, as for
    ceil([1.1, 2]) = [2]_dac
  */
  template <bool (*jump)(const interval&, double)>
  decorated_interval stepwise(decoration d, const interval& x, const interval& r)
  {
    if (!bound_equal(r.left(), r.right())) {
      return make_decorated(r, dec_min(d, decoration::def));
    }
    if (jump(x, r.left())) {
      return make_decorated(r, dec_min(d, decoration::dac));
    }
    return make_decorated(r, dec_continuous(d, r));
  }

  // An operation that is no interval extension of a point function (11.7.1):
  // trv, and NaI for a NaI input
  decorated_interval trivial(decoration d, const interval& r)
  {
    return d == decoration::ill ? gaol_core::nai() : make_decorated(r, dec_min(d, decoration::trv));
  }

  /*
    The local decoration of an operation over the interval parts of its
    inputs, found before its result (see partial()): continuous over them,
    which gives com where the result is bounded (dec_continuous()), dac, def
    or trv
  */
  enum class local { continuous, dac, def, trv };

  decorated_interval decorate(decoration d, local l, const interval& r)
  {
    switch (l) {
    case local::continuous: return make_decorated(r, dec_continuous(d, r));
    case local::dac: return make_decorated(r, dec_min(d, decoration::dac));
    case local::def: return make_decorated(r, dec_min(d, decoration::def));
    case local::trv: break;
    }
    return make_decorated(r, dec_min(d, decoration::trv));
  }

  // x^e, pown of Table 9.1: defined everywhere for e >= 0, where x does not
  // hold 0 for e < 0
  local pown_local(const interval& x, long long e)
  {
    return (e >= 0 || dec_without_zero(x)) ? local::continuous : local::trv;
  }

  // The decoration of the pow of Table 9.1 over x and y, defined for x > 0,
  // and for x = 0 where y > 0, and continuous there (footnote c)
  bool standard_pow_inside(const interval& x, const interval& y)
  {
    return bound_greater(x.left(), 0.0) || (bound_greater_equal(x.left(), 0.0) && bound_greater(y.left(), 0.0));
  }

  /*
    atan2(y, x), defined but at (0, 0), and not continuous on the half-line
    y = 0, x < 0 (Table 9.1, footnote f), where it is pi, -pi being its limit
    from below: its restriction to the box is continuous unless the box holds
    a point of the half-line and a point below it, that is y holds 0 and a
    negative number and x a negative number. A box that holds points of the
    half-line, only from above (y = [0, ...]), gives a continuous
    restriction, but atan2 is not continuous at these points, as com asks
    (11.2): dac
  */
  decoration atan2_decoration(decoration d, const interval& y, const interval& x, const interval& r)
  {
    if (y.set_contains(0.0) && x.set_contains(0.0)) {
      return dec_min(d, decoration::trv);
    }
    if (y.set_contains(0.0) && bound_less(x.left(), 0.0)) {
      return dec_min(d, bound_less(y.left(), 0.0) ? decoration::def : decoration::dac);
    }
    return dec_continuous(d, r);
  }

} // namespace

namespace gaol_core {

  std::ostream& operator<<(std::ostream& os, decoration d)
  {
    return os << gaol_detail::decoration_name(d);
  }

  decorated_interval::decorated_interval(double l, double u)
    : x_(interval::emptyset()), d_(decoration::ill)
  {
    if (gaol_detail::valid_bounds(l, u)) {
      *this = new_dec(interval(l, u, gaol_detail::silent));
    } else {
      gaol_detail::signal_exception(interval_exception::UndefinedOperation);
    }
  }

  decorated_interval::decorated_interval(double d)
    : x_(interval::emptyset()), d_(decoration::ill)
  {
    if (gaol_detail::dec_parameter(d)) {
      *this = make_decorated(interval(d, gaol_detail::silent), decoration::com);
    } else {
      gaol_detail::signal_exception(interval_exception::UndefinedOperation);
    }
  }

  decorated_interval set_dec(const interval& x, decoration d)
  {
    if (d == decoration::ill) {
      gaol_detail::signal_exception(interval_exception::UndefinedOperation);
      return nai();
    }
    // trv for an object that holds no interval, dac at most for an unbounded one
    const decoration most = gaol_detail::invalid_operand(x) ? decoration::trv : gaol_detail::new_decoration(x);
    if (most == decoration::trv) {
      return make_decorated(interval::emptyset(), decoration::trv);
    }
    return make_decorated(x, dec_min(d, most));
  }

  // The operators with a double, an exact parameter [d]_com
  decorated_interval operator+(const decorated_interval& x, double d)
  {
    return gaol_detail::dec_parameter(d) ? continuous(x.decoration_part(), part(x) + d) : nai();
  }

  decorated_interval operator+(double d, const decorated_interval& x)
  {
    return x + d;
  }

  decorated_interval operator-(const decorated_interval& x, double d)
  {
    return gaol_detail::dec_parameter(d) ? continuous(x.decoration_part(), part(x) - d) : nai();
  }

  decorated_interval operator-(double d, const decorated_interval& x)
  {
    return gaol_detail::dec_parameter(d) ? continuous(x.decoration_part(), d - part(x)) : nai();
  }

  decorated_interval operator*(const decorated_interval& x, double d)
  {
    return gaol_detail::dec_parameter(d) ? continuous(x.decoration_part(), part(x) * d) : nai();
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
      // which checks its operand
      return make_decorated(part(x) / d, decoration::trv);
    }
    return continuous(x.decoration_part(), part(x) / d);
  }

  decorated_interval operator/(double d, const decorated_interval& x)
  {
    if (!gaol_detail::dec_parameter(d)) {
      return nai();
    }
    return partial(x.decoration_part(), dec_without_zero(part(x)), [&] { return d / part(x); });
  }

  decorated_interval operator&(const decorated_interval& x, const decorated_interval& y)
  {
    return trivial(dec_min(x.decoration_part(), y.decoration_part()), part(x) & part(y));
  }

  decorated_interval operator|(const decorated_interval& x, const decorated_interval& y)
  {
    return trivial(dec_min(x.decoration_part(), y.decoration_part()), part(x) | part(y));
  }

  decorated_interval operator%(const decorated_interval& x, const decorated_interval& y)
  {
    return trivial(dec_min(x.decoration_part(), y.decoration_part()), part(x) % part(y));
  }

  bool operator==(const decorated_interval& x, const decorated_interval& y)
  {
    return !x.is_nai() && !y.is_nai() && part(x).set_eq(part(y));
  }

  bool operator!=(const decorated_interval& x, const decorated_interval& y)
  {
    return !x.is_nai() && !y.is_nai() && !part(x).set_eq(part(y));
  }

} // namespace gaol_core

// The functions that the templates of gaol/core/gaol_decorated.h call: the bare
// ones, of gaol_core, are found for the interval parts by their type (GAOL v5)
namespace gaol_detail {
namespace dec {

  decorated_interval inverse(const decorated_interval& x)
  {
    return partial(x.decoration_part(), dec_without_zero(part(x)), [&] { return inverse(part(x)); });
  }

  decorated_interval sqr(const decorated_interval& x)
  {
    return continuous(x.decoration_part(), sqr(part(x)));
  }

  decorated_interval sqrt(const decorated_interval& x)
  {
    return partial(x.decoration_part(), bound_greater_equal(part(x).left(), 0.0), [&] { return sqrt(part(x)); });
  }

  decorated_interval fma(const decorated_interval& x, const decorated_interval& y, const decorated_interval& z)
  {
    return continuous(dec_min(dec_min(x.decoration_part(), y.decoration_part()), z.decoration_part()),
                      fma(part(x), part(y), part(z)));
  }

  decorated_interval gaol_pown_ll(const decorated_interval& x, long long e)
  {
    const local l = pown_local(part(x), e);
    return decorate(x.decoration_part(), l, gaol_pown_ll(part(x), e));
  }

  decorated_interval pow_standard(const decorated_interval& x, const decorated_interval& y)
  {
    return partial(dec_min(x.decoration_part(), y.decoration_part()), standard_pow_inside(part(x), part(y)),
                   [&] { return pow_standard(part(x), part(y)); });
  }

  /*
    The local decoration of h(x, n) over x for the point integer exponent n,
    h being GAOL's pow below: that of the integer power x^n, but where n = 0
    and x holds 0, where h is not continuous at (0, 0), though its
    restriction to x by n = 0 is (h(x, 0) = 1): dac, as for ceil([1.1, 2])
  */
  static local hybrid_integer_local(const interval& x, double n)
  {
    if ((bound_bits(n) << 1) == 0 && x.set_contains(0.0)) {
      return local::dac;
    }
    return (bound_greater_equal(n, 0.0) || dec_without_zero(x)) ? local::continuous : local::trv;
  }

  /*
    GAOL's pow: the function h of gaol_pow_hybrid() (gaol_interval_pow.cpp),
    pown(x, n) where y is an integer n and the standard pow elsewhere, over x
    and y: defined where x > 0, at x = 0 for y > 0 and at (0, 0), where h is
    1 and is not continuous (pown(0, 0) = 1, pow(0, y) = 0 for y > 0), and at
    x < 0 for the integers y alone, which a y that is no point holds with the
    numbers between them
  */
  decorated_interval gaol_pow_hybrid(const decorated_interval& x, const decorated_interval& y)
  {
    const interval& a = part(x);
    const interval& b = part(y);
    local l = local::trv;
    if (!b.is_empty() && bound_equal(b.left(), b.right())) {
      l = integral(b.left()) ? hybrid_integer_local(a, b.left())
                             : (standard_pow_inside(a, b) ? local::continuous : local::trv);
    } else if (bound_greater(a.left(), 0.0) || (bound_greater_equal(a.left(), 0.0) && bound_greater(b.left(), 0.0))) {
      l = local::continuous;
    } else if (bound_greater_equal(a.left(), 0.0) && bound_greater_equal(b.left(), 0.0)) {
      // a.left() = 0 and b.left() = 0: (0, 0) inside, h defined, not continuous
      l = local::def;
    }
    return decorate(dec_min(x.decoration_part(), y.decoration_part()), l, gaol_pow_hybrid(a, b));
  }

  decorated_interval gaol_pow_real(const decorated_interval& x, double p)
  {
    if (!gaol_detail::dec_parameter(p)) {
      return gaol_core::nai();
    }
    const local l = integral(p) ? hybrid_integer_local(part(x), p)
                    : (standard_pow_inside(part(x), interval(p, gaol_detail::silent)) ? local::continuous : local::trv);
    return decorate(x.decoration_part(), l, gaol_pow_real(part(x), p));
  }

  // The exponentials, defined and continuous everywhere
  decorated_interval exp(const decorated_interval& x) { return continuous(x.decoration_part(), exp(part(x))); }
  decorated_interval exp2(const decorated_interval& x) { return continuous(x.decoration_part(), exp2(part(x))); }
  decorated_interval exp10(const decorated_interval& x) { return continuous(x.decoration_part(), exp10(part(x))); }
  decorated_interval expm1(const decorated_interval& x) { return continuous(x.decoration_part(), expm1(part(x))); }
  decorated_interval exp2m1(const decorated_interval& x) { return continuous(x.decoration_part(), exp2m1(part(x))); }
  decorated_interval exp10m1(const decorated_interval& x) { return continuous(x.decoration_part(), exp10m1(part(x))); }

  // The logarithms, defined for x > 0, and for x > -1 those of 1 + x
  decorated_interval log(const decorated_interval& x)
  {
    return partial(x.decoration_part(), bound_greater(part(x).left(), 0.0), [&] { return log(part(x)); });
  }

  decorated_interval log2(const decorated_interval& x)
  {
    return partial(x.decoration_part(), bound_greater(part(x).left(), 0.0), [&] { return log2(part(x)); });
  }

  decorated_interval log10(const decorated_interval& x)
  {
    return partial(x.decoration_part(), bound_greater(part(x).left(), 0.0), [&] { return log10(part(x)); });
  }

  decorated_interval log1p(const decorated_interval& x)
  {
    return partial(x.decoration_part(), bound_greater(part(x).left(), -1.0), [&] { return log1p(part(x)); });
  }

  decorated_interval log2p1(const decorated_interval& x)
  {
    return partial(x.decoration_part(), bound_greater(part(x).left(), -1.0), [&] { return log2p1(part(x)); });
  }

  decorated_interval log10p1(const decorated_interval& x)
  {
    return partial(x.decoration_part(), bound_greater(part(x).left(), -1.0), [&] { return log10p1(part(x)); });
  }

  // (1 + x)^y - 1, defined for x > -1, and for x = -1 where y > 0 (Table 10.5)
  decorated_interval compoundm1(const decorated_interval& x, const decorated_interval& y)
  {
    const interval& a = part(x);
    const interval& b = part(y);
    const bool inside = bound_greater(a.left(), -1.0) || (bound_greater_equal(a.left(), -1.0) && bound_greater(b.left(), 0.0));
    return partial(dec_min(x.decoration_part(), y.decoration_part()), inside, [&] { return compoundm1(a, b); });
  }

  decorated_interval sin(const decorated_interval& x) { return continuous(x.decoration_part(), sin(part(x))); }
  decorated_interval cos(const decorated_interval& x) { return continuous(x.decoration_part(), cos(part(x))); }
  decorated_interval atan(const decorated_interval& x) { return continuous(x.decoration_part(), atan(part(x))); }
  decorated_interval sinpi(const decorated_interval& x) { return continuous(x.decoration_part(), sinpi(part(x))); }
  decorated_interval cospi(const decorated_interval& x) { return continuous(x.decoration_part(), cospi(part(x))); }
  decorated_interval atanpi(const decorated_interval& x) { return continuous(x.decoration_part(), atanpi(part(x))); }

  /*
    The tangents, defined but at the poles: GAOL's tan() and tanpi() return a
    bounded nonempty interval for a nonempty x if and only if x lies inside
    the domain (an x that holds a pole and more gives [-oo, +oo], the tangent
    of a double next to a pole is far from overflowing, and tanpi() of a
    point half-integer, a pole, is empty; no double is a pole of tan()), so
    that the result tells it
  */
  decorated_interval tan(const decorated_interval& x)
  {
    const interval r = tan(part(x));
    return partial(x.decoration_part(), !r.is_empty() && !gaol_detail::dec_unbounded(r), r);
  }

  decorated_interval tanpi(const decorated_interval& x)
  {
    const interval r = tanpi(part(x));
    return partial(x.decoration_part(), !r.is_empty() && !gaol_detail::dec_unbounded(r), r);
  }

  // The inverse sines and cosines, defined on [-1, 1]
  decorated_interval asin(const decorated_interval& x)
  {
    const interval& a = part(x);
    return partial(x.decoration_part(), bound_greater_equal(a.left(), -1.0) && bound_less_equal(a.right(), 1.0), [&] { return asin(a); });
  }

  decorated_interval acos(const decorated_interval& x)
  {
    const interval& a = part(x);
    return partial(x.decoration_part(), bound_greater_equal(a.left(), -1.0) && bound_less_equal(a.right(), 1.0), [&] { return acos(a); });
  }

  decorated_interval asinpi(const decorated_interval& x)
  {
    const interval& a = part(x);
    return partial(x.decoration_part(), bound_greater_equal(a.left(), -1.0) && bound_less_equal(a.right(), 1.0), [&] { return asinpi(a); });
  }

  decorated_interval acospi(const decorated_interval& x)
  {
    const interval& a = part(x);
    return partial(x.decoration_part(), bound_greater_equal(a.left(), -1.0) && bound_less_equal(a.right(), 1.0), [&] { return acospi(a); });
  }

  decorated_interval atan2(const decorated_interval& y, const decorated_interval& x)
  {
    const interval r = atan2(part(y), part(x));
    return make_decorated(r, atan2_decoration(dec_min(y.decoration_part(), x.decoration_part()), part(y), part(x), r));
  }

  decorated_interval atan2pi(const decorated_interval& y, const decorated_interval& x)
  {
    const interval r = atan2pi(part(y), part(x));
    return make_decorated(r, atan2_decoration(dec_min(y.decoration_part(), x.decoration_part()), part(y), part(x), r));
  }

  decorated_interval sinh(const decorated_interval& x) { return continuous(x.decoration_part(), sinh(part(x))); }
  decorated_interval cosh(const decorated_interval& x) { return continuous(x.decoration_part(), cosh(part(x))); }
  decorated_interval tanh(const decorated_interval& x) { return continuous(x.decoration_part(), tanh(part(x))); }
  decorated_interval asinh(const decorated_interval& x) { return continuous(x.decoration_part(), asinh(part(x))); }

  decorated_interval acosh(const decorated_interval& x)
  {
    return partial(x.decoration_part(), bound_greater_equal(part(x).left(), 1.0), [&] { return acosh(part(x)); });
  }

  decorated_interval atanh(const decorated_interval& x)
  {
    const interval& a = part(x);
    return partial(x.decoration_part(), bound_greater(a.left(), -1.0) && bound_less(a.right(), 1.0), [&] { return atanh(a); });
  }

  decorated_interval sign(const decorated_interval& x)
  {
    return stepwise<jump_at_zero>(x.decoration_part(), part(x), sign(part(x)));
  }

  decorated_interval ceil(const decorated_interval& x)
  {
    return stepwise<jump_at_n>(x.decoration_part(), part(x), ceil(part(x)));
  }

  decorated_interval floor(const decorated_interval& x)
  {
    return stepwise<jump_at_n>(x.decoration_part(), part(x), floor(part(x)));
  }

  decorated_interval trunc(const decorated_interval& x)
  {
    return stepwise<jump_at_nonzero_n>(x.decoration_part(), part(x), trunc(part(x)));
  }

  decorated_interval round_ties_to_even(const decorated_interval& x)
  {
    return stepwise<jump_at_half>(x.decoration_part(), part(x), round_ties_to_even(part(x)));
  }

  decorated_interval round_ties_to_away(const decorated_interval& x)
  {
    return stepwise<jump_at_half>(x.decoration_part(), part(x), round_ties_to_away(part(x)));
  }

  decorated_interval abs(const decorated_interval& x) { return continuous(x.decoration_part(), abs(part(x))); }

  decorated_interval min(const decorated_interval& x, const decorated_interval& y)
  {
    return continuous(dec_min(x.decoration_part(), y.decoration_part()), min(part(x), part(y)));
  }

  decorated_interval max(const decorated_interval& x, const decorated_interval& y)
  {
    return continuous(dec_min(x.decoration_part(), y.decoration_part()), max(part(x), part(y)));
  }

  decorated_interval hypot(const decorated_interval& x, const decorated_interval& y)
  {
    return continuous(dec_min(x.decoration_part(), y.decoration_part()), hypot(part(x), part(y)));
  }

  decorated_interval rsqrt(const decorated_interval& x)
  {
    return partial(x.decoration_part(), bound_greater(part(x).left(), 0.0), [&] { return rsqrt(part(x)); });
  }

  decorated_interval erf(const decorated_interval& x) { return continuous(x.decoration_part(), erf(part(x))); }
  decorated_interval erfc(const decorated_interval& x) { return continuous(x.decoration_part(), erfc(part(x))); }

  decorated_interval cancel_minus(const decorated_interval& x, const decorated_interval& y)
  {
    return trivial(dec_min(x.decoration_part(), y.decoration_part()), cancel_minus(part(x), part(y)));
  }

  decorated_interval cancel_plus(const decorated_interval& x, const decorated_interval& y)
  {
    return trivial(dec_min(x.decoration_part(), y.decoration_part()), cancel_plus(part(x), part(y)));
  }

  decorated_interval integer(const decorated_interval& x)
  {
    return trivial(x.decoration_part(), integer(part(x)));
  }

} // namespace dec
} // namespace gaol_detail
