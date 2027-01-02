/*-*-C++-*------------------------------------------------------------------
 * GAOL -- not Just Another Interval Library
 *--------------------------------------------------------------------------
 * Copyright (c) 2026 ENSTA, France
 *
 * By: Jordan NININ (created 2026-12-30)
 *--------------------------------------------------------------------------
 * GAOL is a software distributed WITHOUT ANY WARRANTY. Read the associated
 * COPYING.LIB file for information.
 *--------------------------------------------------------------------------*/

/*
  The reverse functions written once for every kind of interval
  (gaol/core/gaol_marked_reverse.cpp, GAOL v5). On boxes of intervals, a bare
  reverse is the interval part of the total one without iota, and a decorated
  one is the bare one decorated trv, NaI where an argument is NaI. Each name of
  gaol_ieee1788 is then checked on a point that tells its function from the
  others: the reverse keeps the point t whose image makes c, and empties
  another point, where the function has another value.
*/

#include <iostream>
#include <limits>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

#include "unit_tests.h"
#include <gaol/gaol.h>
#include <gaol/gaol_ieee1788.h>

using gaol::interval;
using gaol::decorated_interval;
using gaol::total_interval;
using gaol::decoration;

namespace {

  // An enumeration as an order, with a unary + of its own, which is not to be
  // called: +q would give it again, and the same function again, for ever
  enum plus_order : int { plus_three = 3 };
  plus_order operator+(plus_order p) { return p; }

  const double inf = std::numeric_limits<double>::infinity();

  typedef interval (*B0)(const interval&);
  typedef decorated_interval (*D0)(const decorated_interval&);
  typedef total_interval (*T0)(const total_interval&);
  typedef interval (*B1)(const interval&, const interval&);
  typedef interval (*B2)(const interval&, const interval&, const interval&);
  typedef interval (*B3)(const interval&, const interval&, const interval&, const interval&);
  typedef decorated_interval (*D1)(const decorated_interval&, const decorated_interval&);
  typedef decorated_interval (*D2)(const decorated_interval&, const decorated_interval&, const decorated_interval&);
  typedef decorated_interval (*D3)(const decorated_interval&, const decorated_interval&, const decorated_interval&,
                                   const decorated_interval&);
  typedef total_interval (*T1)(const total_interval&, const total_interval&);
  typedef total_interval (*T2)(const total_interval&, const total_interval&, const total_interval&);
  typedef total_interval (*T3)(const total_interval&, const total_interval&, const total_interval&, const total_interval&);

  // The empty set, points, intervals of each sign, around 0 and unbounded ones
  std::vector<interval> boxes()
  {
    return { interval::emptyset(), interval(0.0), interval(1.0), interval(-1.0), interval(0.5, 2.0),
             interval(-2.0, -0.5), interval(-1.0, 1.0), interval(-3.0, 5.0), interval(2.0, inf),
             interval(-inf, 0.0), interval(), interval(0.25), interval(-0.75, 0.5), interval(10.0, 11.0) };
  }

  decorated_interval dec(const interval& x) { return gaol::new_dec(x); }
  total_interval tot(const interval& x) { return total_interval(x); }

  // A decorated result against the bare one of its interval parts
  bool is_trivial(const decorated_interval& r, const interval& bare)
  {
    return !r.is_nai() && r.decoration_part() == decoration::trv && r.interval_part().set_eq(bare);
  }

  bool is_without_iota(const total_interval& r, const interval& bare)
  {
    return !r.has_iota() && r.interval_part().set_eq(bare);
  }

  // x with iota, or without it, as the bit i of flags says
  decorated_interval dec_by(const interval& x, unsigned flags, int i)
  {
    return (flags >> i & 1u) != 0 ? decorated_interval::with_iota(x) : dec(x);
  }
  total_interval tot_by(const interval& x, unsigned flags, int i)
  {
    return (flags >> i & 1u) != 0 ? total_interval::with_iota(x) : total_interval(x);
  }

  // A decorated result against the total one of the same parts and iota
  bool is_as_total(const decorated_interval& r, const total_interval& t)
  {
    return !r.is_nai() && r.decoration_part() == decoration::trv && r.interval_part().set_eq(t.interval_part())
           && r.has_iota() == t.has_iota();
  }

  // What failed, for the message of the test
  std::string failures;

