/*-*-C++-*------------------------------------------------------------------
 * GAOL -- not Just Another Interval Library
 *--------------------------------------------------------------------------
 * Copyright (c) 2026 ENSTA, France
 *
 * By: Jordan NININ (created 2026-12-29)
 *--------------------------------------------------------------------------
 * GAOL is a software distributed WITHOUT ANY WARRANTY. Read the associated
 * COPYING.LIB file for information.
 *--------------------------------------------------------------------------*/

/*!
  \file   gaol_iota_reverse.cpp
  \brief  The reverse (relational) functions of the total intervals (GAOL v5)

  Each one contracts an argument of a constraint: the hull of the values t of
  x for which the constraint holds, iota included (P. Filiol, T. Bollengier,
  L. Jaulin and J.-C. Le Lann, "A new interval arithmetic to generate the
  complementary of contractors", proposition 5 and algorithm 3 for one
  argument, section III.B for two). A constraint f(t) = z, z in c, holds
  - for a real t where f has a value, when that value is in c: what the bare
    reverse function gives;
  - for a real t where f has none, f(t) = iota, when c holds iota;
  - for t = iota, f(iota) = iota, when c holds iota.

  With a second argument s of the function, taken in y:
  - y with no value at all (the empty set without iota) leaves no t;
  - where c and y both hold iota, every real t is a solution, s = iota giving
    iota: nothing is contracted;
  - otherwise s = iota is no use, and the real t are those of the bare reverse
    function, with, where c holds iota, those for which f(t, s) has no value
    for some real s of y;
  - t = iota is a solution when c holds iota.

  This is the "optimal" backward contractor of the article (page 7), in which
  each case where an argument is iota must also keep the real values of the
  other argument. Algorithm 5 of the article contracts nothing where c holds
  iota and keeps iota in t where c does not: sound, but not minimal.
*/

#include <cmath>
#include <limits>

#include "gaol/gaol_interval.h"
#include "gaol/core/gaol_marked_functions.h"

namespace {

  using gaol_core::interval;
  using gaol_core::total_interval;
  using gaol_detail::bound_equal;
  using gaol_detail::bound_greater;
  using gaol_detail::bound_greater_equal;
  using gaol_detail::bound_less;
  using gaol_detail::bound_less_equal;

  // 2^52, from which on no double has a fraction of 1/2
  const double two_52 = 4503599627370496.0;

  inline total_interval total_of(const interval& x, bool iota)
  {
    return iota ? total_interval::with_iota(x) : total_interval(x);
  }

  // Whether v holds neither a real number nor iota
  inline bool has_no_value(const total_interval& v)
  {
    return v.interval_part().is_empty() && !v.has_iota();
  }

  inline bool is_point_zero(const interval& x)
  {
    return !x.is_empty() && bound_equal(x.left(), 0.0) && bound_equal(x.right(), 0.0);
  }

  inline bool is_integer_point(const interval& x)
  {
    return !x.is_empty() && bound_equal(x.left(), x.right()) && gaol_detail::integral(x.left());
  }

  // The reals of x among which the reverse of a function of one argument looks
  // for those without a value: none where c lacks iota, which costs nothing then
  inline interval iota_candidates(const total_interval& c, const total_interval& x)
  {
    return c.has_iota() ? x.interval_part() : interval::emptyset();
  }

  // The reals of c that the reverse of a function of two arguments is to
  // reach: none where c and y both hold iota, binary_rel() then keeping all of
  // x, so that a function as costly as pow_rel() returns at once
  inline interval sought(const total_interval& c, const total_interval& y)
  {
    return (c.has_iota() && y.has_iota()) ? interval::emptyset() : c.interval_part();
  }

  // The hulls of the reals of x that are <= b, >= b, < b and > b
  inline interval at_most(const interval& x, double b)
  {
    return x & interval(-GAOL_INFINITY, b);
  }

  inline interval at_least(const interval& x, double b)
  {
    return x & interval(b, GAOL_INFINITY);
  }

  inline interval below(const interval& x, double b)
  {
    return (!x.is_empty() && bound_less(x.left(), b)) ? at_most(x, b) : interval::emptyset();
  }

  inline interval above(const interval& x, double b)
  {
    return (!x.is_empty() && bound_greater(x.right(), b)) ? at_least(x, b) : interval::emptyset();
  }

  // Outside [-1, 1], the domain of asin, acos, asinpi and acospi
  inline interval outside_unit(const interval& t)
  {
    return below(t, -1.0) | above(t, 1.0);
  }

  // The hull of the t of x for which atan2 has no value for some s: 0 where s
  // holds 0
  inline interval at_origin(const interval& s, const interval& t)
  {
    return s.set_contains(0.0) ? t & interval::zero() : interval::emptyset();
  }

