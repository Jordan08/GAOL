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

/*
  The total intervals (gaol/core/gaol_iota.h, GAOL v5): total_interval and the
  flag iota of the decorated intervals. For every function, on an input inside
  its domain, one that leaves it, the empty set, {iota} and an input that
  holds iota: the interval part is that of the bare function, iota comes from
  the inputs and from leaving the domain, and an empty input adds none. Then
  the set operations, the operators with a double, == and the texts.
*/

#include <cstdint>
#include <functional>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

#include "unit_tests.h"
#include <gaol/gaol.h>
#include <gaol/gaol_ieee1788.h>

using gaol::interval;
using gaol::decoration;
using gaol::decorated_interval;
using gaol::total_interval;

namespace {

  const double inf = std::numeric_limits<double>::infinity();
  const double nan_ = std::numeric_limits<double>::quiet_NaN();

  int undefined_count = 0;
  int part_of_nai_count = 0;

  void count_signal(gaol::interval_exception e)
  {
    if (e == gaol::interval_exception::UndefinedOperation) {
      ++undefined_count;
    } else if (e == gaol::interval_exception::IntvlPartOfNaI) {
      ++part_of_nai_count;
    }
  }

  void reset() { undefined_count = part_of_nai_count = 0; }

  bool same(const interval& a, const interval& b) { return a.set_eq(b); }

  /*
    Whether D x{...} and x = {...} compile, x of type D, with braces round
    values of the types T...
  */
  template <class D, class... T>
  auto braces_make(int) -> decltype(void(D{std::declval<T>()...}), std::true_type());
  template <class D, class... T> std::false_type braces_make(...);
  template <class D, class... T>
  auto braces_assign(int) -> decltype(void(std::declval<D&>() = {std::declval<T>()...}), std::true_type());
  template <class D, class... T> std::false_type braces_assign(...);
  template <class D, class... T>
  auto braces_add(int) -> decltype(void(std::declval<D&>() += {std::declval<T>()...}), std::true_type());
  template <class D, class... T> std::false_type braces_add(...);
  template <class D, class... T>
  auto braces_sub(int) -> decltype(void(std::declval<D&>() -= {std::declval<T>()...}), std::true_type());
  template <class D, class... T> std::false_type braces_sub(...);
  template <class D, class... T>
  auto braces_mul(int) -> decltype(void(std::declval<D&>() *= {std::declval<T>()...}), std::true_type());
  template <class D, class... T> std::false_type braces_mul(...);
  template <class D, class... T>
  auto braces_div(int) -> decltype(void(std::declval<D&>() /= {std::declval<T>()...}), std::true_type());
  template <class D, class... T> std::false_type braces_div(...);

  // x has the interval part r and holds iota as told
  bool is(const total_interval& x, const interval& r, bool iota)
  {
    return same(x.interval_part(), r) && x.has_iota() == iota;
  }

  bool is(const decorated_interval& x, const interval& r, bool iota)
  {
    return !x.is_nai() && same(x.interval_part(), r) && x.has_iota() == iota
           && (!iota || x.decoration_part() == decoration::trv);
  }

  total_interval with(const interval& x) { return total_interval::with_iota(x); }
  total_interval only() { return total_interval::only_iota(); }
  decorated_interval dec(const interval& x) { return gaol::new_dec(x); }
  // x_trv with iota
  decorated_interval dec_iota(const interval& x)
  {
    decorated_interval y = gaol::textToDecoratedInterval("[empty] U {iota}");
    return x.is_empty() ? y : y | gaol::set_dec(x, decoration::trv);
  }

  interval I(double l, double u) { return interval(l, u); }
  const interval none = interval::emptyset();

  /*
    A function of one variable over x, bare, total or decorated: inside, an x
    of its domain (none where it has none), outside, one that leaves it (none
    where it is defined everywhere)
  */
  template <class F>
  void unary(F f, const interval& inside, const interval& outside, const char* name, bool has_inside = true, bool has_outside = true)
  {
    if (has_inside) {
      const interval r = f(inside);
      gaol_unit::check(is(f(total_interval(inside)), r, false), __LINE__, std::string(name) + " inside its domain: no iota");
      gaol_unit::check(is(f(with(inside)), r, true), __LINE__, std::string(name) + " keeps the iota of its input");
      gaol_unit::check(is(f(dec(inside)), r, false), __LINE__, std::string(name) + " of a decorated interval inside its domain: no iota");
      gaol_unit::check(is(f(dec_iota(inside)), r, true), __LINE__, std::string(name) + " of a decorated interval keeps iota");
    }
    if (has_outside) {
      const interval r = f(outside);
      gaol_unit::check(is(f(total_interval(outside)), r, true), __LINE__, std::string(name) + " outside its domain: iota");
      gaol_unit::check(is(f(dec(outside)), r, true), __LINE__, std::string(name) + " of a decorated interval outside its domain: iota");
    }
    gaol_unit::check(is(f(total_interval(none)), none, false), __LINE__, std::string(name) + " of the empty set: no iota");
    gaol_unit::check(is(f(dec(none)), none, false), __LINE__, std::string(name) + " of a decorated empty set: no iota");
    gaol_unit::check(is(f(only()), none, true), __LINE__, std::string(name) + " of {iota}: {iota}");
  }

  // The same for a function of two variables
  template <class F>
  void binary(F f, const interval& x, const interval& y, const char* name, bool has_outside, const interval& ox = none,
              const interval& oy = none)
  {
    const interval r = f(x, y);
    gaol_unit::check(is(f(total_interval(x), total_interval(y)), r, false), __LINE__, std::string(name) + " inside its domain: no iota");
    gaol_unit::check(is(f(with(x), total_interval(y)), r, true), __LINE__, std::string(name) + " keeps the iota of its first input");
    gaol_unit::check(is(f(total_interval(x), with(y)), r, true), __LINE__, std::string(name) + " keeps the iota of its second input");
    gaol_unit::check(is(f(dec(x), dec(y)), r, false), __LINE__, std::string(name) + " of decorated intervals: no iota");
    gaol_unit::check(is(f(dec_iota(x), dec(y)), r, true), __LINE__, std::string(name) + " of decorated intervals keeps the first iota");
    gaol_unit::check(is(f(dec(x), dec_iota(y)), r, true), __LINE__, std::string(name) + " of decorated intervals keeps the second iota");
    if (has_outside) {
      const interval o = f(ox, oy);
      gaol_unit::check(is(f(total_interval(ox), total_interval(oy)), o, true), __LINE__, std::string(name) + " outside its domain: iota");
      gaol_unit::check(is(f(dec(ox), dec(oy)), o, true), __LINE__, std::string(name) + " of decorated intervals outside its domain: iota");
      // An empty input leaves no value, whatever the other
      gaol_unit::check(is(f(total_interval(none), total_interval(oy)), none, false), __LINE__, std::string(name) + ": empty first, no iota");
      gaol_unit::check(is(f(total_interval(ox), total_interval(none)), none, false), __LINE__, std::string(name) + ": empty second, no iota");
      gaol_unit::check(is(f(dec(none), dec(oy)), none, false), __LINE__, std::string(name) + ": decorated empty first, no iota");
      gaol_unit::check(is(f(dec(ox), dec(none)), none, false), __LINE__, std::string(name) + ": decorated empty second, no iota");
    }
    gaol_unit::check(is(f(only(), total_interval(y)), none, true), __LINE__, std::string(name) + " of {iota} and y: {iota}");
  }

#define GAOL_IOTA_F1(name, expression)                                            \
  struct name##_f {                                                               \
    template <class X> X operator()(const X& x) const { using namespace gaol; return expression; } \
  }
#define GAOL_IOTA_F2(name, expression)                                            \
  struct name##_f {                                                               \
    template <class X> X operator()(const X& x, const X& y) const { using namespace gaol; return expression; } \
  }

  GAOL_IOTA_F1(inverse, inverse(x));
  GAOL_IOTA_F1(sqr, sqr(x));
  GAOL_IOTA_F1(sqrt, sqrt(x));
  GAOL_IOTA_F1(exp, exp(x));
  GAOL_IOTA_F1(exp2, exp2(x));
  GAOL_IOTA_F1(exp10, exp10(x));
  GAOL_IOTA_F1(expm1, expm1(x));
  GAOL_IOTA_F1(exp2m1, exp2m1(x));
  GAOL_IOTA_F1(exp10m1, exp10m1(x));
  GAOL_IOTA_F1(log, log(x));
  GAOL_IOTA_F1(log2, log2(x));
  GAOL_IOTA_F1(log10, log10(x));
  GAOL_IOTA_F1(log1p, log1p(x));
  GAOL_IOTA_F1(log2p1, log2p1(x));
  GAOL_IOTA_F1(log10p1, log10p1(x));
  GAOL_IOTA_F1(sin, sin(x));
  GAOL_IOTA_F1(cos, cos(x));
  GAOL_IOTA_F1(tan, tan(x));
  GAOL_IOTA_F1(asin, asin(x));
  GAOL_IOTA_F1(acos, acos(x));
  GAOL_IOTA_F1(atan, atan(x));
  GAOL_IOTA_F1(sinpi, sinpi(x));
  GAOL_IOTA_F1(cospi, cospi(x));
  GAOL_IOTA_F1(tanpi, tanpi(x));
  GAOL_IOTA_F1(asinpi, asinpi(x));
  GAOL_IOTA_F1(acospi, acospi(x));
  GAOL_IOTA_F1(atanpi, atanpi(x));
  GAOL_IOTA_F1(sinh, sinh(x));
  GAOL_IOTA_F1(cosh, cosh(x));
  GAOL_IOTA_F1(tanh, tanh(x));
  GAOL_IOTA_F1(asinh, asinh(x));
  GAOL_IOTA_F1(acosh, acosh(x));
  GAOL_IOTA_F1(atanh, atanh(x));
  GAOL_IOTA_F1(sign, sign(x));
  GAOL_IOTA_F1(ceil, ceil(x));
  GAOL_IOTA_F1(floor, floor(x));
  GAOL_IOTA_F1(trunc, trunc(x));
  GAOL_IOTA_F1(even, round_ties_to_even(x));
  GAOL_IOTA_F1(away, round_ties_to_away(x));
  GAOL_IOTA_F1(abs, abs(x));
  GAOL_IOTA_F1(rsqrt, rsqrt(x));
  GAOL_IOTA_F1(erf, erf(x));
  GAOL_IOTA_F1(erfc, erfc(x));
  GAOL_IOTA_F1(neg, -x);
  GAOL_IOTA_F1(pow2, pow(x, 2));
  GAOL_IOTA_F1(pow_2, pow(x, -2));
  GAOL_IOTA_F1(pow_long, pow(x, -2L));
  GAOL_IOTA_F1(root2, nth_root(x, 2));
  GAOL_IOTA_F1(root3, nth_root(x, 3));
  GAOL_IOTA_F1(root_3, nth_root(x, -3));
  GAOL_IOTA_F1(root_2, nth_root(x, -2));
  GAOL_IOTA_F1(root0, nth_root(x, 0));
  GAOL_IOTA_F1(pow_half, pow(x, 0.5));
  GAOL_IOTA_F1(pow_minus, pow(x, -2.0));
  GAOL_IOTA_F1(pow_zero, pow(x, 0.0));
  GAOL_IOTA_F1(plus1, x + 1.0);
  GAOL_IOTA_F1(times3, 3 * x);
  GAOL_IOTA_F1(over2, x / 2.0);
  GAOL_IOTA_F1(one_over, 1.0 / x);

  GAOL_IOTA_F2(add, x + y);
  GAOL_IOTA_F2(sub, x - y);
  GAOL_IOTA_F2(mul, x * y);
  GAOL_IOTA_F2(div, x / y);
  GAOL_IOTA_F2(pow, pow(x, y));
  GAOL_IOTA_F2(pow_standard, pow_standard(x, y));
  GAOL_IOTA_F2(atan2, atan2(x, y));
  GAOL_IOTA_F2(atan2pi, atan2pi(x, y));
  GAOL_IOTA_F2(min, min(x, y));
  GAOL_IOTA_F2(max, max(x, y));
  GAOL_IOTA_F2(hypot, hypot(x, y));
  GAOL_IOTA_F2(compoundm1, compoundm1(x, y));
}

