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

/*
  The reverse functions of the total intervals (gaol/core/gaol_marked_reverse.cpp,
  GAOL v5). Each is checked against its forward function: points of x, iota
  among them, and of the other arguments, iota among them, are taken through
  the forward function, and each point that satisfies the constraint for sure
  must be in the result of the reverse. Then the results are checked to be in
  x, to hold iota by the rule, and without iota anywhere to be those of the bare
  functions; then exact results, among them those of the article (P. Filiol, T.
  Bollengier, L. Jaulin and J.-C. Le Lann, "A new interval arithmetic to
  generate the complementary of contractors").
*/

#include <algorithm>
#include <functional>
#include <limits>
#include <sstream>
#include <string>
#include <type_traits>
#include <vector>

#include "unit_tests.h"
#include <gaol/gaol.h>
#include <gaol/gaol_ieee1788.h>

#if GAOL_USING_SSE2_INSTRUCTIONS
#  include <xmmintrin.h>
#endif

using gaol::interval;
using gaol::total_interval;

namespace {

  // Enumerations as orders of pownRev(): one beyond the ints, and one with a
  // unary + of its own, which +p would call, and for ever
  enum long_order : long long { long_order_3 = (1LL << 40) + 3 };
  enum plus_order : int { plus_order_2 = 2 };
  plus_order operator+(plus_order p) { return p; }

  const double inf = std::numeric_limits<double>::infinity();
  const interval none = interval::emptyset();

  interval I(double l, double u) { return interval(l, u); }
  interval I(double d) { return interval(d); }
  total_interval X(double l, double u) { return total_interval(I(l, u)); }
  total_interval X(double d) { return total_interval(I(d)); }
  total_interval with(const interval& x) { return total_interval::with_iota(x); }
  total_interval only() { return total_interval::only_iota(); }

  bool is(const total_interval& x, const interval& r, bool iota)
  {
    return x.interval_part().set_eq(r) && x.has_iota() == iota;
  }

  std::string text(const total_interval& x)
  {
    std::ostringstream s;
    s.precision(17);
    s << x;
    return s.str();
  }

  // The doubles that the bounds and the points of the checks are drawn from
  const std::vector<double>& pool()
  {
    // With values far from 0, next to 2^52, to the largest double and to the
    // smallest one
    static const std::vector<double> p = {
      -1.7976931348623157e308, -1e300, -1e20, -4503599627370496.0, -100000.25, -1000.0, -100.0, -10.0,
      -7.5, -4.0, -3.5, -3.0, -2.5, -2.0, -1.75, -1.5, -1.25,
      -1.0000000000000002, -1.0, -0.9999999999999999, -0.75, -0.5, -0.25, -1e-10, -1e-300, 0.0,
      4.9406564584124654e-324, 1e-300, 1e-10, 0.25, 0.4999999999, 0.5, 0.5000000001, 0.75,
      0.9999999999999999, 1.0, 1.0000000000000002, 1.25, 1.5,
      1.5707963267948966, 1.75, 2.0, 2.5, 3.0, 3.141592653589793, 3.5, 4.0, 5.0, 6.283185307179586,
      7.5, 10.0, 100.0, 1000.0, 100000.5, 1234567.3, 4503599627370495.5, 9007199254740994.0, 1e20, 1e300,
      1e308, 1.7976931348623157e308 };
    return p;
  }

  double any_double()
  {
    return pool()[static_cast<size_t>(gaol_unit::integer()) % pool().size()];
  }

  interval any_interval()
  {
    const int k = gaol_unit::integer() % 20;
    if (k == 0) {
      return none;
    }
    if (k < 4) {
      return I(any_double());
    }
    double l = any_double(), u = any_double();
    if (l > u) {
      std::swap(l, u);
    }
    if (k == 4 || k == 6) {
      l = -inf;
    }
    if (k == 5 || k == 6) {
      u = inf;
    }
    return I(l, u);
  }

  total_interval any_total()
  {
    const interval x = any_interval();
    return gaol_unit::integer() % 3 == 0 ? with(x) : total_interval(x);
  }

  // Points of x, each as a total interval of one value, iota among them
  std::vector<total_interval> points(const total_interval& x, size_t most)
  {
    std::vector<total_interval> p;
    const interval r = x.interval_part();
    if (!r.is_empty()) {
      for (const double d : pool()) {
        if (r.set_contains(d)) {
          p.push_back(X(d));
        }
      }
      for (const double d : { r.left(), r.right(), r.midpoint() }) {
        if (gaol::is_finite(d) && r.set_contains(d)) {
          p.push_back(X(d));
        }
      }
    }
    std::shuffle(p.begin(), p.end(), gaol_unit::generator());
    if (p.size() > most) {
      p.erase(p.begin() + static_cast<std::ptrdiff_t>(most), p.end());
    }
    if (x.has_iota()) {
      p.push_back(only());
    }
    return p;
  }

  // Whether v, the value of the forward function at a point, is in c for sure
  bool surely_in(const total_interval& v, const total_interval& c)
  {
    if (v.interval_part().is_empty()) {
      return v.has_iota() && c.has_iota();
    }
    return !v.has_iota() && c.interval_part().set_contains(v.interval_part());
  }

  bool holds(const total_interval& r, const total_interval& t)
  {
    return t.has_iota() ? r.has_iota() : r.interval_part().set_contains(t.interval_part());
  }

  bool has_values(const total_interval& v)
  {
    return !v.interval_part().is_empty() || v.has_iota();
  }

  // c, drawn or made to hold the value v of the forward function at a point
  total_interval constraint(const total_interval& v)
  {
    total_interval c = any_total();
    if (gaol_unit::integer() % 2 == 0) {
      const interval hull = c.interval_part() | v.interval_part();
      c = (c.has_iota() || v.has_iota()) ? with(hull) : total_interval(hull);
    }
    return c;
  }

  typedef total_interval T;
  typedef std::function<T(const T&, const T&)> reverse_1;
  typedef std::function<T(const T&)> forward_1;
  typedef std::function<T(const T&, const T&, const T&)> reverse_2;
  typedef std::function<T(const T&, const T&)> forward_2;
  typedef std::function<interval(const interval&, const interval&)> bare_1;
  typedef std::function<interval(const interval&, const interval&, const interval&)> bare_2;

  // The first failure of each kind, one check for each
  struct outcome {
    std::string lost, outside, mark, bare;

    void report(int line, const std::string& name) const
    {
      gaol_unit::check(lost.empty(), line, name + " loses no solution: " + lost);
      gaol_unit::check(outside.empty(), line, name + " stays in x: " + outside);
      gaol_unit::check(mark.empty(), line, name + " holds iota by the rule: " + mark);
      gaol_unit::check(bare.empty(), line, name + " without iota is the bare function: " + bare);
    }
  };