  /*
    r, but the empty set where r is one point that is no solution: f, the
    function reversed, has no value there or none in c. A bare reverse
    function gives the hull of its solutions, which can be one point where
    the domain of f is open, as exp([-oo, c]) inter [-5, 0] = [0] for log
  */
  template <class F>
  inline interval without_false_point(const interval& r, const interval& c, F f)
  {
    if (!r.is_empty() && bound_equal(r.left(), r.right()) && (f(r) & c).is_empty()) {
      return interval::emptyset();
    }
    return r;
  }

  // The reverse of a function of one argument: real, the solutions where it
  // has a value, and outside, the hull of the reals of x where it has none
  inline total_interval unary_rel(const total_interval& c, const total_interval& x, interval real,
                                  const interval& outside = interval::emptyset())
  {
    if (c.has_iota()) {
      real |= outside;
    }
    return total_of(real, c.has_iota() && x.has_iota());
  }

  // The reverse of a function of two arguments, the other one in y: real, what
  // the bare reverse function gives, and outside, the hull of the t of x where
  // the function has no value for some s of y
  inline total_interval binary_rel(const total_interval& c, const total_interval& y, const total_interval& x,
                                   const interval& real, const interval& outside = interval::emptyset())
  {
    if (has_no_value(y)) {
      return total_interval(interval::emptyset());
    }
    interval r = real;
    if (c.has_iota()) {
      r = y.has_iota() ? x.interval_part() : r | outside;
    }
    return total_of(r, c.has_iota() && x.has_iota());
  }

  // The same with two other arguments, for a function that is total
  inline total_interval ternary_rel(const total_interval& c, const total_interval& y, const total_interval& z,
                                    const total_interval& x, const interval& real)
  {
    if (has_no_value(y) || has_no_value(z)) {
      return total_interval(interval::emptyset());
    }
    const bool any = c.has_iota() && (y.has_iota() || z.has_iota());
    return total_of(any ? x.interval_part() : real, c.has_iota() && x.has_iota());
  }

  /*
    The t of x whose rounding to the nearest integer is in c: those within 1/2
    of the integers of c. The ends at 1/2 are solutions or not by the tie
    rule, which only matters where x meets them in one point
  */
  template <class Round>
  inline interval nearest_rel(const interval& c, const interval& x, Round round)
  {
    if (c.is_empty() || x.is_empty()) {
      return interval::emptyset();
    }
    const double a = gaol_core::ceil(c).left(), b = gaol_core::floor(c).right();
    if (bound_greater(a, b)) {
      return interval::emptyset();
    }
    // a - 1/2 and b + 1/2 are doubles below 2^52; beyond, the neighbours are
    const double largest = std::numeric_limits<double>::max();
    const double lo = std::fabs(a) < two_52 ? a - 0.5 : (std::fabs(a) <= largest ? gaol_core::previous_float(a) : a);
    const double hi = std::fabs(b) < two_52 ? b + 0.5 : (std::fabs(b) <= largest ? gaol_core::next_float(b) : b);
    return without_false_point(x & interval(lo, hi), c, round);
  }

  /*
    The hull of the t of x that lie in a piece base[i] + k period, k an
    integer: the preimage by a periodic function, f, of c. Each end is looked
    for in the pieces next to that of the bound of x, the quotient being off by
    less than one. Beyond 2^52 more than a period lies between two doubles,
    and the bound of x is kept
  */
  template <class F>
  inline interval periodic_hull(const interval& c, const interval* base, int n, double period,
                                const interval& x, F f)
  {
    if (x.is_empty() || base[0].is_empty()) {
      return interval::emptyset();
    }
    const double xl = x.left(), xu = x.right();
    double left = GAOL_INFINITY, right = -GAOL_INFINITY;
    bool left_found = false, right_found = false;
    if (!(std::fabs(xl) <= two_52)) {
      left = xl;
      left_found = true;
    }
    if (!(std::fabs(xu) <= two_52)) {
      right = xu;
      right_found = true;
    }
    for (int i = 0; i < n; ++i) {
      if (std::fabs(xl) <= two_52) {
        const double k0 = std::ceil((xl - base[i].right())/period);
        for (int j = -1; j <= 2; ++j) {
          const interval piece = without_false_point((base[i] + interval((k0 + j)*period)) & x, c, f);
          if (!piece.is_empty()) {
            left = (left_found && left <= piece.left()) ? left : piece.left();
            left_found = true;
            break;
          }
        }
      }
      if (std::fabs(xu) <= two_52) {
        const double k1 = std::floor((xu - base[i].left())/period);
        for (int j = 1; j >= -2; --j) {
          const interval piece = without_false_point((base[i] + interval((k1 + j)*period)) & x, c, f);
          if (!piece.is_empty()) {
            right = (right_found && right >= piece.right()) ? right : piece.right();
            right_found = true;
            break;
          }
        }
      }
    }
    if (!left_found || !right_found || bound_greater(left, right)) {
      return interval::emptyset();
    }
    return without_false_point(interval(left, right), c, f);
  }