namespace {

  // Enumerations as orders of pown() and rootn(): one beyond the ints, and one
  // with a unary + of its own, which +p would call, and for ever
  enum long_order : long long { long_order_3 = (1LL << 40) + 3 };
  enum plus_order : int { plus_order_2 = 2 };
  plus_order operator+(plus_order p) { return p; }
  // One whose unary + gives another integer, which is not the order either
  enum shifted_order : int { shifted_order_3 = 3 };
  int operator+(shifted_order) { return 5; }

  // Whether pown(), rootn() and add() of gaol_ieee1788 take arguments of the types T...
#define GAOL_IOTA_CAN(name) \
  template <class... T> \
  auto can_##name(int) -> decltype(void(gaol_ieee1788::name(std::declval<T>()...)), std::true_type()); \
  template <class... T> std::false_type can_##name(...);
  GAOL_IOTA_CAN(pown)
  GAOL_IOTA_CAN(rootn)
  GAOL_IOTA_CAN(add)
#undef GAOL_IOTA_CAN
  static_assert(decltype(can_pown<total_interval, int>(0))::value, "pown of a total interval");
  static_assert(!decltype(can_pown<total_interval, double>(0))::value, "no pown of a floating-point order");
  static_assert(!decltype(can_pown<total_interval, float>(0))::value, "no pown of a floating-point order");
  static_assert(!decltype(can_rootn<total_interval, double>(0))::value, "no rootn of a floating-point order");
  static_assert(decltype(can_add<total_interval, total_interval>(0))::value, "add of total intervals");
  static_assert(!decltype(can_add<interval, total_interval>(0))::value, "no add of a bare and a total interval");
  static_assert(!decltype(can_add<total_interval, decorated_interval>(0))::value, "no add of a total and a decorated interval");

  bool alike(const total_interval& a, const total_interval& b) { return is(a, b.interval_part(), b.has_iota()); }

  // The same double, a NaN included
  bool same_number(double a, double b) { return a == b || (a != a && b != b); }

} // namespace

class iota_test {
public:

  void setUp() { gaol::set_exception_handler(count_signal); reset(); }
  void tearDown() { gaol::set_exception_handler(nullptr); }

  void test_type()
  {
    static_assert(std::is_base_of<gaol_core::marked_interval<total_interval, interval, gaol_detail::iota_mark>, total_interval>::value,
                  "total_interval is a marked interval");
    static_assert(sizeof(total_interval) == sizeof(decorated_interval), "an interval and one octet");
    static_assert(!decltype(braces_make<total_interval, double, double>(0))::value
                  && !decltype(braces_make<total_interval, double>(0))::value, "total_interval{1.0, 2.0}");
    // Nor do braces make one from an interval: it is written x(y)
    static_assert(!decltype(braces_make<total_interval, interval>(0))::value
                  && !decltype(braces_make<total_interval, decorated_interval>(0))::value, "total_interval x{y}");
    static_assert(std::is_constructible<total_interval, interval>::value
                  && std::is_constructible<total_interval, decorated_interval>::value, "total_interval x(y)");
    static_assert(decltype(braces_make<total_interval, total_interval>(0))::value
                  && decltype(braces_make<total_interval>(0))::value, "total_interval x{t} and x{}");
    static_assert(!decltype(braces_assign<total_interval, double, double>(0))::value
                  && !decltype(braces_assign<total_interval, double>(0))::value
                  && !decltype(braces_assign<total_interval, interval>(0))::value, "x = {1.0, 2.0}");
    static_assert(decltype(braces_assign<total_interval>(0))::value, "x = {}");
    static_assert(!decltype(braces_add<total_interval>(0))::value && !decltype(braces_sub<total_interval>(0))::value
                  && !decltype(braces_mul<total_interval>(0))::value && !decltype(braces_div<total_interval>(0))::value,
                  "x += {}, x *= {}");
    static_assert(decltype(braces_add<total_interval, total_interval>(0))::value
                  && decltype(braces_mul<total_interval, total_interval>(0))::value, "x += {y}");
    static_assert(!std::is_convertible<interval, total_interval>::value, "no implicit conversion from interval");
    static_assert(!std::is_convertible<decorated_interval, total_interval>::value, "no implicit conversion from decorated_interval");
    static_assert(!std::is_convertible<total_interval, interval>::value, "no implicit conversion to interval");
    static_assert(std::is_trivially_copyable<total_interval>::value, "trivially copyable, as interval");
    // Braces leave the call to the bare function
    TEST_TRUE(same(gaol::sqrt({1.0, 4.0}), I(1.0, 2.0)));
    TEST_TRUE(same(gaol::sqrt({I(1.0, 4.0)}), I(1.0, 2.0)));
    TEST_TRUE(same(gaol::nth_root({1.0, 4.0}, 2), I(1.0, 2.0)));
    TEST_TRUE(same(gaol::pow({1.0, 2.0}, 2), I(1.0, 4.0)));
    // x = {} is [-oo, +oo] without iota
    total_interval z = with(I(1.0, 2.0));
    z = {};
    TEST_TRUE(is(z, interval::universe(), false));
    // x = d, x = n and x = y of a bare y assign what the constructors make,
    // without iota; x = d of a decorated d takes its iota
    z = 2.5;
    TEST_TRUE(is(z, I(2.5, 2.5), false));
    z = with(I(1.0, 2.0));
    z = 7;
    TEST_TRUE(is(z, I(7.0, 7.0), false));
    z = (std::int64_t(1) << 53) + 1;
    TEST_TRUE(is(z, I(9007199254740992.0, 9007199254740994.0), false));
    // an unscoped enumeration is the integer it promotes to
    enum number { three = 3 };
    z = with(I(1.0, 2.0));
    z = three;
    TEST_TRUE(is(z, I(3.0, 3.0), false));
    TEST_TRUE(gaol::nth_root(with(I(1.0, 8.0)), three) == gaol::nth_root(with(I(1.0, 8.0)), 3));
    z = with(I(1.0, 2.0));
    z = I(3.0, 4.0);
    TEST_TRUE(is(z, I(3.0, 4.0), false));
    interval bare(5.0, 6.0);
    z = std::ref(bare);
    TEST_TRUE(is(z, I(5.0, 6.0), false));
    const decorated_interval outside = gaol::sqrt(decorated_interval(-1.0, 4.0));
    z = outside;
    TEST_TRUE(outside.has_iota() && is(z, I(0.0, 2.0), true));
    z = decorated_interval(1.0, 2.0);
    TEST_TRUE(is(z, I(1.0, 2.0), false));
    // A type that converts to both is assigned as a decorated one
    struct both {
      operator interval() const { return interval(1.0, 2.0); }
      operator decorated_interval() const { return gaol::sqrt(decorated_interval(-1.0, 4.0)); }
    };
    z = both();
    TEST_TRUE(is(z, I(0.0, 2.0), true));
  }

  void test_construction()
  {
    TEST_TRUE(is(total_interval(), interval::universe(), false));
    TEST_TRUE(is(total_interval(I(1.0, 2.0)), I(1.0, 2.0), false));
    TEST_TRUE(is(total_interval(1.0, 2.0), I(1.0, 2.0), false));
    TEST_TRUE(is(total_interval(1, 2), I(1.0, 2.0), false));
    TEST_TRUE(is(total_interval(0.5), I(0.5, 0.5), false));
    TEST_TRUE(is(total_interval(3), I(3.0, 3.0), false));
    TEST_TRUE(undefined_count == 0);
    TEST_TRUE(is(total_interval(2.0, 1.0), none, false));
    TEST_TRUE(is(total_interval(inf), none, false));
    TEST_TRUE(undefined_count == 2);
    TEST_TRUE(is(with(I(1.0, 2.0)), I(1.0, 2.0), true));
    TEST_TRUE(is(with(none), none, true));
    TEST_TRUE(is(only(), none, true));
    reset();
    TEST_TRUE(is(total_interval(dec(I(1.0, 2.0))), I(1.0, 2.0), false));
    TEST_TRUE(is(total_interval(gaol::sqrt(dec(I(-1.0, 4.0)))), I(0.0, 2.0), true));
    TEST_TRUE(part_of_nai_count == 0);
    TEST_TRUE(is(total_interval(gaol::nai()), none, false));
    TEST_TRUE(part_of_nai_count == 1);
  }