  void check(const char* name, bool right)
  {
    if (!right && failures.find(name) == std::string::npos) {
      failures += std::string(name) + " ";
    }
  }

  bool none_failed()
  {
    if (!failures.empty()) {
      std::cerr << "failed: " << failures << std::endl;
    }
    return failures.empty();
  }

  void three_kinds(const char* name, B1 bare, D1 decorated, T1 total)
  {
    for (const interval& c : boxes()) {
      for (const interval& x : boxes()) {
        const interval r = bare(c, x);
        check(name, is_without_iota(total(tot(c), tot(x)), r));
        check(name, is_trivial(decorated(dec(c), dec(x)), r));
        for (unsigned i = 0; i < 4; ++i) {
          check(name, is_as_total(decorated(dec_by(c, i, 0), dec_by(x, i, 1)), total(tot_by(c, i, 0), tot_by(x, i, 1))));
        }
      }
    }
    check(name, decorated(gaol::nai(), dec(interval(1.0))).is_nai() && decorated(dec(interval(1.0)), gaol::nai()).is_nai());
  }

  void three_kinds(const char* name, B2 bare, D2 decorated, T2 total)
  {
    for (const interval& c : boxes()) {
      for (const interval& y : boxes()) {
        for (const interval& x : boxes()) {
          const interval r = bare(c, y, x);
          check(name, is_without_iota(total(tot(c), tot(y), tot(x)), r));
          check(name, is_trivial(decorated(dec(c), dec(y), dec(x)), r));
          for (unsigned i = 0; i < 8; ++i) {
            check(name, is_as_total(decorated(dec_by(c, i, 0), dec_by(y, i, 1), dec_by(x, i, 2)),
                                    total(tot_by(c, i, 0), tot_by(y, i, 1), tot_by(x, i, 2))));
          }
        }
      }
    }
    const decorated_interval one = dec(interval(1.0));
    check(name, decorated(gaol::nai(), one, one).is_nai() && decorated(one, gaol::nai(), one).is_nai()
                && decorated(one, one, gaol::nai()).is_nai());
  }

  void three_kinds(const char* name, B3 bare, D3 decorated, T3 total)
  {
    for (const interval& c : boxes()) {
      for (const interval& y : boxes()) {
        for (const interval& z : boxes()) {
          for (const interval& x : boxes()) {
            const interval r = bare(c, y, z, x);
            check(name, is_without_iota(total(tot(c), tot(y), tot(z), tot(x)), r));
            check(name, is_trivial(decorated(dec(c), dec(y), dec(z), dec(x)), r));
            for (unsigned i = 0; i < 16; ++i) {
              check(name, is_as_total(decorated(dec_by(c, i, 0), dec_by(y, i, 1), dec_by(z, i, 2), dec_by(x, i, 3)),
                                      total(tot_by(c, i, 0), tot_by(y, i, 1), tot_by(z, i, 2), tot_by(x, i, 3))));
            }
          }
        }
      }
    }
    const decorated_interval one = dec(interval(1.0));
    check(name, decorated(gaol::nai(), one, one, one).is_nai() && decorated(one, gaol::nai(), one, one).is_nai()
                && decorated(one, one, gaol::nai(), one).is_nai() && decorated(one, one, one, gaol::nai()).is_nai());
  }

#define ONE(name) three_kinds(#name, static_cast<B1>(&gaol::name), static_cast<D1>(&gaol::name), static_cast<T1>(&gaol::name))
#define TWO(name) three_kinds(#name, static_cast<B2>(&gaol::name), static_cast<D2>(&gaol::name), static_cast<T2>(&gaol::name))
#define THREE(name) three_kinds(#name, static_cast<B3>(&gaol::name), static_cast<D3>(&gaol::name), static_cast<T3>(&gaol::name))

  /*
    The name rev of gaol_ieee1788 reverses a function f of one argument: with
    c = f(t), it keeps t in an interval around t, and empties the point far,
    where f has another value. The decorated rev is checked against the bare one
  */
  void standard_one(const char* name, B1 rev, D1 drev, B0 rev0, interval c, double t, double far)
  {
    const interval x(t - 0.125, t + 0.125);
    // Without the argument contracted, it is every real
    check(name, rev0(c).set_eq(rev(c, interval::universe())));
    check(name, rev(c, x).set_contains(t));
    check(name, rev(c, interval(far)).is_empty());
    check(name, is_trivial(drev(dec(c), dec(x)), rev(c, x)));
  }