  // The hull of the half-integers of x, the poles of tanpi
  inline interval half_integers(const interval& x)
  {
    if (x.is_empty()) {
      return x;
    }
    const double xl = x.left(), xu = x.right();
    if (bound_equal(xl, xu)) {
      // tanpi() of a point is empty at its poles only
      return gaol_core::tanpi(x).is_empty() ? x : interval::emptyset();
    }
    double lo = xl, hi = xu;
    if (std::fabs(xl) < two_52) {
      lo = std::ceil(xl - 0.5) + 0.5;
      if (lo < xl) {
        lo += 1.0;
      }
    }
    if (std::fabs(xu) < two_52) {
      hi = std::floor(xu + 0.5) - 0.5;
      if (hi > xu) {
        hi -= 1.0;
      }
    }
    return lo <= hi ? interval(lo, hi) : interval::emptyset();
  }

  // sqrt((a - b)(a + b)) for a >= b >= 0: the product first where it neither
  // overflows nor underflows, exact for small integers; the roots apart
  // elsewhere, that of a + b as 2 sqrt(a/4 + b/4) where a + b overflows
  inline interval root_of_difference_of_squares(double a, double b)
  {
    const interval d = interval(a) - b, s = interval(a) + b, p = d*s;
    if (p.left() >= std::numeric_limits<double>::min() && p.right() < GAOL_INFINITY) {
      return gaol_core::sqrt(p);
    }
    if (s.right() < GAOL_INFINITY) {
      return gaol_core::sqrt(d)*gaol_core::sqrt(s);
    }
    const interval quarter = interval(a)*interval(0.25) + interval(b)*interval(0.25);
    return gaol_core::sqrt(d)*(interval(2.0)*gaol_core::sqrt(quarter));
  }

  // The angles of atan2 for the values c of atan2pi, c within [-1, 1]
  inline interval angles_of(const interval& c)
  {
    if (c.is_empty() || !bound_greater(c.right(), -1.0)) {
      return interval::emptyset();
    }
    return c*interval::pi();
  }

  // The hull of rel(p) for the pieces p of c within [-1, 1] cut at the
  // multiples of 1/4: within each, sinpi and cospi are monotone and not both
  // 0, so that s sinpi/cospi loses nothing at its ends
  template <class Rel>
  inline interval by_quarters(const interval& c, Rel rel)
  {
    interval r = interval::emptyset();
    for (int k = -4; k < 4; ++k) {
      const interval piece = c & interval(0.25*k, 0.25*(k + 1));
      if (!piece.is_empty()) {
        r |= rel(piece);
      }
    }
    return r;
  }

} // namespace

// The functions that the templates of gaol/core/gaol_iota.h call
namespace gaol_detail {
namespace total {

  // The reverses of the functions of one argument that are total

  total_interval sqrt_rel(const total_interval& c, const total_interval& x)
  {
    return unary_rel(c, x, gaol_core::sqrt_rel(c.interval_part(), x.interval_part()));
  }

  total_interval invabs_rel(const total_interval& c, const total_interval& x)
  {
    return unary_rel(c, x, gaol_core::invabs_rel(c.interval_part(), x.interval_part()));
  }

  total_interval asin_rel(const total_interval& c, const total_interval& x)
  {
    return unary_rel(c, x, gaol_core::asin_rel(c.interval_part(), x.interval_part()));
  }

  total_interval acos_rel(const total_interval& c, const total_interval& x)
  {
    return unary_rel(c, x, gaol_core::acos_rel(c.interval_part(), x.interval_part()));
  }

  total_interval atan_rel(const total_interval& c, const total_interval& x)
  {
    // tan has no value at pi/2 + k pi, the zeros of cos
    return unary_rel(c, x, gaol_core::atan_rel(c.interval_part(), x.interval_part()),
                     gaol_core::acos_rel(interval::zero(), iota_candidates(c, x)));
  }

  total_interval acosh_rel(const total_interval& c, const total_interval& x)
  {
    return unary_rel(c, x, gaol_core::acosh_rel(c.interval_part(), x.interval_part()));
  }

  total_interval asinh_rel(const total_interval& c, const total_interval& x)
  {
    return unary_rel(c, x, gaol_core::asinh_rel(c.interval_part(), x.interval_part()));
  }

  total_interval atanh_rel(const total_interval& c, const total_interval& x)
  {
    return unary_rel(c, x, gaol_core::atanh_rel(c.interval_part(), x.interval_part()));
  }

  total_interval floor_rel(const total_interval& c, const total_interval& x)
  {
    return unary_rel(c, x, gaol_core::floor_rel(c.interval_part(), x.interval_part()));
  }

  total_interval sign_rel(const total_interval& c, const total_interval& x)
  {
    return unary_rel(c, x, gaol_core::sign_rel(c.interval_part(), x.interval_part()));
  }

  total_interval ceil_rel(const total_interval& c, const total_interval& x)
  {
    // ceil(t) = -floor(-t), exactly
    return unary_rel(c, x, -gaol_core::floor_rel(-c.interval_part(), -x.interval_part()));
  }