  void test_unary_functions()
  {
    unary(inverse_f(), I(1.0, 2.0), I(-1.0, 1.0), "inverse()");
    unary(inverse_f(), I(1.0, 2.0), I(0.0, 0.0), "inverse()");
    unary(sqr_f(), I(-1.0, 2.0), none, "sqr()", true, false);
    unary(sqrt_f(), I(0.0, 4.0), I(-1.0, 4.0), "sqrt()");
    unary(sqrt_f(), I(1.0, 4.0), I(-2.0, -1.0), "sqrt()");
    unary(exp_f(), I(-1.0, 1.0), none, "exp()", true, false);
    unary(exp2_f(), I(-1.0, 1.0), none, "exp2()", true, false);
    unary(exp10_f(), I(-1.0, 1.0), none, "exp10()", true, false);
    unary(expm1_f(), I(-1.0, 1.0), none, "expm1()", true, false);
    unary(exp2m1_f(), I(-1.0, 1.0), none, "exp2m1()", true, false);
    unary(exp10m1_f(), I(-1.0, 1.0), none, "exp10m1()", true, false);
    unary(log_f(), I(1.0, 2.0), I(0.0, 1.0), "log()");
    unary(log2_f(), I(1.0, 2.0), I(-2.0, -1.0), "log2()");
    unary(log10_f(), I(1.0, 2.0), I(-1.0, 1.0), "log10()");
    unary(log1p_f(), I(0.0, 1.0), I(-1.0, 0.0), "log1p()");
    unary(log2p1_f(), I(0.0, 1.0), I(-2.0, 0.0), "log2p1()");
    unary(log10p1_f(), I(0.0, 1.0), I(-1.0, 1.0), "log10p1()");
    unary(sin_f(), I(0.0, 4.0), none, "sin()", true, false);
    unary(cos_f(), I(0.0, 4.0), none, "cos()", true, false);
    unary(tan_f(), I(0.0, 1.0), I(1.0, 2.0), "tan()");
    unary(tanpi_f(), I(0.0, 0.25), I(0.0, 1.0), "tanpi()");
    unary(tanpi_f(), I(0.0, 0.25), I(0.5, 0.5), "tanpi()");
    unary(asin_f(), I(-1.0, 1.0), I(0.0, 2.0), "asin()");
    unary(acos_f(), I(-1.0, 1.0), I(2.0, 3.0), "acos()");
    unary(asinpi_f(), I(-1.0, 1.0), I(-2.0, 0.0), "asinpi()");
    unary(acospi_f(), I(-1.0, 1.0), I(0.0, 2.0), "acospi()");
    unary(atan_f(), I(-1.0, 1.0), none, "atan()", true, false);
    unary(atanpi_f(), I(-1.0, 1.0), none, "atanpi()", true, false);
    unary(sinpi_f(), I(0.0, 1.0), none, "sinpi()", true, false);
    unary(cospi_f(), I(0.0, 1.0), none, "cospi()", true, false);
    unary(sinh_f(), I(-1.0, 1.0), none, "sinh()", true, false);
    unary(cosh_f(), I(-1.0, 1.0), none, "cosh()", true, false);
    unary(tanh_f(), I(-1.0, 1.0), none, "tanh()", true, false);
    unary(asinh_f(), I(-1.0, 1.0), none, "asinh()", true, false);
    unary(acosh_f(), I(1.0, 2.0), I(0.0, 2.0), "acosh()");
    unary(atanh_f(), I(-0.5, 0.5), I(0.0, 1.0), "atanh()");
    unary(atanh_f(), I(-0.5, 0.5), I(-1.0, 0.0), "atanh()");
    // Defined everywhere: no iota across their discontinuities
    unary(sign_f(), I(-1.0, 1.0), none, "sign()", true, false);
    unary(ceil_f(), I(1.1, 2.5), none, "ceil()", true, false);
    unary(floor_f(), I(1.1, 2.5), none, "floor()", true, false);
    unary(trunc_f(), I(-1.5, 2.5), none, "trunc()", true, false);
    unary(even_f(), I(0.5, 1.5), none, "round_ties_to_even()", true, false);
    unary(away_f(), I(0.5, 1.5), none, "round_ties_to_away()", true, false);
    unary(abs_f(), I(-1.0, 2.0), none, "abs()", true, false);
    unary(erf_f(), I(-1.0, 1.0), none, "erf()", true, false);
    unary(erfc_f(), I(-1.0, 1.0), none, "erfc()", true, false);
    unary(rsqrt_f(), I(1.0, 4.0), I(0.0, 4.0), "rsqrt()");
    unary(neg_f(), I(-1.0, 2.0), none, "-x", true, false);
  }

  void test_powers()
  {
    unary(pow2_f(), I(-1.0, 2.0), none, "pow(x, 2)", true, false);
    unary(pow_2_f(), I(1.0, 2.0), I(-1.0, 1.0), "pow(x, -2)");
    unary(pow_long_f(), I(1.0, 2.0), I(-1.0, 1.0), "pow(x, -2L)");
    unary(root2_f(), I(1.0, 4.0), I(-1.0, 4.0), "nth_root(x, 2)");
    unary(root3_f(), I(-8.0, 8.0), none, "nth_root(x, 3)", true, false);
    unary(root_3_f(), I(1.0, 8.0), I(-1.0, 1.0), "nth_root(x, -3)");
    unary(root_2_f(), I(1.0, 4.0), I(0.0, 1.0), "nth_root(x, -2)");
    // nth_root(x, 0) has no value anywhere
    unary(root0_f(), none, I(1.0, 2.0), "nth_root(x, 0)", false, true);
    unary(pow_half_f(), I(0.0, 4.0), I(-1.0, 4.0), "pow(x, 0.5)");
    unary(pow_minus_f(), I(1.0, 2.0), I(-1.0, 1.0), "pow(x, -2.0)");
    // GAOL's h(x, 0) = 1 holds at (0, 0), where it is not continuous, but defined
    unary(pow_zero_f(), I(-1.0, 1.0), none, "pow(x, 0.0)", true, false);
    TEST_TRUE(is(gaol::pow(total_interval(1.0, 2.0), inf), none, true));
    TEST_TRUE(is(gaol::pow(total_interval(1.0, 2.0), nan_), none, true));
  }

  // An unscoped enumeration is the integer it holds, and no unary + of it is
  // called, for total and decorated intervals
  void test_unscoped_enumerations()
  {
    TEST_TRUE(+shifted_order_3 == 5);
    const total_interval t(1.0, 2.0);
    const decorated_interval d = dec(I(1.0, 2.0)), c = dec(I(8.0, 27.0)), x = dec(I(0.0, 10.0));
    const auto same_as = [](const decorated_interval& a, const decorated_interval& b) {
      return is(a, b.interval_part(), b.has_iota()) && a.decoration_part() == b.decoration_part();
    };
    TEST_TRUE(alike(gaol::nth_root(t, shifted_order_3), gaol::nth_root(t, 3)));
    TEST_TRUE(same_as(gaol::nth_root(d, shifted_order_3), gaol::nth_root(d, 3)));
    TEST_TRUE(same_as(gaol_ieee1788::pown(d, shifted_order_3), gaol_ieee1788::pown(d, 3)));
    TEST_TRUE(same_as(gaol_ieee1788::rootn(d, shifted_order_3), gaol_ieee1788::rootn(d, 3)));
    TEST_TRUE(same_as(gaol_ieee1788::pownRev(c, shifted_order_3), gaol_ieee1788::pownRev(c, 3)));
    TEST_TRUE(same_as(gaol_ieee1788::pownRev(c, x, shifted_order_3), gaol_ieee1788::pownRev(c, x, 3)));
    total_interval u;
    u = shifted_order_3;
    TEST_TRUE(is(u, I(3.0, 3.0), false));
    decorated_interval v;
    v = shifted_order_3;
    TEST_TRUE(same_as(v, dec(I(3.0, 3.0))));
  }

  void test_binary_functions()
  {
    binary(add_f(), I(1.0, 2.0), I(3.0, 4.0), "+", false);
    binary(sub_f(), I(1.0, 2.0), I(3.0, 4.0), "-", false);
    binary(mul_f(), I(1.0, 2.0), I(3.0, 4.0), "*", false);
    binary(div_f(), I(1.0, 2.0), I(2.0, 4.0), "/", true, I(1.0, 2.0), I(-1.0, 1.0));
    binary(div_f(), I(1.0, 2.0), I(2.0, 4.0), "/", true, I(1.0, 2.0), I(0.0, 0.0));
    binary(pow_f(), I(1.0, 2.0), I(0.5, 0.5), "pow(x, y)", true, I(-1.0, 2.0), I(0.5, 0.5));
    binary(pow_f(), I(1.0, 2.0), I(1.0, 2.0), "pow(x, y)", true, I(-1.0, 2.0), I(0.5, 1.5));
    binary(pow_standard_f(), I(1.0, 2.0), I(0.5, 0.5), "pow_standard()", true, I(0.0, 2.0), I(0.0, 0.0));
    binary(pow_standard_f(), I(1.0, 2.0), I(2.0, 3.0), "pow_standard()", true, I(-1.0, 1.0), I(2.0, 2.0));
    binary(atan2_f(), I(1.0, 2.0), I(1.0, 2.0), "atan2()", true, I(-1.0, 1.0), I(-1.0, 1.0));
    binary(atan2pi_f(), I(1.0, 2.0), I(-2.0, -1.0), "atan2pi()", true, I(0.0, 0.0), I(0.0, 1.0));
    binary(min_f(), I(1.0, 2.0), I(3.0, 4.0), "min()", false);
    binary(max_f(), I(1.0, 2.0), I(3.0, 4.0), "max()", false);
    binary(hypot_f(), I(1.0, 2.0), I(3.0, 4.0), "hypot()", false);
    binary(compoundm1_f(), I(0.0, 1.0), I(1.0, 2.0), "compoundm1()", true, I(-2.0, 0.0), I(1.0, 1.0));
    // (0, 0) is in the domain of GAOL's pow, not of the standard one
    TEST_TRUE(is(gaol::pow(total_interval(0.0, 1.0), total_interval(0.0, 1.0)), gaol::pow(I(0.0, 1.0), I(0.0, 1.0)), false));
    TEST_TRUE(is(gaol::fma(total_interval(1.0, 2.0), total_interval(2.0, 3.0), total_interval(1.0, 1.0)), I(3.0, 7.0), false));
    TEST_TRUE(is(gaol::fma(total_interval(1.0, 2.0), total_interval(2.0, 3.0), only()), none, true));
  }