  // The same for a function of two arguments, u the other one
  void standard_two(const char* name, B2 rev, D2 drev, interval u, interval c, double t, double far)
  {
    const interval x(t - 0.125, t + 0.125);
    check(name, rev(u, c, x).set_contains(t));
    check(name, rev(u, c, interval(far)).is_empty());
    check(name, is_trivial(drev(dec(u), dec(c), dec(x)), rev(u, c, x)));
  }

  void standard_three(const char* name, B3 rev, D3 drev, interval u, interval v, interval c, double t, double far)
  {
    const interval x(t - 0.125, t + 0.125);
    check(name, rev(u, v, c, x).set_contains(t));
    check(name, rev(u, v, c, interval(far)).is_empty());
    check(name, is_trivial(drev(dec(u), dec(v), dec(c), dec(x)), rev(u, v, c, x)));
  }

  // A decorated name of the standard against the total one, each argument
  // with iota or not
  void standard_as_total(const char* name, D0 decorated, T0 total)
  {
    for (const interval& c : boxes()) {
      for (unsigned i = 0; i < 2; ++i) {
        check(name, is_as_total(decorated(dec_by(c, i, 0)), total(tot_by(c, i, 0))));
      }
    }
  }
  void standard_as_total(const char* name, D1 decorated, T1 total)
  {
    for (const interval& a : boxes()) {
      for (const interval& b : boxes()) {
        for (unsigned i = 0; i < 4; ++i) {
          check(name, is_as_total(decorated(dec_by(a, i, 0), dec_by(b, i, 1)), total(tot_by(a, i, 0), tot_by(b, i, 1))));
        }
      }
    }
  }
  void standard_as_total(const char* name, D2 decorated, T2 total)
  {
    for (const interval& a : boxes()) {
      for (const interval& b : boxes()) {
        for (const interval& c : boxes()) {
          for (unsigned i = 0; i < 8; ++i) {
            check(name, is_as_total(decorated(dec_by(a, i, 0), dec_by(b, i, 1), dec_by(c, i, 2)),
                                    total(tot_by(a, i, 0), tot_by(b, i, 1), tot_by(c, i, 2))));
          }
        }
      }
    }
  }