  total_interval trunc_rel(const total_interval& c, const total_interval& x)
  {
    // trunc is floor from 0 up, and ceil from 0 down
    const interval cc = c.interval_part(), xx = x.interval_part();
    const interval up = gaol_core::floor_rel(cc, xx & interval::positive());
    const interval down = -gaol_core::floor_rel(-cc, -(xx & interval::negative()));
    return unary_rel(c, x, up | down);
  }

  total_interval round_ties_to_even_rel(const total_interval& c, const total_interval& x)
  {
    return unary_rel(c, x, nearest_rel(c.interval_part(), x.interval_part(),
                                       [](const interval& t) { return gaol_core::round_ties_to_even(t); }));
  }

  total_interval round_ties_to_away_rel(const total_interval& c, const total_interval& x)
  {
    return unary_rel(c, x, nearest_rel(c.interval_part(), x.interval_part(),
                                       [](const interval& t) { return gaol_core::round_ties_to_away(t); }));
  }

  // GAOL has no reverse of erf: x is kept where it holds a solution or may
  total_interval erf_rel(const total_interval& c, const total_interval& x)
  {
    const interval cc = c.interval_part(), xx = x.interval_part();
    const bool some = !cc.is_empty() && bound_greater(cc.right(), -1.0) && bound_less(cc.left(), 1.0)
      && !(gaol_core::erf(xx) & cc).is_empty();
    return unary_rel(c, x, some ? xx : interval::emptyset());
  }

  total_interval erfc_rel(const total_interval& c, const total_interval& x)
  {
    const interval cc = c.interval_part(), xx = x.interval_part();
    const bool some = !cc.is_empty() && bound_greater(cc.right(), 0.0) && bound_less(cc.left(), 2.0)
      && !(gaol_core::erfc(xx) & cc).is_empty();
    return unary_rel(c, x, some ? xx : interval::emptyset());
  }

  // The logarithms, reversed by the exponentials: a total function each

  total_interval log_rel(const total_interval& c, const total_interval& x)
  {
    return unary_rel(c, x, gaol_core::log(c.interval_part()) & x.interval_part());
  }

  total_interval log2_rel(const total_interval& c, const total_interval& x)
  {
    return unary_rel(c, x, gaol_core::log2(c.interval_part()) & x.interval_part());
  }

  total_interval log10_rel(const total_interval& c, const total_interval& x)
  {
    return unary_rel(c, x, gaol_core::log10(c.interval_part()) & x.interval_part());
  }

  total_interval log1p_rel(const total_interval& c, const total_interval& x)
  {
    return unary_rel(c, x, gaol_core::log1p(c.interval_part()) & x.interval_part());
  }

  total_interval log2p1_rel(const total_interval& c, const total_interval& x)
  {
    return unary_rel(c, x, gaol_core::log2p1(c.interval_part()) & x.interval_part());
  }

  total_interval log10p1_rel(const total_interval& c, const total_interval& x)
  {
    return unary_rel(c, x, gaol_core::log10p1(c.interval_part()) & x.interval_part());
  }

  // The exponentials, reversing the logarithms, which have no value for
  // t <= 0, or t <= -1 for those of 1 + t

  total_interval exp_rel(const total_interval& c, const total_interval& x)
  {
    const interval cc = c.interval_part();
    return unary_rel(c, x, without_false_point(gaol_core::exp(cc) & x.interval_part(), cc,
                                               [](const interval& t) { return gaol_core::log(t); }),
                     at_most(iota_candidates(c, x), 0.0));
  }

  total_interval exp2_rel(const total_interval& c, const total_interval& x)
  {
    const interval cc = c.interval_part();
    return unary_rel(c, x, without_false_point(gaol_core::exp2(cc) & x.interval_part(), cc,
                                               [](const interval& t) { return gaol_core::log2(t); }),
                     at_most(iota_candidates(c, x), 0.0));
  }

  total_interval exp10_rel(const total_interval& c, const total_interval& x)
  {
    const interval cc = c.interval_part();
    return unary_rel(c, x, without_false_point(gaol_core::exp10(cc) & x.interval_part(), cc,
                                               [](const interval& t) { return gaol_core::log10(t); }),
                     at_most(iota_candidates(c, x), 0.0));
  }

  total_interval expm1_rel(const total_interval& c, const total_interval& x)
  {
    const interval cc = c.interval_part();
    return unary_rel(c, x, without_false_point(gaol_core::expm1(cc) & x.interval_part(), cc,
                                               [](const interval& t) { return gaol_core::log1p(t); }),
                     at_most(iota_candidates(c, x), -1.0));
  }

  total_interval exp2m1_rel(const total_interval& c, const total_interval& x)
  {
    const interval cc = c.interval_part();
    return unary_rel(c, x, without_false_point(gaol_core::exp2m1(cc) & x.interval_part(), cc,
                                               [](const interval& t) { return gaol_core::log2p1(t); }),
                     at_most(iota_candidates(c, x), -1.0));
  }