  // with_iota(), only_iota() and the constructor from a total_interval of the
  // decorated intervals
  void test_decorated_iota()
  {
    TEST_TRUE(is(decorated_interval::with_iota(I(1.0, 2.0)), I(1.0, 2.0), true));
    TEST_TRUE(is(decorated_interval::with_iota(interval::universe()), interval::universe(), true));
    TEST_TRUE(is(decorated_interval::with_iota(interval::emptyset()), interval::emptyset(), true));
    TEST_TRUE(is(decorated_interval::only_iota(), interval::emptyset(), true));
    TEST_TRUE(decorated_interval::only_iota() == gaol::log(decorated_interval(-2.0, -1.0)));
    // From a total interval: trv where it holds iota, new_dec() of its
    // interval part otherwise, and back
    TEST_TRUE(is(decorated_interval(with(I(1.0, 2.0))), I(1.0, 2.0), true));
    TEST_TRUE(is(decorated_interval(only()), interval::emptyset(), true));
    const total_interval bounded(1.0, 2.0), entire, nothing(interval::emptyset());
    const decorated_interval from_bounded(bounded), from_entire(entire), from_nothing(nothing);
    TEST_TRUE(is(from_bounded, I(1.0, 2.0), false) && from_bounded.decoration_part() == decoration::com);
    TEST_TRUE(is(from_entire, interval::universe(), false) && from_entire.decoration_part() == decoration::dac);
    TEST_TRUE(is(from_nothing, interval::emptyset(), false) && from_nothing.decoration_part() == decoration::trv);
    TEST_TRUE(is(total_interval(decorated_interval(with(I(3.0, 4.0)))), I(3.0, 4.0), true));
    // A total interval holds no decoration: without iota, the decoration is
    // that of a new input, com here where floor(d) was def
    const decorated_interval d = gaol::floor(dec(I(1.1, 2.5)));
    TEST_TRUE(d.decoration_part() == decoration::def
              && decorated_interval(total_interval(d)).decoration_part() == decoration::com);
    // The constructor is explicit, and braces make no decorated interval
    static_assert(std::is_constructible<decorated_interval, total_interval>::value, "decorated_interval x(t)");
    static_assert(!std::is_convertible<total_interval, decorated_interval>::value,
                  "no implicit conversion from total_interval");
    static_assert(!decltype(braces_make<decorated_interval, total_interval>(0))::value, "decorated_interval x{t}");
    static_assert(!decltype(braces_assign<decorated_interval, total_interval>(0))::value, "x = {t}");
    static_assert(decltype(braces_make<decorated_interval, decorated_interval>(0))::value
                  && decltype(braces_make<decorated_interval>(0))::value
                  && decltype(braces_assign<decorated_interval>(0))::value, "x{d}, x{} and x = {}");
  }

  void test_set_operations()
  {
    const interval a = I(1.0, 3.0), b = I(2.0, 4.0);
    for (const bool ix : { false, true }) {
      for (const bool iy : { false, true }) {
        const total_interval x = ix ? with(a) : total_interval(a), y = iy ? with(b) : total_interval(b);
        TEST_TRUE(is(x & y, I(2.0, 3.0), ix && iy));
        TEST_TRUE(is(x | y, I(1.0, 4.0), ix || iy));
        // See test_relational_division()
        TEST_TRUE(is(x % y, ix && iy ? interval::universe() : a % b, ix));
        TEST_TRUE(is(gaol::cancel_minus(x, y), gaol::cancel_minus(a, b), ix || iy));
        TEST_TRUE(is(gaol::cancel_plus(x, y), gaol::cancel_plus(a, b), ix || iy));
        TEST_TRUE(is(gaol::integer(x), gaol::integer(a), ix));
        total_interval w = x;
        w &= y;
        TEST_TRUE(w == (x & y));
        w = x;
        w |= y;
        TEST_TRUE(w == (x | y));
        w = x;
        w %= y;
        TEST_TRUE(w == x % y);
        const decorated_interval dx = ix ? dec_iota(a) : dec(a), dy = iy ? dec_iota(b) : dec(b);
        TEST_TRUE(is(dx & dy, I(2.0, 3.0), ix && iy));
        TEST_TRUE(is(dx | dy, I(1.0, 4.0), ix || iy));
        TEST_TRUE((dx & dy).decoration_part() == decoration::trv && (dx | dy).decoration_part() == decoration::trv);
        TEST_TRUE(is(dx % dy, ix && iy ? interval::universe() : a % b, ix));
        TEST_TRUE((dx % dy).decoration_part() == decoration::trv);
      }
    }
    // {iota} is kept where both hold it, even where the parts are disjoint
    TEST_TRUE(is(with(I(1.0, 2.0)) & with(I(3.0, 4.0)), none, true));
    TEST_TRUE((dec_iota(a) & gaol::nai()).is_nai() && (gaol::nai() | dec_iota(a)).is_nai());
    TEST_FALSE(gaol::nai().has_iota());
  }

  // x % y of total and decorated intervals, the z with z t in x for a t of y,
  // iota among them: div_rel(x, y, [-oo, +oo] U {iota})
  void test_relational_division()
  {
    const total_interval any = with(interval::universe());
    // 7 * iota = iota, which x holds: every number is a solution
    TEST_TRUE(is(with(I(5.0, 5.0)) % with(I(1.0, 1.0)), interval::universe(), true));
    TEST_TRUE(is(only() % only(), interval::universe(), true));
    // The iota of y alone gives none: iota * t is no number of x
    TEST_TRUE(is(total_interval(5.0) % with(I(1.0, 1.0)), I(5.0, 5.0), false));
    TEST_TRUE(is(total_interval(5.0) % only(), none, false));
    // A y without any value leaves no solution
    TEST_TRUE(is(with(I(5.0, 5.0)) % total_interval(none), none, false));
    TEST_TRUE(is(only() % total_interval(1.0), none, true));

    const interval parts[] = { none, I(0.0, 0.0), I(1.0, 1.0), I(5.0, 5.0), I(1.0, 2.0), I(-1.0, 2.0),
                               I(0.0, 3.0), I(-inf, 0.0), interval::universe() };
    for (const interval& a : parts) {
      for (const interval& b : parts) {
        for (const bool ix : { false, true }) {
          for (const bool iy : { false, true }) {
            const total_interval x = ix ? with(a) : total_interval(a), y = iy ? with(b) : total_interval(b);
            const total_interval q = x % y;
            const bool no_value = b.is_empty() && !iy;
            const bool every = !no_value && ix && iy;
            const interval expected = no_value ? none : every ? interval::universe() : a % b;
            TEST_TRUE(is(q, expected, !no_value && ix));
            TEST_TRUE(q == gaol::div_rel(x, y, any));
            total_interval w = x;
            w %= y;
            TEST_TRUE(w == q);
            const decorated_interval dx = ix ? dec_iota(a) : dec(a), dy = iy ? dec_iota(b) : dec(b);
            const decorated_interval dq = dx % dy;
            TEST_TRUE(is(dq, expected, !no_value && ix) && dq.decoration_part() == decoration::trv);
            decorated_interval dw = dx;
            dw %= dy;
            TEST_TRUE(is(dw, expected, !no_value && ix));
          }
        }
      }
    }
  }

  void test_double_operators()
  {
    const total_interval x(1.0, 2.0);
    for (const double d : { inf, -inf, nan_ }) {
      TEST_TRUE(is(x + d, none, true) && is(d + x, none, true) && is(x - d, none, true) && is(d - x, none, true));
      TEST_TRUE(is(x * d, none, true) && is(d * x, none, true) && is(x / d, none, true) && is(d / x, none, true));
    }
    TEST_TRUE(is(x + 1.0, I(2.0, 3.0), false) && is(1.0 - x, I(-1.0, 0.0), false) && is(x * 2, I(2.0, 4.0), false));
    TEST_TRUE(is(x / 0.0, none, true));
    TEST_TRUE(is(total_interval(none) / 0.0, none, false));
    TEST_TRUE(is(only() / 0.0, none, true));
    TEST_TRUE(is(1.0 / total_interval(-1.0, 1.0), 1.0 / I(-1.0, 1.0), true));
    TEST_TRUE(is(1.0 / total_interval(none), none, false));
    // A decorated interval: the same iota, x + inf staying NaI
    TEST_TRUE(is(dec(I(1.0, 2.0)) / 0.0, none, true));
    TEST_TRUE(is(dec(none) / 0.0, none, false));
    TEST_TRUE(is(1.0 / dec(I(-1.0, 1.0)), 1.0 / I(-1.0, 1.0), true));
    TEST_TRUE(is(dec_iota(I(1.0, 2.0)) + 1.0, I(2.0, 3.0), true));
    TEST_TRUE(is(dec_iota(I(1.0, 2.0)) * 3, I(3.0, 6.0), true));
    TEST_TRUE((dec_iota(I(1.0, 2.0)) + inf).is_nai());
    total_interval y = x;
    y += 1.0;
    y *= y;
    TEST_TRUE(is(y, I(4.0, 9.0), false));
    y -= only();
    TEST_TRUE(is(y, none, true));
  }