  const int trials = 1500;

  // f(t) in c, t in x, the other names being those of the arguments of rev
  void unary(int line, const std::string& name, reverse_1 rev, forward_1 f, bare_1 bare = bare_1())
  {
    outcome o;
    for (int n = 0; n < trials; ++n) {
      const T x = any_total();
      const std::vector<T> ts = points(x, 40);
      const T c = constraint(ts.empty() ? only() : f(ts.front()));
      const T r = rev(c, x);
      const std::string at = "c = " + text(c) + ", x = " + text(x) + " gives " + text(r);
      for (const T& t : ts) {
        if (o.lost.empty() && surely_in(f(t), c) && !holds(r, t)) {
          o.lost = at + ", without " + text(t);
        }
      }
      if (o.outside.empty() && !x.interval_part().set_contains(r.interval_part())) {
        o.outside = at;
      }
      if (o.mark.empty() && r.has_iota() != (x.has_iota() && c.has_iota())) {
        o.mark = at;
      }
      if (bare && o.bare.empty() && !c.has_iota() && !x.has_iota()
          && !r.interval_part().set_eq(bare(c.interval_part(), x.interval_part()))) {
        o.bare = at;
      }
    }
    o.report(line, name);
  }

  // f(t, s) in c, t in x, s in y
  void binary(int line, const std::string& name, reverse_2 rev, forward_2 f, bare_2 bare = bare_2())
  {
    outcome o;
    for (int n = 0; n < trials; ++n) {
      const T x = any_total(), y = any_total();
      const std::vector<T> ts = points(x, 10), ss = points(y, 10);
      const T c = constraint(ts.empty() || ss.empty() ? only() : f(ts.front(), ss.front()));
      const T r = rev(c, y, x);
      const std::string at = "c = " + text(c) + ", y = " + text(y) + ", x = " + text(x) + " gives " + text(r);
      for (const T& t : ts) {
        for (const T& s : ss) {
          if (o.lost.empty() && surely_in(f(t, s), c) && !holds(r, t)) {
            o.lost = at + ", without " + text(t) + " (s = " + text(s) + ")";
          }
        }
      }
      if (o.outside.empty() && !x.interval_part().set_contains(r.interval_part())) {
        o.outside = at;
      }
      if (o.mark.empty() && r.has_iota() != (x.has_iota() && c.has_iota() && has_values(y))) {
        o.mark = at;
      }
      if (bare && o.bare.empty() && !c.has_iota() && !x.has_iota() && !y.has_iota()
          && !r.interval_part().set_eq(bare(c.interval_part(), y.interval_part(), x.interval_part()))) {
        o.bare = at;
      }
    }
    o.report(line, name);
  }

  // f(t, s, u) in c, t in x
  void ternary(int line, const std::string& name, std::function<T(const T&, const T&, const T&, const T&)> rev,
               std::function<T(const T&, const T&, const T&)> f)
  {
    outcome o;
    for (int n = 0; n < trials; ++n) {
      const T x = any_total(), y = any_total(), z = any_total();
      const std::vector<T> ts = points(x, 6), ss = points(y, 6), us = points(z, 6);
      const T c = constraint(ts.empty() || ss.empty() || us.empty() ? only() : f(ts.front(), ss.front(), us.front()));
      const T r = rev(c, y, z, x);
      const std::string at = "c = " + text(c) + ", y = " + text(y) + ", z = " + text(z) + ", x = " + text(x)
        + " gives " + text(r);
      for (const T& t : ts) {
        for (const T& s : ss) {
          for (const T& u : us) {
            if (o.lost.empty() && surely_in(f(t, s, u), c) && !holds(r, t)) {
              o.lost = at + ", without " + text(t);
            }
          }
        }
      }
      if (o.outside.empty() && !x.interval_part().set_contains(r.interval_part())) {
        o.outside = at;
      }
      if (o.mark.empty() && r.has_iota() != (x.has_iota() && c.has_iota() && has_values(y) && has_values(z))) {
        o.mark = at;
      }
    }
    o.report(line, name);
  }

} // namespace

// The reverse function rev of the forward function fwd, and the bare reverse of the same name
#define REV(rev) [](const T& c, const T& x) { return gaol::rev(c, x); }
#define FWD(expression) [](const T& t) { using namespace gaol; return expression; }
#define BARE(rev) [](const interval& c, const interval& x) { return gaol::rev(c, x); }
#define REV2(rev) [](const T& c, const T& y, const T& x) { return gaol::rev(c, y, x); }
#define FWD2(expression) [](const T& t, const T& s) { using namespace gaol; return expression; }
#define BARE2(rev) [](const interval& c, const interval& y, const interval& x) { return gaol::rev(c, y, x); }

class iota_reverse_test {
public:
  void setUp() {}
  void tearDown() {}