  total_interval exp10m1_rel(const total_interval& c, const total_interval& x)
  {
    const interval cc = c.interval_part();
    return unary_rel(c, x, without_false_point(gaol_core::exp10m1(cc) & x.interval_part(), cc,
                                               [](const interval& t) { return gaol_core::log10p1(t); }),
                     at_most(iota_candidates(c, x), -1.0));
  }

  // The powers and roots of one argument

  total_interval sqr_rel(const total_interval& c, const total_interval& x)
  {
    return unary_rel(c, x, gaol_core::sqr(c.interval_part() & interval::positive()) & x.interval_part(),
                     below(iota_candidates(c, x), 0.0));
  }

  total_interval rsqrt_rel(const total_interval& c, const total_interval& x)
  {
    // 1/sqrt(t) = s > 0 where t = s^-2
    const interval cc = c.interval_part();
    const interval r = gaol_core::gaol_pown_ll(cc & interval::positive(), -2) & x.interval_part();
    return unary_rel(c, x, without_false_point(r, cc, [](const interval& t) { return gaol_core::rsqrt(t); }),
                     at_most(iota_candidates(c, x), 0.0));
  }

  total_interval inverse_rel(const total_interval& c, const total_interval& x)
  {
    // 1/t = s where 1 = t s
    const interval cc = c.interval_part();
    const interval r = gaol_core::div_rel(interval(1.0), cc, x.interval_part());
    return unary_rel(c, x, without_false_point(r, cc, [](const interval& t) { return gaol_core::inverse(t); }),
                     iota_candidates(c, x) & interval::zero());
  }

  total_interval nth_root_rel(const total_interval& c, long long q, const total_interval& x)
  {
    // t^q has no value at 0 for q < 0
    return unary_rel(c, x, gaol_core::nth_root_rel(c.interval_part(), q, x.interval_part()),
                     q < 0 ? iota_candidates(c, x) & interval::zero() : interval::emptyset());
  }

  total_interval pown_rel(const total_interval& c, long long q, const total_interval& x)
  {
    // The t whose q-th root s is in c: t = s^q, s >= 0 for an even q, s != 0
    // for q < 0; nth_root(t, 0) has no value
    const interval cc = c.interval_part(), xx = x.interval_part();
    const bool odd = (q % 2) != 0;
    // r, the t = s^q; outside, the t without a q-th root: all of them for q = 0
    const interval t = iota_candidates(c, x);
    interval r = interval::emptyset(), outside = t;
    if (q > 0) {
      r = gaol_core::gaol_pown_ll(odd ? cc : cc & interval::positive(), q) & xx;
      outside = odd ? interval::emptyset() : below(t, 0.0);
    } else if (q < 0) {
      // Each sign apart: the hull of both would join them across 0
      r = gaol_core::gaol_pown_ll(cc & interval::positive(), q) & xx;
      if (odd) {
        r |= gaol_core::gaol_pown_ll(cc & interval::negative(), q) & xx;
      }
      r = without_false_point(r, cc, [q](const interval& t) { return gaol_core::nth_root(t, q); });
      outside = odd ? t & interval::zero() : at_most(t, 0.0);
    }
    return unary_rel(c, x, r, outside);
  }

  // The trigonometric and hyperbolic functions, reversing their inverses

  total_interval sin_rel(const total_interval& c, const total_interval& x)
  {
    // asin(t) is in [-pi/2, pi/2], whose ends are no doubles
    const interval cc = c.interval_part();
    interval r = interval::emptyset();
    if (!cc.is_empty() && !bound_greater(cc.left(), gaol_core::gaol_half_pi_dn)
        && !bound_less(cc.right(), -gaol_core::gaol_half_pi_dn)) {
      r = gaol_core::sin(cc & interval(-gaol_core::gaol_half_pi_up, gaol_core::gaol_half_pi_up)) & x.interval_part();
    }
    return unary_rel(c, x, r, outside_unit(iota_candidates(c, x)));
  }

  total_interval cos_rel(const total_interval& c, const total_interval& x)
  {
    // acos(t) is in [0, pi]
    const interval cc = c.interval_part();
    interval r = interval::emptyset();
    if (!cc.is_empty() && !bound_greater(cc.left(), gaol_core::gaol_pi_dn) && !bound_less(cc.right(), 0.0)) {
      r = gaol_core::cos(cc & interval(0.0, gaol_core::gaol_pi_up)) & x.interval_part();
    }
    return unary_rel(c, x, r, outside_unit(iota_candidates(c, x)));
  }

  total_interval tan_rel(const total_interval& c, const total_interval& x)
  {
    // atan(t) is in (-pi/2, pi/2): a bound of c beyond gives an infinite one
    const interval cc = c.interval_part();
    interval r = interval::emptyset();
    if (!cc.is_empty() && !bound_greater(cc.left(), gaol_core::gaol_half_pi_dn)
        && !bound_less(cc.right(), -gaol_core::gaol_half_pi_dn)) {
      const double lo = bound_less(cc.left(), -gaol_core::gaol_half_pi_dn)
        ? -GAOL_INFINITY : gaol_core::tan(interval(cc.left())).left();
      const double hi = bound_greater(cc.right(), gaol_core::gaol_half_pi_dn)
        ? GAOL_INFINITY : gaol_core::tan(interval(cc.right())).right();
      r = interval(lo, hi) & x.interval_part();
    }
    return unary_rel(c, x, r);
  }