  // Whether pown_rel() and rootnRev() of bare intervals take an order of type Q
  template <class Q, class = decltype(gaol::pown_rel(interval(), std::declval<Q>(), interval()))>
  constexpr bool takes_pown_rel(int) { return true; }
  template <class Q>
  constexpr bool takes_pown_rel(long) { return false; }
  template <class Q, class = decltype(gaol_ieee1788::rootnRev(interval(), std::declval<Q>()))>
  constexpr bool takes_rootn_rev(int) { return true; }
  template <class Q>
  constexpr bool takes_rootn_rev(long) { return false; }
  // The same for decorated intervals
  template <class Q, class = decltype(gaol_ieee1788::rootnRev(std::declval<const decorated_interval&>(),
                                                               std::declval<Q>()))>
  constexpr bool takes_dec_rootn_rev(int) { return true; }
  template <class Q>
  constexpr bool takes_dec_rootn_rev(long) { return false; }

#define BOTH(D, T, name) static_cast<D>(&gaol_ieee1788::name), static_cast<T>(&gaol_ieee1788::name)
// A reverse of one argument and of two, without and with the argument contracted
#define AS_TOTAL_1(name) standard_as_total(#name, BOTH(D0, T0, name)); standard_as_total(#name, BOTH(D1, T1, name))
#define AS_TOTAL_2(name) standard_as_total(#name, BOTH(D1, T1, name)); standard_as_total(#name, BOTH(D2, T2, name))
#define STD(name) static_cast<B1>(&gaol_ieee1788::name), static_cast<D1>(&gaol_ieee1788::name)
#define STD_1(name, f, t, far) \
  standard_one(#name, STD(name), static_cast<B0>(&gaol_ieee1788::name), gaol::f(interval(t)), t, far)
#define STD_2(name, u, c, t, far) \
  standard_two(#name, static_cast<B2>(&gaol_ieee1788::name), static_cast<D2>(&gaol_ieee1788::name), interval(u), c, t, far)
#define STD_3(name, u, v, c, t, far) \
  standard_three(#name, static_cast<B3>(&gaol_ieee1788::name), static_cast<D3>(&gaol_ieee1788::name), \
                 interval(u), interval(v), c, t, far)
}

class marked_reverse_test {
public:
  void setUp() {}
  void tearDown() {}

  void test_functions_of_one_argument()
  {
    failures.clear();
    ONE(sqr_rel); ONE(sqrt_rel); ONE(rsqrt_rel); ONE(inverse_rel); ONE(invabs_rel);
    ONE(exp_rel); ONE(exp2_rel); ONE(exp10_rel); ONE(expm1_rel); ONE(exp2m1_rel); ONE(exp10m1_rel);
    ONE(log_rel); ONE(log2_rel); ONE(log10_rel); ONE(log1p_rel); ONE(log2p1_rel); ONE(log10p1_rel);
    ONE(sin_rel); ONE(cos_rel); ONE(tan_rel); ONE(asin_rel); ONE(acos_rel); ONE(atan_rel);
    ONE(sinpi_rel); ONE(cospi_rel); ONE(tanpi_rel); ONE(asinpi_rel); ONE(acospi_rel); ONE(atanpi_rel);
    ONE(sinh_rel); ONE(cosh_rel); ONE(tanh_rel); ONE(asinh_rel); ONE(acosh_rel); ONE(atanh_rel);
    ONE(sign_rel); ONE(ceil_rel); ONE(floor_rel); ONE(trunc_rel);
    ONE(round_ties_to_even_rel); ONE(round_ties_to_away_rel); ONE(erf_rel); ONE(erfc_rel);
    TEST_TRUE(none_failed());
  }

  void test_functions_of_several_arguments()
  {
    // c - u overflows: the t of t 1e308 - 1e308 = 1e308 is 2
    TEST_SEQ(gaol::fma_rel(interval(1e308), interval(1e308), interval(-1e308), interval::universe()), interval(2.0));
    TEST_TRUE(is_trivial(gaol::fma_rel(dec(interval(1e308)), dec(interval(1e308)), dec(interval(-1e308)),
                                       dec(interval::universe())), interval(2.0)));
    failures.clear();
    TWO(add_rel); TWO(sub_rel_x); TWO(sub_rel_y); TWO(div_rel); TWO(div_rel_x); TWO(div_rel_y);
    TWO(max_rel); TWO(min_rel); TWO(atan2_rel_y); TWO(atan2_rel_x); TWO(atan2pi_rel_y); TWO(atan2pi_rel_x);
    TWO(pow_rel); TWO(pow_exponent_rel); TWO(pow_standard_rel); TWO(pow_standard_exponent_rel);
    TWO(hypot_rel); TWO(compoundm1_rel); TWO(compoundm1_exponent_rel);
    THREE(fma_rel); THREE(fma_addend_rel);
    TEST_TRUE(none_failed());
  }

  void test_functions_of_an_integer()
  {
    failures.clear();
    const int orders[] = { -3, -2, -1, 0, 1, 2, 3 };
    for (int q : orders) {
      for (const interval& c : boxes()) {
        for (const interval& x : boxes()) {
          const interval root = gaol::nth_root_rel(c, q, x), power = gaol::pown_rel(c, q, x);
          check("nth_root_rel", is_without_iota(gaol::nth_root_rel(tot(c), q, tot(x)), root));
          check("nth_root_rel", is_trivial(gaol::nth_root_rel(dec(c), q, dec(x)), root));
          check("pown_rel", is_without_iota(gaol::pown_rel(tot(c), q, tot(x)), power));
          check("pown_rel", is_trivial(gaol::pown_rel(dec(c), q, dec(x)), power));
          check("rootnRev", gaol_ieee1788::rootnRev(c, x, q).set_eq(power));
          check("rootnRev", is_trivial(gaol_ieee1788::rootnRev(dec(c), dec(x), q), power));
        }
      }
    }
    // nth_root(t, 3) = 2 for t = 8
    TEST_SEQ(gaol::pown_rel(interval(2.0), 3, interval(0.0, 10.0)), interval(8.0));
    TEST_SEQ(gaol_ieee1788::rootnRev(interval(2.0), 3), interval(8.0));
    TEST_TRUE(gaol_ieee1788::rootnRev(dec(interval(2.0)), 3).interval_part().set_eq(interval(8.0)));
    // An order beyond the long longs keeps its parity and its sign
    TEST_SEQ(gaol::pown_rel(interval(1.0), std::numeric_limits<unsigned long long>::max(), interval(-2.0, 2.0)),
             interval(1.0));
    check("nth_root_rel", gaol::nth_root_rel(gaol::nai(), 2, dec(interval(1.0))).is_nai());
    check("pown_rel", gaol::pown_rel(dec(interval(1.0)), 2, gaol::nai()).is_nai());
    TEST_TRUE(none_failed());
  }

  void test_names_of_the_standard()
  {
    failures.clear();
    STD_1(sqrtRev, sqrt, 4.0, 9.0);
    STD_1(rSqrtRev, rsqrt, 4.0, 9.0);
    STD_1(recipRev, inverse, 4.0, 9.0);
    STD_1(expRev, exp, 1.5, 3.0);
    STD_1(exp2Rev, exp2, 1.5, 3.0);
    STD_1(exp10Rev, exp10, 1.5, 3.0);
    STD_1(expm1Rev, expm1, 1.5, 3.0);
    STD_1(exp2m1Rev, exp2m1, 1.5, 3.0);
    STD_1(exp10m1Rev, exp10m1, 1.5, 3.0);
    STD_1(logRev, log, 3.0, 5.0);
    STD_1(log2Rev, log2, 3.0, 5.0);
    STD_1(log10Rev, log10, 3.0, 5.0);
    STD_1(logp1Rev, log1p, 3.0, 5.0);
    STD_1(log2p1Rev, log2p1, 3.0, 5.0);
    STD_1(log10p1Rev, log10p1, 3.0, 5.0);
    STD_1(asinRev, asin, 0.5, 0.875);
    STD_1(acosRev, acos, 0.5, 0.875);
    STD_1(atanRev, atan, 2.0, 3.0);
    STD_1(sinPiRev, sinpi, 0.125, 0.375);
    STD_1(cosPiRev, cospi, 0.125, 0.375);
    STD_1(tanPiRev, tanpi, 0.125, 0.375);
    STD_1(asinPiRev, asinpi, 0.5, 0.875);
    STD_1(acosPiRev, acospi, 0.5, 0.875);
    STD_1(atanPiRev, atanpi, 2.0, 3.0);
    STD_1(asinhRev, asinh, 2.0, 3.0);
    STD_1(acoshRev, acosh, 2.0, 3.0);
    STD_1(atanhRev, atanh, 0.5, 0.875);
    STD_1(signRev, sign, 2.0, -2.0);
    STD_1(floorRev, floor, 2.5, 3.5);
    STD_1(ceilRev, ceil, 2.5, 1.5);
    STD_1(truncRev, trunc, -2.5, -3.5);
    // 2.5 rounds to 2 to even, and to 3 away from 0
    STD_1(roundTiesToEvenRev, round_ties_to_even, 2.5, 3.0);
    STD_1(roundTiesToAwayRev, round_ties_to_away, 2.5, 2.0);
    STD_1(erfRev, erf, 1.5, 0.5);
    STD_1(erfcRev, erfc, 1.5, 0.5);

    // c = f(t, u) or f(u, t), with u and t such that another order gives
    // another result
    STD_2(addRev, 2.0, interval(9.0), 7.0, 5.0);
    STD_2(subRev1, 2.0, interval(5.0), 7.0, 3.0);
    STD_2(subRev2, 2.0, interval(-5.0), 7.0, 3.0);
    STD_2(divRev1, 2.0, interval(3.5), 7.0, 14.0);
    STD_2(divRev2, 14.0, interval(2.0), 7.0, 28.0);
    STD_2(maxRev, 2.0, interval(7.0), 7.0, 5.0);
    STD_2(minRev, 9.0, interval(7.0), 7.0, 8.0);
    STD_2(atan2PiRev1, 2.0, gaol::atan2pi(interval(7.0), interval(2.0)), 7.0, 1.0);
    STD_2(atan2PiRev2, 2.0, gaol::atan2pi(interval(2.0), interval(7.0)), 7.0, 1.0);
    STD_2(hypotRev, 3.0, interval(5.0), 4.0, 6.0);
    STD_2(compoundm1Rev1, 2.0, interval(1.25), 0.5, 2.0);
    STD_2(compoundm1Rev2, 1.0, interval(7.0), 3.0, 1.0);
    STD_3(fmaRev1, 2.0, 3.0, interval(17.0), 7.0, 5.0);
    STD_3(fmaRev2, 2.0, 3.0, interval(17.0), 7.0, 5.0);
    STD_3(fmaRev3, 2.0, 3.0, interval(13.0), 7.0, 5.0);
    // powRev1() reverses the pow of the standard, which has no negative base
    check("powRev1", gaol_ieee1788::powRev1(interval(2.0), interval(9.0), interval(-3.125, -2.875)).is_empty());
    TEST_TRUE(none_failed());

    // c = f(t) is absent: x is [-oo, +oo]
    TEST_SEQ(gaol_ieee1788::sqrtRev(interval(2.0)), interval(4.0));
    TEST_SEQ(gaol_ieee1788::addRev(interval(2.0), interval(9.0)), interval(7.0));
    TEST_SEQ(gaol_ieee1788::fmaRev3(interval(2.0), interval(3.0), interval(13.0)), interval(7.0));
    TEST_TRUE(is_trivial(gaol_ieee1788::sqrtRev(dec(interval(2.0))), interval(4.0)));
    TEST_TRUE(is_trivial(gaol_ieee1788::addRev(dec(interval(2.0)), dec(interval(9.0))), interval(7.0)));
    TEST_TRUE(is_trivial(gaol_ieee1788::fmaRev3(dec(interval(2.0)), dec(interval(3.0)), dec(interval(13.0))),
                         interval(7.0)));
    TEST_TRUE(gaol_ieee1788::sqrtRev(gaol::nai()).is_nai());
    TEST_TRUE(gaol_ieee1788::addRev(gaol::nai(), dec(interval(9.0))).is_nai());
  }

  void test_the_iota_of_a_decorated_interval()
  {
    // sqrt([-1, 4]) holds iota: with iota in c, a decorated reverse keeps the
    // x outside the domain, as a total one
    const decorated_interval c = gaol::sqrt(dec(interval(-1.0, 4.0))), x = dec(interval(-5.0, 9.0));
    TEST_TRUE(c.has_iota());
    TEST_TRUE(is_as_total(gaol::sqr_rel(c, x), total_interval(interval(-5.0, 4.0))));
    // Of the names of the standard, powRev1(): its pow() has no value for a
    // negative x, which the iota of c therefore keeps
    const decorated_interval two = dec(interval(2.0));
    TEST_TRUE(gaol_ieee1788::powRev1(two, c, x).interval_part().set_contains(-5.0));
    TEST_FALSE(gaol_ieee1788::powRev1(two, dec(c.interval_part()), x).interval_part().set_contains(-5.0));
    // y = iota gives iota for every x: IEEE 1788-2015 has no iota, and [5, 5]
    // without it
    const decorated_interval one = decorated_interval::with_iota(interval(1.0)),
                             five = decorated_interval::with_iota(interval(5.0));
    TEST_TRUE(is_as_total(gaol_ieee1788::mulRev(one, five), total_interval()));
    TEST_TRUE(is_trivial(gaol_ieee1788::mulRev(dec(interval(1.0)), dec(interval(5.0))), interval(5.0)));
  }

  // The names of the standard written by hand in gaol/gaol_ieee1788.h
  void test_names_of_the_standard_with_iota()
  {
    failures.clear();
    AS_TOTAL_1(sqrRev); AS_TOTAL_1(absRev); AS_TOTAL_1(sinRev); AS_TOTAL_1(cosRev);
    AS_TOTAL_1(tanRev); AS_TOTAL_1(coshRev); AS_TOTAL_1(sinhRev); AS_TOTAL_1(tanhRev);
    AS_TOTAL_2(mulRev); AS_TOTAL_2(powRev1); AS_TOTAL_2(powRev2);
    AS_TOTAL_2(atan2Rev1); AS_TOTAL_2(atan2Rev2);

    // pownRev(), its order an int, another integer or an enumeration
    enum order { three = 3 };
#define POWN_REV(p) \
    standard_as_total("pownRev", static_cast<D0>([](const decorated_interval& c) { return gaol_ieee1788::pownRev(c, p); }), \
                      static_cast<T0>([](const total_interval& c) { return gaol_ieee1788::pownRev(c, p); })); \
    standard_as_total("pownRev", \
                      static_cast<D1>([](const decorated_interval& c, const decorated_interval& x) { \
                        return gaol_ieee1788::pownRev(c, x, p); }), \
                      static_cast<T1>([](const total_interval& c, const total_interval& x) { \
                        return gaol_ieee1788::pownRev(c, x, p); }))
    POWN_REV(3);
    POWN_REV(-2);
    POWN_REV(4294967299LL);
    POWN_REV(order(3));
#undef POWN_REV

    // mulRevToPair(), which has no argument contracted
    for (const interval& b : boxes()) {
      for (const interval& c : boxes()) {
        for (unsigned i = 0; i < 4; ++i) {
          const std::pair<decorated_interval, decorated_interval> d =
              gaol_ieee1788::mulRevToPair(dec_by(b, i, 0), dec_by(c, i, 1));
          const std::pair<total_interval, total_interval> t =
              gaol_ieee1788::mulRevToPair(tot_by(b, i, 0), tot_by(c, i, 1));
          check("mulRevToPair", !d.first.has_iota() && !d.second.has_iota()
                && d.first.interval_part().set_eq(t.first.interval_part())
                && d.second.interval_part().set_eq(t.second.interval_part()));
        }
      }
    }
    TEST_TRUE(none_failed());
  }

  void test_orders()
  {
    // An unscoped enumeration is an integer order, as for nth_root_rel()
    enum Order { three = 3 };
    TEST_SEQ(gaol::pown_rel(interval(2.0), three, interval(0.0, 10.0)), interval(8.0));
    TEST_SEQ(gaol_ieee1788::rootnRev(interval(2.0), three), interval(8.0));
    TEST_SEQ(gaol_ieee1788::rootnRev(interval(2.0), interval(0.0, 10.0), three), interval(8.0));
    TEST_TRUE(is_trivial(gaol_ieee1788::rootnRev(dec(interval(2.0)), three), interval(8.0)));
    TEST_TRUE(is_trivial(gaol::pown_rel(dec(interval(2.0)), three, dec(interval(0.0, 10.0))), interval(8.0)));
    TEST_TRUE(is_trivial(gaol::nth_root_rel(dec(interval(8.0)), three, dec(interval(0.0, 10.0))), interval(2.0)));
    TEST_TRUE(gaol::pown_rel(gaol::total_interval(interval(2.0)), three, gaol::total_interval(interval(0.0, 10.0)))
              == gaol::total_interval(interval(8.0)));
    TEST_SEQ(gaol::pown_rel(interval(2.0), 3u, interval(0.0, 10.0)), interval(8.0));
    TEST_SEQ(gaol::pown_rel(interval(2.0), static_cast<short>(3), interval(0.0, 10.0)), interval(8.0));
    // A floating-point order is refused, rather than truncated
    static_assert(takes_pown_rel<int>(0) && takes_rootn_rev<int>(0), "an int order");
    static_assert(!takes_pown_rel<double>(0) && !takes_pown_rel<float>(0) && !takes_pown_rel<long double>(0),
                  "pown_rel of a floating-point order");
    static_assert(!takes_rootn_rev<double>(0) && !takes_rootn_rev<float>(0) && !takes_rootn_rev<long double>(0),
                  "rootnRev of a floating-point order");
    static_assert(takes_dec_rootn_rev<int>(0) && !takes_dec_rootn_rev<double>(0) && !takes_dec_rootn_rev<float>(0),
                  "rootnRev of a floating-point order, decorated");
    struct converts_to_double { operator double() const { return 2.5; } };
    static_assert(!takes_rootn_rev<converts_to_double>(0) && !takes_dec_rootn_rev<converts_to_double>(0),
                  "rootnRev of an order that converts to a double");
    // An enumeration stays an order, whatever its underlying type
    enum long_order : long { long_three = 3 };
    enum unsigned_order : unsigned { unsigned_three = 3 };
    TEST_SEQ(gaol_ieee1788::rootnRev(interval(2.0), long_three), interval(8.0));
    TEST_SEQ(gaol_ieee1788::rootnRev(interval(2.0), interval(0.0, 10.0), unsigned_three), interval(8.0));
    TEST_TRUE(is_trivial(gaol_ieee1788::rootnRev(dec(interval(2.0)), long_three), interval(8.0)));
    TEST_TRUE(is_trivial(gaol_ieee1788::rootnRev(dec(interval(2.0)), dec(interval(0.0, 10.0)), unsigned_three), interval(8.0)));
    TEST_SEQ(gaol::pown_rel(interval(2.0), unsigned_three, interval(0.0, 10.0)), interval(8.0));
    // An order beyond the ints, which rootnRev() cut to 3
    enum huge_order : long long { huge = (1LL << 32) + 3 };
    const interval root = gaol::pown_rel(interval(2.0), (1LL << 32) + 3, interval(0.0, 10.0));
    TEST_SEQ(gaol::pown_rel(interval(2.0), huge, interval(0.0, 10.0)), root);
    TEST_SEQ(gaol_ieee1788::rootnRev(interval(2.0), huge), gaol::pown_rel(interval(2.0), (1LL << 32) + 3, interval::universe()));
    TEST_SEQ(gaol_ieee1788::rootnRev(interval(2.0), interval(0.0, 10.0), huge), root);
    TEST_TRUE(is_trivial(gaol_ieee1788::rootnRev(dec(interval(2.0)), dec(interval(0.0, 10.0)), huge), root));
    const interval two(2.0), wide(0.0, 10.0), eight(8.0);
    TEST_SEQ(gaol::pown_rel(two, plus_three, wide), eight);
    TEST_SEQ(gaol_ieee1788::rootnRev(two, plus_three), eight);
    TEST_SEQ(gaol_ieee1788::rootnRev(two, wide, plus_three), eight);
    TEST_TRUE(is_trivial(gaol::pown_rel(dec(two), plus_three, dec(wide)), eight));
    TEST_TRUE(is_trivial(gaol::nth_root_rel(dec(eight), plus_three, dec(wide)), gaol::nth_root_rel(eight, 3, wide)));
    TEST_TRUE(is_trivial(gaol_ieee1788::rootnRev(dec(two), plus_three), eight));
    TEST_TRUE(is_trivial(gaol_ieee1788::rootnRev(dec(two), dec(wide), plus_three), eight));
    TEST_TRUE(+plus_three == plus_three);
  }

  void test_braces_make_bare_intervals()
  {
    static_assert(std::is_same<decltype(gaol::add_rel({5.0, 5.0}, {1.0, 1.0}, {0.0, 9.0})), interval>::value, "add_rel");
    static_assert(std::is_same<decltype(gaol::sqr_rel({1.0, 2.0}, {0.0, 9.0})), interval>::value, "sqr_rel");
    static_assert(std::is_same<decltype(gaol::fma_rel({7.0, 7.0}, {2.0, 2.0}, {1.0, 1.0}, {0.0, 9.0})), interval>::value,
                  "fma_rel");
    static_assert(std::is_same<decltype(gaol::pown_rel({1.0, 2.0}, 2, {0.0, 9.0})), interval>::value, "pown_rel");
    static_assert(std::is_same<decltype(gaol_ieee1788::addRev({2.0, 2.0}, {9.0, 9.0})), interval>::value, "addRev");
    static_assert(std::is_same<decltype(gaol_ieee1788::rootnRev({1.0, 2.0}, 3)), interval>::value, "rootnRev");
    TEST_SEQ(gaol::add_rel({5.0, 5.0}, {1.0, 1.0}, {0.0, 9.0}), interval(4.0));
  }
};

GAOL_UNIT_MAIN(marked_reverse_test, "marked_reverse",
               GAOL_UNIT_TEST(test_functions_of_one_argument),
               GAOL_UNIT_TEST(test_functions_of_several_arguments),
               GAOL_UNIT_TEST(test_functions_of_an_integer),
               GAOL_UNIT_TEST(test_names_of_the_standard),
               GAOL_UNIT_TEST(test_the_iota_of_a_decorated_interval),
               GAOL_UNIT_TEST(test_names_of_the_standard_with_iota),
               GAOL_UNIT_TEST(test_orders),
               GAOL_UNIT_TEST(test_braces_make_bare_intervals))