  void test_functions_of_one_variable()
  {
    unary(__LINE__, "sqr_rel", REV(sqr_rel), FWD(sqrt(t)));
    unary(__LINE__, "sqrt_rel", REV(sqrt_rel), FWD(sqr(t)), BARE(sqrt_rel));
    unary(__LINE__, "rsqrt_rel", REV(rsqrt_rel), FWD(rsqrt(t)));
    unary(__LINE__, "inverse_rel", REV(inverse_rel), FWD(inverse(t)));
    unary(__LINE__, "invabs_rel", REV(invabs_rel), FWD(abs(t)), BARE(invabs_rel));
    unary(__LINE__, "exp_rel", REV(exp_rel), FWD(log(t)));
    unary(__LINE__, "exp2_rel", REV(exp2_rel), FWD(log2(t)));
    unary(__LINE__, "exp10_rel", REV(exp10_rel), FWD(log10(t)));
    unary(__LINE__, "expm1_rel", REV(expm1_rel), FWD(log1p(t)));
    unary(__LINE__, "exp2m1_rel", REV(exp2m1_rel), FWD(log2p1(t)));
    unary(__LINE__, "exp10m1_rel", REV(exp10m1_rel), FWD(log10p1(t)));
    unary(__LINE__, "log_rel", REV(log_rel), FWD(exp(t)));
    unary(__LINE__, "log2_rel", REV(log2_rel), FWD(exp2(t)));
    unary(__LINE__, "log10_rel", REV(log10_rel), FWD(exp10(t)));
    unary(__LINE__, "log1p_rel", REV(log1p_rel), FWD(expm1(t)));
    unary(__LINE__, "log2p1_rel", REV(log2p1_rel), FWD(exp2m1(t)));
    unary(__LINE__, "log10p1_rel", REV(log10p1_rel), FWD(exp10m1(t)));
    unary(__LINE__, "sin_rel", REV(sin_rel), FWD(asin(t)));
    unary(__LINE__, "cos_rel", REV(cos_rel), FWD(acos(t)));
    unary(__LINE__, "tan_rel", REV(tan_rel), FWD(atan(t)));
    unary(__LINE__, "asin_rel", REV(asin_rel), FWD(sin(t)), BARE(asin_rel));
    unary(__LINE__, "acos_rel", REV(acos_rel), FWD(cos(t)), BARE(acos_rel));
    unary(__LINE__, "atan_rel", REV(atan_rel), FWD(tan(t)), BARE(atan_rel));
    unary(__LINE__, "sinpi_rel", REV(sinpi_rel), FWD(asinpi(t)));
    unary(__LINE__, "cospi_rel", REV(cospi_rel), FWD(acospi(t)));
    unary(__LINE__, "tanpi_rel", REV(tanpi_rel), FWD(atanpi(t)));
    unary(__LINE__, "asinpi_rel", REV(asinpi_rel), FWD(sinpi(t)));
    unary(__LINE__, "acospi_rel", REV(acospi_rel), FWD(cospi(t)));
    unary(__LINE__, "atanpi_rel", REV(atanpi_rel), FWD(tanpi(t)));
    unary(__LINE__, "sinh_rel", REV(sinh_rel), FWD(asinh(t)));
    unary(__LINE__, "cosh_rel", REV(cosh_rel), FWD(acosh(t)));
    unary(__LINE__, "tanh_rel", REV(tanh_rel), FWD(atanh(t)));
    unary(__LINE__, "asinh_rel", REV(asinh_rel), FWD(sinh(t)), BARE(asinh_rel));
    unary(__LINE__, "acosh_rel", REV(acosh_rel), FWD(cosh(t)), BARE(acosh_rel));
    unary(__LINE__, "atanh_rel", REV(atanh_rel), FWD(tanh(t)), BARE(atanh_rel));
    unary(__LINE__, "sign_rel", REV(sign_rel), FWD(sign(t)), BARE(sign_rel));
    unary(__LINE__, "floor_rel", REV(floor_rel), FWD(floor(t)), BARE(floor_rel));
    unary(__LINE__, "ceil_rel", REV(ceil_rel), FWD(ceil(t)));
    unary(__LINE__, "trunc_rel", REV(trunc_rel), FWD(trunc(t)));
    unary(__LINE__, "round_ties_to_even_rel", REV(round_ties_to_even_rel), FWD(round_ties_to_even(t)));
    unary(__LINE__, "round_ties_to_away_rel", REV(round_ties_to_away_rel), FWD(round_ties_to_away(t)));
    unary(__LINE__, "erf_rel", REV(erf_rel), FWD(erf(t)));
    unary(__LINE__, "erfc_rel", REV(erfc_rel), FWD(erfc(t)));
  }

  void test_powers_and_roots()
  {
    for (const int q : { -4, -3, -2, -1, 0, 1, 2, 3, 4 }) {
      unary(__LINE__, "pown_rel " + std::to_string(q),
            [q](const T& c, const T& x) { return gaol::pown_rel(c, q, x); },
            [q](const T& t) { return gaol::nth_root(t, q); });
      unary(__LINE__, "nth_root_rel " + std::to_string(q),
            [q](const T& c, const T& x) { return gaol::nth_root_rel(c, q, x); },
            [q](const T& t) { return gaol::pow(t, q); },
            [q](const interval& c, const interval& x) { return gaol::nth_root_rel(c, q, x); });
    }
  }

  void test_functions_of_two_variables()
  {
    binary(__LINE__, "add_rel", REV2(add_rel), FWD2(t + s));
    binary(__LINE__, "sub_rel_x", REV2(sub_rel_x), FWD2(t - s));
    binary(__LINE__, "sub_rel_y", REV2(sub_rel_y), FWD2(s - t));
    binary(__LINE__, "div_rel", REV2(div_rel), FWD2(t*s), BARE2(div_rel));
    binary(__LINE__, "div_rel_x", REV2(div_rel_x), FWD2(t/s));
    binary(__LINE__, "div_rel_y", REV2(div_rel_y), FWD2(s/t));
    binary(__LINE__, "max_rel", REV2(max_rel), FWD2(max(t, s)), BARE2(max_rel));
    binary(__LINE__, "min_rel", REV2(min_rel), FWD2(min(t, s)), BARE2(min_rel));
    binary(__LINE__, "atan2_rel_y", REV2(atan2_rel_y), FWD2(atan2(t, s)), BARE2(atan2_rel_y));
    binary(__LINE__, "atan2_rel_x", REV2(atan2_rel_x), FWD2(atan2(s, t)), BARE2(atan2_rel_x));
    binary(__LINE__, "atan2pi_rel_y", REV2(atan2pi_rel_y), FWD2(atan2pi(t, s)));
    binary(__LINE__, "atan2pi_rel_x", REV2(atan2pi_rel_x), FWD2(atan2pi(s, t)));
    binary(__LINE__, "pow_rel", REV2(pow_rel), FWD2(gaol::pow(t, s)), BARE2(pow_rel));
    binary(__LINE__, "pow_exponent_rel", REV2(pow_exponent_rel), FWD2(gaol::pow(s, t)), BARE2(pow_exponent_rel));
    // pow_standard_rel() is found by the type of its arguments, gaol not naming it
    binary(__LINE__, "pow_standard_rel",
           [](const T& c, const T& y, const T& x) { return pow_standard_rel(c, y, x); }, FWD2(pow_standard(t, s)),
           [](const interval& c, const interval& y, const interval& x) { return pow_standard_rel(c, y, x); });
    binary(__LINE__, "pow_standard_exponent_rel",
           [](const T& c, const T& y, const T& x) { return pow_standard_exponent_rel(c, y, x); }, FWD2(pow_standard(s, t)),
           [](const interval& c, const interval& y, const interval& x) { return pow_standard_exponent_rel(c, y, x); });
    binary(__LINE__, "hypot_rel", REV2(hypot_rel), FWD2(hypot(t, s)));
    binary(__LINE__, "compoundm1_rel", REV2(compoundm1_rel), FWD2(compoundm1(t, s)));
    binary(__LINE__, "compoundm1_exponent_rel", REV2(compoundm1_exponent_rel), FWD2(compoundm1(s, t)));
    ternary(__LINE__, "fma_rel",
            [](const T& c, const T& y, const T& z, const T& x) { return gaol::fma_rel(c, y, z, x); },
            [](const T& t, const T& s, const T& u) { return gaol::fma(t, s, u); });
    ternary(__LINE__, "fma_addend_rel",
            [](const T& c, const T& y, const T& z, const T& x) { return gaol::fma_addend_rel(c, y, z, x); },
            [](const T& t, const T& s, const T& u) { return gaol::fma(s, u, t); });
  }