  total_interval asinpi_rel(const total_interval& c, const total_interval& x)
  {
    const interval cc = c.interval_part();
    const interval a = gaol_core::asinpi(cc);
    const interval base[2] = { a, interval(1.0) - a };
    return unary_rel(c, x, periodic_hull(cc, base, 2, 2.0, x.interval_part(),
                                         [](const interval& t) { return gaol_core::sinpi(t); }));
  }

  total_interval acospi_rel(const total_interval& c, const total_interval& x)
  {
    const interval cc = c.interval_part();
    const interval a = gaol_core::acospi(cc);
    const interval base[2] = { a, -a };
    return unary_rel(c, x, periodic_hull(cc, base, 2, 2.0, x.interval_part(),
                                         [](const interval& t) { return gaol_core::cospi(t); }));
  }

  total_interval atanpi_rel(const total_interval& c, const total_interval& x)
  {
    const interval cc = c.interval_part();
    const interval base[1] = { gaol_core::atanpi(cc) };
    return unary_rel(c, x, periodic_hull(cc, base, 1, 1.0, x.interval_part(),
                                         [](const interval& t) { return gaol_core::tanpi(t); }),
                     half_integers(iota_candidates(c, x)));
  }

  total_interval sinpi_rel(const total_interval& c, const total_interval& x)
  {
    const interval cc = c.interval_part() & interval(-0.5, 0.5);
    return unary_rel(c, x, gaol_core::sinpi(cc) & x.interval_part(), outside_unit(iota_candidates(c, x)));
  }

  total_interval cospi_rel(const total_interval& c, const total_interval& x)
  {
    const interval cc = c.interval_part() & interval(0.0, 1.0);
    return unary_rel(c, x, gaol_core::cospi(cc) & x.interval_part(), outside_unit(iota_candidates(c, x)));
  }

  total_interval tanpi_rel(const total_interval& c, const total_interval& x)
  {
    // atanpi(t) is in (-1/2, 1/2)
    const interval cc = c.interval_part();
    interval r = interval::emptyset();
    if (!cc.is_empty() && bound_less(cc.left(), 0.5) && bound_greater(cc.right(), -0.5)) {
      const double lo = bound_less_equal(cc.left(), -0.5) ? -GAOL_INFINITY : gaol_core::tanpi(interval(cc.left())).left();
      const double hi = bound_greater_equal(cc.right(), 0.5) ? GAOL_INFINITY : gaol_core::tanpi(interval(cc.right())).right();
      r = interval(lo, hi) & x.interval_part();
    }
    return unary_rel(c, x, r);
  }

  total_interval sinh_rel(const total_interval& c, const total_interval& x)
  {
    return unary_rel(c, x, gaol_core::sinh(c.interval_part()) & x.interval_part());
  }

  total_interval cosh_rel(const total_interval& c, const total_interval& x)
  {
    // acosh(t) >= 0, and has no value for t < 1
    return unary_rel(c, x, gaol_core::cosh(c.interval_part() & interval::positive()) & x.interval_part(),
                     below(iota_candidates(c, x), 1.0));
  }

  total_interval tanh_rel(const total_interval& c, const total_interval& x)
  {
    const interval cc = c.interval_part(), out = iota_candidates(c, x);
    return unary_rel(c, x, without_false_point(gaol_core::tanh(cc) & x.interval_part(), cc,
                                               [](const interval& t) { return gaol_core::atanh(t); }),
                     out.is_empty() ? out : at_most(out, -1.0) | at_least(out, 1.0));
  }

  // The operations: + - * / and fma

  total_interval add_rel(const total_interval& z, const total_interval& y, const total_interval& x)
  {
    const interval c = sought(z, y), s = y.interval_part(), t = x.interval_part();
    return binary_rel(z, y, x, t & (c - s));
  }

  total_interval sub_rel_x(const total_interval& z, const total_interval& y, const total_interval& x)
  {
    const interval c = sought(z, y), s = y.interval_part(), t = x.interval_part();
    return binary_rel(z, y, x, t & (c + s));
  }

  total_interval sub_rel_y(const total_interval& z, const total_interval& x, const total_interval& y)
  {
    const interval c = sought(z, x), s = x.interval_part(), t = y.interval_part();
    return binary_rel(z, x, y, t & (s - c));
  }

  total_interval div_rel(const total_interval& z, const total_interval& y, const total_interval& x)
  {
    const interval c = sought(z, y), s = y.interval_part(), t = x.interval_part();
    return binary_rel(z, y, x, gaol_core::div_rel(c, s, t));
  }

