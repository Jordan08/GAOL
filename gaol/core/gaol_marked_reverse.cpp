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
  \file   gaol_marked_reverse.cpp
  \brief  The reverse (relational) functions of every kind of interval (GAOL v5)

  Each one contracts an argument of a constraint: the hull of the values t of
  x for which the constraint holds. A reverse is written once, on interval
  parts, as two functions: real(), its solutions where the reversed function
  has a value, and outside(), the hull of the t of x where it has none. What a
  kind of interval makes of the two is written once for each number of
  arguments, in unary_rel(), binary_rel() and ternary_rel():
  - a bare interval takes real();
  - a decorated interval takes real() too, decorated trv, and is NaI where an
    argument is NaI (12.12.4, 11.7.1). Its iota is not used;
  - a total interval takes real(), and outside() and iota by the rules below.
  For the three kinds, an argument that holds no interval gives the empty set
  after one InvalidOperand signal, where the mode of the thread asks for it.
  The bare reverses that gaol_interval_relational.cpp defines are not made
  here.

  For total intervals (P. Filiol, T. Bollengier, L. Jaulin and J.-C. Le Lann,
  "A new interval arithmetic to generate the complementary of contractors",
  proposition 5 and algorithm 3 for one argument, section III.B for two), the
  values include iota. A constraint f(t) = z, z in c, holds
  - for a real t where f has a value, when that value is in c: real();
  - for a real t where f has none, f(t) = iota, when c holds iota;
  - for t = iota, f(iota) = iota, when c holds iota.

  With a second argument s of the function, taken in y:
  - y with no value at all (the empty set without iota) leaves no t;
  - where c and y both hold iota, every real t is a solution, s = iota giving
    iota: nothing is contracted;
  - otherwise s = iota is no use, and the real t are those of real(), with,
    where c holds iota, those for which f(t, s) has no value for some real s
    of y;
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

// A function kept out of line (see periodic_hull())
#if defined(__GNUC__) || defined(__clang__)
#  define GAOL_REVERSE_NOINLINE __attribute__((noinline))
#elif defined(_MSC_VER)
#  define GAOL_REVERSE_NOINLINE __declspec(noinline)
#else
#  define GAOL_REVERSE_NOINLINE
#endif

namespace {

  using gaol_core::interval;
  using gaol_core::decorated_interval;
  using gaol_core::decoration;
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

  inline interval nowhere(const interval&)
  {
    return interval::emptyset();
  }