  void test_article()
  {
    // (54) and (55): y = sqrt(x)
    TEST_TRUE(is(gaol::sqr_rel(with(I(-1.0, 2.0)), X(-2.0, 9.0)), I(-2.0, 4.0), false));
    TEST_TRUE(is(gaol::sqr_rel(with(I(3.0, 15.0)), X(4.0, 9.0)), I(9.0), false));
    TEST_TRUE(is(gaol::sqr_rel(X(3.0), X(4.0, 9.0)), I(9.0), false));
    // (56): z = x + y, iota where x or y is
    TEST_TRUE(is(gaol::add_rel(X(5.0), with(I(1.0)), with(I(0.0, 10.0))), I(4.0), false));
    TEST_TRUE(is(gaol::add_rel(with(I(5.0)), with(I(1.0)), with(I(0.0, 10.0))), I(0.0, 10.0), true));
    TEST_TRUE(is(gaol::add_rel(with(I(5.0)), X(1.0), with(I(0.0, 10.0))), I(4.0), true));
    // (60): x in [1, 2], y in [3, 4] U {iota}, z in [6, 9] U {iota}
    TEST_TRUE(is(gaol::add_rel(with(I(6.0, 9.0)), with(I(3.0, 4.0)), X(1.0, 2.0)), I(1.0, 2.0), false));
    TEST_TRUE(is(gaol::add_rel(with(I(6.0, 9.0)), X(1.0, 2.0), with(I(3.0, 4.0))), I(4.0), true));
  }