  void test_comparisons()
  {
    const total_interval x(1.0, 2.0), y = with(I(1.0, 2.0));
    TEST_TRUE(x == total_interval(1.0, 2.0) && !(x != total_interval(1.0, 2.0)));
    TEST_TRUE(x != y && !(x == y) && y == with(I(1.0, 2.0)));
    TEST_TRUE(only() != total_interval(none) && only() == with(none));
    // The same for the decorated intervals, the decoration aside
    TEST_TRUE(dec(I(1.0, 2.0)) == gaol::set_dec(I(1.0, 2.0), decoration::def));
    TEST_TRUE(dec(I(1.0, 2.0)) != dec_iota(I(1.0, 2.0)) && !(dec(I(1.0, 2.0)) == dec_iota(I(1.0, 2.0))));
    TEST_TRUE(dec_iota(I(1.0, 2.0)) == dec_iota(I(1.0, 2.0)));
    TEST_TRUE(gaol::sqrt(dec(I(-1.0, 4.0))) != gaol::set_dec(I(0.0, 2.0), decoration::trv));
    TEST_TRUE(!(gaol::nai() == gaol::nai()) && !(gaol::nai() != gaol::nai()));
    // equal() of IEEE 1788-2015 compares the interval parts alone
    TEST_TRUE(gaol_ieee1788::equal(dec(I(1.0, 2.0)), dec_iota(I(1.0, 2.0))));
    // set_dec() and new_dec() make no iota
    TEST_FALSE(gaol::set_dec(I(1.0, 2.0), decoration::trv).has_iota());
    TEST_FALSE(gaol::new_dec(none).has_iota());
    TEST_TRUE(dec_iota(I(1.0, 2.0)).decoration_part() == decoration::trv);
    TEST_TRUE(gaol_ieee1788::decorationPart(dec_iota(I(1.0, 2.0))) == decoration::trv);
    // mulRevToPair() in its two branches, b without 0 and b with it: every
    // number where b and c both hold iota, and no output holds it
    for (const interval& b : { I(1.0, 2.0), I(-1.0, 1.0) }) {
      const std::pair<decorated_interval, decorated_interval> p =
          gaol_ieee1788::mulRevToPair(dec_iota(b), dec_iota(I(4.0, 6.0)));
      TEST_TRUE(is(p.first, interval::universe(), false) && is(p.second, none, false));
      TEST_TRUE(p.first.decoration_part() == decoration::trv && p.second.decoration_part() == decoration::trv);
      const std::pair<decorated_interval, decorated_interval> one =
          gaol_ieee1788::mulRevToPair(dec_iota(b), dec(I(4.0, 6.0)));
      const std::pair<interval, interval> bare = gaol_ieee1788::mulRevToPair(b, I(4.0, 6.0));
      TEST_TRUE(is(one.first, bare.first, false) && is(one.second, bare.second, false));
    }
  }

  // Every function called without its namespace in a program that opens std,
  // for a total interval and for a class derived from it: no function of std
  // takes the call, and gaol::name() gives the same result
  void test_calls()
  {
    using namespace std;
    using namespace gaol;
    struct derived : total_interval {
      derived() : total_interval(0.25, 0.75) {}
    };
    const total_interval x = with(I(0.25, 0.75)), y(2.0, 3.0);
    const derived z;
    const auto alike = [](const total_interval& a, const total_interval& b) {
      return is(a, b.interval_part(), b.has_iota());
    };
#define GAOL_TEST_SAME(name, ...) \
    TEST_TRUE(alike(name(__VA_ARGS__), gaol::name(__VA_ARGS__)))
#define GAOL_TEST_CALL(name) GAOL_TEST_SAME(name, x); GAOL_TEST_SAME(name, z);
#define GAOL_TEST_CALL_2(name) GAOL_TEST_SAME(name, x, y); GAOL_TEST_SAME(name, z, y);
    GAOL_TEST_CALL(inverse) GAOL_TEST_CALL(sqr) GAOL_TEST_CALL(sqrt) GAOL_TEST_CALL(rsqrt)
    GAOL_TEST_CALL(exp) GAOL_TEST_CALL(exp2) GAOL_TEST_CALL(exp10) GAOL_TEST_CALL(expm1)
    GAOL_TEST_CALL(exp2m1) GAOL_TEST_CALL(exp10m1) GAOL_TEST_CALL(log) GAOL_TEST_CALL(log2)
    GAOL_TEST_CALL(log10) GAOL_TEST_CALL(log1p) GAOL_TEST_CALL(log2p1) GAOL_TEST_CALL(log10p1)
    GAOL_TEST_CALL(sin) GAOL_TEST_CALL(cos) GAOL_TEST_CALL(tan) GAOL_TEST_CALL(asin)
    GAOL_TEST_CALL(acos) GAOL_TEST_CALL(atan) GAOL_TEST_CALL(sinpi) GAOL_TEST_CALL(cospi)
    GAOL_TEST_CALL(tanpi) GAOL_TEST_CALL(asinpi) GAOL_TEST_CALL(acospi) GAOL_TEST_CALL(atanpi)
    GAOL_TEST_CALL(sinh) GAOL_TEST_CALL(cosh) GAOL_TEST_CALL(tanh) GAOL_TEST_CALL(asinh)
    GAOL_TEST_CALL(atanh) GAOL_TEST_CALL(sign) GAOL_TEST_CALL(ceil) GAOL_TEST_CALL(floor)
    GAOL_TEST_CALL(trunc) GAOL_TEST_CALL(round_ties_to_even) GAOL_TEST_CALL(round_ties_to_away)
    GAOL_TEST_CALL(abs) GAOL_TEST_CALL(erf) GAOL_TEST_CALL(erfc) GAOL_TEST_CALL(integer)
    GAOL_TEST_SAME(acosh, y);
    GAOL_TEST_CALL_2(atan2) GAOL_TEST_CALL_2(atan2pi) GAOL_TEST_CALL_2(hypot) GAOL_TEST_CALL_2(compoundm1)
    GAOL_TEST_CALL_2(cancel_minus) GAOL_TEST_CALL_2(cancel_plus)
    GAOL_TEST_SAME(fma, x, y, x); GAOL_TEST_SAME(fma, z, y, x);
    // The powers that gaol::pow() calls, which gaol has not
    TEST_TRUE(alike(pow_standard(x, y), gaol_core::pow_standard(x, y)) && alike(pow_standard(z, y), gaol_core::pow_standard(z, y)));
    TEST_TRUE(alike(gaol_pow_hybrid(x, y), gaol_core::gaol_pow_hybrid(x, y))
              && alike(gaol_pow_hybrid(z, y), gaol_core::gaol_pow_hybrid(z, y)));
    TEST_TRUE(alike(gaol_pown_ll(x, 3LL), gaol_core::gaol_pown_ll(x, 3LL)) && alike(gaol_pown_ll(z, 3LL), gaol_core::gaol_pown_ll(z, 3LL)));
    TEST_TRUE(alike(gaol_pow_real(x, 0.5), gaol_core::gaol_pow_real(x, 0.5))
              && alike(gaol_pow_real(z, 0.5), gaol_core::gaol_pow_real(z, 0.5)));
    GAOL_TEST_SAME(nth_root, x, 3); GAOL_TEST_SAME(nth_root, z, 3);
    GAOL_TEST_SAME(min, x, y); GAOL_TEST_SAME(max, x, y);
#undef GAOL_TEST_CALL_2
#undef GAOL_TEST_CALL
#undef GAOL_TEST_SAME
    TEST_TRUE(exact_string(x) == gaol::exact_string(x));
    TEST_TRUE(alike(pow(x, 2), gaol::pow(x, 2)) && alike(pow(z, y), gaol::pow(z, y)));
  }

  void test_texts()
  {
    const std::vector<interval> parts = { none, I(1.0, 2.0), I(-inf, 0.1), interval::universe(), I(0.1, 0.1),
                                          I(-4.9e-324, 4.9e-324), I(0.0, 0.0) };
    const gaol::interval_format::format_t format = interval::format();
    for (const interval& p : parts) {
      for (const bool iota : { false, true }) {
        const total_interval x = iota ? with(p) : total_interval(p);
        interval::format(gaol::interval_format::bounds);
        std::ostringstream os;
        os << x;
        const std::string text = os.str();
        TEST_TRUE((text.find(" U {iota}") != std::string::npos) == iota);
        // The bounds are written outward: the reading encloses x
        const total_interval back = gaol::textToTotalInterval(text);
        TEST_TRUE(back.interval_part().set_contains(p) && back.has_iota() == iota);
        std::istringstream is(text);
        total_interval read;
        is >> read;
        TEST_TRUE(!is.fail() && read == back);
        // exact_string() and the hexadecimal format read back as x
        TEST_TRUE(gaol::textToTotalInterval(gaol::exact_string(x)) == x);
        interval::format(gaol::interval_format::hexa);
        std::ostringstream hex;
        hex << x;
        TEST_TRUE(gaol::textToTotalInterval(hex.str()) == x);
        // The decorated intervals write and read it too
        interval::format(gaol::interval_format::bounds);
        const decorated_interval d = iota ? dec_iota(p) : dec(p);
        std::ostringstream decorated;
        decorated << d;
        const decorated_interval dback = gaol::textToDecoratedInterval(decorated.str());
        TEST_TRUE(!dback.is_nai() && dback.has_iota() == iota && dback.interval_part().set_contains(p));
        TEST_TRUE(gaol::textToDecoratedInterval(gaol::exact_string(d)) == d);
        const std::string standard = gaol_ieee1788::intervalToText(d);
        const decorated_interval sback = gaol_ieee1788::textToDecoratedInterval(standard);
        TEST_TRUE(!sback.is_nai() && sback.has_iota() == iota && sback.interval_part().set_contains(p));
      }
    }
    interval::format(format);
    std::ostringstream wide;
    wide.width(20);
    wide << only();
    TEST_TRUE(wide.str() == "    [empty] U {iota}");
  }