  inline interval nowhere_2(const interval&, const interval&)
  {
    return interval::emptyset();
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

  // The decorated result of a reverse: r, its bare solutions, decorated trv
  inline decorated_interval trivial(const interval& r)
  {
    return gaol_detail::make_decorated(r, decoration::trv);
  }

  /*
    The helpers check the rounding direction after the NaI and the invalid
    operands, and before real() and outside() read a bound: upward, the flush
    modes cleared, as every operation that computes bounds (GAOL v5), and not
    only in the operations they call: a solution can be empty after comparisons
    of bounds alone, and periodic_hull() computes on doubles, which would be
    done as the program has them with GAOL_PRESERVE_ROUNDING, where -0 + 0 is
    -0 rounding downward and two subnormal bounds compare equal under
    denormals-are-zero
  */

  // The reverse of a function of one argument: real(c, x) and outside(x)
  template <class Real, class Outside>
  inline interval unary_rel(const interval& c, const interval& x, Real real, Outside)
  {
    if (gaol_detail::invalid_operand(c, x)) {
      return interval::emptyset();
    }
    GAOL_RND_ENTER();
    const interval r = real(c, x);
    GAOL_RND_LEAVE();
    return r;
  }

  template <class Real, class Outside>
  inline decorated_interval unary_rel(const decorated_interval& c, const decorated_interval& x, Real real, Outside)
  {
    if (c.is_nai() || x.is_nai()) {
      return gaol_core::nai();
    }
    if (gaol_detail::invalid_operand(c.interval_part(), x.interval_part())) {
      return trivial(interval::emptyset());
    }
    GAOL_RND_ENTER();
    const interval r = real(c.interval_part(), x.interval_part());
    GAOL_RND_LEAVE();
    return trivial(r);
  }

  template <class Real, class Outside>
  inline total_interval unary_rel(const total_interval& c, const total_interval& x, Real real, Outside outside)
  {
    if (gaol_detail::invalid_operand(c.interval_part(), x.interval_part())) {
      return total_interval(interval::emptyset());
    }
    GAOL_RND_ENTER();
    interval r = real(c.interval_part(), x.interval_part());
    if (c.has_iota()) {
      r |= outside(x.interval_part());
    }
    GAOL_RND_LEAVE();
    return total_of(r, c.has_iota() && x.has_iota());
  }

  // The same for a function that has a value everywhere
  template <class D, class Real>
  inline D unary_rel(const D& c, const D& x, Real real)
  {
    return unary_rel(c, x, real, nowhere);
  }

  // The reverse of a function of two arguments, the other one in y: real(c, y,
  // x), and outside(y, x), for some s of y
  template <class Real, class Outside>
  inline interval binary_rel(const interval& c, const interval& y, const interval& x, Real real, Outside)
  {
    if (gaol_detail::invalid_operand(c, y, x) || y.is_empty()) {
      return interval::emptyset();
    }
    GAOL_RND_ENTER();
    const interval r = real(c, y, x);
    GAOL_RND_LEAVE();
    return r;
  }

  template <class Real, class Outside>
  inline decorated_interval binary_rel(const decorated_interval& c, const decorated_interval& y,
                                       const decorated_interval& x, Real real, Outside)
  {
    if (c.is_nai() || y.is_nai() || x.is_nai()) {
      return gaol_core::nai();
    }
    const interval s = y.interval_part();
    if (gaol_detail::invalid_operand(c.interval_part(), s, x.interval_part()) || s.is_empty()) {
      return trivial(interval::emptyset());
    }
    GAOL_RND_ENTER();
    const interval r = real(c.interval_part(), s, x.interval_part());
    GAOL_RND_LEAVE();
    return trivial(r);
  }

  template <class Real, class Outside>
  inline total_interval binary_rel(const total_interval& c, const total_interval& y, const total_interval& x,
                                   Real real, Outside outside)
  {
    if (gaol_detail::invalid_operand(c.interval_part(), y.interval_part(), x.interval_part()) || has_no_value(y)) {
      return total_interval(interval::emptyset());
    }
    interval r;
    if (c.has_iota() && y.has_iota()) {
      r = x.interval_part(); // a copy, which needs no check
    } else {
      GAOL_RND_ENTER();
      r = real(c.interval_part(), y.interval_part(), x.interval_part());
      if (c.has_iota()) {
        r |= outside(y.interval_part(), x.interval_part());
      }
      GAOL_RND_LEAVE();
    }
    return total_of(r, c.has_iota() && x.has_iota());
  }

  // The same with two other arguments, for a function that has a value
  // everywhere
  template <class Real>
  inline interval ternary_rel(const interval& c, const interval& y, const interval& z, const interval& x, Real real)
  {
    if (gaol_detail::invalid_operand(c, y, z) || gaol_detail::invalid_operand(x) || y.is_empty() || z.is_empty()) {
      return interval::emptyset();
    }
    GAOL_RND_ENTER();
    const interval r = real(c, y, z, x);
    GAOL_RND_LEAVE();
    return r;
  }

  template <class Real>
  inline decorated_interval ternary_rel(const decorated_interval& c, const decorated_interval& y,
                                        const decorated_interval& z, const decorated_interval& x, Real real)
  {
    if (c.is_nai() || y.is_nai() || z.is_nai() || x.is_nai()) {
      return gaol_core::nai();
    }
    const interval s = y.interval_part(), u = z.interval_part();
    if (gaol_detail::invalid_operand(c.interval_part(), s, u) || gaol_detail::invalid_operand(x.interval_part())
        || s.is_empty() || u.is_empty()) {
      return trivial(interval::emptyset());
    }
    GAOL_RND_ENTER();
    const interval r = real(c.interval_part(), s, u, x.interval_part());
    GAOL_RND_LEAVE();
    return trivial(r);
  }

  template <class Real>
  inline total_interval ternary_rel(const total_interval& c, const total_interval& y, const total_interval& z,
                                    const total_interval& x, Real real)
  {
    if (gaol_detail::invalid_operand(c.interval_part(), y.interval_part(), z.interval_part())
        || gaol_detail::invalid_operand(x.interval_part()) || has_no_value(y) || has_no_value(z)) {
      return total_interval(interval::emptyset());
    }
    interval r;
    if (c.has_iota() && (y.has_iota() || z.has_iota())) {
      r = x.interval_part(); // a copy, which needs no check
    } else {
      GAOL_RND_ENTER();
      r = real(c.interval_part(), y.interval_part(), z.interval_part(), x.interval_part());
      GAOL_RND_LEAVE();
    }
    return total_of(r, c.has_iota() && x.has_iota());
  }

  /*
    The t of x whose rounding to the nearest integer is in c: those within 1/2
    of the integers of c. The ends at 1/2 are solutions or not by the tie
    rule, which only matters where x meets them in one point
  */
  template <class Round>
  GAOL_REVERSE_NOINLINE interval nearest_rel(const interval& c, const interval& x, Round round)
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
    and the bound of x is kept. A function of its own, as nearest_rel(): in
    the body of the function that checks the rounding direction, GCC does not
    keep the arithmetic on doubles between the check and the restoration with
    GAOL_PRESERVE_ROUNDING (tests/tools/asm-order/check_order.py)
  */
  template <class F>
  GAOL_REVERSE_NOINLINE interval periodic_hull(const interval& c, const interval* base, int n, double period,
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

// The reverses, each written once: D is interval, decorated_interval or
// total_interval, and c, y, x... are named as the arguments of a reverse
namespace {
namespace reverse_of {

  // The reverses of the functions of one argument that have a value everywhere

  template <class D>
  inline D sqrt_rel(const D& c, const D& x)
  {
    return unary_rel(c, x, [](const interval& s, const interval& t) { return gaol_core::sqrt_rel(s, t); });
  }

  template <class D>
  inline D invabs_rel(const D& c, const D& x)
  {
    return unary_rel(c, x, [](const interval& s, const interval& t) { return gaol_core::invabs_rel(s, t); });
  }

  template <class D>
  inline D asin_rel(const D& c, const D& x)
  {
    return unary_rel(c, x, [](const interval& s, const interval& t) { return gaol_core::asin_rel(s, t); });
  }

  template <class D>
  inline D acos_rel(const D& c, const D& x)
  {
    return unary_rel(c, x, [](const interval& s, const interval& t) { return gaol_core::acos_rel(s, t); });
  }

  template <class D>
  inline D atan_rel(const D& c, const D& x)
  {
    // tan has no value at pi/2 + k pi, the zeros of cos
    return unary_rel(c, x, [](const interval& s, const interval& t) { return gaol_core::atan_rel(s, t); },
                     [](const interval& t) { return gaol_core::acos_rel(interval::zero(), t); });
  }

  template <class D>
  inline D acosh_rel(const D& c, const D& x)
  {
    return unary_rel(c, x, [](const interval& s, const interval& t) { return gaol_core::acosh_rel(s, t); });
  }

  template <class D>
  inline D asinh_rel(const D& c, const D& x)
  {
    return unary_rel(c, x, [](const interval& s, const interval& t) { return gaol_core::asinh_rel(s, t); });
  }

  template <class D>
  inline D atanh_rel(const D& c, const D& x)
  {
    return unary_rel(c, x, [](const interval& s, const interval& t) { return gaol_core::atanh_rel(s, t); });
  }

  template <class D>
  inline D floor_rel(const D& c, const D& x)
  {
    return unary_rel(c, x, [](const interval& s, const interval& t) { return gaol_core::floor_rel(s, t); });
  }

  template <class D>
  inline D sign_rel(const D& c, const D& x)
  {
    return unary_rel(c, x, [](const interval& s, const interval& t) { return gaol_core::sign_rel(s, t); });
  }

  template <class D>
  inline D ceil_rel(const D& c, const D& x)
  {
    // ceil(t) = -floor(-t), exactly
    return unary_rel(c, x, [](const interval& s, const interval& t) { return -gaol_core::floor_rel(-s, -t); });
  }

  template <class D>
  inline D trunc_rel(const D& c, const D& x)
  {
    // trunc is floor from 0 up, and ceil from 0 down
    return unary_rel(c, x, [](const interval& s, const interval& t) {
      const interval up = gaol_core::floor_rel(s, t & interval::positive());
      const interval down = -gaol_core::floor_rel(-s, -(t & interval::negative()));
      return up | down;
    });
  }

  template <class D>
  inline D round_ties_to_even_rel(const D& c, const D& x)
  {
    return unary_rel(c, x, [](const interval& s, const interval& t) {
      return nearest_rel(s, t, [](const interval& u) { return gaol_core::round_ties_to_even(u); });
    });
  }

  template <class D>
  inline D round_ties_to_away_rel(const D& c, const D& x)
  {
    return unary_rel(c, x, [](const interval& s, const interval& t) {
      return nearest_rel(s, t, [](const interval& u) { return gaol_core::round_ties_to_away(u); });
    });
  }

  // GAOL has no reverse of erf: x is kept where it holds a solution or may
  template <class D>
  inline D erf_rel(const D& c, const D& x)
  {
    return unary_rel(c, x, [](const interval& s, const interval& t) {
      const bool some = !s.is_empty() && bound_greater(s.right(), -1.0) && bound_less(s.left(), 1.0)
        && !(gaol_core::erf(t) & s).is_empty();
      return some ? t : interval::emptyset();
    });
  }

  template <class D>
  inline D erfc_rel(const D& c, const D& x)
  {
    return unary_rel(c, x, [](const interval& s, const interval& t) {
      const bool some = !s.is_empty() && bound_greater(s.right(), 0.0) && bound_less(s.left(), 2.0)
        && !(gaol_core::erfc(t) & s).is_empty();
      return some ? t : interval::emptyset();
    });
  }

  // The logarithms, reversed by the exponentials: a total function each

  template <class D>
  inline D log_rel(const D& c, const D& x)
  {
    return unary_rel(c, x, [](const interval& s, const interval& t) { return gaol_core::log(s) & t; });
  }

  template <class D>
  inline D log2_rel(const D& c, const D& x)
  {
    return unary_rel(c, x, [](const interval& s, const interval& t) { return gaol_core::log2(s) & t; });
  }

  template <class D>
  inline D log10_rel(const D& c, const D& x)
  {
    return unary_rel(c, x, [](const interval& s, const interval& t) { return gaol_core::log10(s) & t; });
  }

  template <class D>
  inline D log1p_rel(const D& c, const D& x)
  {
    return unary_rel(c, x, [](const interval& s, const interval& t) { return gaol_core::log1p(s) & t; });
  }

  template <class D>
  inline D log2p1_rel(const D& c, const D& x)
  {
    return unary_rel(c, x, [](const interval& s, const interval& t) { return gaol_core::log2p1(s) & t; });
  }

  template <class D>
  inline D log10p1_rel(const D& c, const D& x)
  {
    return unary_rel(c, x, [](const interval& s, const interval& t) { return gaol_core::log10p1(s) & t; });
  }

  // The exponentials, reversing the logarithms, which have no value for
  // t <= 0, or t <= -1 for those of 1 + t

  template <class D>
  inline D exp_rel(const D& c, const D& x)
  {
    return unary_rel(c, x,
                     [](const interval& s, const interval& t) {
                       return without_false_point(gaol_core::exp(s) & t, s, [](const interval& u) { return gaol_core::log(u); });
                     },
                     [](const interval& t) { return at_most(t, 0.0); });
  }

  template <class D>
  inline D exp2_rel(const D& c, const D& x)
  {
    return unary_rel(c, x,
                     [](const interval& s, const interval& t) {
                       return without_false_point(gaol_core::exp2(s) & t, s, [](const interval& u) { return gaol_core::log2(u); });
                     },
                     [](const interval& t) { return at_most(t, 0.0); });
  }

  template <class D>
  inline D exp10_rel(const D& c, const D& x)
  {
    return unary_rel(c, x,
                     [](const interval& s, const interval& t) {
                       return without_false_point(gaol_core::exp10(s) & t, s, [](const interval& u) { return gaol_core::log10(u); });
                     },
                     [](const interval& t) { return at_most(t, 0.0); });
  }

  template <class D>
  inline D expm1_rel(const D& c, const D& x)
  {
    return unary_rel(c, x,
                     [](const interval& s, const interval& t) {
                       return without_false_point(gaol_core::expm1(s) & t, s, [](const interval& u) { return gaol_core::log1p(u); });
                     },
                     [](const interval& t) { return at_most(t, -1.0); });
  }

  template <class D>
  inline D exp2m1_rel(const D& c, const D& x)
  {
    return unary_rel(c, x,
                     [](const interval& s, const interval& t) {
                       return without_false_point(gaol_core::exp2m1(s) & t, s, [](const interval& u) { return gaol_core::log2p1(u); });
                     },
                     [](const interval& t) { return at_most(t, -1.0); });
  }

  template <class D>
  inline D exp10m1_rel(const D& c, const D& x)
  {
    return unary_rel(c, x,
                     [](const interval& s, const interval& t) {
                       return without_false_point(gaol_core::exp10m1(s) & t, s, [](const interval& u) { return gaol_core::log10p1(u); });
                     },
                     [](const interval& t) { return at_most(t, -1.0); });
  }

  // The powers and roots of one argument

  template <class D>
  inline D sqr_rel(const D& c, const D& x)
  {
    return unary_rel(c, x, [](const interval& s, const interval& t) { return gaol_core::sqr(s & interval::positive()) & t; },
                     [](const interval& t) { return below(t, 0.0); });
  }

  template <class D>
  inline D rsqrt_rel(const D& c, const D& x)
  {
    // 1/sqrt(t) = s > 0 where t = s^-2
    return unary_rel(c, x,
                     [](const interval& s, const interval& t) {
                       const interval r = gaol_core::gaol_pown_ll(s & interval::positive(), -2) & t;
                       return without_false_point(r, s, [](const interval& u) { return gaol_core::rsqrt(u); });
                     },
                     [](const interval& t) { return at_most(t, 0.0); });
  }

  template <class D>
  inline D inverse_rel(const D& c, const D& x)
  {
    // 1/t = s where 1 = t s
    return unary_rel(c, x,
                     [](const interval& s, const interval& t) {
                       const interval r = gaol_core::div_rel(interval(1.0), s, t);
                       return without_false_point(r, s, [](const interval& u) { return gaol_core::inverse(u); });
                     },
                     [](const interval& t) { return t & interval::zero(); });
  }

  template <class D>
  inline D nth_root_rel(const D& c, long long q, const D& x)
  {
    // t^q has no value at 0 for q < 0
    return unary_rel(c, x, [q](const interval& s, const interval& t) { return gaol_core::nth_root_rel(s, q, t); },
                     [q](const interval& t) { return q < 0 ? t & interval::zero() : interval::emptyset(); });
  }

  template <class D>
  inline D pown_rel(const D& c, long long q, const D& x)
  {
    // The t whose q-th root s is in c: t = s^q, s >= 0 for an even q, s != 0
    // for q < 0; nth_root(t, 0) has no value
    return unary_rel(c, x,
                     [q](const interval& s, const interval& t) {
                       const bool odd = (q % 2) != 0;
                       interval r = interval::emptyset();
                       if (q > 0) {
                         r = gaol_core::gaol_pown_ll(odd ? s : s & interval::positive(), q) & t;
                       } else if (q < 0) {
                         // Each sign apart: the hull of both would join them across 0
                         r = gaol_core::gaol_pown_ll(s & interval::positive(), q) & t;
                         if (odd) {
                           r |= gaol_core::gaol_pown_ll(s & interval::negative(), q) & t;
                         }
                         r = without_false_point(r, s, [q](const interval& u) { return gaol_core::nth_root(u, q); });
                       }
                       return r;
                     },
                     [q](const interval& t) {
                       const bool odd = (q % 2) != 0;
                       if (q == 0) {
                         return t;
                       }
                       if (q > 0) {
                         return odd ? interval::emptyset() : below(t, 0.0);
                       }
                       return odd ? t & interval::zero() : at_most(t, 0.0);
                     });
  }

  // The trigonometric and hyperbolic functions, reversing their inverses

  template <class D>
  inline D sin_rel(const D& c, const D& x)
  {
    // asin(t) is in [-pi/2, pi/2], whose ends are no doubles
    return unary_rel(c, x,
                     [](const interval& s, const interval& t) {
                       if (s.is_empty() || bound_greater(s.left(), gaol_core::gaol_half_pi_dn)
                           || bound_less(s.right(), -gaol_core::gaol_half_pi_dn)) {
                         return interval::emptyset();
                       }
                       return gaol_core::sin(s & interval(-gaol_core::gaol_half_pi_up, gaol_core::gaol_half_pi_up)) & t;
                     },
                     outside_unit);
  }

  template <class D>
  inline D cos_rel(const D& c, const D& x)
  {
    // acos(t) is in [0, pi]
    return unary_rel(c, x,
                     [](const interval& s, const interval& t) {
                       if (s.is_empty() || bound_greater(s.left(), gaol_core::gaol_pi_dn) || bound_less(s.right(), 0.0)) {
                         return interval::emptyset();
                       }
                       return gaol_core::cos(s & interval(0.0, gaol_core::gaol_pi_up)) & t;
                     },
                     outside_unit);
  }

  template <class D>
  inline D tan_rel(const D& c, const D& x)
  {
    // atan(t) is in (-pi/2, pi/2): a bound of c beyond gives an infinite one
    return unary_rel(c, x, [](const interval& s, const interval& t) {
      if (s.is_empty() || bound_greater(s.left(), gaol_core::gaol_half_pi_dn)
          || bound_less(s.right(), -gaol_core::gaol_half_pi_dn)) {
        return interval::emptyset();
      }
      const double lo = bound_less(s.left(), -gaol_core::gaol_half_pi_dn)
        ? -GAOL_INFINITY : gaol_core::tan(interval(s.left())).left();
      const double hi = bound_greater(s.right(), gaol_core::gaol_half_pi_dn)
        ? GAOL_INFINITY : gaol_core::tan(interval(s.right())).right();
      return interval(lo, hi) & t;
    });
  }

  template <class D>
  inline D asinpi_rel(const D& c, const D& x)
  {
    return unary_rel(c, x,
                     [](const interval& s, const interval& t) {
                       const interval a = gaol_core::asinpi(s);
                       const interval base[2] = { a, interval(1.0) - a };
                       return periodic_hull(s, base, 2, 2.0, t, [](const interval& u) { return gaol_core::sinpi(u); });
                     });
  }

  template <class D>
  inline D acospi_rel(const D& c, const D& x)
  {
    return unary_rel(c, x,
                     [](const interval& s, const interval& t) {
                       const interval a = gaol_core::acospi(s);
                       const interval base[2] = { a, -a };
                       return periodic_hull(s, base, 2, 2.0, t, [](const interval& u) { return gaol_core::cospi(u); });
                     });
  }

  template <class D>
  inline D atanpi_rel(const D& c, const D& x)
  {
    return unary_rel(c, x,
                     [](const interval& s, const interval& t) {
                       const interval a = gaol_core::atanpi(s);
                       const interval base[1] = { a };
                       return periodic_hull(s, base, 1, 1.0, t, [](const interval& u) { return gaol_core::tanpi(u); });
                     },
                     half_integers);
  }

  template <class D>
  inline D sinpi_rel(const D& c, const D& x)
  {
    return unary_rel(c, x, [](const interval& s, const interval& t) { return gaol_core::sinpi(s & interval(-0.5, 0.5)) & t; },
                     outside_unit);
  }

  template <class D>
  inline D cospi_rel(const D& c, const D& x)
  {
    return unary_rel(c, x, [](const interval& s, const interval& t) { return gaol_core::cospi(s & interval(0.0, 1.0)) & t; },
                     outside_unit);
  }

  template <class D>
  inline D tanpi_rel(const D& c, const D& x)
  {
    // atanpi(t) is in (-1/2, 1/2)
    return unary_rel(c, x, [](const interval& s, const interval& t) {
      if (s.is_empty() || !bound_less(s.left(), 0.5) || !bound_greater(s.right(), -0.5)) {
        return interval::emptyset();
      }
      const double lo = bound_less_equal(s.left(), -0.5) ? -GAOL_INFINITY : gaol_core::tanpi(interval(s.left())).left();
      const double hi = bound_greater_equal(s.right(), 0.5) ? GAOL_INFINITY : gaol_core::tanpi(interval(s.right())).right();
      return interval(lo, hi) & t;
    });
  }

  template <class D>
  inline D sinh_rel(const D& c, const D& x)
  {
    return unary_rel(c, x, [](const interval& s, const interval& t) { return gaol_core::sinh(s) & t; });
  }

  template <class D>
  inline D cosh_rel(const D& c, const D& x)
  {
    // acosh(t) >= 0, and has no value for t < 1
    return unary_rel(c, x, [](const interval& s, const interval& t) { return gaol_core::cosh(s & interval::positive()) & t; },
                     [](const interval& t) { return below(t, 1.0); });
  }

  template <class D>
  inline D tanh_rel(const D& c, const D& x)
  {
    return unary_rel(c, x,
                     [](const interval& s, const interval& t) {
                       return without_false_point(gaol_core::tanh(s) & t, s, [](const interval& u) { return gaol_core::atanh(u); });
                     },
                     [](const interval& t) { return at_most(t, -1.0) | at_least(t, 1.0); });
  }

  // The operations: + - * / and fma

  template <class D>
  inline D add_rel(const D& z, const D& y, const D& x)
  {
    return binary_rel(z, y, x, [](const interval& c, const interval& s, const interval& t) { return t & (c - s); },
                      nowhere_2);
  }

  template <class D>
  inline D sub_rel_x(const D& z, const D& y, const D& x)
  {
    return binary_rel(z, y, x, [](const interval& c, const interval& s, const interval& t) { return t & (c + s); },
                      nowhere_2);
  }

  template <class D>
  inline D sub_rel_y(const D& z, const D& x, const D& y)
  {
    return binary_rel(z, x, y, [](const interval& c, const interval& s, const interval& t) { return t & (s - c); },
                      nowhere_2);
  }

  template <class D>
  inline D div_rel(const D& z, const D& y, const D& x)
  {
    return binary_rel(z, y, x, [](const interval& c, const interval& s, const interval& t) { return gaol_core::div_rel(c, s, t); },
                      nowhere_2);
  }

  template <class D>
  inline D div_rel_x(const D& z, const D& y, const D& x)
  {
    // t/s = c where t = c s, s != 0
    return binary_rel(z, y, x,
                      [](const interval& c, const interval& s, const interval& t) {
                        if (s.is_empty() || is_point_zero(s)) {
                          return interval::emptyset();
                        }
                        const interval r = t & (c*s);
                        // 0 is in c s by s = 0 alone where 0 is not in c
                        return (is_point_zero(r) && !c.set_contains(0.0)) ? interval::emptyset() : r;
                      },
                      [](const interval& s, const interval& t) { return s.set_contains(0.0) ? t : interval::emptyset(); });
  }

  template <class D>
  inline D div_rel_y(const D& z, const D& x, const D& y)
  {
    // s/t = c where s = t c, t != 0
    return binary_rel(z, x, y,
                      [](const interval& c, const interval& s, const interval& t) {
                        const interval r = gaol_core::div_rel(s, c, t);
                        return is_point_zero(r) ? interval::emptyset() : r;
                      },
                      [](const interval& s, const interval& t) { return s.is_empty() ? s : t & interval::zero(); });
  }

  /*
    The t of x with s t + u in c, s t being in c - u. Where c - u overflows,
    c and u bounded, the halves of c and u, exact but for the subnormals and
    rounded outwards, give its half, whose quotient by the half of s is the
    same: with c = u = 1e308 in magnitude, c - u was [DBL_MAX, +oo] and t was
    [1.79, +oo] where it is [2]
  */
  inline interval factor_rel(const interval& c, const interval& s, const interval& u, const interval& t)
  {
    const auto bounded = [](const interval& x) { return x.left() > -GAOL_INFINITY && x.right() < GAOL_INFINITY; };
    const interval d = c - u;
    const interval r = gaol_core::div_rel(d, s, t);
    if (!d.is_empty() && !bounded(d) && bounded(c) && bounded(u)) {
      return r & gaol_core::div_rel(0.5*c - 0.5*u, 0.5*s, t);
    }
    return r;
  }

  template <class D>
  inline D fma_rel(const D& z, const D& b, const D& d, const D& a)
  {
    // a b + d in z where a b is in z - d
    return ternary_rel(z, b, d, a, factor_rel);
  }

  template <class D>
  inline D fma_addend_rel(const D& z, const D& a, const D& b, const D& d)
  {
    // c - a b, rounded once: c - a*b would lose it where c is next to a b
    return ternary_rel(z, a, b, d, [](const interval& c, const interval& s, const interval& u, const interval& t) {
      return t & gaol_core::fma(-s, u, c);
    });
  }

  // min and max

  template <class D>
  inline D max_rel(const D& z, const D& y, const D& x)
  {
    return binary_rel(z, y, x, [](const interval& c, const interval& s, const interval& t) { return gaol_core::max_rel(c, s, t); },
                      nowhere_2);
  }

  template <class D>
  inline D min_rel(const D& z, const D& y, const D& x)
  {
    return binary_rel(z, y, x, [](const interval& c, const interval& s, const interval& t) { return gaol_core::min_rel(c, s, t); },
                      nowhere_2);
  }

  // atan2 has no value at (0, 0)

  template <class D>
  inline D atan2_rel_y(const D& z, const D& x, const D& y)
  {
    return binary_rel(z, x, y,
                      [](const interval& c, const interval& s, const interval& t) { return gaol_core::atan2_rel_y(c, s, t); },
                      [](const interval& s, const interval& t) { return s.set_contains(0.0) ? t & interval::zero() : interval::emptyset(); });
  }

  template <class D>
  inline D atan2_rel_x(const D& z, const D& y, const D& x)
  {
    return binary_rel(z, y, x,
                      [](const interval& c, const interval& s, const interval& t) { return gaol_core::atan2_rel_x(c, s, t); },
                      [](const interval& s, const interval& t) { return s.set_contains(0.0) ? t & interval::zero() : interval::emptyset(); });
  }

  // atan2pi(t, s) = c also puts (s, t) on the line t cospi(c) = s sinpi(c).
  // c pi alone is wide where the slope tanpi(c) is steep, pi/2 being no double:
  // at c = 1/2, the line leaves x = 0 only
  template <class D>
  inline D atan2pi_rel_y(const D& z, const D& x, const D& y)
  {
    return binary_rel(z, x, y,
                      [](const interval& c, const interval& s, const interval& t) {
                        return by_quarters(c, [&s, &t](const interval& p) {
                          return gaol_core::div_rel(s*gaol_core::sinpi(p), gaol_core::cospi(p),
                                                    gaol_core::atan2_rel_y(angles_of(p), s, t));
                        });
                      },
                      [](const interval& s, const interval& t) { return s.set_contains(0.0) ? t & interval::zero() : interval::emptyset(); });
  }

  template <class D>
  inline D atan2pi_rel_x(const D& z, const D& y, const D& x)
  {
    return binary_rel(z, y, x,
                      [](const interval& c, const interval& s, const interval& t) {
                        return by_quarters(c, [&s, &t](const interval& p) {
                          return gaol_core::div_rel(s*gaol_core::cospi(p), gaol_core::sinpi(p),
                                                    gaol_core::atan2_rel_x(angles_of(p), s, t));
                        });
                      },
                      [](const interval& s, const interval& t) { return s.set_contains(0.0) ? t & interval::zero() : interval::emptyset(); });
  }

  // GAOL's pow has no value for t < 0 with a non-integer exponent, nor for
  // t = 0 with a negative one

  template <class D>
  inline D pow_rel(const D& z, const D& y, const D& x)
  {
    return binary_rel(z, y, x,
                      [](const interval& c, const interval& s, const interval& t) { return gaol_core::pow_rel(c, s, t); },
                      [](const interval& s, const interval& t) {
                        interval r = interval::emptyset();
                        if (!s.is_empty()) {
                          if (!is_integer_point(s)) {
                            r = below(t, 0.0);
                          }
                          if (bound_less(s.left(), 0.0)) {
                            r |= t & interval::zero();
                          }
                        }
                        return r;
                      });
  }

  template <class D>
  inline D pow_exponent_rel(const D& z, const D& h, const D& y)
  {
    return binary_rel(z, h, y,
                      [](const interval& c, const interval& s, const interval& t) { return gaol_core::pow_exponent_rel(c, s, t); },
                      [](const interval& s, const interval& t) {
                        interval r = interval::emptyset();
                        if (!s.is_empty()) {
                          if (bound_less(s.left(), 0.0) && !is_integer_point(t)) {
                            r = t;
                          }
                          if (s.set_contains(0.0)) {
                            r |= below(t, 0.0);
                          }
                        }
                        return r;
                      });
  }

  // The pow of IEEE 1788 has no value for t < 0, nor for t = 0 with an
  // exponent <= 0

  template <class D>
  inline D pow_standard_rel(const D& z, const D& y, const D& x)
  {
    return binary_rel(z, y, x,
                      [](const interval& c, const interval& s, const interval& t) { return gaol_core::pow_standard_rel(c, s, t); },
                      [](const interval& s, const interval& t) {
                        interval r = interval::emptyset();
                        if (!s.is_empty()) {
                          r = below(t, 0.0);
                          if (bound_less_equal(s.left(), 0.0)) {
                            r |= t & interval::zero();
                          }
                        }
                        return r;
                      });
  }

  template <class D>
  inline D pow_standard_exponent_rel(const D& z, const D& h, const D& y)
  {
    return binary_rel(z, h, y,
                      [](const interval& c, const interval& s, const interval& t) { return gaol_core::pow_standard_exponent_rel(c, s, t); },
                      [](const interval& s, const interval& t) {
                        interval r = interval::emptyset();
                        if (!s.is_empty()) {
                          if (bound_less(s.left(), 0.0)) {
                            r = t;
                          } else if (s.set_contains(0.0)) {
                            r = at_most(t, 0.0);
                          }
                        }
                        return r;
                      });
  }

  template <class D>
  inline D hypot_rel(const D& z, const D& y, const D& x)
  {
    // t^2 = c^2 - s^2, c >= 0, which grows with c and decreases with |s|
    return binary_rel(z, y, x,
                      [](const interval& c, const interval& s, const interval& t) {
                        const interval cc = c & interval::positive();
                        if (cc.is_empty() || s.is_empty() || t.is_empty()) {
                          return interval::emptyset();
                        }
                        const interval a = gaol_core::abs(s);
                        const double cl = cc.left(), cu = cc.right(), al = a.left(), au = a.right();
                        if (bound_less(cu, al)) {
                          return interval::emptyset();
                        }
                        double lo = 0.0, hi = GAOL_INFINITY;
                        if (bound_greater(cl, au)) {
                          lo = root_of_difference_of_squares(cl, au).left();
                        }
                        if (cu < GAOL_INFINITY) {
                          hi = root_of_difference_of_squares(cu, al).right();
                        }
                        return gaol_core::invabs_rel(interval(lo, hi), t);
                      },
                      nowhere_2);
  }

  // (1 + t)^s - 1 has a value for t > -1, and for t = -1 where s > 0

  template <class D>
  inline D compoundm1_rel(const D& z, const D& y, const D& x)
  {
    return binary_rel(z, y, x,
                      [](const interval& c, const interval& s, const interval& t) {
                        if (c.is_empty() || s.is_empty() || t.is_empty()) {
                          return interval::emptyset();
                        }
                        // s log(1 + t) = log(1 + c), which keeps the precision next to 0
                        const interval l = gaol_core::div_rel(gaol_core::log1p(c), s, gaol_core::log1p(t));
                        interval r = without_false_point(gaol_core::expm1(l) & t, c,
                                                         [&s](const interval& u) { return gaol_core::compoundm1(u, s); });
                        if (t.set_contains(-1.0) && c.set_contains(-1.0) && bound_greater(s.right(), 0.0)) {
                          r |= interval(-1.0);
                        }
                        return r;
                      },
                      [](const interval& s, const interval& t) {
                        interval r = interval::emptyset();
                        if (!s.is_empty()) {
                          r = below(t, -1.0);
                          if (bound_less_equal(s.left(), 0.0)) {
                            r |= t & interval(-1.0);
                          }
                        }
                        return r;
                      });
  }

  template <class D>
  inline D compoundm1_exponent_rel(const D& z, const D& h, const D& y)
  {
    return binary_rel(z, h, y,
                      [](const interval& c, const interval& s, const interval& t) {
                        if (c.is_empty() || s.is_empty() || t.is_empty()) {
                          return interval::emptyset();
                        }
                        interval r = gaol_core::div_rel(gaol_core::log1p(c), gaol_core::log1p(s), t);
                        if (s.set_contains(-1.0) && c.set_contains(-1.0)) {
                          r |= above(t, 0.0);
                        }
                        return without_false_point(r, c, [&s](const interval& u) { return gaol_core::compoundm1(s, u); });
                      },
                      [](const interval& s, const interval& t) {
                        interval r = interval::emptyset();
                        if (!s.is_empty()) {
                          if (bound_less(s.left(), -1.0)) {
                            r = t;
                          } else if (s.set_contains(-1.0)) {
                            r = at_most(t, 0.0);
                          }
                        }
                        return r;
                      });
  }

} // namespace reverse_of
} // namespace

// The public functions: GAOL_MARKED_REVERSE_n(), the decorated and total
// reverses of a function of n arguments, which the templates of
// gaol/core/gaol_decorated.h and gaol/core/gaol_iota.h call, and
// GAOL_REVERSE_n(), which adds the bare one
#define GAOL_MARKED_REVERSE_1(name) \
  namespace gaol_detail { \
  namespace dec { decorated_interval name(const decorated_interval& c, const decorated_interval& x) \
    { return reverse_of::name(c, x); } } \
  namespace total { total_interval name(const total_interval& c, const total_interval& x) \
    { return reverse_of::name(c, x); } } \
  }
#define GAOL_MARKED_REVERSE_2(name) \
  namespace gaol_detail { \
  namespace dec { decorated_interval name(const decorated_interval& c, const decorated_interval& y, \
                                          const decorated_interval& x) { return reverse_of::name(c, y, x); } } \
  namespace total { total_interval name(const total_interval& c, const total_interval& y, const total_interval& x) \
    { return reverse_of::name(c, y, x); } } \
  }
#define GAOL_MARKED_REVERSE_3(name) \
  namespace gaol_detail { \
  namespace dec { decorated_interval name(const decorated_interval& c, const decorated_interval& y, \
                                          const decorated_interval& z, const decorated_interval& x) \
    { return reverse_of::name(c, y, z, x); } } \
  namespace total { total_interval name(const total_interval& c, const total_interval& y, const total_interval& z, \
                                        const total_interval& x) { return reverse_of::name(c, y, z, x); } } \
  }
#define GAOL_REVERSE_1(name) \
  GAOL_MARKED_REVERSE_1(name) \
  namespace gaol_core { interval name(const interval& c, const interval& x) { return reverse_of::name(c, x); } }
#define GAOL_REVERSE_2(name) \
  GAOL_MARKED_REVERSE_2(name) \
  namespace gaol_core { interval name(const interval& c, const interval& y, const interval& x) \
    { return reverse_of::name(c, y, x); } }
#define GAOL_REVERSE_3(name) \
  GAOL_MARKED_REVERSE_3(name) \
  namespace gaol_core { interval name(const interval& c, const interval& y, const interval& z, const interval& x) \
    { return reverse_of::name(c, y, z, x); } }

GAOL_MARKED_REVERSE_1(sqrt_rel)
GAOL_MARKED_REVERSE_1(invabs_rel)
GAOL_MARKED_REVERSE_1(asin_rel)
GAOL_MARKED_REVERSE_1(acos_rel)
GAOL_MARKED_REVERSE_1(atan_rel)
GAOL_MARKED_REVERSE_1(acosh_rel)
GAOL_MARKED_REVERSE_1(asinh_rel)
GAOL_MARKED_REVERSE_1(atanh_rel)
GAOL_MARKED_REVERSE_1(floor_rel)
GAOL_MARKED_REVERSE_1(sign_rel)
GAOL_REVERSE_1(ceil_rel)
GAOL_REVERSE_1(trunc_rel)
GAOL_REVERSE_1(round_ties_to_even_rel)
GAOL_REVERSE_1(round_ties_to_away_rel)
GAOL_REVERSE_1(erf_rel)
GAOL_REVERSE_1(erfc_rel)
GAOL_REVERSE_1(log_rel)
GAOL_REVERSE_1(log2_rel)
GAOL_REVERSE_1(log10_rel)
GAOL_REVERSE_1(log1p_rel)
GAOL_REVERSE_1(log2p1_rel)
GAOL_REVERSE_1(log10p1_rel)
GAOL_REVERSE_1(exp_rel)
GAOL_REVERSE_1(exp2_rel)
GAOL_REVERSE_1(exp10_rel)
GAOL_REVERSE_1(expm1_rel)
GAOL_REVERSE_1(exp2m1_rel)
GAOL_REVERSE_1(exp10m1_rel)
GAOL_REVERSE_1(sqr_rel)
GAOL_REVERSE_1(rsqrt_rel)
GAOL_REVERSE_1(inverse_rel)
GAOL_REVERSE_1(sin_rel)
GAOL_REVERSE_1(cos_rel)
GAOL_REVERSE_1(tan_rel)
GAOL_REVERSE_1(asinpi_rel)
GAOL_REVERSE_1(acospi_rel)
GAOL_REVERSE_1(atanpi_rel)
GAOL_REVERSE_1(sinpi_rel)
GAOL_REVERSE_1(cospi_rel)
GAOL_REVERSE_1(tanpi_rel)
GAOL_REVERSE_1(sinh_rel)
GAOL_REVERSE_1(cosh_rel)
GAOL_REVERSE_1(tanh_rel)
GAOL_REVERSE_2(add_rel)
GAOL_REVERSE_2(sub_rel_x)
GAOL_REVERSE_2(sub_rel_y)
GAOL_MARKED_REVERSE_2(div_rel)
GAOL_REVERSE_2(div_rel_x)
GAOL_REVERSE_2(div_rel_y)
GAOL_REVERSE_3(fma_rel)
GAOL_REVERSE_3(fma_addend_rel)
GAOL_MARKED_REVERSE_2(max_rel)
GAOL_MARKED_REVERSE_2(min_rel)
GAOL_MARKED_REVERSE_2(atan2_rel_y)
GAOL_MARKED_REVERSE_2(atan2_rel_x)
GAOL_REVERSE_2(atan2pi_rel_y)
GAOL_REVERSE_2(atan2pi_rel_x)
GAOL_MARKED_REVERSE_2(pow_rel)
GAOL_MARKED_REVERSE_2(pow_exponent_rel)
GAOL_MARKED_REVERSE_2(pow_standard_rel)
GAOL_MARKED_REVERSE_2(pow_standard_exponent_rel)
GAOL_REVERSE_2(hypot_rel)
GAOL_REVERSE_2(compoundm1_rel)
GAOL_REVERSE_2(compoundm1_exponent_rel)

// Those of an integer q; the bare nth_root_rel() is in gaol_interval_relational.cpp
namespace gaol_detail {
namespace dec {
  decorated_interval nth_root_rel(const decorated_interval& c, long long q, const decorated_interval& x)
  {
    return reverse_of::nth_root_rel(c, q, x);
  }
  decorated_interval pown_rel(const decorated_interval& c, long long q, const decorated_interval& x)
  {
    return reverse_of::pown_rel(c, q, x);
  }
} // namespace dec
namespace total {
  total_interval nth_root_rel(const total_interval& c, long long q, const total_interval& x)
  {
    return reverse_of::nth_root_rel(c, q, x);
  }
  total_interval pown_rel(const total_interval& c, long long q, const total_interval& x)
  {
    return reverse_of::pown_rel(c, q, x);
  }
} // namespace total
} // namespace gaol_detail

namespace gaol_core {
  interval pown_rel(const interval& c, long long q, const interval& x)
  {
    return reverse_of::pown_rel(c, q, x);
  }
} // namespace gaol_core