  total_interval div_rel_x(const total_interval& z, const total_interval& y, const total_interval& x)
  {
    // t/s = c where t = c s, s != 0
    const interval c = sought(z, y), s = y.interval_part(), t = x.interval_part();
    interval r = interval::emptyset();
    if (!s.is_empty() && !is_point_zero(s)) {
      r = t & (c*s);
      // 0 is in c s by s = 0 alone where 0 is not in c
      if (is_point_zero(r) && !c.set_contains(0.0)) {
        r = interval::emptyset();
      }
    }
    return binary_rel(z, y, x, r, s.set_contains(0.0) ? t : interval::emptyset());
  }

  total_interval div_rel_y(const total_interval& z, const total_interval& x, const total_interval& y)
  {
    // s/t = c where s = t c, t != 0
    const interval c = sought(z, x), s = x.interval_part(), t = y.interval_part();
    const interval r = gaol_core::div_rel(s, c, t);
    interval outside = interval::emptyset();
    if (z.has_iota() && !s.is_empty()) {
      outside = t & interval::zero();
    }
    return binary_rel(z, x, y, is_point_zero(r) ? interval::emptyset() : r, outside);
  }

  total_interval fma_rel(const total_interval& z, const total_interval& b, const total_interval& d, const total_interval& a)
  {
    // a b + d in z where a b is in z - d
    const interval c = z.interval_part(), s = b.interval_part(), u = d.interval_part(), t = a.interval_part();
    return ternary_rel(z, b, d, a, gaol_core::div_rel(c - u, s, t));
  }

  total_interval fma_addend_rel(const total_interval& z, const total_interval& a, const total_interval& b, const total_interval& d)
  {
    // c - a b, rounded once: c - a*b would lose it where c is next to a b
    const interval c = z.interval_part(), s = a.interval_part(), u = b.interval_part(), t = d.interval_part();
    return ternary_rel(z, a, b, d, t & gaol_core::fma(-s, u, c));
  }

  // min and max

  total_interval max_rel(const total_interval& z, const total_interval& y, const total_interval& x)
  {
    const interval c = sought(z, y), s = y.interval_part(), t = x.interval_part();
    return binary_rel(z, y, x, gaol_core::max_rel(c, s, t));
  }

  total_interval min_rel(const total_interval& z, const total_interval& y, const total_interval& x)
  {
    const interval c = sought(z, y), s = y.interval_part(), t = x.interval_part();
    return binary_rel(z, y, x, gaol_core::min_rel(c, s, t));
  }

  // atan2 has no value at (0, 0)

  total_interval atan2_rel_y(const total_interval& z, const total_interval& x, const total_interval& y)
  {
    const interval c = sought(z, x), s = x.interval_part(), t = y.interval_part();
    return binary_rel(z, x, y, gaol_core::atan2_rel_y(c, s, t), at_origin(s, t));
  }

  total_interval atan2_rel_x(const total_interval& z, const total_interval& y, const total_interval& x)
  {
    const interval c = sought(z, y), s = y.interval_part(), t = x.interval_part();
    return binary_rel(z, y, x, gaol_core::atan2_rel_x(c, s, t), at_origin(s, t));
  }

  // atan2pi(t, s) = c also puts (s, t) on the line t cospi(c) = s sinpi(c).
  // c pi alone is wide where the slope tanpi(c) is steep, pi/2 being no double:
  // at c = 1/2, the line leaves x = 0 only
  total_interval atan2pi_rel_y(const total_interval& z, const total_interval& x, const total_interval& y)
  {
    const interval c = sought(z, x), s = x.interval_part(), t = y.interval_part();
    const interval r = by_quarters(c, [&s, &t](const interval& p) {
      return gaol_core::div_rel(s*gaol_core::sinpi(p), gaol_core::cospi(p), gaol_core::atan2_rel_y(angles_of(p), s, t));
    });
    return binary_rel(z, x, y, r, at_origin(s, t));
  }

  total_interval atan2pi_rel_x(const total_interval& z, const total_interval& y, const total_interval& x)
  {
    const interval c = sought(z, y), s = y.interval_part(), t = x.interval_part();
    const interval r = by_quarters(c, [&s, &t](const interval& p) {
      return gaol_core::div_rel(s*gaol_core::cospi(p), gaol_core::sinpi(p), gaol_core::atan2_rel_x(angles_of(p), s, t));
    });
    return binary_rel(z, y, x, r, at_origin(s, t));
  }

  // GAOL's pow has no value for t < 0 with a non-integer exponent, nor for
  // t = 0 with a negative one

  total_interval pow_rel(const total_interval& z, const total_interval& y, const total_interval& x)
  {
    const interval c = sought(z, y), s = y.interval_part(), t = x.interval_part();
    interval outside = interval::emptyset();
    if (z.has_iota() && !s.is_empty()) {
      if (!is_integer_point(s)) {
        outside = below(t, 0.0);
      }
      if (bound_less(s.left(), 0.0)) {
        outside |= t & interval::zero();
      }
    }
    return binary_rel(z, y, x, gaol_core::pow_rel(c, s, t), outside);
  }