  void test_exact_results()
  {
    const total_interval all = X(-5.0, 5.0);
    TEST_TRUE(is(gaol::exp_rel(X(0.0), all), I(1.0), false));
    TEST_TRUE(is(gaol::exp_rel(with(I(0.0)), all), I(-5.0, 1.0), false));
    TEST_TRUE(is(gaol::exp_rel(X(-inf, -800.0), X(-5.0, 0.0)), none, false));
    TEST_TRUE(is(gaol::log_rel(X(1.0), all), I(0.0), false));
    TEST_TRUE(is(gaol::log_rel(X(0.0), all), none, false));
    TEST_TRUE(is(gaol::expm1_rel(with(I(0.0)), all), I(-5.0, 0.0), false));
    TEST_TRUE(is(gaol::rsqrt_rel(X(0.5), all), I(4.0), false));
    TEST_TRUE(is(gaol::rsqrt_rel(with(I(0.5)), all), I(-5.0, 4.0), false));
    TEST_TRUE(is(gaol::rsqrt_rel(X(0.0), all), none, false));
    TEST_TRUE(is(gaol::inverse_rel(X(2.0), all), I(0.5), false));
    TEST_TRUE(is(gaol::inverse_rel(with(I(2.0)), all), I(0.0, 0.5), false));
    TEST_TRUE(is(gaol::inverse_rel(X(-1.0, 1.0), X(-0.5, 0.5)), none, false));
    TEST_TRUE(is(gaol::inverse_rel(only(), with(I(-5.0, 5.0))), I(0.0), true));
    TEST_TRUE(is(gaol::sqr_rel(X(-2.0, -1.0), all), none, false));
    TEST_TRUE(is(gaol::sqr_rel(with(I(-2.0, -1.0)), all), I(-5.0, 0.0), false));
    TEST_TRUE(is(gaol::sin_rel(X(0.0), all), I(0.0), false));
    TEST_TRUE(is(gaol::sin_rel(with(I(0.0)), X(0.0, 5.0)), I(0.0, 5.0), false));
    TEST_TRUE(is(gaol::sin_rel(X(2.0, 3.0), all), none, false));
    TEST_TRUE(is(gaol::cos_rel(X(0.0), all), I(1.0), false));
    TEST_TRUE(is(gaol::cos_rel(X(-1.0, -0.5), all), none, false));
    TEST_TRUE(is(gaol::tan_rel(X(0.0), all), I(0.0), false));
    TEST_TRUE(is(gaol::tan_rel(X(2.0, 3.0), all), none, false));
    TEST_TRUE(is(gaol::tan_rel(X(-inf, inf), all), I(-5.0, 5.0), false));
    TEST_TRUE(is(gaol::atan_rel(only(), X(0.0, 10.0)), gaol::acos_rel(I(0.0), I(0.0, 10.0)), false));
    TEST_TRUE(is(gaol::sinpi_rel(X(0.5), all), I(1.0), false));
    TEST_TRUE(is(gaol::cospi_rel(X(0.0), all), I(1.0), false));
    TEST_TRUE(is(gaol::tanpi_rel(X(0.0), all), I(0.0), false));
    TEST_TRUE(is(gaol::tanpi_rel(X(0.5, 1.0), all), none, false));
    TEST_TRUE(is(gaol::asinpi_rel(X(1.0), X(0.0, 10.0)), I(0.5, 8.5), false));
    TEST_TRUE(is(gaol::asinpi_rel(X(1.0), X(1e20)), none, false));
    TEST_TRUE(is(gaol::acospi_rel(X(1.0), X(1.0, 10.0)), I(2.0, 10.0), false));
    TEST_TRUE(is(gaol::atanpi_rel(X(0.0), X(0.5, 10.0)), I(1.0, 10.0), false));
    TEST_TRUE(is(gaol::atanpi_rel(with(I(0.0)), X(0.25, 10.0)), I(0.5, 10.0), false));
    TEST_TRUE(is(gaol::atanpi_rel(only(), X(1.6, 2.4)), none, false));
    TEST_TRUE(is(gaol::atanpi_rel(only(), X(0.0, 10.0)), I(0.5, 9.5), false));
    TEST_TRUE(is(gaol::cosh_rel(X(0.0), all), I(1.0), false));
    TEST_TRUE(is(gaol::cosh_rel(with(I(0.0)), all), I(-5.0, 1.0), false));
    TEST_TRUE(is(gaol::tanh_rel(only(), all), I(-5.0, 5.0), false));
    TEST_TRUE(is(gaol::tanh_rel(only(), X(-0.5, 0.5)), none, false));
    TEST_TRUE(is(gaol::ceil_rel(X(3.0), X(0.0, 5.0)), I(2.0, 3.0), false));
    TEST_TRUE(is(gaol::ceil_rel(X(3.0), X(0.0, 2.0)), none, false));
    TEST_TRUE(is(gaol::trunc_rel(X(0.0), all), I(-1.0, 1.0), false));
    TEST_TRUE(is(gaol::trunc_rel(X(1.0), all), I(1.0, 2.0), false));
    TEST_TRUE(is(gaol::trunc_rel(X(-1.0), all), I(-2.0, -1.0), false));
    TEST_TRUE(is(gaol::round_ties_to_even_rel(X(2.0), all), I(1.5, 2.5), false));
    TEST_TRUE(is(gaol::round_ties_to_even_rel(X(1.0), X(0.0, 0.5)), none, false));
    TEST_TRUE(is(gaol::round_ties_to_even_rel(X(0.0), X(0.5, 3.0)), I(0.5), false));
    TEST_TRUE(is(gaol::round_ties_to_away_rel(X(1.0), X(0.0, 0.5)), I(0.5), false));
    TEST_TRUE(is(gaol::round_ties_to_away_rel(X(0.0), X(0.5, 3.0)), none, false));
    TEST_TRUE(is(gaol::erf_rel(X(2.0, 3.0), all), none, false));
    TEST_TRUE(is(gaol::erfc_rel(X(1.0), all), I(-5.0, 5.0), false));
    TEST_TRUE(is(gaol::pown_rel(X(2.0), 2, X(-10.0, 10.0)), I(4.0), false));
    TEST_TRUE(is(gaol::pown_rel(with(I(2.0)), 2, X(-10.0, 10.0)), I(-10.0, 4.0), false));
    TEST_TRUE(is(gaol::pown_rel(X(1.0), -2, X(0.0, 5.0)), I(1.0), false));
    TEST_TRUE(is(gaol::pown_rel(X(-2.0), 3, X(-10.0, 10.0)), I(-8.0), false));
    TEST_TRUE(is(gaol::pown_rel(X(-1.0, 1.0), -3, X(-0.5, 0.5)), none, false));
    TEST_TRUE(is(gaol::pown_rel(only(), 0, X(-1.0, 1.0)), I(-1.0, 1.0), false));
    TEST_TRUE(is(gaol::pown_rel(X(1.0), 0, X(-1.0, 1.0)), none, false));
    TEST_TRUE(is(gaol::nth_root_rel(X(4.0), 2, all), I(-2.0, 2.0), false));
    TEST_TRUE(is(gaol::nth_root_rel(only(), -2L, all), I(0.0), false));

    TEST_TRUE(is(gaol::sub_rel_x(X(1.0), X(2.0), X(0.0, 10.0)), I(3.0), false));
    TEST_TRUE(is(gaol::sub_rel_y(X(1.0), X(5.0), X(0.0, 10.0)), I(4.0), false));
    TEST_TRUE(is(gaol::div_rel_x(X(2.0), X(0.0), all), none, false));
    TEST_TRUE(is(gaol::div_rel_x(X(2.0), X(0.0, 1.0), all), I(0.0, 2.0), false));
    TEST_TRUE(is(gaol::div_rel_x(X(2.0), X(0.0, 1.0), X(-5.0, 0.0)), none, false));
    TEST_TRUE(is(gaol::div_rel_x(only(), X(0.0, 1.0), all), I(-5.0, 5.0), false));
    TEST_TRUE(is(gaol::div_rel_x(only(), X(1.0, 2.0), all), none, false));
    TEST_TRUE(is(gaol::div_rel_y(X(2.0), X(0.0), all), none, false));
    TEST_TRUE(is(gaol::div_rel_y(X(2.0), X(1.0), all), I(0.5), false));
    TEST_TRUE(is(gaol::div_rel_y(only(), X(1.0), all), I(0.0), false));
    TEST_TRUE(is(gaol::pow_rel(X(4.0), X(2.0), all), I(-2.0, 2.0), false));
    TEST_TRUE(is(gaol::pow_rel(only(), X(0.5), all), I(-5.0, 0.0), false));
    TEST_TRUE(is(gaol::pow_rel(only(), X(-1.0), all), I(0.0), false));
    TEST_TRUE(is(gaol::pow_exponent_rel(only(), X(-2.0), X(-3.0, 3.0)), I(-3.0, 3.0), false));
    TEST_TRUE(is(gaol::pow_exponent_rel(only(), X(0.0), X(-3.0, 3.0)), I(-3.0, 0.0), false));
    TEST_TRUE(is(pow_standard_rel(only(), X(2.0), all), I(-5.0, 0.0), false));
    TEST_TRUE(is(pow_standard_exponent_rel(only(), X(0.0), X(-3.0, 3.0)), I(-3.0, 0.0), false));
    TEST_TRUE(is(gaol::hypot_rel(X(5.0), X(3.0), X(-10.0, 10.0)), I(-4.0, 4.0), false));
    TEST_TRUE(is(gaol::hypot_rel(X(5.0), X(6.0), X(-10.0, 10.0)), none, false));
    TEST_TRUE(is(gaol::hypot_rel(X(5.0), X(-5.0, 5.0), X(-10.0, 10.0)), I(-5.0, 5.0), false));
    TEST_HULL(gaol::compoundm1_rel(X(3.0), X(2.0), X(-10.0, 10.0)).interval_part(), 1.0, 1.0);
    TEST_TRUE(is(gaol::compoundm1_rel(only(), X(2.0), all), I(-5.0, -1.0), false));
    TEST_TRUE(is(gaol::compoundm1_rel(X(-1.0), X(2.0), all), I(-1.0), false));
    // log1p(3)/log1p(1), three roundings: within a few doubles of 2
    const interval two = gaol::compoundm1_exponent_rel(X(3.0), X(1.0), all).interval_part();
    TEST_TRUE(two.set_contains(2.0) && two.width() < 1e-15);
    // Beyond the doubles whose squares are doubles
    const interval large = gaol::hypot_rel(X(5e200), X(3e200), X(0.0, 1e300)).interval_part();
    TEST_TRUE(large.set_contains(4e200) && large.width() < 1e186);
    TEST_TRUE(is(gaol::compoundm1_exponent_rel(X(-1.0), X(-1.0), all), I(0.0, 5.0), false));
    // The precision of compoundm1 next to 0 is kept
    const interval tiny = gaol::compoundm1_rel(X(1e-20), X(1.0), X(-1.0, 1.0)).interval_part();
    TEST_TRUE(tiny.set_contains(1e-20) && tiny.width() < 1e-34);
    TEST_TRUE(is(gaol::atan2_rel_y(only(), X(0.0), all), I(0.0), false));
    TEST_HULL(gaol::log2_rel(X(4.0), all).interval_part(), 2.0, 2.0);
    TEST_HULL(gaol::log10_rel(X(100.0), all).interval_part(), 2.0, 2.0);
    TEST_TRUE(is(gaol::log1p_rel(X(0.0), all), I(0.0), false));
    TEST_HULL(gaol::log2p1_rel(X(1.0), all).interval_part(), 1.0, 1.0);
    TEST_HULL(gaol::log10p1_rel(X(9.0), all).interval_part(), 1.0, 1.0);
    TEST_HULL(gaol::exp2_rel(X(2.0), all).interval_part(), 4.0, 4.0);
    TEST_HULL(gaol::exp10_rel(X(2.0), X(0.0, 1000.0)).interval_part(), 100.0, 100.0);
    TEST_HULL(gaol::exp2m1_rel(X(2.0), all).interval_part(), 3.0, 3.0);
    TEST_HULL(gaol::exp10m1_rel(X(1.0), X(0.0, 100.0)).interval_part(), 9.0, 9.0);
    TEST_TRUE(is(gaol::sinh_rel(X(0.0), all), I(0.0), false));
    TEST_TRUE(is(gaol::atan2pi_rel_y(X(0.5), X(0.0), all), I(0.0, 5.0), false));
    TEST_TRUE(is(gaol::atan2pi_rel_x(X(-1.0), X(0.0), all), none, false));
    // Through c pi alone, pi/2 being no double, these three were wide:
    // atan2pi(y, x) = 1/2 on x = 0 < y only, and next to 1/2 the slope is
    // tanpi(c), which c pi loses
    const total_interval huge = X(-1e300, 1e300);
    TEST_TRUE(is(gaol::atan2pi_rel_y(X(0.5), X(1.0), huge), none, false));
    TEST_TRUE(is(gaol::atan2pi_rel_x(X(0.5), X(1e10), huge), I(0.0), false));
    const interval steep = gaol::atan2pi_rel_y(X(0.49999999), X(1.0), X(0.0, 1e9)).interval_part();
    TEST_TRUE(steep.set_contains(31830988.635133483) && steep.set_contains(31830988.635133486)
              && steep.width() < 1e-7);
    // The same for an interval c that goes past the steep value
    const interval above_half = gaol::atan2pi_rel_y(X(0.4999999999, 0.6), X(1.0), X(0.0, inf)).interval_part();
    TEST_TRUE(above_half.left() <= 3183098598.4671474 && above_half.left() > 3183098598.46);
    TEST_TRUE(is(gaol::atan2pi_rel_y(X(0.5, 1.0), X(1.0), X(0.0, inf)), none, false));
    // 1 - 2^-43 is a double: the rounding direction has no say in it
    const interval before_one = gaol::atan2pi_rel_x(X(0.0, 1.0 - std::ldexp(1.0, -43)), X(1.0), huge).interval_part();
    TEST_TRUE(before_one.left() <= -2799883368761.064 && before_one.left() > -2799883368761.07);
    // Next to DBL_MAX, a + b overflows in sqrt((a - b)(a + b))
    const interval leg = gaol::hypot_rel(X(1e308), X(0.95e308), X(0.0, inf)).interval_part();
    TEST_TRUE(leg.set_contains(3.1224989991992013e307) && leg.set_contains(3.122498999199202e307)
              && leg.width() < 1e293);
    const double largest = std::numeric_limits<double>::max();
    const interval top = gaol::hypot_rel(X(largest), X(largest/2.0), X(0.0, inf)).interval_part();
    TEST_TRUE(top.set_contains(1.5568479229996502e308) && top.set_contains(1.5568479229996504e308)
              && top.width() < 1e294);
    TEST_TRUE(is(gaol::fma_rel(X(7.0), X(2.0), X(1.0), X(-10.0, 10.0)), I(3.0), false));
    TEST_TRUE(is(gaol::fma_addend_rel(X(7.0), X(3.0), X(2.0), X(-10.0, 10.0)), I(1.0), false));
    // 1 - (1 + 2^-30)(1 - 2^-30) = 2^-60, which the rounded product would lose
    TEST_TRUE(is(gaol::fma_addend_rel(X(1.0), X(1.0 + std::ldexp(1.0, -30)), X(1.0 - std::ldexp(1.0, -30)), X(-1.0, 1.0)),
                 I(std::ldexp(1.0, -60)), false));

    // c - a's sum overflows: the t of a b + d = c is 2
    TEST_TRUE(is(gaol::fma_rel(X(1e308), X(1e308), X(-1e308), X(-inf, inf)), I(2.0), false));
    // The periodic reverses far from 0, where a bound of x must not be kept
    const double far_away = 1073741824.0; // 2^30
    TEST_TRUE(is(gaol::asinpi_rel(X(1.0), X(far_away, far_away + 10.0)), I(far_away + 0.5, far_away + 8.5), false));
    TEST_TRUE(is(gaol::acospi_rel(X(1.0), X(far_away + 1.0, far_away + 10.0)), I(far_away + 2.0, far_away + 10.0), false));
    TEST_TRUE(is(gaol::atanpi_rel(X(0.0), X(far_away + 0.5, far_away + 10.5)), I(far_away + 1.0, far_away + 10.0), false));
    // From 2^52 on a half-integer is no double: the pole 2^52 + 0.5 of tanpi
    // lies above 2^52, which x keeps as a bound
    const double two_52 = 4503599627370496.0;
    TEST_TRUE(is(gaol::atanpi_rel(only(), X(two_52, two_52 + 2.0)), I(two_52, two_52 + 2.0), false));
    // The exponents for which a power leaves its domain, 0 included
    TEST_TRUE(is(gaol::compoundm1_exponent_rel(only(), X(-1.0), X(0.0, 5.0)), I(0.0), false));
    TEST_TRUE(is(pow_standard_exponent_rel(only(), X(0.0), X(0.0, 5.0)), I(0.0), false));
    // An unscoped enumeration is an integer order, as for the bare intervals
    enum order { second = 2 };
    TEST_TRUE(gaol::pown_rel(X(4.0), second, X(-3.0, 3.0)) == gaol::pown_rel(X(4.0), 2, X(-3.0, 3.0)));
    TEST_TRUE(gaol::nth_root_rel(X(2.0), second, X(-9.0, 9.0)) == gaol::nth_root_rel(X(2.0), 2, X(-9.0, 9.0)));
#if GAOL_USING_SSE2_INSTRUCTIONS && !defined(_M_IX86) && !defined(__i386__)
    // The periodic reverses compute on doubles: under the denormals-are-zero
    // of the caller, which a build with GAOL_PRESERVE_ROUNDING keeps between
    // its operations, the solution -1e-310 of acospi_rel() was lost
    {
      const unsigned int csr = _mm_getcsr();
      volatile double subnormal_bound = -1e-310;
      const total_interval c = with(I(0.0, 1.0)), t = with(interval(subnormal_bound, 2.5));
      _mm_setcsr(csr | 0x0040);
      const total_interval r = gaol::acospi_rel(c, t);
      _mm_setcsr(csr);
      TEST_TRUE(r.has_iota() && r.interval_part().left() == -1e-310 && r.interval_part().right() == 2.5);
    }
#endif

    // An argument with no value leaves nothing
    TEST_TRUE(is(gaol::add_rel(only(), total_interval(none), with(I(0.0, 1.0))), none, false));
    TEST_TRUE(is(gaol::fma_rel(only(), only(), total_interval(none), with(I(0.0, 1.0))), none, false));
  }