  // An expression read as a total interval holds iota where the same
  // operations on total intervals do, and has the bounds of textToInterval()
  void test_reading_expressions()
  {
    reset();
    const auto check = [](const std::string& text, const total_interval& expected, int line) {
      const total_interval read = gaol::textToTotalInterval(text);
      gaol_unit::check(read == expected && read.interval_part() == gaol::textToInterval(text), line, text);
      std::istringstream is(text);
      total_interval streamed;
      is >> streamed;
      gaol_unit::check(!is.fail() && streamed == expected, line, ">> " + text);
    };
    // The arguments, with their value: some hold iota, some leave the domains
    const std::vector<std::pair<std::string, total_interval>> args = {
      { "[1, 4]", total_interval(1.0, 4.0) },     { "[-1, 4]", total_interval(-1.0, 4.0) },
      { "[-2, -1]", total_interval(-2.0, -1.0) }, { "[0, 0]", total_interval(0.0, 0.0) },
      { "[-1, 1]", total_interval(-1.0, 1.0) },   { "[1.5, 2.5]", total_interval(1.5, 2.5) },
      { "[empty]", total_interval(none) },        { "[entire]", total_interval() },
      { "sqrt([-1, 4])", with(I(0.0, 2.0)) },     { "sqrt(-1)", only() }
    };
    // The third argument of fma() alone holds iota
    check("fma([1, 2], [2, 3], sqrt(-1))", gaol::fma(total_interval(1.0, 2.0), total_interval(2.0, 3.0), only()), __LINE__);
    check("fma([1, 2], [2, 3], sqrt([-1, 4]))",
          gaol::fma(total_interval(1.0, 2.0), total_interval(2.0, 3.0), with(I(0.0, 2.0))), __LINE__);
    for (const auto& a : args) {
      const std::string& s = a.first;
      const total_interval& x = a.second;
#define GAOL_CHECK_1(name) check(#name "(" + s + ")", gaol::name(x), __LINE__);
      GAOL_CHECK_1(sqr) GAOL_CHECK_1(sqrt) GAOL_CHECK_1(exp) GAOL_CHECK_1(exp2) GAOL_CHECK_1(exp10)
      GAOL_CHECK_1(expm1) GAOL_CHECK_1(exp2m1) GAOL_CHECK_1(exp10m1) GAOL_CHECK_1(log) GAOL_CHECK_1(log2)
      GAOL_CHECK_1(log10) GAOL_CHECK_1(log1p) GAOL_CHECK_1(log2p1) GAOL_CHECK_1(log10p1) GAOL_CHECK_1(sin)
      GAOL_CHECK_1(cos) GAOL_CHECK_1(tan) GAOL_CHECK_1(asin) GAOL_CHECK_1(acos) GAOL_CHECK_1(atan)
      GAOL_CHECK_1(sinh) GAOL_CHECK_1(cosh) GAOL_CHECK_1(tanh) GAOL_CHECK_1(asinh) GAOL_CHECK_1(acosh)
      GAOL_CHECK_1(atanh) GAOL_CHECK_1(sinpi) GAOL_CHECK_1(cospi) GAOL_CHECK_1(tanpi) GAOL_CHECK_1(asinpi)
      GAOL_CHECK_1(acospi) GAOL_CHECK_1(atanpi) GAOL_CHECK_1(rsqrt) GAOL_CHECK_1(sign) GAOL_CHECK_1(ceil)
      GAOL_CHECK_1(floor) GAOL_CHECK_1(trunc) GAOL_CHECK_1(integer) GAOL_CHECK_1(round_ties_to_even)
      GAOL_CHECK_1(round_ties_to_away) GAOL_CHECK_1(abs) GAOL_CHECK_1(inverse) GAOL_CHECK_1(erf)
      GAOL_CHECK_1(erfc)
#undef GAOL_CHECK_1
      check("cbrt(" + s + ")", gaol::nth_root(x, 3), __LINE__);
      for (const int q : { -2, 0, 2, 3 }) {
        check("nth_root(" + s + ", " + std::to_string(q) + ")", gaol::nth_root(x, q), __LINE__);
      }
      // The integer exponents, which pow() takes by another path
      for (const int q : { -2, -1, 0, 2, 3 }) {
        check("pow(" + s + ", " + std::to_string(q) + ")", gaol::pow(x, total_interval(q)), __LINE__);
      }
      check("-" + s, -x, __LINE__);
      for (const auto& b : args) {
        const std::string both = "(" + s + ", " + b.first + ")";
        const total_interval& y = b.second;
#define GAOL_CHECK_2(name) check(#name + both, gaol::name(x, y), __LINE__);
        GAOL_CHECK_2(atan2) GAOL_CHECK_2(atan2pi) GAOL_CHECK_2(hypot) GAOL_CHECK_2(compoundm1)
        GAOL_CHECK_2(pow) GAOL_CHECK_2(min) GAOL_CHECK_2(max) GAOL_CHECK_2(cancel_minus) GAOL_CHECK_2(cancel_plus)
#undef GAOL_CHECK_2
        check("hull" + both, x | y, __LINE__);
        check("intersect" + both, x & y, __LINE__);
        check("fma(" + s + ", " + b.first + ", " + s + ")", gaol::fma(x, y, x), __LINE__);
        check(s + " + " + b.first, x + y, __LINE__);
        check(s + " - " + b.first, x - y, __LINE__);
        check(s + " * " + b.first, x * y, __LINE__);
        check(s + " / " + b.first, x / y, __LINE__);
      }
    }
    // Brackets, parentheses and signs keep the iota of what they hold, and so
    // does the integer of nth_root()
    check("[sqrt([-1, 4])]", with(I(0.0, 2.0)), __LINE__);
    check("[sqrt([-1, 4]), 5]", with(I(0.0, 5.0)), __LINE__);
    check("[1, sqrt([-1, 4])]", with(I(1.0, 2.0)), __LINE__);
    check("[sqrt([-1, 4]), ]", with(I(0.0, inf)), __LINE__);
    check("<1, 1 + 0 * sqrt([-1, 1])>", with(I(1.0, 1.0)), __LINE__);
    check("+(-sqrt([-1, 4]))", with(I(-2.0, 0.0)), __LINE__);
    check("nth_root(8, 3 + 0 * sqrt([-1, 1]))", with(I(2.0, 2.0)), __LINE__);
    check("exp(log([-1, 1]))", gaol::exp(gaol::log(total_interval(-1.0, 1.0))), __LINE__);
    TEST_TRUE(is(gaol::textToTotalInterval("[sqrt([-1, 4])] U {iota}"), I(0.0, 2.0), true));
    TEST_TRUE(undefined_count == 0);
    // The other readings are as they were: a decorated one decorates the value
    // of the expression (decided before iota), and the bare one has no flag
    const decorated_interval d = gaol::textToDecoratedInterval("sqrt([-1, 4])");
    TEST_TRUE(d.interval_part() == I(0.0, 2.0) && !d.has_iota() && d.decoration_part() == decoration::com);
    TEST_TRUE(!gaol_ieee1788::textToDecoratedInterval("sqrt([-1, 4])").has_iota());
  }