  total_interval pow_exponent_rel(const total_interval& z, const total_interval& h, const total_interval& y)
  {
    const interval c = sought(z, h), s = h.interval_part(), t = y.interval_part();
    interval outside = interval::emptyset();
    if (z.has_iota() && !s.is_empty()) {
      if (bound_less(s.left(), 0.0) && !is_integer_point(t)) {
        outside = t;
      }
      if (s.set_contains(0.0)) {
        outside |= below(t, 0.0);
      }
    }
    return binary_rel(z, h, y, gaol_core::pow_exponent_rel(c, s, t), outside);
  }

  // The pow of IEEE 1788 has no value for t < 0, nor for t = 0 with an
  // exponent <= 0

  total_interval pow_standard_rel(const total_interval& z, const total_interval& y, const total_interval& x)
  {
    const interval c = sought(z, y), s = y.interval_part(), t = x.interval_part();
    interval outside = interval::emptyset();
    if (z.has_iota() && !s.is_empty()) {
      outside = below(t, 0.0);
      if (bound_less_equal(s.left(), 0.0)) {
        outside |= t & interval::zero();
      }
    }
    return binary_rel(z, y, x, gaol_core::pow_standard_rel(c, s, t), outside);
  }

  total_interval pow_standard_exponent_rel(const total_interval& z, const total_interval& h, const total_interval& y)
  {
    const interval c = sought(z, h), s = h.interval_part(), t = y.interval_part();
    interval outside = interval::emptyset();
    if (z.has_iota() && !s.is_empty()) {
      if (bound_less(s.left(), 0.0)) {
        outside = t;
      } else if (s.set_contains(0.0)) {
        outside = at_most(t, 0.0);
      }
    }
    return binary_rel(z, h, y, gaol_core::pow_standard_exponent_rel(c, s, t), outside);
  }

  total_interval hypot_rel(const total_interval& z, const total_interval& y, const total_interval& x)
  {
    // t^2 = c^2 - s^2, c >= 0, which grows with c and decreases with |s|
    const interval c = sought(z, y), s = y.interval_part(), t = x.interval_part();
    const interval cc = c & interval::positive();
    interval r = interval::emptyset();
    if (!cc.is_empty() && !s.is_empty() && !t.is_empty()) {
      const interval a = gaol_core::abs(s);
      const double cl = cc.left(), cu = cc.right(), al = a.left(), au = a.right();
      if (!bound_less(cu, al)) {
        double lo = 0.0, hi = GAOL_INFINITY;
        if (bound_greater(cl, au)) {
          lo = root_of_difference_of_squares(cl, au).left();
        }
        if (cu < GAOL_INFINITY) {
          hi = root_of_difference_of_squares(cu, al).right();
        }
        r = gaol_core::invabs_rel(interval(lo, hi), t);
      }
    }
    return binary_rel(z, y, x, r);
  }

  // (1 + t)^s - 1 has a value for t > -1, and for t = -1 where s > 0

  total_interval compoundm1_rel(const total_interval& z, const total_interval& y, const total_interval& x)
  {
    const interval c = sought(z, y), s = y.interval_part(), t = x.interval_part();
    interval r = interval::emptyset(), outside = interval::emptyset();
    if (!c.is_empty() && !s.is_empty() && !t.is_empty()) {
      // s log(1 + t) = log(1 + c), which keeps the precision next to 0
      const interval l = gaol_core::div_rel(gaol_core::log1p(c), s, gaol_core::log1p(t));
      r = without_false_point(gaol_core::expm1(l) & t, c,
                              [&s](const interval& u) { return gaol_core::compoundm1(u, s); });
      if (t.set_contains(-1.0) && c.set_contains(-1.0) && bound_greater(s.right(), 0.0)) {
        r |= interval(-1.0);
      }
    }
    if (z.has_iota() && !s.is_empty()) {
      outside = below(t, -1.0);
      if (bound_less_equal(s.left(), 0.0)) {
        outside |= t & interval(-1.0);
      }
    }
    return binary_rel(z, y, x, r, outside);
  }

  total_interval compoundm1_exponent_rel(const total_interval& z, const total_interval& h, const total_interval& y)
  {
    const interval c = sought(z, h), s = h.interval_part(), t = y.interval_part();
    interval r = interval::emptyset(), outside = interval::emptyset();
    if (!c.is_empty() && !s.is_empty() && !t.is_empty()) {
      r = gaol_core::div_rel(gaol_core::log1p(c), gaol_core::log1p(s), t);
      if (s.set_contains(-1.0) && c.set_contains(-1.0)) {
        r |= above(t, 0.0);
      }
      r = without_false_point(r, c, [&s](const interval& u) { return gaol_core::compoundm1(s, u); });
    }
    if (z.has_iota() && !s.is_empty()) {
      if (bound_less(s.left(), -1.0)) {
        outside = t;
      } else if (s.set_contains(-1.0)) {
        outside = at_most(t, 0.0);
      }
    }
    return binary_rel(z, h, y, r, outside);
  }

} // namespace total
} // namespace gaol_detail