  // The reverse functions of gaol_ieee1788 on total intervals: those of gaol,
  // with the names and the order of the arguments of the standard
  void test_standard_names()
  {
    namespace ieee = gaol_ieee1788;
    const std::vector<total_interval> samples = {
      X(-1.0, 4.0), with(I(0.25, 0.75)), X(2.0, 3.0), with(I(-2.0, 3.0)), X(-8.0, -1.0), X(0.0),
      total_interval(), with(interval::universe()), total_interval(none), only()
    };

#define GAOL_TEST_REVERSE_3(name, reverse) \
    gaol_unit::check(is(ieee::name(b, d, c, x), gaol_core::reverse(c, b, d, x).interval_part(), gaol_core::reverse(c, b, d, x).has_iota()), \
                     __LINE__, #name " of total intervals"); \
    gaol_unit::check(is(ieee::name(b, d, c), gaol_core::reverse(c, b, d, total_interval()).interval_part(), false), \
                     __LINE__, #name " without x holds no iota");
#define GAOL_TEST_REVERSE(name, reverse) \
    gaol_unit::check(is(ieee::name(c, x), gaol_core::reverse(c, x).interval_part(), gaol_core::reverse(c, x).has_iota()), \
                     __LINE__, #name " of total intervals"); \
    gaol_unit::check(is(ieee::name(c), gaol_core::reverse(c, total_interval()).interval_part(), false), \
                     __LINE__, #name " without x holds no iota");
#define GAOL_TEST_REVERSE_2(name, reverse) \
    gaol_unit::check(is(ieee::name(b, c, x), gaol_core::reverse(c, b, x).interval_part(), gaol_core::reverse(c, b, x).has_iota()), \
                     __LINE__, #name " of total intervals"); \
    gaol_unit::check(is(ieee::name(b, c), gaol_core::reverse(c, b, total_interval()).interval_part(), false), \
                     __LINE__, #name " without x holds no iota");

    for (const total_interval& c : samples) {
      for (const total_interval& x : samples) {
        GAOL_TEST_REVERSE(sqrRev, sqrt_rel)
        GAOL_TEST_REVERSE(absRev, invabs_rel)
        GAOL_TEST_REVERSE(sinRev, asin_rel)
        GAOL_TEST_REVERSE(cosRev, acos_rel)
        GAOL_TEST_REVERSE(tanRev, atan_rel)
        GAOL_TEST_REVERSE(coshRev, acosh_rel)
        GAOL_TEST_REVERSE(sinhRev, asinh_rel)
        GAOL_TEST_REVERSE(tanhRev, atanh_rel)
        GAOL_TEST_REVERSE(sqrtRev, sqr_rel)
        GAOL_TEST_REVERSE(rSqrtRev, rsqrt_rel)
        GAOL_TEST_REVERSE(recipRev, inverse_rel)
        GAOL_TEST_REVERSE(expRev, log_rel)
        GAOL_TEST_REVERSE(exp2Rev, log2_rel)
        GAOL_TEST_REVERSE(exp10Rev, log10_rel)
        GAOL_TEST_REVERSE(expm1Rev, log1p_rel)
        GAOL_TEST_REVERSE(exp2m1Rev, log2p1_rel)
        GAOL_TEST_REVERSE(exp10m1Rev, log10p1_rel)
        GAOL_TEST_REVERSE(logRev, exp_rel)
        GAOL_TEST_REVERSE(log2Rev, exp2_rel)
        GAOL_TEST_REVERSE(log10Rev, exp10_rel)
        GAOL_TEST_REVERSE(logp1Rev, expm1_rel)
        GAOL_TEST_REVERSE(log2p1Rev, exp2m1_rel)
        GAOL_TEST_REVERSE(log10p1Rev, exp10m1_rel)
        GAOL_TEST_REVERSE(asinRev, sin_rel)
        GAOL_TEST_REVERSE(acosRev, cos_rel)
        GAOL_TEST_REVERSE(atanRev, tan_rel)
        GAOL_TEST_REVERSE(sinPiRev, asinpi_rel)
        GAOL_TEST_REVERSE(cosPiRev, acospi_rel)
        GAOL_TEST_REVERSE(tanPiRev, atanpi_rel)
        GAOL_TEST_REVERSE(asinPiRev, sinpi_rel)
        GAOL_TEST_REVERSE(acosPiRev, cospi_rel)
        GAOL_TEST_REVERSE(atanPiRev, tanpi_rel)
        GAOL_TEST_REVERSE(asinhRev, sinh_rel)
        GAOL_TEST_REVERSE(acoshRev, cosh_rel)
        GAOL_TEST_REVERSE(atanhRev, tanh_rel)
        GAOL_TEST_REVERSE(signRev, sign_rel)
        GAOL_TEST_REVERSE(ceilRev, ceil_rel)
        GAOL_TEST_REVERSE(floorRev, floor_rel)
        GAOL_TEST_REVERSE(truncRev, trunc_rel)
        GAOL_TEST_REVERSE(roundTiesToEvenRev, round_ties_to_even_rel)
        GAOL_TEST_REVERSE(roundTiesToAwayRev, round_ties_to_away_rel)
        GAOL_TEST_REVERSE(erfRev, erf_rel)
        GAOL_TEST_REVERSE(erfcRev, erfc_rel)
        for (const int p : { -3, -2, 0, 2, 3 }) {
          const total_interval r = gaol::nth_root_rel(c, p, x), free = gaol::nth_root_rel(c, p, total_interval());
          TEST_TRUE(is(ieee::pownRev(c, x, p), r.interval_part(), r.has_iota()));
          TEST_TRUE(is(ieee::pownRev(c, x, static_cast<long long>(p)), r.interval_part(), r.has_iota()));
          TEST_TRUE(is(ieee::pownRev(c, p), free.interval_part(), false));
          TEST_TRUE(is(ieee::pownRev(c, static_cast<long long>(p)), free.interval_part(), false));
        }
        for (const total_interval& b : samples) {
          GAOL_TEST_REVERSE_2(mulRev, div_rel)
          GAOL_TEST_REVERSE_2(powRev1, pow_standard_rel)
          GAOL_TEST_REVERSE_2(powRev2, pow_standard_exponent_rel)
          GAOL_TEST_REVERSE_2(atan2Rev1, atan2_rel_y)
          GAOL_TEST_REVERSE_2(atan2Rev2, atan2_rel_x)
          GAOL_TEST_REVERSE_2(addRev, add_rel)
          GAOL_TEST_REVERSE_2(subRev1, sub_rel_x)
          GAOL_TEST_REVERSE_2(subRev2, sub_rel_y)
          GAOL_TEST_REVERSE_2(divRev1, div_rel_x)
          GAOL_TEST_REVERSE_2(divRev2, div_rel_y)
          GAOL_TEST_REVERSE_2(maxRev, max_rel)
          GAOL_TEST_REVERSE_2(minRev, min_rel)
          GAOL_TEST_REVERSE_2(atan2PiRev1, atan2pi_rel_y)
          GAOL_TEST_REVERSE_2(atan2PiRev2, atan2pi_rel_x)
          GAOL_TEST_REVERSE_2(hypotRev, hypot_rel)
          GAOL_TEST_REVERSE_2(compoundm1Rev1, compoundm1_rel)
          GAOL_TEST_REVERSE_2(compoundm1Rev2, compoundm1_exponent_rel)
        }
      }
      // fma, with its two other arguments, and rootn with its order
      for (const total_interval& b : samples) {
        const total_interval d = with(I(0.5, 1.0)), x = X(-4.0, 9.0);
        GAOL_TEST_REVERSE_3(fmaRev1, fma_rel)
        GAOL_TEST_REVERSE_3(fmaRev2, fma_rel)
        GAOL_TEST_REVERSE_3(fmaRev3, fma_addend_rel)
      }
      for (const total_interval& x : samples) {
        for (const int q : { -3, -2, 0, 2, 3 }) {
          const total_interval r = gaol::pown_rel(c, q, x), free = gaol::pown_rel(c, q, total_interval());
          TEST_TRUE(is(ieee::rootnRev(c, x, q), r.interval_part(), r.has_iota()));
          TEST_TRUE(is(ieee::rootnRev(c, x, static_cast<long long>(q)), r.interval_part(), r.has_iota()));
          TEST_TRUE(is(ieee::rootnRev(c, q), free.interval_part(), false));
          TEST_TRUE(is(ieee::rootnRev(c, static_cast<long long>(q)), free.interval_part(), false));
        }
      }
      // The pair of the quotient: its hull is mulRev(), and no part holds iota
      for (const total_interval& b : samples) {
        const std::pair<total_interval, total_interval> pair = ieee::mulRevToPair(b, c);
        const total_interval hull = ieee::convexHull(pair.first, pair.second);
        gaol_unit::check(is(hull, ieee::mulRev(b, c).interval_part(), false), __LINE__,
                         "mulRevToPair(" + text(b) + ", " + text(c) + ") = " + text(pair.first) + ", " + text(pair.second));
      }
    }
#undef GAOL_TEST_REVERSE_3
#undef GAOL_TEST_REVERSE_2
#undef GAOL_TEST_REVERSE

    // iota = b x iota for every x
    const auto all = ieee::mulRevToPair(with(I(1.0, 2.0)), with(I(3.0, 4.0)));
    TEST_TRUE(is(all.first, interval::universe(), false) && is(all.second, none, false));
    // Two parts, as for bare intervals
    const auto two = ieee::mulRevToPair(X(-1.0, 1.0), X(1.0, 2.0));
    TEST_TRUE(is(two.first, I(-inf, -1.0), false) && is(two.second, I(1.0, inf), false));

    // The order of an enumeration, whole, and with no operator of its own
    const total_interval c = X(1.0, 8.0), x = X(0.0, 10.0);
    const total_interval far = gaol::nth_root_rel(c, (1LL << 40) + 3, x);
    TEST_TRUE(is(ieee::pownRev(c, x, long_order_3), far.interval_part(), far.has_iota()));
    TEST_TRUE(is(ieee::pownRev(c, x, plus_order_2), gaol::nth_root_rel(c, 2, x).interval_part(), false));
    // [1, 1.5]^3 lies inside x: the order cut to 3 would give [1, 3.375]
    const total_interval d = X(1.0, 1.5);
    const total_interval root = gaol::pown_rel(d, (1LL << 40) + 3, x);
    TEST_TRUE(is(ieee::rootnRev(d, x, long_order_3), root.interval_part(), root.has_iota()));
    TEST_TRUE(is(ieee::rootnRev(c, x, plus_order_2), gaol::pown_rel(c, 2, x).interval_part(), false));
    TEST_TRUE(+plus_order_2 == plus_order_2);
    // Nor do pown_rel() and nth_root_rel() of gaol call that operator
    TEST_TRUE(is(gaol::pown_rel(c, plus_order_2, x), gaol::pown_rel(c, 2, x).interval_part(), false));
    TEST_TRUE(is(gaol::nth_root_rel(c, plus_order_2, x), gaol::nth_root_rel(c, 2, x).interval_part(), false));

    // Braces choose the bare functions
    static_assert(std::is_same<decltype(ieee::sqrRev({1.0, 4.0})), interval>::value, "sqrRev of braces is bare");
    static_assert(std::is_same<decltype(ieee::mulRev({1.0, 2.0}, {3.0, 4.0})), interval>::value, "mulRev of braces is bare");
    static_assert(std::is_same<decltype(ieee::pownRev({1.0, 4.0}, 2)), interval>::value, "pownRev of braces is bare");
    static_assert(std::is_same<decltype(ieee::rootnRev({1.0, 4.0}, 2)), interval>::value, "rootnRev of braces is bare");
    static_assert(std::is_same<decltype(ieee::addRev({1.0, 2.0}, {3.0, 4.0})), interval>::value, "addRev of braces is bare");
    static_assert(std::is_same<decltype(ieee::sqrtRev({1.0, 4.0})), interval>::value, "sqrtRev of braces is bare");
  }

  void test_bare_reverses_unchanged()
  {
    // Braces make bare intervals alone
    static_assert(std::is_same<decltype(gaol::sqrt_rel({4.0, 9.0}, {-5.0, 5.0})), interval>::value, "sqrt_rel");
    static_assert(std::is_same<decltype(gaol::div_rel({4.0, 9.0}, {1.0, 2.0}, {-5.0, 5.0})), interval>::value, "div_rel");
    static_assert(std::is_same<decltype(gaol::nth_root_rel({4.0, 9.0}, 2, {-5.0, 5.0})), interval>::value, "nth_root_rel");
    TEST_SEQ(gaol::sqrt_rel({4.0, 9.0}, {-5.0, 5.0}), I(-3.0, 3.0));
  }
};

GAOL_UNIT_MAIN(iota_reverse_test, "iota_reverse",
               GAOL_UNIT_TEST(test_functions_of_one_variable),
               GAOL_UNIT_TEST(test_powers_and_roots),
               GAOL_UNIT_TEST(test_functions_of_two_variables),
               GAOL_UNIT_TEST(test_article),
               GAOL_UNIT_TEST(test_exact_results),
               GAOL_UNIT_TEST(test_bare_reverses_unchanged),
               GAOL_UNIT_TEST(test_standard_names))