  // The names of gaol_ieee1788 on total intervals, against those of gaol
  void test_standard_names()
  {
    namespace ieee = gaol_ieee1788;
    const std::vector<total_interval> samples = {
      with(I(0.25, 0.75)), total_interval(2.0, 3.0), total_interval(-2.0, 3.0), with(I(-4.0, -1.0)),
      total_interval(none), only(), total_interval(), with(interval::universe()), total_interval(1.0), with(I(1.0, 1.0))
    };

#define GAOL_TEST_1(name, expected) \
    gaol_unit::check(alike(ieee::name(x), (expected)), __LINE__, #name " of a total interval");
#define GAOL_TEST_2(name, expected) \
    gaol_unit::check(alike(ieee::name(x, y), (expected)), __LINE__, #name " of total intervals");

    for (const total_interval& x : samples) {
      GAOL_TEST_1(neg, -x)
      GAOL_TEST_1(recip, gaol::inverse(x))
      GAOL_TEST_1(sqr, gaol::sqr(x))
      GAOL_TEST_1(sqrt, gaol::sqrt(x))
      GAOL_TEST_1(exp, gaol::exp(x))
      GAOL_TEST_1(roundTiesToEven, gaol::round_ties_to_even(x))
      GAOL_TEST_1(roundTiesToAway, gaol::round_ties_to_away(x))
      GAOL_TEST_1(logp1, gaol::log1p(x))
      GAOL_TEST_1(rSqrt, gaol::rsqrt(x))
      GAOL_TEST_1(sinPi, gaol::sinpi(x))
      GAOL_TEST_1(cosPi, gaol::cospi(x))
      GAOL_TEST_1(tanPi, gaol::tanpi(x))
      GAOL_TEST_1(asinPi, gaol::asinpi(x))
      GAOL_TEST_1(acosPi, gaol::acospi(x))
      GAOL_TEST_1(atanPi, gaol::atanpi(x))
      for (const int p : { -2, -1, 0, 2, 3 }) {
        gaol_unit::check(alike(ieee::pown(x, p), gaol::pow(x, p)), __LINE__, "pown of a total interval");
        gaol_unit::check(alike(ieee::pown(x, static_cast<long long>(p)), gaol::pow(x, p)), __LINE__, "pown of a long long order");
        gaol_unit::check(alike(ieee::rootn(x, p), gaol::nth_root(x, p)), __LINE__, "rootn of a total interval");
        gaol_unit::check(alike(ieee::rootn(x, static_cast<long long>(p)), gaol::nth_root(x, p)), __LINE__, "rootn of a long long order");
        // The pow of Table 9.1 for a number, integer or not
        gaol_unit::check(alike(ieee::pow(x, p), gaol_core::pow_standard(x, total_interval(p))), __LINE__, "pow of an integer");
        gaol_unit::check(alike(ieee::pow(x, p + 0.5), gaol_core::pow_standard(x, total_interval(p + 0.5))), __LINE__, "pow of a double");
      }
      // The order of an enumeration, whole, and with no operator of its own
      TEST_TRUE(alike(ieee::pown(x, long_order_3), gaol::pow(x, (1LL << 40) + 3)));
      TEST_TRUE(alike(ieee::rootn(x, long_order_3), gaol::nth_root(x, (1LL << 40) + 3)));
      TEST_TRUE(alike(ieee::pown(x, plus_order_2), gaol::sqr(x)));
      TEST_TRUE(alike(ieee::rootn(x, plus_order_2), gaol::nth_root(x, 2)));
      // No number as an exponent: {iota}
      TEST_TRUE(alike(ieee::pow(x, nan_), only()));
      TEST_TRUE(alike(ieee::pow(x, inf), only()));

      TEST_TRUE(same_number(ieee::inf(x), ieee::inf(x.interval_part())));
      TEST_TRUE(same_number(ieee::sup(x), ieee::sup(x.interval_part())));
      TEST_TRUE(same_number(ieee::mid(x), ieee::mid(x.interval_part())));
      TEST_TRUE(same_number(ieee::wid(x), ieee::wid(x.interval_part())));
      TEST_TRUE(same_number(ieee::rad(x), ieee::rad(x.interval_part())));
      TEST_TRUE(same_number(ieee::mag(x), ieee::mag(x.interval_part())));
      TEST_TRUE(same_number(ieee::mig(x), ieee::mig(x.interval_part())));
      double m = 0.0, r = 0.0;
      ieee::midRad(x, m, r);
      double bm = 0.0, br = 0.0;
      ieee::midRad(x.interval_part(), bm, br);
      TEST_TRUE(same_number(m, bm) && same_number(r, br));
      TEST_TRUE(same(ieee::intervalPart(x), x.interval_part()));

      // The texts, which textToTotalInterval() reads back
      const std::string text = ieee::intervalToText(x);
      TEST_TRUE(text == ieee::intervalToText(x.interval_part()) + (x.has_iota() ? " U {iota}" : ""));
      const total_interval back = ieee::textToTotalInterval(text);
      TEST_TRUE(back.has_iota() == x.has_iota() && back.interval_part().set_contains(x.interval_part()));
      TEST_TRUE(ieee::intervalToExact(x) == gaol::exact_string(x));
      TEST_TRUE(alike(ieee::textToTotalInterval(ieee::intervalToExact(x)), x));

      for (const total_interval& y : samples) {
        GAOL_TEST_2(add, x + y)
        GAOL_TEST_2(sub, x - y)
        GAOL_TEST_2(mul, x * y)
        GAOL_TEST_2(div, x / y)
        GAOL_TEST_2(pow, gaol_core::pow_standard(x, y))
        GAOL_TEST_2(atan2Pi, gaol::atan2pi(x, y))
        GAOL_TEST_2(cancelMinus, gaol::cancel_minus(x, y))
        GAOL_TEST_2(cancelPlus, gaol::cancel_plus(x, y))
        GAOL_TEST_2(intersection, x & y)
        GAOL_TEST_2(convexHull, x | y)
        // The relations of sets agree with == and with the intersection
        TEST_TRUE(ieee::equal(x, y) == (x == y));
        TEST_TRUE(ieee::equal(x, y) == (ieee::subset(x, y) && ieee::subset(y, x)));
        TEST_TRUE(ieee::disjoint(x, y) == ieee::isEmpty(ieee::intersection(x, y)));
        // The order relations: the interval parts
        const interval a = x.interval_part(), b = y.interval_part();
        TEST_TRUE(ieee::less(x, y) == ieee::less(a, b));
        TEST_TRUE(ieee::strictLess(x, y) == ieee::strictLess(a, b));
        TEST_TRUE(ieee::precedes(x, y) == ieee::precedes(a, b));
        TEST_TRUE(ieee::strictPrecedes(x, y) == ieee::strictPrecedes(a, b));
        TEST_TRUE(ieee::overlap(x, y) == ieee::overlap(a, b));
      }
    }
#undef GAOL_TEST_2
#undef GAOL_TEST_1

    // The pow of the standard has no negative base, where gaol::pow() takes
    // the integer power
    TEST_TRUE(is(ieee::pow(total_interval(-4.0, -1.0), 2), none, true));
    TEST_TRUE(is(gaol::pow(total_interval(-4.0, -1.0), 2), I(1.0, 16.0), false));

    // The sets, iota among their elements
    const total_interval x12(1.0, 2.0), x03(0.0, 3.0);
    TEST_FALSE(ieee::isEmpty(only()));
    TEST_TRUE(ieee::isEmpty(total_interval(none)));
    TEST_FALSE(ieee::equal(x12, with(I(1.0, 2.0))));
    TEST_TRUE(ieee::subset(x12, with(I(1.0, 2.0))) && !ieee::subset(with(I(1.0, 2.0)), x12));
    TEST_TRUE(ieee::subset(only(), with(I(1.0, 2.0))) && !ieee::subset(only(), x03));
    TEST_TRUE(ieee::interior(x12, x03) && ieee::interior(with(I(1.0, 2.0)), with(I(0.0, 3.0))));
    TEST_FALSE(ieee::interior(with(I(1.0, 2.0)), x03));
    TEST_TRUE(ieee::interior(only(), only()));
    TEST_TRUE(ieee::disjoint(with(I(1.0, 2.0)), total_interval(3.0, 4.0)));
    TEST_FALSE(ieee::disjoint(with(I(1.0, 2.0)), with(I(3.0, 4.0))));
    TEST_TRUE(ieee::isEntire(total_interval()) && !ieee::isEntire(with(interval::universe())));
    TEST_TRUE(ieee::isCommonInterval(x12) && !ieee::isCommonInterval(with(I(1.0, 2.0))));
    TEST_TRUE(ieee::isSingleton(total_interval(1.0)) && !ieee::isSingleton(with(I(1.0, 1.0))) && !ieee::isSingleton(only()));
    TEST_TRUE(ieee::isMember(1.5, with(I(1.0, 2.0))) && ieee::isMember(2, with(I(1.0, 2.0))) && !ieee::isMember(3.0, only()));
    TEST_FALSE(ieee::isMember(9007199254740993LL, total_interval(9007199254740992.0)));

    TEST_TRUE(+plus_order_2 == plus_order_2);

    // A class derived from total_interval
    struct derived : total_interval {
      derived() : total_interval(0.25, 0.75) {}
    };
    const derived z;
    TEST_TRUE(alike(ieee::add(z, x12), z + x12) && alike(ieee::pown(z, 2LL), gaol::sqr(z)));
    TEST_TRUE(alike(ieee::pown(z, plus_order_2), gaol::sqr(z)) && !ieee::isEmpty(z) && ieee::isMember(0.5, z));

    // Braces choose the bare functions; with a total interval, the other
    // argument is one too
    static_assert(std::is_same<decltype(ieee::add({1.0, 2.0}, {3.0, 4.0})), interval>::value, "add of braces is bare");
    static_assert(std::is_same<decltype(ieee::neg({1.0, 2.0})), interval>::value, "neg of braces is bare");
    static_assert(std::is_same<decltype(ieee::pown({1.0, 2.0}, 2)), interval>::value, "pown of braces is bare");
    static_assert(std::is_same<decltype(ieee::pow({1.0, 2.0}, 2)), interval>::value, "pow of braces is bare");
    static_assert(std::is_same<decltype(ieee::intersection({1.0, 2.0}, {3.0, 4.0})), interval>::value, "intersection of braces is bare");
    TEST_TRUE(ieee::inf({1.0, 2.0}) == 1.0 && ieee::equal({1.0, 2.0}, {1.0, 2.0}) && ieee::isMember(1.5, {1.0, 2.0}));
    TEST_TRUE(ieee::intervalToText({1.0, 2.0}) == "[1, 2]");
    TEST_TRUE(alike(ieee::add(only(), {}), only()));

    // The reading, with the names of the standard: the empty set, without
    // iota, and UndefinedOperation for what is no total interval
    TEST_TRUE(undefined_count == 0);
    TEST_TRUE(is(ieee::textToTotalInterval("[1, 2] U {iota}"), I(1.0, 2.0), true));
    TEST_TRUE(is(ieee::textToTotalInterval("[empty] U {iota}"), none, true));
    TEST_TRUE(is(ieee::textToTotalInterval("pown([2], 3)"), I(8.0, 8.0), false));
    TEST_TRUE(is(ieee::textToTotalInterval(std::string("sinPi([0.5])")), I(1.0, 1.0), false));
    TEST_TRUE(undefined_count == 0);
    for (const char* const t : { "[1, 2]_com", "[1, 2]_trv U {iota}", "[nai]", "[1, 2] U {nan}", "U {iota}",
                                 "sqrt([1, 4]) U {iota}", "[2, 1] U {iota}", "foo" }) {
      reset();
      const total_interval refused = ieee::textToTotalInterval(t);
      // "[2, 1]" is a literal of no interval, read as the empty set
      const bool empty_literal = std::string(t) == "[2, 1] U {iota}";
      gaol_unit::check(is(refused, none, empty_literal) && undefined_count == 1, __LINE__,
                       std::string("gaol_ieee1788::textToTotalInterval() of ") + t);
    }
#if GAOL_EXCEPTIONS_ENABLED
    reset();
    bool thrown = false;
    try {
      const total_interval refused = ieee::textToTotalInterval(static_cast<const char*>(nullptr));
      (void)refused;
    } catch (const std::invalid_argument&) {
      thrown = true;
    }
    TEST_TRUE(thrown && undefined_count == 1);
#endif
  }

  // The names of gaol_ieee1788 in an expression, read by textToTotalInterval():
  // each gives iota where the function of that name on total intervals does
  void test_standard_expressions()
  {
    namespace ieee = gaol_ieee1788;
    reset();
    const auto check = [](const std::string& text, const total_interval& expected, int line) {
      const total_interval read = ieee::textToTotalInterval(text);
      gaol_unit::check(read == expected && read.interval_part() == ieee::textToInterval(text), line, text);
    };
    // x holds iota, which the function keeps; w leaves the domains, so that
    // the function gives it itself
    const std::string x = "sqrt([-1, 4])", y = "[1, 2]", w = "[-2, 2]";
    const total_interval a = ieee::sqrt(total_interval(-1.0, 4.0)), b(1.0, 2.0), c(-2.0, 2.0);
#define GAOL_CHECK_UNARY(f)                                  \
    check(#f "(" + x + ")", ieee::f(a), __LINE__);           \
    check(#f "(" + w + ")", ieee::f(c), __LINE__)
#define GAOL_CHECK_BINARY(f)                                 \
    check(#f "(" + x + ", " + y + ")", ieee::f(a, b), __LINE__); \
    check(#f "(" + y + ", " + x + ")", ieee::f(b, a), __LINE__); \
    check(#f "(" + x + ", " + x + ")", ieee::f(a, a), __LINE__); \
    check(#f "(" + w + ", " + w + ")", ieee::f(c, c), __LINE__)
    GAOL_CHECK_UNARY(neg); GAOL_CHECK_UNARY(recip); GAOL_CHECK_UNARY(sqr); GAOL_CHECK_UNARY(sqrt);
    GAOL_CHECK_UNARY(exp); GAOL_CHECK_UNARY(exp2); GAOL_CHECK_UNARY(exp10);
    GAOL_CHECK_UNARY(log); GAOL_CHECK_UNARY(log2); GAOL_CHECK_UNARY(log10);
    GAOL_CHECK_UNARY(sin); GAOL_CHECK_UNARY(cos); GAOL_CHECK_UNARY(tan);
    GAOL_CHECK_UNARY(asin); GAOL_CHECK_UNARY(acos); GAOL_CHECK_UNARY(atan);
    GAOL_CHECK_UNARY(sinh); GAOL_CHECK_UNARY(cosh); GAOL_CHECK_UNARY(tanh);
    GAOL_CHECK_UNARY(asinh); GAOL_CHECK_UNARY(acosh); GAOL_CHECK_UNARY(atanh);
    GAOL_CHECK_UNARY(sign); GAOL_CHECK_UNARY(ceil); GAOL_CHECK_UNARY(floor); GAOL_CHECK_UNARY(trunc);
    GAOL_CHECK_UNARY(roundTiesToEven); GAOL_CHECK_UNARY(roundTiesToAway); GAOL_CHECK_UNARY(abs);
    GAOL_CHECK_UNARY(expm1); GAOL_CHECK_UNARY(exp2m1); GAOL_CHECK_UNARY(exp10m1);
    GAOL_CHECK_UNARY(logp1); GAOL_CHECK_UNARY(log2p1); GAOL_CHECK_UNARY(log10p1); GAOL_CHECK_UNARY(rSqrt);
    GAOL_CHECK_UNARY(sinPi); GAOL_CHECK_UNARY(cosPi); GAOL_CHECK_UNARY(tanPi);
    GAOL_CHECK_UNARY(asinPi); GAOL_CHECK_UNARY(acosPi); GAOL_CHECK_UNARY(atanPi);
    GAOL_CHECK_BINARY(add); GAOL_CHECK_BINARY(sub); GAOL_CHECK_BINARY(mul); GAOL_CHECK_BINARY(div);
    GAOL_CHECK_BINARY(pow); GAOL_CHECK_BINARY(atan2); GAOL_CHECK_BINARY(atan2Pi);
    GAOL_CHECK_BINARY(min); GAOL_CHECK_BINARY(max); GAOL_CHECK_BINARY(hypot); GAOL_CHECK_BINARY(compoundm1);
    GAOL_CHECK_BINARY(cancelMinus); GAOL_CHECK_BINARY(cancelPlus);
    GAOL_CHECK_BINARY(intersection); GAOL_CHECK_BINARY(convexHull);
#undef GAOL_CHECK_UNARY
#undef GAOL_CHECK_BINARY
    check("fma(" + x + ", " + y + ", " + y + ")", ieee::fma(a, b, b), __LINE__);
    check("fma(" + y + ", " + x + ", " + y + ")", ieee::fma(b, a, b), __LINE__);
    check("fma(" + y + ", " + y + ", " + x + ")", ieee::fma(b, b, a), __LINE__);
    check("pown(" + x + ", 2)", ieee::pown(a, 2), __LINE__);
    check("pown(" + w + ", -1)", ieee::pown(c, -1), __LINE__);
    check("rootn(" + x + ", 3)", ieee::rootn(a, 3), __LINE__);
    check("rootn(" + w + ", 2)", ieee::rootn(c, 2), __LINE__);
    // The iota of the integer is that of the result
    check("pown([1, 2], 2 + 0 * sqrt([-1, 1]))", with(I(1.0, 4.0)), __LINE__);
    check("rootn([1, 4], 2 + 0 * sqrt([-1, 1]))", with(I(1.0, 2.0)), __LINE__);
    // The operators, the brackets
    check(x + " + 1", ieee::add(a, total_interval(1.0)), __LINE__);
    check("[" + x + ", 5]", with(I(0.0, 5.0)), __LINE__);
    TEST_TRUE(is(ieee::textToTotalInterval("[" + x + ", 5] U {iota}"), I(0.0, 5.0), true));
    // pow is the pow of the standard, which a negative base leaves, as that of
    // gaol does not for an integer exponent
    check("pow([-4, -1], 2)", only(), __LINE__);
    TEST_TRUE(is(gaol::textToTotalInterval("pow([-4, -1], 2)"), I(1.0, 16.0), false));
    TEST_TRUE(undefined_count == 0);
  }

  void test_reading()
  {
    TEST_TRUE(is(gaol::textToTotalInterval("[1, 2]"), I(1.0, 2.0), false));
    TEST_TRUE(is(gaol::textToTotalInterval("[1, 2] U {iota}"), I(1.0, 2.0), true));
    TEST_TRUE(is(gaol::textToTotalInterval("[1, 2]u{IOTA}"), I(1.0, 2.0), true));
    TEST_TRUE(is(gaol::textToTotalInterval("[empty] U {iota}"), none, true));
    TEST_TRUE(is(gaol::textToTotalInterval("3.5?5 U {iota}"), gaol::textToInterval("3.5?5"), true));
    TEST_TRUE(is(gaol::textToTotalInterval("1 + 2"), I(3.0, 3.0), false));
    TEST_TRUE(is(gaol::textToTotalInterval(std::string("sqrt([4, 9])")), I(2.0, 3.0), false));
    TEST_TRUE(undefined_count == 0);
#if GAOL_EXCEPTIONS_ENABLED
    // What is no total interval: an error, as of textToInterval()
    for (const char* const t : { "[1, 2]_com", "[1, 2]_trv U {iota}", "[nai]", "sqrt([1, 4]) U {iota}", "[1, 2] U {nan}",
                                 "U {iota}", "[1, 2] U {iota} U {iota}", "foo" }) {
      reset();
      bool thrown = false;
      try {
        const total_interval refused = gaol::textToTotalInterval(t);
        (void)refused;
      } catch (const std::invalid_argument&) {
        thrown = true;
      }
      gaol_unit::check(thrown && undefined_count == 1, __LINE__, std::string("textToTotalInterval() refuses ") + t);
      std::istringstream in(t);
      total_interval x = with(I(5.0, 6.0));
      thrown = false;
      try {
        in >> x;
      } catch (const std::invalid_argument&) {
        thrown = true;
      }
      gaol_unit::check(thrown && in.fail() && is(x, none, false), __LINE__, std::string("operator>> of total_interval refuses ") + t);
    }
    bool thrown = false;
    try {
      const interval refused = gaol::textToInterval("[1, 2] U {iota}");
      (void)refused;
    } catch (const std::invalid_argument&) {
      thrown = true;
    }
    TEST_TRUE(thrown);
    thrown = false;
    try {
      const total_interval refused = gaol::textToTotalInterval(static_cast<const char*>(nullptr));
      (void)refused;
    } catch (const std::invalid_argument&) {
      thrown = true;
    }
    TEST_TRUE(thrown);
#endif
    // The end of the input leaves x as it was
    std::istringstream empty("");
    total_interval x = with(I(5.0, 6.0));
    empty >> x;
    TEST_TRUE(empty.fail() && x == with(I(5.0, 6.0)));
    // Decorated literals with iota: trv alone
    TEST_TRUE(is(gaol::textToDecoratedInterval("[1, 2] U {iota}"), I(1.0, 2.0), true));
    TEST_TRUE(is(gaol::textToDecoratedInterval("[1, 2]_trv U {iota}"), I(1.0, 2.0), true));
    reset();
    for (const char* const t : { "[1, 2]_com U {iota}", "[1, 2]_def U {iota}", "[nai] U {iota}" }) {
      gaol_unit::check(gaol::textToDecoratedInterval(t).is_nai(), __LINE__, std::string("NaI for ") + t);
    }
    TEST_TRUE(undefined_count == 3);
  }
};

GAOL_UNIT_MAIN(iota_test, "iota",
               GAOL_UNIT_TEST(test_type),
               GAOL_UNIT_TEST(test_construction),
               GAOL_UNIT_TEST(test_unary_functions),
               GAOL_UNIT_TEST(test_powers),
               GAOL_UNIT_TEST(test_unscoped_enumerations),
               GAOL_UNIT_TEST(test_binary_functions),
               GAOL_UNIT_TEST(test_decorated_iota),
               GAOL_UNIT_TEST(test_set_operations),
               GAOL_UNIT_TEST(test_relational_division),
               GAOL_UNIT_TEST(test_double_operators),
               GAOL_UNIT_TEST(test_comparisons),
               GAOL_UNIT_TEST(test_calls),
               GAOL_UNIT_TEST(test_texts),
               GAOL_UNIT_TEST(test_reading_expressions),
               GAOL_UNIT_TEST(test_standard_names),
               GAOL_UNIT_TEST(test_standard_expressions),
               GAOL_UNIT_TEST(test_reading))
