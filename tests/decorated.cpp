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

/*
  The decorated intervals of IEEE 1788-2015 (Clause 11, 12.12; GAOL v5):
  new_dec(), set_dec(), nai() and the parts, the decorated constructors and
  their signals, the min rule of 11.6 and the strongest local decoration of
  each operation (12.12.2) at the edges of its domain and of its continuity,
  com becoming dac on overflow (11.9), NaI through every operation, the
  trivial decorations of 11.7.1, the numeric and boolean functions of
  11.7.2, and the decorations under the modes that flush the subnormals to
  zero, which the domain tests on the bounds compared as bounds do not see;
  and the braces, which make bare intervals alone.
  doc/compare/itf1788 runs the decorated cases of ITF1788 besides.
*/

#include <algorithm>
#include <array>
#include <cmath>
#include <functional>
#include <initializer_list>
#include <limits>
#include <sstream>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

#include "unit_tests.h"
#include <gaol/gaol.h>
#include <gaol/gaol_ieee1788.h>

#if GAOL_USING_SSE2_INSTRUCTIONS
#  include <emmintrin.h>
#endif

using gaol::interval;
using gaol::decoration;
using gaol::decorated_interval;

// set_dec(), operator<< and the functions of a program take a decoration by
// value, from code that another compiler may have built: GCC and Clang agree
// on an int, not on a type of one byte
static_assert(std::is_same<std::underlying_type<decoration>::type, int>::value, "decoration is an int");

namespace {

  const double inf = std::numeric_limits<double>::infinity();
  const double dmax = std::numeric_limits<double>::max();
  const double tiny = std::numeric_limits<double>::denorm_min();

  // The exceptions signalled since the last reset()
  int undefined_count = 0;
  int part_of_nai_count = 0;
  int invalid_count = 0;
  int other_count = 0;

  void count_signal(gaol::interval_exception e)
  {
    if (e == gaol::interval_exception::UndefinedOperation) {
      ++undefined_count;
    } else if (e == gaol::interval_exception::IntvlPartOfNaI) {
      ++part_of_nai_count;
    } else if (e == gaol::interval_exception::InvalidOperand) {
      ++invalid_count;
    } else {
      ++other_count;
    }
  }

  void reset()
  {
    undefined_count = part_of_nai_count = invalid_count = other_count = 0;
  }

  bool signals(int undefined, int part_of_nai, int invalid)
  {
    return undefined_count == undefined && part_of_nai_count == part_of_nai && invalid_count == invalid && other_count == 0;
  }
  bool no_signal() { return signals(0, 0, 0); }

  // x_d, by set_dec(), for an x and a d that 11.4 permits together
  decorated_interval dv(double l, double u, decoration d) { return gaol::set_dec(interval(l, u), d); }
  decorated_interval empty_trv() { return gaol::new_dec(interval::emptyset()); }

  // x has the interval part [l, u] (the empty set for l > u) and the decoration d
  bool has(const decorated_interval& x, double l, double u, decoration d)
  {
    if (x.is_nai() || x.decoration_part() != d) {
      return false;
    }
    const interval p = gaol_detail::part(x);
    if (l > u) {
      return p.is_empty();
    }
    return !p.is_empty() && p.left() == l && p.right() == u;
  }

  // a and b have the same interval part and the same decoration
  bool same(const decorated_interval& a, const decorated_interval& b)
  {
    const interval p = gaol_detail::part(a), q = gaol_detail::part(b);
    return a.decoration_part() == b.decoration_part()
      && (p.is_empty() ? q.is_empty() : p.left() == q.left() && p.right() == q.right());
  }

  // x is NaI, with the empty set as its interval part
  bool is_nai(const decorated_interval& x)
  {
    return x.is_nai() && x.decoration_part() == decoration::ill && gaol_detail::part(x).is_empty();
  }

  // A user's type that is a bare interval, and a new_dec() of its namespace
  namespace user {
    struct wrapper {
      operator interval() const { return interval(1.0, 2.0); }
    };
    inline decorated_interval new_dec(const wrapper&) { return gaol::new_dec(interval(100.0, 101.0)); }
  }

  // A user's type that is both
  struct both {
    operator decorated_interval() const { return dv(1.0, 2.0, decoration::trv); }
    operator interval() const { return interval(1.0, 2.0); }
  };

  // The decoration of x, NaI or not
  decoration dec(const decorated_interval& x) { return x.decoration_part(); }

  /*
    Whether braces round the numbers T... make or change a decorated interval
    (the type D, so that the test is one of a template): D{...}, a D to be
    made from {...}, x = {...}, x += {...} and max(x, {...})
  */
  template <class D> void take(const D&);
  template <class D, class... T>
  auto braces_make(int) -> decltype(void(D{std::declval<T>()...}), std::true_type());
  template <class D, class... T> std::false_type braces_make(...);
  template <class D, class... T>
  auto braces_convert(int) -> decltype(take<D>({std::declval<T>()...}), std::true_type());
  template <class D, class... T> std::false_type braces_convert(...);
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
  template <class D, class... T>
  auto braces_and(int) -> decltype(void(std::declval<D&>() &= {std::declval<T>()...}), std::true_type());
  template <class D, class... T> std::false_type braces_and(...);
  template <class D, class... T>
  auto braces_or(int) -> decltype(void(std::declval<D&>() |= {std::declval<T>()...}), std::true_type());
  template <class D, class... T> std::false_type braces_or(...);
  template <class D, class... T>
  auto braces_rem(int) -> decltype(void(std::declval<D&>() %= {std::declval<T>()...}), std::true_type());
  template <class D, class... T> std::false_type braces_rem(...);
  template <class D, class... T>
  auto braces_max(int) -> decltype(void(max(std::declval<D&>(), {std::declval<T>()...})), std::true_type());
  template <class D, class... T> std::false_type braces_max(...);

  // The inputs of the sweeps of every operation
  std::vector<decorated_interval> sweep_inputs()
  {
    return {
      dv(1.0, 2.0, decoration::com), dv(-1.0, 1.0, decoration::com), dv(0.0, 0.0, decoration::com),
      dv(-0.0, 0.0, decoration::dac), dv(0.5, 0.5, decoration::com), dv(1.5, 1.5, decoration::def),
      dv(-2.0, -1.0, decoration::def), dv(0.0, inf, decoration::dac), dv(-inf, -1.0, decoration::dac),
      decorated_interval(), empty_trv(), dv(tiny, 1.0, decoration::com), dv(dmax, dmax, decoration::com),
      dv(-dmax, dmax, decoration::com), dv(1000.0, 1000.0, decoration::com), dv(2.0, 2.0, decoration::trv),
    };
  }

  std::string text(decoration d)
  {
    std::ostringstream os;
    os << d;
    return os.str();
  }

} // namespace

class decorated_test {
public:
  void setUp() { gaol::set_exception_handler(count_signal); reset(); }
  void tearDown() { gaol::set_exception_handler(nullptr); }

  // The type: its layout, a trivially copyable class, its decorations ordered
  // as their propagation order (19), and their names
  void test_type()
  {
    static_assert(std::is_trivially_copyable<decorated_interval>::value, "decorated_interval is trivially copyable");
    // 32 bytes with the SSE2 and the NEON intervals, aligned on 16; 24 with the
    // SSE2 intervals of two doubles (32-bit Windows) and the FPU ones, aligned on 8
    static_assert(sizeof(decorated_interval) == sizeof(interval) + alignof(interval), "an interval and a decoration, padded to the alignment of the interval");
    // The marked interval whose mark is a decoration (gaol_marked_interval.h),
    // which adds no data to it; a decorated interval converts to no bare one,
    // which would lose its decoration without a word, and its base makes none,
    // which set_dec() alone does
    using marked = gaol_core::marked_interval<decorated_interval, interval, gaol_detail::decoration_mark>;
    static_assert(std::is_base_of<marked, decorated_interval>::value && sizeof(marked) == sizeof(decorated_interval),
                  "a decorated interval is a marked interval, and no more");
    static_assert(!std::is_convertible<decorated_interval, interval>::value, "no decorated interval converts to a bare one");
    static_assert(!std::is_constructible<decorated_interval, const marked&>::value, "the base makes no decorated interval");
    TEST_TRUE(decoration::ill < decoration::trv && decoration::trv < decoration::def
              && decoration::def < decoration::dac && decoration::dac < decoration::com);
    TEST_TRUE(static_cast<int>(decoration::ill) == 0 && static_cast<int>(decoration::trv) == 4
              && static_cast<int>(decoration::def) == 8 && static_cast<int>(decoration::dac) == 12
              && static_cast<int>(decoration::com) == 16);
    TEST_TRUE(text(decoration::com) == "com" && text(decoration::dac) == "dac" && text(decoration::def) == "def"
              && text(decoration::trv) == "trv" && text(decoration::ill) == "ill");
  }

  // new_dec(), set_dec(), nai() and the parts (11.5, 12.12.11)
  void test_management()
  {
    TEST_TRUE(has(gaol::new_dec(interval(1.0, 2.0)), 1.0, 2.0, decoration::com));
    TEST_TRUE(has(gaol::new_dec(interval(1.0, inf)), 1.0, inf, decoration::dac));
    TEST_TRUE(has(gaol::new_dec(interval::universe()), -inf, inf, decoration::dac));
    TEST_TRUE(has(gaol::new_dec(interval::emptyset()), 1.0, 0.0, decoration::trv));
    TEST_TRUE(has(decorated_interval(), -inf, inf, decoration::dac));

    // The combinations that 11.4 forbids, corrected
    TEST_TRUE(has(gaol::set_dec(interval::emptyset(), decoration::com), 1.0, 0.0, decoration::trv));
    TEST_TRUE(has(gaol::set_dec(interval::emptyset(), decoration::dac), 1.0, 0.0, decoration::trv));
    TEST_TRUE(has(gaol::set_dec(interval::emptyset(), decoration::def), 1.0, 0.0, decoration::trv));
    TEST_TRUE(has(gaol::set_dec(interval(-inf, 2.0), decoration::com), -inf, 2.0, decoration::dac));
    TEST_TRUE(has(gaol::set_dec(interval(-inf, 2.0), decoration::def), -inf, 2.0, decoration::def));
    TEST_TRUE(has(gaol::set_dec(interval(1.0, 2.0), decoration::trv), 1.0, 2.0, decoration::trv));
    TEST_TRUE(no_signal());
    // set_dec(x, ill): NaI and UndefinedOperation (GAOL v5)
    TEST_TRUE(is_nai(gaol::set_dec(interval(1.0, 2.0), decoration::ill)));
    TEST_TRUE(undefined_count == 1 && part_of_nai_count == 0);
    reset();

    // The parts: intervalPart(NaI) is the empty set and signals IntvlPartOfNaI
    const decorated_interval x = dv(1.0, 2.0, decoration::def);
    TEST_SEQ(x.interval_part(), interval(1.0, 2.0));
    TEST_TRUE(x.decoration_part() == decoration::def && !x.is_nai());
    TEST_TRUE(no_signal());
    const decorated_interval n = gaol::nai();
    TEST_TRUE(is_nai(n));
    TEST_TRUE(n.decoration_part() == decoration::ill);
    TEST_TRUE(no_signal());
    TEST_EMPTY(n.interval_part());
    TEST_TRUE(part_of_nai_count == 1 && undefined_count == 0);
    reset();
    TEST_EMPTY(gaol_ieee1788::intervalPart(n));
    TEST_TRUE(part_of_nai_count == 1);
    reset();
    TEST_TRUE(gaol_ieee1788::decorationPart(n) == decoration::ill && gaol_ieee1788::isNaI(n));
    TEST_TRUE(!gaol_ieee1788::isNaI(x));
    TEST_TRUE(has(gaol_ieee1788::newDec(interval(-3.0, 4.0)), -3.0, 4.0, decoration::com));
    TEST_TRUE(has(gaol_ieee1788::setDec(interval(-3.0, 4.0), decoration::dac), -3.0, 4.0, decoration::dac));
    TEST_TRUE(no_signal());
  }

  // The decorated constructors (12.12.7): newDec of the bare result, NaI and
  // one signal of UndefinedOperation where the bare one fails
  void test_constructors()
  {
    TEST_TRUE(has(decorated_interval(1.0, 2.0), 1.0, 2.0, decoration::com));
    TEST_TRUE(has(decorated_interval(-inf, 2.0), -inf, 2.0, decoration::dac));
    TEST_TRUE(has(decorated_interval(-inf, inf), -inf, inf, decoration::dac));
    TEST_TRUE(has(decorated_interval(3.0), 3.0, 3.0, decoration::com));
    TEST_TRUE(no_signal());
    TEST_TRUE(is_nai(decorated_interval(2.0, 1.0)));
    TEST_TRUE(undefined_count == 1);
    reset();
    TEST_TRUE(is_nai(decorated_interval(inf, inf)));
    TEST_TRUE(is_nai(decorated_interval(-inf, -inf)));
    TEST_TRUE(is_nai(decorated_interval(std::nan(""), 1.0)));
    TEST_TRUE(undefined_count == 3);
    reset();
    TEST_TRUE(is_nai(decorated_interval(inf)));
    TEST_TRUE(is_nai(decorated_interval(std::nan(""))));
    TEST_TRUE(undefined_count == 2 && part_of_nai_count == 0 && other_count == 0);
    reset();
  }

  // + - * / (Table 9.1): the min rule, the domain of /, com becoming dac on
  // overflow, NaI and the empty set through them
  void test_arithmetic()
  {
    const decorated_interval a = dv(1.0, 2.0, decoration::com);
    const decorated_interval b = dv(-1.0, 3.0, decoration::dac);
    const decorated_interval c = dv(2.0, 4.0, decoration::def);
    const decorated_interval t = dv(1.0, 2.0, decoration::trv);
    TEST_TRUE(has(a + a, 2.0, 4.0, decoration::com));
    TEST_TRUE(has(a + b, 0.0, 5.0, decoration::dac));
    TEST_TRUE(has(c - a, 0.0, 3.0, decoration::def));
    TEST_TRUE(has(a * t, 1.0, 4.0, decoration::trv));
    TEST_TRUE(has(a / a, 0.5, 2.0, decoration::com));
    TEST_TRUE(has(c / a, 1.0, 4.0, decoration::def));
    // b holds 0: out of the domain of x / y
    TEST_TRUE(dec(a / b) == decoration::trv);
    TEST_TRUE(dec(a / dv(0.0, 2.0, decoration::com)) == decoration::trv);
    TEST_TRUE(dec(a / dv(-2.0, -0.0, decoration::com)) == decoration::trv);
    TEST_TRUE(has(a / dv(-2.0, -1.0, decoration::com), -2.0, -0.5, decoration::com));
    // The overflow of 11.9: com inputs, an unbounded result
    const decorated_interval m = dv(dmax, dmax, decoration::com);
    TEST_TRUE(has(m + m, dmax, inf, decoration::dac));
    TEST_TRUE(has(m * m, dmax, inf, decoration::dac));
    TEST_TRUE(has(m - (-m), dmax, inf, decoration::dac));
    // The unary operators keep the decoration
    TEST_TRUE(has(-c, -4.0, -2.0, decoration::def));
    TEST_TRUE(has(+c, 2.0, 4.0, decoration::def));
    // NaI, and the empty set, which has trv
    TEST_TRUE(is_nai(a + gaol::nai()) && is_nai(gaol::nai() * b) && is_nai(gaol::nai() / gaol::nai()));
    TEST_TRUE(has(a + empty_trv(), 1.0, 0.0, decoration::trv));
    TEST_TRUE(has(empty_trv() / a, 1.0, 0.0, decoration::trv));
    // The compound assignments
    decorated_interval x = a;
    x += b;
    TEST_TRUE(has(x, 0.0, 5.0, decoration::dac));
    x /= b;
    TEST_TRUE(dec(x) == decoration::trv);
    decorated_interval y = a;
    y += 2.0;
    y *= 2.0;
    y -= 1.0;
    y /= 2.0;
    TEST_TRUE(has(y, 2.5, 3.5, decoration::com));
    y /= 0.0;
    TEST_TRUE(has(y, 1.0, 0.0, decoration::trv));
    TEST_TRUE(no_signal());
  }

  // x &= y, x |= y and x %= y, and == and != of an object that holds no
  // interval, which signal InvalidOperand where the mode of the thread asks
  // for it, as the bare ones do (GAOL v5)
  void test_sets_and_equality()
  {
    const decorated_interval a = dv(1.0, 3.0, decoration::com);
    const decorated_interval b = dv(2.0, 4.0, decoration::dac);
    decorated_interval x = a;
    x &= b;
    TEST_TRUE(has(x, 2.0, 3.0, decoration::trv));
    x = a;
    x |= b;
    TEST_TRUE(has(x, 1.0, 4.0, decoration::trv));
    x = a;
    x %= b;
    TEST_TRUE(same(x, a % b));
    TEST_TRUE(a == a && !(a != a) && a != b && !(a == b));
    TEST_TRUE(no_signal());
#if GAOL_USING_SSE2_INSTRUCTIONS || GAOL_USING_NEON_INSTRUCTIONS
#  if GAOL_USING_SSE2_INSTRUCTIONS
    const interval bad(_mm_set_pd(1.0, -2.0));
#  else
    const interval bad(vsetq_lane_f64(1.0, vdupq_n_f64(-2.0), 1));
#  endif
    const decorated_interval z = gaol::new_dec(bad);
    gaol::set_invalid_operand_mode(true);
    const decorated_interval made = gaol_detail::make_decorated(bad, decoration::trv);
    TEST_TRUE(!(made == made) && signals(0, 0, 1));
    reset();
    TEST_TRUE(!(made != made) && signals(0, 0, 1));
    reset();
    TEST_TRUE(!(made == a) && signals(0, 0, 1));
    reset();
    TEST_TRUE(!(a != made) && signals(0, 0, 1));
    reset();
    // NaI has no operand to check
    TEST_TRUE(!(gaol::nai() == a) && !(gaol::nai() != a) && no_signal());
    gaol::set_invalid_operand_mode(false);
    TEST_TRUE(z.decoration_part() == decoration::trv);
#endif
  }

  // A double as the exact parameter [d]_com (GAOL v5), NaI for an infinite
  // one or a NaN, x / 0.0 Empty_trv
  void test_double_parameters()
  {
    const decorated_interval a = dv(1.0, 2.0, decoration::com);
    TEST_TRUE(has(a + 2.0, 3.0, 4.0, decoration::com));
    TEST_TRUE(has(2.0 + a, 3.0, 4.0, decoration::com));
    TEST_TRUE(has(a - 2.0, -1.0, 0.0, decoration::com));
    TEST_TRUE(has(2.0 - a, 0.0, 1.0, decoration::com));
    TEST_TRUE(has(a * -2.0, -4.0, -2.0, decoration::com));
    TEST_TRUE(has(-2.0 * a, -4.0, -2.0, decoration::com));
    TEST_TRUE(has(a / 2.0, 0.5, 1.0, decoration::com));
    TEST_TRUE(has(2.0 / a, 1.0, 2.0, decoration::com));
    TEST_TRUE(dec(2.0 / dv(-1.0, 1.0, decoration::com)) == decoration::trv);
    TEST_TRUE(has(dv(dmax, dmax, decoration::com) + dmax, dmax, inf, decoration::dac));
    TEST_TRUE(is_nai(a + inf) && is_nai(inf - a) && is_nai(a * std::nan("")) && is_nai(-inf / a));
    TEST_TRUE(has(a / 0.0, 1.0, 0.0, decoration::trv));
    TEST_TRUE(has(a / -0.0, 1.0, 0.0, decoration::trv));
    TEST_TRUE(has(dv(0.0, 0.0, decoration::com) / 0.0, 1.0, 0.0, decoration::trv) && has(decorated_interval() / 0.0, 1.0, 0.0, decoration::trv));
    TEST_TRUE(is_nai(gaol::nai() / 0.0));
    TEST_TRUE(no_signal());
  }

  /*
    An integer as the exact parameter it is (GAOL v5): the tightest interval
    containing it, decorated com, as the bare interval(n) is. An integer
    beyond 2^53, converted to the nearest double, was lost:
    decorated_interval(2^53 + 1) and [0] + (2^53 + 1) were [2^53 + 2]_com
  */
  void test_integer_parameters()
  {
    const long long n = 9007199254740993LL; // 2^53 + 1, no double
    const double below = 9007199254740992.0, above = 9007199254740994.0;
    const unsigned long long m = 18446744073709551615ULL; // 2^64 - 1
    TEST_TRUE(has(decorated_interval(n), below, above, decoration::com));
    TEST_TRUE(has(decorated_interval(n, n), below, above, decoration::com));
    TEST_TRUE(has(decorated_interval(0, n), 0.0, above, decoration::com));
    TEST_TRUE(has(decorated_interval(-n, 0.5), -above, 0.5, decoration::com));
    TEST_TRUE(has(decorated_interval(m), 18446744073709549568.0, 18446744073709551616.0, decoration::com));
    TEST_TRUE(has(decorated_interval(1, 2), 1.0, 2.0, decoration::com));
    TEST_TRUE(has(decorated_interval(3), 3.0, 3.0, decoration::com));
    TEST_TRUE(no_signal());
    // 2^53 + 1 > 2^53, compared as the integers they are, though both lie
    // between the doubles 2^53 and 2^53 + 2: NaI, as the bare one is empty
    TEST_TRUE(is_nai(decorated_interval(n, 9007199254740992LL)));
    TEST_TRUE(undefined_count == 1 && other_count == 0);
    reset();
    TEST_TRUE(is_nai(decorated_interval(1, std::nan(""))));
    TEST_TRUE(undefined_count == 1 && other_count == 0);
    reset();

    // The operators, in either order, give the interval part of the bare
    // operation with the same integer
    const decorated_interval z = dv(0.0, 0.0, decoration::com);
    const decorated_interval a = dv(1.0, 2.0, decoration::com);
    TEST_TRUE(has(z + n, below, above, decoration::com));
    TEST_TRUE(has(n + z, below, above, decoration::com));
    TEST_TRUE(has(z - n, -above, -below, decoration::com));
    TEST_TRUE(has(n - z, below, above, decoration::com));
    TEST_TRUE(has(z + m, 18446744073709549568.0, 18446744073709551616.0, decoration::com));
    const interval b(1.0, 2.0);
    TEST_SEQ(gaol_detail::part(a * n), b * n);
    TEST_SEQ(gaol_detail::part(n * a), n * b);
    TEST_SEQ(gaol_detail::part(a / n), b / n);
    TEST_SEQ(gaol_detail::part(n / a), n / b);
    TEST_TRUE(dec(a * n) == decoration::com && dec(n * a) == decoration::com);
    TEST_TRUE(dec(a / n) == decoration::com && dec(n / a) == decoration::com);
    TEST_TRUE(dec(n / dv(-1.0, 1.0, decoration::com)) == decoration::trv);
    decorated_interval w = z;
    w += n;
    TEST_TRUE(has(w, below, above, decoration::com));
    w -= n;
    TEST_SEQ(gaol_detail::part(w), interval(n) - n);
    w = a;
    w *= n;
    TEST_SEQ(gaol_detail::part(w), b * n);
    w /= n;
    TEST_SEQ(gaol_detail::part(w), b * n / n);
    TEST_TRUE(dec(w) == decoration::com);
    // An integer that is a double takes the double: x / 0 is Empty_trv as
    // x / 0.0, overflow gives dac, NaI stays NaI
    TEST_TRUE(has(a + 2, 3.0, 4.0, decoration::com) && has(2 - a, 0.0, 1.0, decoration::com));
    TEST_TRUE(has(a / 0, 1.0, 0.0, decoration::trv) && has(a / 0LL, 1.0, 0.0, decoration::trv));
    TEST_TRUE(has(dv(dmax, dmax, decoration::com) * n, dmax, inf, decoration::dac));
    TEST_TRUE(is_nai(gaol::nai() + n) && is_nai(n - gaol::nai()) && is_nai(gaol::nai() / 0));
    TEST_TRUE(no_signal());

    // pow() and isMember() of gaol_ieee1788 with an integer: n converted to
    // a double, whichever the rounding, was 2^53 or 2^53 + 2, and the lower
    // bound of pow(1 + 2^-52, n) that of a single exponent
    const decorated_interval c = dv(1.0000000000000002, 1.0000000000000002, decoration::com);
    TEST_SEQ(gaol_detail::part(gaol_ieee1788::pow(c, n)), gaol_ieee1788::pow(interval(1.0000000000000002), n));
    TEST_TRUE(dec(gaol_ieee1788::pow(c, n)) == decoration::com);
    TEST_TRUE(!gaol_ieee1788::isMember(n, dv(below, below, decoration::com)));
    TEST_TRUE(!gaol_ieee1788::isMember(n, dv(above, above, decoration::com)));
    TEST_TRUE(gaol_ieee1788::isMember(n, dv(below, above, decoration::com)));
    TEST_TRUE(!gaol_ieee1788::isMember(n, gaol::nai()));
    TEST_TRUE(no_signal());
  }

  // The functions with a domain (Table 9.1, Table 10.5): trv where the input
  // leaves it, com inside and bounded, and at its edges
  void test_partial_functions()
  {
    using gaol::decorated_interval;
    TEST_TRUE(has(sqrt(dv(0.0, 4.0, decoration::com)), 0.0, 2.0, decoration::com));
    TEST_TRUE(has(sqrt(dv(-0.0, 4.0, decoration::com)), 0.0, 2.0, decoration::com));
    TEST_TRUE(has(sqrt(dv(-1.0, 4.0, decoration::com)), 0.0, 2.0, decoration::trv));
    TEST_TRUE(has(sqrt(dv(-4.0, -1.0, decoration::com)), 1.0, 0.0, decoration::trv));
    TEST_TRUE(has(sqrt(dv(4.0, inf, decoration::dac)), 2.0, inf, decoration::dac));
    TEST_TRUE(dec(log(dv(0.0, 1.0, decoration::com))) == decoration::trv);
    TEST_TRUE(has(log(dv(1.0, 1.0, decoration::com)), 0.0, 0.0, decoration::com));
    TEST_TRUE(dec(log2(dv(-0.0, 1.0, decoration::com))) == decoration::trv);
    TEST_TRUE(dec(log10(dv(1.0, 10.0, decoration::def))) == decoration::def);
    TEST_TRUE(dec(log1p(dv(-1.0, 1.0, decoration::com))) == decoration::trv);
    TEST_TRUE(dec(log1p(dv(-0.5, 1.0, decoration::com))) == decoration::com);
    TEST_TRUE(dec(log2p1(dv(-1.0, 0.0, decoration::com))) == decoration::trv);
    TEST_TRUE(dec(log10p1(dv(0.0, 9.0, decoration::com))) == decoration::com);
    TEST_TRUE(dec(asin(dv(-1.0, 1.0, decoration::com))) == decoration::com);
    TEST_TRUE(dec(asin(dv(-1.0, 1.5, decoration::com))) == decoration::trv);
    TEST_TRUE(dec(acos(dv(-2.0, 1.0, decoration::com))) == decoration::trv);
    TEST_TRUE(dec(asinpi(dv(0.0, 1.0, decoration::dac))) == decoration::dac);
    TEST_TRUE(dec(acospi(dv(1.0, 2.0, decoration::com))) == decoration::trv);
    TEST_TRUE(dec(acosh(dv(1.0, 2.0, decoration::com))) == decoration::com);
    TEST_TRUE(dec(acosh(dv(0.5, 2.0, decoration::com))) == decoration::trv);
    TEST_TRUE(dec(atanh(dv(-0.5, 0.5, decoration::com))) == decoration::com);
    TEST_TRUE(dec(atanh(dv(-1.0, 0.5, decoration::com))) == decoration::trv);
    TEST_TRUE(dec(atanh(dv(-0.5, 1.0, decoration::com))) == decoration::trv);
    TEST_TRUE(dec(rsqrt(dv(0.0, 4.0, decoration::com))) == decoration::trv);
    TEST_TRUE(dec(rsqrt(dv(1.0, 4.0, decoration::com))) == decoration::com);
    TEST_TRUE(dec(inverse(dv(-1.0, 1.0, decoration::com))) == decoration::trv);
    TEST_TRUE(has(inverse(dv(2.0, 4.0, decoration::com)), 0.25, 0.5, decoration::com));
    // 1/[2^-1074, 1] overflows: dac
    TEST_TRUE(has(inverse(dv(tiny, 1.0, decoration::com)), 1.0, inf, decoration::dac));
    TEST_TRUE(no_signal());
  }

  /* A floating-point order does not compile for a decorated interval either
     (GAOL v5): pown(x, 2.5) and pownRev(c, x, 2.5) of gaol_ieee1788 cut 2.5
     to 2, as those of a bare interval did */
  template <typename N, typename = void> struct takes_pown : std::false_type {};
  template <typename N>
  struct takes_pown<N, decltype(void(gaol_ieee1788::pown(std::declval<const decorated_interval&>(),
                                                         std::declval<N>())))> : std::true_type {};
  template <typename N, typename = void> struct takes_rootn : std::false_type {};
  template <typename N>
  struct takes_rootn<N, decltype(void(gaol_ieee1788::rootn(std::declval<const decorated_interval&>(),
                                                           std::declval<N>())))> : std::true_type {};
  template <typename N, typename = void> struct takes_pown_rev : std::false_type {};
  template <typename N>
  struct takes_pown_rev<N, decltype(void(gaol_ieee1788::pownRev(std::declval<const decorated_interval&>(),
                                                               std::declval<N>())))> : std::true_type {};
  template <typename N, typename = void> struct takes_pown_rev_x : std::false_type {};
  template <typename N>
  struct takes_pown_rev_x<N, decltype(void(gaol_ieee1788::pownRev(std::declval<const decorated_interval&>(),
                                                                 std::declval<const decorated_interval&>(),
                                                                 std::declval<N>())))> : std::true_type {};
  template <typename N>
  struct takes_order_count
    : std::integral_constant<int, takes_pown<N>::value + takes_rootn<N>::value + takes_pown_rev<N>::value
                                  + takes_pown_rev_x<N>::value> {};
  static_assert(takes_order_count<float>::value == 0, "no float order");
  static_assert(takes_order_count<double>::value == 0, "no double order");
  static_assert(takes_order_count<long double>::value == 0, "no long double order");
  struct converts_to_double { operator double() const { return 2.5; } };
  static_assert(takes_order_count<converts_to_double>::value == 0, "no order that converts to a double");
  static_assert(takes_order_count<int>::value == 4 && takes_order_count<unsigned long long>::value == 4
                && takes_order_count<char>::value == 4, "an order of an integer type");
  enum plain_order { plain_three = 3 };
  enum long_order : long { long_three = 3 };
  static_assert(takes_order_count<plain_order>::value == 4 && takes_order_count<long_order>::value == 4,
                "an order of an enumeration");

  // The integer powers and the roots (Table 9.1, Table 10.5)
  void test_powers()
  {
    const decorated_interval z = dv(-1.0, 2.0, decoration::com);
    TEST_TRUE(has(gaol_core::gaol_pown_ll(z, 2), 0.0, 4.0, decoration::com));
    TEST_TRUE(has(gaol_core::gaol_pown_ll(z, 0), 1.0, 1.0, decoration::com));
    TEST_TRUE(dec(gaol_core::gaol_pown_ll(z, -2)) == decoration::trv);
    TEST_TRUE(has(gaol_core::gaol_pown_ll(dv(1.0, 2.0, decoration::com), -1), 0.5, 1.0, decoration::com));
    TEST_TRUE(dec(gaol_ieee1788::pown(dv(-2.0, -1.0, decoration::def), -3)) == decoration::def);
    TEST_TRUE(dec(gaol::nth_root(z, 3)) == decoration::com);
    TEST_TRUE(dec(gaol::nth_root(z, 2)) == decoration::trv);
    TEST_TRUE(dec(gaol::nth_root(dv(0.0, 4.0, decoration::com), 2)) == decoration::com);
    TEST_TRUE(dec(gaol::nth_root(dv(0.0, 4.0, decoration::com), -2)) == decoration::trv);
    TEST_TRUE(dec(gaol::nth_root(dv(1.0, 4.0, decoration::com), -2)) == decoration::com);
    TEST_TRUE(dec(gaol::nth_root(z, -3)) == decoration::trv);
    TEST_TRUE(dec(gaol_ieee1788::rootn(dv(-8.0, -1.0, decoration::com), -3)) == decoration::com);
    // an unscoped enumeration is the integer it promotes to, as with the bare
    // functions
    enum order { third = 3 };
    TEST_TRUE(same(gaol::nth_root(z, third), gaol::nth_root(z, 3)));
    TEST_TRUE(same(gaol_ieee1788::rootn(z, third), gaol::nth_root(z, 3)));
    // an order beyond the ints, which pown() and pownRev() cut to 2
    enum huge_order : long long { huge = (1LL << 32) + 2 };
    const long long as_integer = (1LL << 32) + 2;
    const decorated_interval four = dv(4.0, 4.0, decoration::com);
    TEST_TRUE(same(gaol_ieee1788::pown(z, huge), gaol_ieee1788::pown(z, as_integer)));
    TEST_TRUE(same(gaol_ieee1788::pownRev(four, z, huge), gaol_ieee1788::pownRev(four, z, as_integer)));
    TEST_TRUE(same(gaol_ieee1788::pownRev(four, huge), gaol_ieee1788::pownRev(four, as_integer)));
    // nth_root(x, 0) is empty in GAOL: Empty_trv; NaI stays NaI
    TEST_TRUE(has(gaol::nth_root(z, 0), 1.0, 0.0, decoration::trv));
    TEST_TRUE(is_nai(gaol::nth_root(gaol::nai(), 0)));
    // NaI where the bare power of the empty set would be a constant
    TEST_TRUE(is_nai(gaol_core::gaol_pown_ll(gaol::nai(), 0)) && is_nai(gaol::pow(gaol::nai(), 0.0)));
    TEST_TRUE(is_nai(gaol::pow(gaol::nai(), dv(0.0, 0.0, decoration::com))));
    // the integers of other types, as for the bare intervals
    TEST_TRUE(has(gaol::pow(z, 2L), 0.0, 4.0, decoration::com) && has(gaol::pow(z, 2u), 0.0, 4.0, decoration::com));
    TEST_TRUE(dec(gaol::pow(z, -1LL)) == decoration::trv);
    TEST_TRUE(has(gaol_ieee1788::pown(z, 2L), 0.0, 4.0, decoration::com));
    TEST_TRUE(dec(gaol_ieee1788::rootn(z, 2L)) == decoration::trv && dec(gaol::nth_root(z, 3u)) == decoration::com);
    TEST_TRUE(dec(gaol::nth_root(z, -2LL)) == decoration::trv && has(gaol::nth_root(z, 0ULL), 1.0, 0.0, decoration::trv));
    TEST_TRUE(no_signal());
  }

  // pow: the standard one, defined for x > 0 and for x = 0 where y > 0, and
  // GAOL's, decorated as the function it computes (GAOL v5)
  void test_pow()
  {
    const decorated_interval x01 = dv(0.0, 1.0, decoration::com);
    const decorated_interval y12 = dv(1.0, 2.0, decoration::com);
    // gaol_ieee1788::pow
    TEST_TRUE(dec(gaol_ieee1788::pow(dv(1.0, 2.0, decoration::com), dv(-1.0, 1.0, decoration::com))) == decoration::com);
    TEST_TRUE(dec(gaol_ieee1788::pow(x01, y12)) == decoration::com);
    TEST_TRUE(dec(gaol_ieee1788::pow(x01, dv(0.0, 1.0, decoration::com))) == decoration::trv);
    TEST_TRUE(dec(gaol_ieee1788::pow(dv(-1.0, 1.0, decoration::com), y12)) == decoration::trv);
    TEST_TRUE(dec(gaol_ieee1788::pow(x01, 2.5)) == decoration::com);
    TEST_TRUE(dec(gaol_ieee1788::pow(x01, -2.5)) == decoration::trv);
    TEST_TRUE(is_nai(gaol_ieee1788::pow(x01, inf)));
    // gaol::pow: the integer power for a point integer exponent, dac where
    // the exponent is 0 and the base holds 0, h not being continuous at (0, 0)
    TEST_TRUE(has(gaol::pow(x01, dv(0.0, 0.0, decoration::com)), 1.0, 1.0, decoration::dac));
    TEST_TRUE(has(gaol::pow(dv(1.0, 2.0, decoration::com), dv(0.0, 0.0, decoration::com)), 1.0, 1.0, decoration::com));
    TEST_TRUE(has(gaol::pow(dv(-2.0, -1.0, decoration::com), dv(3.0, 3.0, decoration::com)), -8.0, -1.0, decoration::com));
    TEST_TRUE(dec(gaol::pow(dv(-2.0, 1.0, decoration::com), dv(-1.0, -1.0, decoration::com))) == decoration::trv);
    // a y that is no point: defined but not continuous at (0, 0): def
    TEST_TRUE(dec(gaol::pow(x01, dv(0.0, 1.0, decoration::com))) == decoration::def);
    TEST_TRUE(dec(gaol::pow(x01, y12)) == decoration::com);
    TEST_TRUE(dec(gaol::pow(x01, dv(-1.0, 1.0, decoration::com))) == decoration::trv);
    TEST_TRUE(dec(gaol::pow(dv(-1.0, 1.0, decoration::com), y12)) == decoration::trv);
    // a point y that is no integer: the standard pow
    TEST_TRUE(dec(gaol::pow(x01, dv(0.5, 0.5, decoration::com))) == decoration::com);
    TEST_TRUE(dec(gaol::pow(x01, dv(-0.5, -0.5, decoration::com))) == decoration::trv);
    // gaol::pow(x, p) and gaol::pow(x, e)
    TEST_TRUE(has(gaol::pow(x01, 0.0), 1.0, 1.0, decoration::dac));
    TEST_TRUE(dec(gaol::pow(dv(-2.0, -1.0, decoration::com), 2.0)) == decoration::com);
    TEST_TRUE(dec(gaol::pow(dv(-2.0, -1.0, decoration::com), 2.5)) == decoration::trv);
    TEST_TRUE(is_nai(gaol::pow(x01, std::nan(""))));
    TEST_TRUE(has(gaol::pow(x01, 0), 1.0, 1.0, decoration::com));
    TEST_TRUE(dec(gaol::pow(x01, -1)) == decoration::trv);
    // compoundm1, defined for x > -1, and for x = -1 where y > 0
    TEST_TRUE(dec(compoundm1(dv(-1.0, 1.0, decoration::com), y12)) == decoration::com);
    TEST_TRUE(dec(compoundm1(dv(-1.0, 1.0, decoration::com), dv(0.0, 1.0, decoration::com))) == decoration::trv);
    TEST_TRUE(dec(compoundm1(dv(-2.0, 1.0, decoration::com), y12)) == decoration::trv);
    TEST_TRUE(dec(compoundm1(dv(-0.5, 1.0, decoration::dac), dv(-1.0, 1.0, decoration::com))) == decoration::dac);
    TEST_TRUE(no_signal());
  }

  // The functions defined and continuous everywhere: the min rule, and com
  // becoming dac on overflow
  void test_continuous_functions()
  {
    const decorated_interval a = dv(-1.0, 1.0, decoration::com);
    TEST_TRUE(dec(exp(a)) == decoration::com && dec(exp2(a)) == decoration::com && dec(exp10(a)) == decoration::com);
    TEST_TRUE(dec(expm1(a)) == decoration::com && dec(exp2m1(a)) == decoration::com && dec(exp10m1(a)) == decoration::com);
    TEST_TRUE(dec(sin(a)) == decoration::com && dec(cos(a)) == decoration::com && dec(atan(a)) == decoration::com);
    TEST_TRUE(dec(sinpi(a)) == decoration::com && dec(cospi(a)) == decoration::com && dec(atanpi(a)) == decoration::com);
    TEST_TRUE(dec(sinh(a)) == decoration::com && dec(cosh(a)) == decoration::com && dec(tanh(a)) == decoration::com);
    TEST_TRUE(dec(asinh(a)) == decoration::com && dec(abs(a)) == decoration::com && dec(sqr(a)) == decoration::com);
    TEST_TRUE(dec(erf(a)) == decoration::com && dec(erfc(a)) == decoration::com);
    TEST_TRUE(dec(min(a, dv(0.0, inf, decoration::dac))) == decoration::dac);
    TEST_TRUE(dec(max(a, dv(0.0, 2.0, decoration::def))) == decoration::def);
    TEST_TRUE(dec(hypot(a, a)) == decoration::com);
    TEST_TRUE(dec(fma(a, a, dv(0.0, 1.0, decoration::trv))) == decoration::trv);
    // overflow
    TEST_TRUE(has(exp(dv(1000.0, 1000.0, decoration::com)), dmax, inf, decoration::dac));
    TEST_TRUE(dec(cosh(dv(1000.0, 1000.0, decoration::com))) == decoration::dac);
    TEST_TRUE(dec(sqr(dv(dmax, dmax, decoration::com))) == decoration::dac);
    TEST_TRUE(dec(exp(dv(-inf, 0.0, decoration::dac))) == decoration::dac);
    // NaI
    TEST_TRUE(is_nai(exp(gaol::nai())) && is_nai(min(a, gaol::nai())) && is_nai(fma(a, gaol::nai(), a)));
    TEST_TRUE(no_signal());
  }

  // The tangents, from their results: trv where the input holds a pole
  void test_tangents()
  {
    TEST_TRUE(dec(tan(dv(-1.0, 1.0, decoration::com))) == decoration::com);
    TEST_TRUE(dec(tan(dv(1.0, 2.0, decoration::com))) == decoration::trv);
    TEST_TRUE(dec(tan(dv(0.0, inf, decoration::dac))) == decoration::trv);
    TEST_TRUE(dec(tanpi(dv(-0.25, 0.25, decoration::com))) == decoration::com);
    TEST_TRUE(dec(tanpi(dv(0.25, 0.5, decoration::com))) == decoration::trv);
    TEST_TRUE(dec(tanpi(dv(0.5, 1.0, decoration::dac))) == decoration::trv);
    // a point half-integer is a pole of tanpi(): the empty set, with trv (11.4)
    TEST_TRUE(has(tanpi(dv(0.5, 0.5, decoration::com)), 1.0, 0.0, decoration::trv));
    TEST_TRUE(has(tanpi(dv(-1.5, -1.5, decoration::dac)), 1.0, 0.0, decoration::trv));
    TEST_TRUE(has(tanpi(dv(1e15 + 0.5, 1e15 + 0.5, decoration::com)), 1.0, 0.0, decoration::trv));
    TEST_TRUE(has(gaol_ieee1788::tanPi(dv(2.5, 2.5, decoration::com)), 1.0, 0.0, decoration::trv));
    TEST_TRUE(no_signal());
  }

  // atan2(y, x): trv for a box that holds (0, 0), def across the half-line y =
  // 0, x < 0, dac for a box that reaches it from above, com elsewhere
  void test_atan2()
  {
    TEST_TRUE(dec(atan2(dv(-1.0, 1.0, decoration::com), dv(-1.0, 1.0, decoration::com))) == decoration::trv);
    TEST_TRUE(dec(atan2(dv(-1.0, 1.0, decoration::com), dv(-2.0, -1.0, decoration::com))) == decoration::def);
    TEST_TRUE(dec(atan2(dv(-1.0, 0.0, decoration::com), dv(-2.0, -1.0, decoration::com))) == decoration::def);
    TEST_TRUE(dec(atan2(dv(0.0, 1.0, decoration::com), dv(-2.0, -1.0, decoration::com))) == decoration::dac);
    TEST_TRUE(dec(atan2(dv(-0.0, 1.0, decoration::com), dv(-2.0, -1.0, decoration::com))) == decoration::dac);
    TEST_TRUE(dec(atan2(dv(-1.0, 1.0, decoration::com), dv(1.0, 2.0, decoration::com))) == decoration::com);
    TEST_TRUE(dec(atan2(dv(1.0, 2.0, decoration::com), dv(-2.0, 2.0, decoration::com))) == decoration::com);
    TEST_TRUE(dec(atan2pi(dv(-1.0, 1.0, decoration::dac), dv(-2.0, -1.0, decoration::com))) == decoration::def);
    TEST_TRUE(dec(atan2pi(dv(1.0, 2.0, decoration::dac), dv(1.0, 2.0, decoration::com))) == decoration::dac);
    TEST_TRUE(no_signal());
  }

  // sign, the roundings to an integer: def where they jump inside the
  // input, dac where they only jump at a bound of it, com otherwise
  void test_steps()
  {
    TEST_TRUE(has(floor(dv(1.1, 1.9, decoration::com)), 1.0, 1.0, decoration::com));
    TEST_TRUE(has(floor(dv(1.0, 1.9, decoration::com)), 1.0, 1.0, decoration::dac));
    TEST_TRUE(has(floor(dv(1.5, 2.0, decoration::com)), 1.0, 2.0, decoration::def));
    TEST_TRUE(has(floor(dv(1.5, inf, decoration::dac)), 1.0, inf, decoration::def));
    TEST_TRUE(has(ceil(dv(1.1, 2.0, decoration::com)), 2.0, 2.0, decoration::dac));
    TEST_TRUE(has(ceil(dv(1.1, 1.9, decoration::com)), 2.0, 2.0, decoration::com));
    TEST_TRUE(has(ceil(dv(1.0, 1.9, decoration::com)), 1.0, 2.0, decoration::def));
    TEST_TRUE(has(trunc(dv(-0.5, 0.5, decoration::com)), 0.0, 0.0, decoration::com));
    TEST_TRUE(has(trunc(dv(0.0, 0.5, decoration::com)), 0.0, 0.0, decoration::com));
    TEST_TRUE(has(trunc(dv(1.0, 1.5, decoration::com)), 1.0, 1.0, decoration::dac));
    TEST_TRUE(has(trunc(dv(-1.5, -1.0, decoration::com)), -1.0, -1.0, decoration::dac));
    TEST_TRUE(dec(trunc(dv(-1.0, 0.5, decoration::com))) == decoration::def);
    TEST_TRUE(has(round_ties_to_even(dv(1.6, 2.4, decoration::com)), 2.0, 2.0, decoration::com));
    TEST_TRUE(has(round_ties_to_even(dv(1.5, 2.5, decoration::com)), 2.0, 2.0, decoration::dac));
    TEST_TRUE(has(round_ties_to_even(dv(1.6, 2.5, decoration::com)), 2.0, 2.0, decoration::dac));
    TEST_TRUE(has(round_ties_to_away(dv(-3.4, -2.5, decoration::com)), -3.0, -3.0, decoration::dac));
    TEST_TRUE(dec(round_ties_to_even(dv(0.4, 0.6, decoration::com))) == decoration::def);
    TEST_TRUE(has(round_ties_to_away(dv(2.5, 2.6, decoration::com)), 3.0, 3.0, decoration::dac));
    TEST_TRUE(has(round_ties_to_away(dv(2.6, 3.4, decoration::com)), 3.0, 3.0, decoration::com));
    TEST_TRUE(has(sign(dv(1.0, 2.0, decoration::com)), 1.0, 1.0, decoration::com));
    TEST_TRUE(has(sign(dv(0.0, 0.0, decoration::com)), 0.0, 0.0, decoration::dac));
    TEST_TRUE(has(sign(dv(-0.0, 2.0, decoration::com)), 0.0, 1.0, decoration::def));
    TEST_TRUE(has(sign(dv(1.0, inf, decoration::dac)), 1.0, 1.0, decoration::dac));
    // a huge double is an integer: a jump
    TEST_TRUE(has(floor(dv(dmax, dmax, decoration::com)), dmax, dmax, decoration::dac));
    TEST_TRUE(has(round_ties_to_even(dv(4503599627370496.0, 4503599627370496.0, decoration::com)),
                  4503599627370496.0, 4503599627370496.0, decoration::com));
    // 2^52 - 1/2 is a double and a point of discontinuity, rounded to 2^52
    TEST_TRUE(has(round_ties_to_even(dv(4503599627370495.5, 4503599627370495.5, decoration::com)),
                  4503599627370496.0, 4503599627370496.0, decoration::dac));
    TEST_TRUE(has(round_ties_to_away(dv(4503599627370495.5, 4503599627370496.0, decoration::com)),
                  4503599627370496.0, 4503599627370496.0, decoration::dac));
    TEST_TRUE(has(round_ties_to_even(dv(-4503599627370496.0, -4503599627370495.5, decoration::com)),
                  -4503599627370496.0, -4503599627370496.0, decoration::dac));
    TEST_TRUE(no_signal());
  }

  // The operations that are no interval extensions (11.7.1): trv, NaI for a
  // NaI input whatever the bare operation gives for the empty set
  void test_trivial()
  {
    const decorated_interval a = dv(1.0, 3.0, decoration::com);
    const decorated_interval b = dv(2.0, 4.0, decoration::dac);
    TEST_TRUE(has(a & b, 2.0, 3.0, decoration::trv));
    TEST_TRUE(has(a | b, 1.0, 4.0, decoration::trv));
    TEST_TRUE(has(cancel_minus(b, dv(1.0, 2.0, decoration::com)), 1.0, 2.0, decoration::trv));
    TEST_TRUE(has(cancel_plus(b, dv(-2.0, -1.0, decoration::com)), 1.0, 2.0, decoration::trv));
    TEST_TRUE(dec(integer(dv(0.5, 2.5, decoration::com))) == decoration::trv);
    TEST_TRUE(dec(a % b) == decoration::trv);
    // the hull of the empty set and [1, 3] is [1, 3], that of NaI and it NaI;
    // cancel_minus(x, Empty) is Entire, cancel_minus(x, NaI) NaI
    TEST_TRUE(has(empty_trv() | a, 1.0, 3.0, decoration::trv));
    TEST_TRUE(is_nai(gaol::nai() | a) && is_nai(a | gaol::nai()));
    TEST_TRUE(has(cancel_minus(a, empty_trv()), -inf, inf, decoration::trv));
    TEST_TRUE(is_nai(cancel_minus(a, gaol::nai())));
    TEST_TRUE(is_nai(gaol_ieee1788::intersection(gaol::nai(), a)) && is_nai(gaol_ieee1788::convexHull(a, gaol::nai())));
    // the reverse functions (12.12.4)
    TEST_TRUE(has(gaol_ieee1788::sqrRev(dv(1.0, 4.0, decoration::com)), -2.0, 2.0, decoration::trv));
    TEST_TRUE(has(gaol_ieee1788::sqrRev(dv(1.0, 4.0, decoration::com), dv(0.0, 5.0, decoration::com)), 1.0, 2.0, decoration::trv));
    TEST_TRUE(is_nai(gaol_ieee1788::sqrRev(gaol::nai())));
    TEST_TRUE(is_nai(gaol_ieee1788::absRev(dv(1.0, 2.0, decoration::com), gaol::nai())));
    // NaI for a NaI box, in each reverse function that takes one
    {
      const decorated_interval k = dv(0.5, 1.0, decoration::com), x = dv(1.0, 2.0, decoration::com), n = gaol::nai();
      using namespace gaol_ieee1788;
      TEST_TRUE(is_nai(sqrRev(k, n)) && is_nai(absRev(k, n)) && is_nai(sinRev(k, n)) && is_nai(cosRev(k, n)));
      TEST_TRUE(is_nai(tanRev(k, n)) && is_nai(coshRev(k, n)) && is_nai(sinhRev(k, n)) && is_nai(tanhRev(k, n)));
      TEST_TRUE(is_nai(pownRev(k, n, 3)) && is_nai(pownRev(k, n, 3LL)));
      TEST_TRUE(is_nai(mulRev(k, x, n)) && is_nai(powRev1(k, x, n)) && is_nai(powRev2(k, x, n)));
      TEST_TRUE(is_nai(atan2Rev1(k, x, n)) && is_nai(atan2Rev2(k, x, n)));
    }
    TEST_TRUE(dec(gaol_ieee1788::mulRev(dv(1.0, 2.0, decoration::com), dv(2.0, 4.0, decoration::com))) == decoration::trv);
    TEST_TRUE(dec(gaol_ieee1788::pownRev(dv(1.0, 8.0, decoration::com), 3)) == decoration::trv);
    // An exponent beyond the ints, of any integer type, as with the bare
    // pownRev(): converted to an int, 2^32 + 3 was 3 and 2^32 was 0
    long long odd = 4294967299LL, even = 4294967296LL;
    unsigned int wide = 3000000000u;
    const decorated_interval c = dv(2.0, 8.0, decoration::com), x = dv(0.0, 10.0, decoration::com);
    const interval cc(2.0, 8.0), xx(0.0, 10.0);
    TEST_SEQ(gaol_detail::part(gaol_ieee1788::pownRev(c, x, odd)), gaol_ieee1788::pownRev(cc, xx, odd));
    TEST_SEQ(gaol_detail::part(gaol_ieee1788::pownRev(c, x, even)), gaol_ieee1788::pownRev(cc, xx, even));
    TEST_SEQ(gaol_detail::part(gaol_ieee1788::pownRev(c, odd)), gaol_ieee1788::pownRev(cc, odd));
    TEST_SEQ(gaol_detail::part(gaol_ieee1788::pownRev(c, wide)), gaol_ieee1788::pownRev(cc, wide));
    TEST_TRUE(dec(gaol_ieee1788::pownRev(c, x, odd)) == decoration::trv);
    TEST_TRUE(is_nai(gaol_ieee1788::pownRev(gaol::nai(), odd)) && is_nai(gaol_ieee1788::pownRev(c, gaol::nai(), even)));
    TEST_TRUE(no_signal());
  }

  // The two-output division of 12.12.3
  void test_mul_rev_to_pair()
  {
    const std::pair<decorated_interval, decorated_interval> p =
      gaol_ieee1788::mulRevToPair(dv(1.0, 2.0, decoration::com), dv(2.0, 4.0, decoration::com));
    TEST_TRUE(has(p.first, 1.0, 4.0, decoration::com) && has(p.second, 1.0, 0.0, decoration::trv));
    const std::pair<decorated_interval, decorated_interval> q =
      gaol_ieee1788::mulRevToPair(dv(-1.0, 1.0, decoration::com), dv(1.0, 2.0, decoration::com));
    TEST_TRUE(has(q.first, -inf, -1.0, decoration::trv) && has(q.second, 1.0, inf, decoration::trv));
    const std::pair<decorated_interval, decorated_interval> r =
      gaol_ieee1788::mulRevToPair(dv(1.0, 2.0, decoration::dac), dv(1.0, 2.0, decoration::def));
    TEST_TRUE(has(r.first, 0.5, 2.0, decoration::def) && has(r.second, 1.0, 0.0, decoration::trv));
    const std::pair<decorated_interval, decorated_interval> s =
      gaol_ieee1788::mulRevToPair(gaol::nai(), dv(1.0, 2.0, decoration::com));
    TEST_TRUE(is_nai(s.first) && is_nai(s.second));
    const std::pair<decorated_interval, decorated_interval> t =
      gaol_ieee1788::mulRevToPair(empty_trv(), dv(1.0, 2.0, decoration::com));
    TEST_TRUE(has(t.first, 1.0, 0.0, decoration::trv) && has(t.second, 1.0, 0.0, decoration::trv));
    TEST_TRUE(no_signal());
  }

  // The numeric and boolean functions (11.7.2, 12.12.8, 12.12.9): the bare
  // ones on the interval parts, NaN and false for NaI
  void test_numeric_and_boolean()
  {
    using namespace gaol_ieee1788;
    using gaol_ieee1788::inf;
    const decorated_interval a = dv(1.0, 3.0, decoration::def);
    const decorated_interval n = gaol::nai();
    TEST_TRUE(inf(a) == 1.0 && sup(a) == 3.0 && mid(a) == 2.0 && wid(a) == 2.0 && rad(a) == 1.0);
    TEST_TRUE(mag(a) == 3.0 && mig(a) == 1.0);
    TEST_TRUE(std::isnan(inf(n)) && std::isnan(sup(n)) && std::isnan(mid(n)) && std::isnan(wid(n)));
    TEST_TRUE(std::isnan(rad(n)) && std::isnan(mag(n)) && std::isnan(mig(n)));
    double m = 0.0, r = 0.0;
    midRad(n, m, r);
    TEST_TRUE(std::isnan(m) && std::isnan(r));
    midRad(a, m, r);
    TEST_TRUE(m == 2.0 && r == 1.0);
    TEST_TRUE(isEmpty(empty_trv()) && !isEmpty(n) && !isEntire(n) && isEntire(decorated_interval()));
    TEST_TRUE(isCommonInterval(a) && !isCommonInterval(n) && isSingleton(dv(2.0, 2.0, decoration::com)) && !isSingleton(n));
    TEST_TRUE(isMember(2.0, a) && !isMember(2.0, n));
    TEST_TRUE(equal(a, dv(1.0, 3.0, decoration::trv)) && !equal(n, n) && !equal(a, n));
    TEST_TRUE(subset(a, decorated_interval()) && !subset(n, a) && !subset(empty_trv(), n));
    TEST_TRUE(less(a, dv(2.0, 4.0, decoration::com)) && !less(n, a));
    TEST_TRUE(precedes(a, dv(3.0, 4.0, decoration::com)) && !precedes(a, n));
    TEST_TRUE(strictLess(a, dv(2.0, 4.0, decoration::com)) && strictPrecedes(a, dv(4.0, 5.0, decoration::com)));
    TEST_TRUE(!strictLess(n, a) && !strictPrecedes(n, a) && !interior(n, a) && !disjoint(n, a));
    TEST_TRUE(interior(dv(1.5, 2.0, decoration::com), a) && disjoint(a, dv(4.0, 5.0, decoration::com)));
    TEST_TRUE(overlap(a, dv(2.0, 4.0, decoration::com)) == overlapping_state::overlaps);
    TEST_TRUE(overlap(empty_trv(), a) == overlapping_state::firstEmpty);
    // == and != of gaol_core, false for NaI both
    TEST_TRUE(a == dv(1.0, 3.0, decoration::com) && !(a != dv(1.0, 3.0, decoration::com)));
    TEST_TRUE(!(n == n) && !(n != n) && !(a == n) && !(a != n));
    TEST_TRUE(no_signal());
    // overlap() with NaI, to which the standard gives no value: NaI taken as
    // the empty set, after one signal of UndefinedOperation (GAOL v5)
    TEST_TRUE(overlap(n, a) == overlapping_state::firstEmpty);
    TEST_TRUE(signals(1, 0, 0));
    reset();
    TEST_TRUE(overlap(a, n) == overlapping_state::secondEmpty);
    TEST_TRUE(signals(1, 0, 0));
    reset();
    TEST_TRUE(overlap(n, n) == overlapping_state::bothEmpty);
    TEST_TRUE(signals(1, 0, 0));
    reset();
  }

  /*
    The InvalidOperand mode (14.3) on an object that holds no interval, [2, 1]
    made from the lanes of a register (the FPU intervals have none): one
    signal for each call, new_dec(), set_dec() and the results that no bare
    operation computes, x / 0 and nth_root(x, 0), included, UndefinedOperation
    alone where a call has it too (GAOL v5)
  */
  void test_invalid_operand()
  {
#if GAOL_USING_SSE2_INSTRUCTIONS || GAOL_USING_NEON_INSTRUCTIONS
#  if GAOL_USING_SSE2_INSTRUCTIONS
    const interval bad(_mm_set_pd(1.0, -2.0));
#  else
    const interval bad(vsetq_lane_f64(1.0, vdupq_n_f64(-2.0), 1));
#  endif
    const decorated_interval x = gaol::new_dec(bad);
    const decorated_interval a = dv(1.0, 2.0, decoration::com);
    TEST_TRUE(has(x, 1.0, 0.0, decoration::trv) && no_signal());
    gaol::set_invalid_operand_mode(true);
    TEST_TRUE(has(gaol::new_dec(bad), 1.0, 0.0, decoration::trv) && signals(0, 0, 1));
    reset();
    TEST_TRUE(has(gaol::set_dec(bad, decoration::dac), 1.0, 0.0, decoration::trv) && signals(0, 0, 1));
    reset();
    TEST_TRUE(is_nai(gaol::set_dec(bad, decoration::ill)) && signals(1, 0, 0));
    reset();
    TEST_TRUE(has(x + a, 1.0, 0.0, decoration::trv) && signals(0, 0, 1));
    reset();
    TEST_TRUE(has(x / 0.0, 1.0, 0.0, decoration::trv) && signals(0, 0, 1));
    reset();
    TEST_TRUE(has(x / 0, 1.0, 0.0, decoration::trv) && signals(0, 0, 1));
    reset();
    TEST_TRUE(has(nth_root(x, 0), 1.0, 0.0, decoration::trv) && signals(0, 0, 1));
    reset();
    TEST_TRUE(gaol_ieee1788::overlap(gaol::nai(), x) == gaol::overlapping_state::bothEmpty && signals(1, 0, 0));
    reset();
    TEST_TRUE(gaol_ieee1788::overlap(x, a) == gaol::overlapping_state::bothEmpty && signals(0, 0, 1));
    reset();
    // Nothing where the operands hold intervals
    TEST_TRUE(has(gaol::new_dec(interval(1.0, 2.0)), 1.0, 2.0, decoration::com) && has(a / 0.0, 1.0, 0.0, decoration::trv));
    TEST_TRUE(has(nth_root(a, 0), 1.0, 0.0, decoration::trv) && is_nai(nth_root(gaol::nai(), 0)));
    TEST_TRUE(no_signal());
    // The lanes of [+oo, +oo] and of [-oo, -oo], decorated while the mode is
    // off: is_empty() is false for them, and an operation given one gave
    // Empty_dac, or Empty_def, once the mode was on (11.4)
    for (const double side : { inf, -inf }) {
#  if GAOL_USING_SSE2_INSTRUCTIONS
      const interval at_infinity(_mm_set_pd(side, -side), gaol_detail::unchecked_bounds);
#  else
      const interval at_infinity(vsetq_lane_f64(side, vdupq_n_f64(-side), 1), gaol_detail::unchecked_bounds);
#  endif
      gaol::set_invalid_operand_mode(false);
      const decorated_interval made[] = { gaol::new_dec(at_infinity), gaol::set_dec(at_infinity, decoration::com),
                                          gaol::set_dec(at_infinity, decoration::dac), gaol::set_dec(at_infinity, decoration::def) };
      gaol::set_invalid_operand_mode(true);
      for (const decorated_interval& z : made) {
        TEST_TRUE(dec(z) == decoration::trv && no_signal());
        TEST_TRUE(has(z + a, 1.0, 0.0, decoration::trv) && has(-z, 1.0, 0.0, decoration::trv));
        TEST_TRUE(has(exp(z), 1.0, 0.0, decoration::trv) && has(floor(z), 1.0, 0.0, decoration::trv));
        TEST_TRUE(has(max(a, z), 1.0, 0.0, decoration::trv) && has(z * 2.0, 1.0, 0.0, decoration::trv));
        reset();
      }
    }
    gaol::set_invalid_operand_mode(false);
#endif
  }

  // The decorations under the modes that flush the subnormals to zero, which
  // compare the bounds 2^-1074 and 0 equal: the domains are tested on the
  // bounds as bounds (GAOL v5)
  void test_flush_to_zero()
  {
#if GAOL_USING_SSE2_INSTRUCTIONS && !defined(_M_IX86) && !defined(__i386__)
    // The modes set again before each operation, which clears them and
    // leaves them so without GAOL_PRESERVE_ROUNDING (gaol/gaol_fpu.h); the
    // decorated operations test the domain first, in the modes of the program
    const unsigned int csr = _mm_getcsr();
    const unsigned int flush = csr | 0x8040; // denormals-are-zero and flush-to-zero
    const decorated_interval t = dv(tiny, 1.0, decoration::com);
    const decorated_interval s = dv(-tiny, 1.0, decoration::com);
    const decorated_interval u = dv(1.0, 2.0, decoration::com);
    const decorated_interval dt = dv(tiny, tiny, decoration::com);
    const decorated_interval dw = dv(-tiny, tiny + tiny, decoration::com);
    // [2^-1073, 2^-1074], no interval, whose bounds are both read as 0:
    // is_empty() is false for it, and it was decorated com. Made before the
    // modes are set: Visual C++, and Clang without optimization, compute the
    // sum where it stands, and it is 0 under flush-to-zero
    const interval reversed(_mm_set_pd(tiny, -(tiny + tiny)));
    _mm_setcsr(flush);
    const decoration d_log = dec(log(t));
    _mm_setcsr(flush);
    const decoration d_inverse = dec(inverse(t));
    _mm_setcsr(flush);
    const decoration d_sqrt = dec(sqrt(s));
    _mm_setcsr(flush);
    const decoration d_div = dec(u / t);
    _mm_setcsr(flush);
    const decoration d_rsqrt = dec(rsqrt(t));
    _mm_setcsr(flush);
    const decoration d_pown = dec(gaol_core::gaol_pown_ll(t, -1));
    _mm_setcsr(flush);
    const decoration d_rootn = dec(gaol::nth_root(t, -2));
    _mm_setcsr(flush);
    const decoration d_pow = dec(gaol_ieee1788::pow(t, dv(-1.0, 1.0, decoration::com)));
    _mm_setcsr(flush);
    const decoration d_hybrid = dec(gaol::pow(t, dv(-1.0, 1.0, decoration::com)));
    _mm_setcsr(flush);
    const decoration d_atan2 = dec(atan2(dv(tiny, 1.0, decoration::com), dv(-2.0, -1.0, decoration::com)));
    _mm_setcsr(flush);
    const decoration d_sign = dec(sign(t));
    _mm_setcsr(flush);
    const decoration d_ceil = dec(ceil(dv(-0.5, -tiny, decoration::com)));
    _mm_setcsr(flush);
    const decorated_interval d_reversed = gaol::new_dec(reversed);
    _mm_setcsr(flush);
    const decorated_interval d_set = gaol::set_dec(reversed, decoration::com);
    // The intervals whose bounds are read as 0 keep their decorations
    _mm_setcsr(flush);
    const decoration d_point = dec(gaol::new_dec(gaol_detail::part(dt)));
    _mm_setcsr(flush);
    const decoration d_wide = dec(gaol::set_dec(gaol_detail::part(dw), decoration::com));
    _mm_setcsr(csr);
    TEST_TRUE(dec(d_reversed) == decoration::trv && dec(d_set) == decoration::trv);
    TEST_TRUE(d_point == decoration::com && d_wide == decoration::com);
    TEST_TRUE(d_log == decoration::com);
    TEST_TRUE(d_inverse == decoration::dac);
    TEST_TRUE(d_sqrt == decoration::trv);
    TEST_TRUE(d_div == decoration::dac);
    TEST_TRUE(d_rsqrt == decoration::com); // 1/sqrt(2^-1074) = 2^537
    TEST_TRUE(d_pown == decoration::dac); // 1/2^-1074 overflows
    TEST_TRUE(d_rootn == decoration::com);
    TEST_TRUE(d_pow == decoration::dac); // (2^-1074)^-1 overflows
    TEST_TRUE(d_hybrid == decoration::dac);
    TEST_TRUE(d_atan2 == decoration::com); // y > 0: away from the half-line
    TEST_TRUE(d_sign == decoration::com); // [1]: 0 is not in [2^-1074, 1]
    TEST_TRUE(d_ceil == decoration::com); // [0]: -2^-1074 is no jump of ceil
#endif
  }

  // A function of the decorated intervals as a pointer: a lambda, the address of
  // the function being no pointer of this type (GAOL v5, see doc/using.md)
#define GAOL_TEST_UNARY(name) [](const decorated_interval& x) { return gaol::name(x); }
#define GAOL_TEST_BINARY(name) \
  [](const decorated_interval& x, const decorated_interval& y) { return gaol::name(x, y); }

  // 11.4 over every operation and a set of inputs: no empty set with def,
  // dac or com, no com with an unbounded or empty interval, and NaI for NaI
  void test_permitted_combinations()
  {
    typedef decorated_interval (*unary)(const decorated_interval&);
    typedef decorated_interval (*binary)(const decorated_interval&, const decorated_interval&);
    const unary unaries[] = {
      GAOL_TEST_UNARY(sqrt), GAOL_TEST_UNARY(sqr), GAOL_TEST_UNARY(exp), GAOL_TEST_UNARY(exp2),
      GAOL_TEST_UNARY(exp10), GAOL_TEST_UNARY(expm1), GAOL_TEST_UNARY(exp2m1),
      GAOL_TEST_UNARY(exp10m1), GAOL_TEST_UNARY(log), GAOL_TEST_UNARY(log2), GAOL_TEST_UNARY(log10),
      GAOL_TEST_UNARY(log1p), GAOL_TEST_UNARY(log2p1), GAOL_TEST_UNARY(log10p1),
      GAOL_TEST_UNARY(sin), GAOL_TEST_UNARY(cos), GAOL_TEST_UNARY(tan), GAOL_TEST_UNARY(asin),
      GAOL_TEST_UNARY(acos), GAOL_TEST_UNARY(atan), GAOL_TEST_UNARY(sinpi), GAOL_TEST_UNARY(cospi),
      GAOL_TEST_UNARY(tanpi), GAOL_TEST_UNARY(asinpi), GAOL_TEST_UNARY(acospi),
      GAOL_TEST_UNARY(atanpi), GAOL_TEST_UNARY(sinh), GAOL_TEST_UNARY(cosh), GAOL_TEST_UNARY(tanh),
      GAOL_TEST_UNARY(asinh), GAOL_TEST_UNARY(acosh), GAOL_TEST_UNARY(atanh), GAOL_TEST_UNARY(sign),
      GAOL_TEST_UNARY(ceil), GAOL_TEST_UNARY(floor), GAOL_TEST_UNARY(trunc),
      GAOL_TEST_UNARY(round_ties_to_even), GAOL_TEST_UNARY(round_ties_to_away),
      GAOL_TEST_UNARY(abs), GAOL_TEST_UNARY(rsqrt), GAOL_TEST_UNARY(erf), GAOL_TEST_UNARY(erfc),
      GAOL_TEST_UNARY(inverse), GAOL_TEST_UNARY(integer),
      [](const decorated_interval& x) { return -x; },
      [](const decorated_interval& x) { return gaol::pow(x, -3); },
      [](const decorated_interval& x) { return gaol::pow(x, 0.0); },
      [](const decorated_interval& x) { return gaol::pow(x, 0.5); },
      [](const decorated_interval& x) { return gaol::nth_root(x, -2); },
      [](const decorated_interval& x) { return gaol::nth_root(x, 3); },
      [](const decorated_interval& x) { return x / 0.0; },
      [](const decorated_interval& x) { return 1.0 / x; },
      [](const decorated_interval& x) { return gaol_ieee1788::sqrRev(x); },
    };
    const binary binaries[] = {
      [](const decorated_interval& x, const decorated_interval& y) { return x + y; },
      [](const decorated_interval& x, const decorated_interval& y) { return x - y; },
      [](const decorated_interval& x, const decorated_interval& y) { return x * y; },
      [](const decorated_interval& x, const decorated_interval& y) { return x / y; },
      [](const decorated_interval& x, const decorated_interval& y) { return x & y; },
      [](const decorated_interval& x, const decorated_interval& y) { return x | y; },
      [](const decorated_interval& x, const decorated_interval& y) { return x % y; },
      [](const decorated_interval& x, const decorated_interval& y) { return gaol::pow(x, y); },
      GAOL_TEST_BINARY(atan2), GAOL_TEST_BINARY(atan2pi), GAOL_TEST_BINARY(min),
      GAOL_TEST_BINARY(max), GAOL_TEST_BINARY(hypot), GAOL_TEST_BINARY(compoundm1),
      GAOL_TEST_BINARY(cancel_minus), GAOL_TEST_BINARY(cancel_plus), [](const decorated_interval& x, const decorated_interval& y) { return gaol_core::pow_standard(x, y); },
    };
    const std::vector<decorated_interval> inputs = sweep_inputs();
    // 11.4, and NaI for NaI
    const auto permitted = [](const decorated_interval& r) {
      if (r.is_nai()) {
        return gaol_detail::part(r).is_empty();
      }
      const interval p = gaol_detail::part(r);
      if (p.is_empty()) {
        return r.decoration_part() == decoration::trv;
      }
      return r.decoration_part() != decoration::com
        || !(p.left() == -inf || p.right() == inf);
    };
    int wrong = 0;
    for (const unary f : unaries) {
      for (const decorated_interval& x : inputs) {
        wrong += permitted(f(x)) ? 0 : 1;
      }
      wrong += f(gaol::nai()).is_nai() ? 0 : 1;
    }
    for (const binary f : binaries) {
      for (const decorated_interval& x : inputs) {
        for (const decorated_interval& y : inputs) {
          wrong += permitted(f(x, y)) ? 0 : 1;
        }
        wrong += (f(x, gaol::nai()).is_nai() && f(gaol::nai(), x).is_nai()) ? 0 : 1;
      }
    }
    TEST_TRUE(wrong == 0);
    TEST_TRUE(no_signal());
  }

  // The names of gaol_ieee1788 for the decorated intervals
  void test_ieee1788_names()
  {
    using namespace gaol_ieee1788;
    const decorated_interval a = dv(1.0, 2.0, decoration::com);
    const decorated_interval b = dv(-1.0, 1.0, decoration::com);
    TEST_TRUE(has(add(a, a), 2.0, 4.0, decoration::com) && has(sub(a, a), -1.0, 1.0, decoration::com));
    TEST_TRUE(has(mul(a, a), 1.0, 4.0, decoration::com) && dec(div(a, b)) == decoration::trv);
    TEST_TRUE(has(neg(a), -2.0, -1.0, decoration::com) && dec(recip(b)) == decoration::trv);
    TEST_TRUE(dec(roundTiesToEven(a)) == decoration::def && dec(roundTiesToAway(dv(1.1, 1.4, decoration::com))) == decoration::com);
    TEST_TRUE(dec(logp1(b)) == decoration::trv && dec(rSqrt(a)) == decoration::com);
    TEST_TRUE(dec(sinPi(b)) == decoration::com && dec(cosPi(b)) == decoration::com && dec(tanPi(b)) == decoration::trv);
    TEST_TRUE(dec(asinPi(b)) == decoration::com && dec(acosPi(a)) == decoration::trv && dec(atanPi(a)) == decoration::com);
    TEST_TRUE(dec(atan2Pi(b, b)) == decoration::trv);
    TEST_TRUE(dec(pown(b, -1)) == decoration::trv && dec(rootn(a, 2)) == decoration::com);
    TEST_TRUE(dec(cancelMinus(a, a)) == decoration::trv && dec(cancelPlus(a, a)) == decoration::trv);
    TEST_TRUE(dec(sqrt(b)) == decoration::trv && dec(exp(b)) == decoration::com && dec(sign(b)) == decoration::def);
    TEST_TRUE(no_signal());
  }

  // The interval part of every operation is that of the bare one (11.6)
  void test_interval_parts()
  {
    struct unary { const char* name; decorated_interval (*f)(const decorated_interval&); interval (*bare)(const interval&); };
    struct binary {
      const char* name;
      decorated_interval (*f)(const decorated_interval&, const decorated_interval&);
      interval (*bare)(const interval&, const interval&);
    };
#define GAOL_PART_1(e) { #e, [](const decorated_interval& x) { return e; }, [](const interval& x) { return e; } }
#define GAOL_PART_2(e) \
  { #e, [](const decorated_interval& x, const decorated_interval& y) { return e; }, \
    [](const interval& x, const interval& y) { return e; } }
    const unary unaries[] = {
      GAOL_PART_1(gaol::sqrt(x)), GAOL_PART_1(gaol::sqr(x)), GAOL_PART_1(gaol::exp(x)), GAOL_PART_1(gaol::exp2(x)),
      GAOL_PART_1(gaol::exp10(x)), GAOL_PART_1(gaol::expm1(x)), GAOL_PART_1(gaol::exp2m1(x)),
      GAOL_PART_1(gaol::exp10m1(x)), GAOL_PART_1(gaol::log(x)), GAOL_PART_1(gaol::log2(x)), GAOL_PART_1(gaol::log10(x)),
      GAOL_PART_1(gaol::log1p(x)), GAOL_PART_1(gaol::log2p1(x)), GAOL_PART_1(gaol::log10p1(x)),
      GAOL_PART_1(gaol::sin(x)), GAOL_PART_1(gaol::cos(x)), GAOL_PART_1(gaol::tan(x)), GAOL_PART_1(gaol::asin(x)),
      GAOL_PART_1(gaol::acos(x)), GAOL_PART_1(gaol::atan(x)), GAOL_PART_1(gaol::sinpi(x)), GAOL_PART_1(gaol::cospi(x)),
      GAOL_PART_1(gaol::tanpi(x)), GAOL_PART_1(gaol::asinpi(x)), GAOL_PART_1(gaol::acospi(x)),
      GAOL_PART_1(gaol::atanpi(x)), GAOL_PART_1(gaol::sinh(x)), GAOL_PART_1(gaol::cosh(x)), GAOL_PART_1(gaol::tanh(x)),
      GAOL_PART_1(gaol::asinh(x)), GAOL_PART_1(gaol::acosh(x)), GAOL_PART_1(gaol::atanh(x)), GAOL_PART_1(gaol::sign(x)),
      GAOL_PART_1(gaol::ceil(x)), GAOL_PART_1(gaol::floor(x)), GAOL_PART_1(gaol::trunc(x)),
      GAOL_PART_1(gaol::round_ties_to_even(x)), GAOL_PART_1(gaol::round_ties_to_away(x)),
      GAOL_PART_1(gaol::abs(x)), GAOL_PART_1(gaol::rsqrt(x)), GAOL_PART_1(gaol::erf(x)), GAOL_PART_1(gaol::erfc(x)),
      GAOL_PART_1(gaol::inverse(x)), GAOL_PART_1(gaol::integer(x)), GAOL_PART_1(-x), GAOL_PART_1(gaol::pow(x, -3)),
      GAOL_PART_1(gaol::pow(x, 0.0)), GAOL_PART_1(gaol::pow(x, 0.5)), GAOL_PART_1(gaol::nth_root(x, -2)),
      GAOL_PART_1(gaol::nth_root(x, 3)), GAOL_PART_1(x / 0.0), GAOL_PART_1(1.0 / x),
    };
    const binary binaries[] = {
      GAOL_PART_2(x + y), GAOL_PART_2(x - y), GAOL_PART_2(x * y), GAOL_PART_2(x / y), GAOL_PART_2(x & y),
      GAOL_PART_2(x | y), GAOL_PART_2(x % y), GAOL_PART_2(gaol::pow(x, y)), GAOL_PART_2(gaol::atan2(x, y)),
      GAOL_PART_2(gaol::atan2pi(x, y)), GAOL_PART_2(gaol::min(x, y)), GAOL_PART_2(gaol::max(x, y)),
      GAOL_PART_2(gaol::hypot(x, y)), GAOL_PART_2(gaol::compoundm1(x, y)), GAOL_PART_2(gaol::cancel_minus(x, y)),
      GAOL_PART_2(gaol::cancel_plus(x, y)), GAOL_PART_2(gaol_core::pow_standard(x, y)),
    };
#undef GAOL_PART_1
#undef GAOL_PART_2
    const std::vector<decorated_interval> inputs = sweep_inputs();
    const auto part_is = [](const decorated_interval& r, const interval& bare) {
      return gaol_detail::part(r).set_eq(bare);
    };
    for (const unary& f : unaries) {
      int wrong = 0;
      for (const decorated_interval& x : inputs) {
        wrong += part_is(f.f(x), f.bare(gaol_detail::part(x))) ? 0 : 1;
      }
      gaol_unit::check(wrong == 0, __LINE__, std::string("interval part of ") + f.name);
    }
    for (const binary& f : binaries) {
      int wrong = 0;
      for (const decorated_interval& x : inputs) {
        for (const decorated_interval& y : inputs) {
          wrong += part_is(f.f(x, y), f.bare(gaol_detail::part(x), gaol_detail::part(y))) ? 0 : 1;
        }
      }
      gaol_unit::check(wrong == 0, __LINE__, std::string("interval part of ") + f.name);
    }
    int wrong = 0;
    for (const decorated_interval& x : inputs) {
      for (const decorated_interval& y : inputs) {
        for (const decorated_interval& z : inputs) {
          wrong += part_is(gaol::fma(x, y, z),
                           gaol::fma(gaol_detail::part(x), gaol_detail::part(y), gaol_detail::part(z))) ? 0 : 1;
        }
      }
    }
    gaol_unit::check(wrong == 0, __LINE__, "interval part of gaol::fma(x, y, z)");
    TEST_TRUE(no_signal());
  }

  /*
    Braces make bare intervals alone. A function given numbers between braces
    is the bare one, for each name that takes intervals of the two types: the
    calls below do not compile where one is ambiguous, or takes the decorated
    function, whose operand would be made by a deleted constructor. And no
    braces make a decorated interval of numbers.
  */
  void test_braces()
  {
#define BARE_1(f) static_assert(std::is_same<decltype(f({1.0, 2.0})), decltype(f(interval()))>::value, #f)
#define BARE_2(f) \
    static_assert(std::is_same<decltype(f({1.0, 2.0}, {3.0, 4.0})), decltype(f(interval(), interval()))>::value, #f); \
    static_assert(std::is_same<decltype(f(interval(), {3.0, 4.0})), decltype(f(interval(), interval()))>::value, #f); \
    static_assert(std::is_same<decltype(f({1.0, 2.0}, interval())), decltype(f(interval(), interval()))>::value, #f)
#define BARE_3(f) \
    static_assert(std::is_same<decltype(f({1.0, 2.0}, {3.0, 4.0}, {5.0, 6.0})), interval>::value, #f)
#define BARE_N(f, n) static_assert(std::is_same<decltype(f({1.0, 2.0}, n)), interval>::value, #f)
    BARE_1(gaol::inverse); BARE_1(gaol::sqr); BARE_1(gaol::sqrt); BARE_1(gaol::exp); BARE_1(gaol::exp2); BARE_1(gaol::exp10);
    BARE_1(gaol::expm1); BARE_1(gaol::exp2m1); BARE_1(gaol::exp10m1); BARE_1(gaol::log); BARE_1(gaol::log2);
    BARE_1(gaol::log10); BARE_1(gaol::log1p); BARE_1(gaol::log2p1); BARE_1(gaol::log10p1); BARE_1(gaol::sin);
    BARE_1(gaol::cos); BARE_1(gaol::tan); BARE_1(gaol::asin); BARE_1(gaol::acos); BARE_1(gaol::atan); BARE_1(gaol::sinpi);
    BARE_1(gaol::cospi); BARE_1(gaol::tanpi); BARE_1(gaol::asinpi); BARE_1(gaol::acospi); BARE_1(gaol::atanpi);
    BARE_1(gaol::sinh); BARE_1(gaol::cosh); BARE_1(gaol::tanh); BARE_1(gaol::asinh); BARE_1(gaol::acosh); BARE_1(gaol::atanh);
    BARE_1(gaol::sign); BARE_1(gaol::ceil); BARE_1(gaol::floor); BARE_1(gaol::trunc); BARE_1(gaol::round_ties_to_even);
    BARE_1(gaol::round_ties_to_away); BARE_1(gaol::abs); BARE_1(gaol::rsqrt); BARE_1(gaol::erf); BARE_1(gaol::erfc);
    BARE_1(gaol::integer);
    BARE_2(gaol::atan2); BARE_2(gaol::atan2pi); BARE_2(gaol::min); BARE_2(gaol::max); BARE_2(gaol::hypot);
    BARE_2(gaol::compoundm1); BARE_2(gaol::cancel_minus); BARE_2(gaol::cancel_plus); BARE_2(gaol::pow);
    BARE_2(gaol_core::pow_standard);
    BARE_2(gaol_core::gaol_pow_hybrid);
    BARE_N(gaol_core::gaol_pow_real, 0.5);
    BARE_N(gaol_core::gaol_pown_ll, 3LL);
    BARE_3(gaol_core::fma);
    BARE_N(gaol::pow, 3); BARE_N(gaol::pow, 3L); BARE_N(gaol::pow, 3u); BARE_N(gaol::pow, 0.5);
    BARE_N(gaol::nth_root, 3); BARE_N(gaol::nth_root, 3L);
    BARE_1(gaol_ieee1788::neg); BARE_1(gaol_ieee1788::recip); BARE_1(gaol_ieee1788::sqrt); BARE_1(gaol_ieee1788::roundTiesToEven);
    BARE_1(gaol_ieee1788::roundTiesToAway); BARE_1(gaol_ieee1788::logp1); BARE_1(gaol_ieee1788::rSqrt);
    BARE_1(gaol_ieee1788::sinPi); BARE_1(gaol_ieee1788::cosPi); BARE_1(gaol_ieee1788::tanPi); BARE_1(gaol_ieee1788::asinPi);
    BARE_1(gaol_ieee1788::acosPi); BARE_1(gaol_ieee1788::atanPi); BARE_1(gaol_ieee1788::sqrRev); BARE_1(gaol_ieee1788::absRev);
    BARE_1(gaol_ieee1788::sinRev); BARE_1(gaol_ieee1788::cosRev); BARE_1(gaol_ieee1788::tanRev); BARE_1(gaol_ieee1788::sinhRev);
    BARE_1(gaol_ieee1788::coshRev); BARE_1(gaol_ieee1788::tanhRev);
    BARE_1(gaol_ieee1788::inf); BARE_1(gaol_ieee1788::sup); BARE_1(gaol_ieee1788::mid); BARE_1(gaol_ieee1788::wid);
    BARE_1(gaol_ieee1788::rad); BARE_1(gaol_ieee1788::mag); BARE_1(gaol_ieee1788::mig); BARE_1(gaol_ieee1788::isEmpty);
    BARE_1(gaol_ieee1788::isEntire); BARE_1(gaol_ieee1788::isCommonInterval); BARE_1(gaol_ieee1788::isSingleton);
    BARE_2(gaol_ieee1788::add); BARE_2(gaol_ieee1788::sub); BARE_2(gaol_ieee1788::mul); BARE_2(gaol_ieee1788::div);
    BARE_2(gaol_ieee1788::pow); BARE_2(gaol_ieee1788::atan2Pi); BARE_2(gaol_ieee1788::sqrRev); BARE_2(gaol_ieee1788::absRev);
    BARE_2(gaol_ieee1788::sinRev); BARE_2(gaol_ieee1788::cosRev); BARE_2(gaol_ieee1788::tanRev); BARE_2(gaol_ieee1788::sinhRev);
    BARE_2(gaol_ieee1788::coshRev); BARE_2(gaol_ieee1788::tanhRev); BARE_2(gaol_ieee1788::mulRev); BARE_2(gaol_ieee1788::powRev1);
    BARE_2(gaol_ieee1788::powRev2); BARE_2(gaol_ieee1788::atan2Rev1); BARE_2(gaol_ieee1788::atan2Rev2);
    BARE_2(gaol_ieee1788::cancelMinus); BARE_2(gaol_ieee1788::cancelPlus); BARE_2(gaol_ieee1788::intersection);
    BARE_2(gaol_ieee1788::convexHull); BARE_2(gaol_ieee1788::mulRevToPair); BARE_2(gaol_ieee1788::equal);
    BARE_2(gaol_ieee1788::subset); BARE_2(gaol_ieee1788::less); BARE_2(gaol_ieee1788::strictLess);
    BARE_2(gaol_ieee1788::precedes); BARE_2(gaol_ieee1788::strictPrecedes); BARE_2(gaol_ieee1788::interior);
    BARE_2(gaol_ieee1788::disjoint); BARE_2(gaol_ieee1788::overlap);
    BARE_3(gaol_ieee1788::fma); BARE_3(gaol_ieee1788::mulRev); BARE_3(gaol_ieee1788::powRev1); BARE_3(gaol_ieee1788::powRev2);
    BARE_3(gaol_ieee1788::atan2Rev1); BARE_3(gaol_ieee1788::atan2Rev2);
    BARE_N(gaol_ieee1788::pown, 3); BARE_N(gaol_ieee1788::pown, 3L); BARE_N(gaol_ieee1788::pow, 3); BARE_N(gaol_ieee1788::pow, 0.5);
    BARE_N(gaol_ieee1788::rootn, 3); BARE_N(gaol_ieee1788::rootn, 3L); BARE_N(gaol_ieee1788::pownRev, 3); BARE_N(gaol_ieee1788::pownRev, 3L);
    static_assert(std::is_same<decltype(gaol_ieee1788::pownRev({1.0, 2.0}, {3.0, 4.0}, 3)), interval>::value, "pownRev");
    static_assert(std::is_same<decltype(gaol_ieee1788::pownRev({1.0, 2.0}, {3.0, 4.0}, 3L)), interval>::value, "pownRev");
    static_assert(std::is_same<decltype(gaol_ieee1788::isMember(1.5, {1.0, 2.0})), bool>::value, "isMember");
    static_assert(std::is_same<decltype(gaol_ieee1788::isMember(1, {1.0, 2.0})), bool>::value, "isMember");
#undef BARE_1
#undef BARE_2
#undef BARE_3
#undef BARE_N
    // The values are those of the bare intervals, and {} is interval()
    TEST_TRUE(gaol::sqrt({1.0, 4.0}).set_eq(interval(1.0, 2.0)) && gaol::sqrt({4, 9}).set_eq(interval(2.0, 3.0)));
    TEST_TRUE(gaol::exp({}).set_eq(interval(0.0, inf)) && gaol::max({1.0, 2.0}, {0.0, 3.0}).set_eq(interval(1.0, 3.0)));
    TEST_TRUE(gaol_ieee1788::add({1.0, 2.0}, {3.0, 4.0}).set_eq(interval(4.0, 6.0)) && gaol_ieee1788::isMember(1, {1.0, 2.0}));
    double m = 0.0, r = 0.0;
    gaol_ieee1788::midRad({1.0, 3.0}, m, r);
    TEST_TRUE(m == 2.0 && r == 1.0);

    // No braces round numbers make a decorated interval, where the test does
    // find the braces that make a bare one; the constructor does
    typedef decorated_interval D;
    static_assert(decltype(braces_make<interval, double, double>(0))::value && decltype(braces_convert<interval, double, double>(0))::value
                  && decltype(braces_assign<interval, double, double>(0))::value && decltype(braces_add<interval, double, double>(0))::value
                  && decltype(braces_max<interval, double, double>(0))::value, "braces make bare intervals");
    static_assert(!decltype(braces_make<D, double, double>(0))::value && !decltype(braces_make<D, int, int>(0))::value
                  && !decltype(braces_make<D, double>(0))::value && !decltype(braces_make<D, int>(0))::value, "D{1.0, 2.0}");
    static_assert(!decltype(braces_convert<D, double, double>(0))::value && !decltype(braces_convert<D, int, int>(0))::value
                  && !decltype(braces_convert<D, double>(0))::value, "a D from {1.0, 2.0}");
    static_assert(!decltype(braces_assign<D, double, double>(0))::value && !decltype(braces_assign<D, int, int>(0))::value
                  && !decltype(braces_assign<D, double>(0))::value && !decltype(braces_assign<D, int>(0))::value
                  && !decltype(braces_assign<D, double, int>(0))::value && !decltype(braces_assign<D, interval>(0))::value,
                  "x = {1.0, 2.0}");
    static_assert(decltype(braces_assign<D>(0))::value && decltype(braces_assign<D, D>(0))::value, "x = {}, x = {y}");
    // x += {} and the like do not compile, {} being the number 0 there
    static_assert(!decltype(braces_add<D>(0))::value && !decltype(braces_sub<D>(0))::value
                  && !decltype(braces_mul<D>(0))::value && !decltype(braces_div<D>(0))::value, "x += {}, x *= {}");
    static_assert(decltype(braces_add<D, D>(0))::value && decltype(braces_sub<D, D>(0))::value
                  && decltype(braces_mul<D, D>(0))::value && decltype(braces_div<D, D>(0))::value, "x += {y}");
    static_assert(!decltype(braces_and<D>(0))::value && !decltype(braces_or<D>(0))::value
                  && !decltype(braces_rem<D>(0))::value, "x &= {}, x |= {}, x %= {}");
    static_assert(decltype(braces_and<D, D>(0))::value && decltype(braces_or<D, D>(0))::value
                  && decltype(braces_rem<D, D>(0))::value, "x &= {y}");
    // A number or a bare interval is assigned, but makes no decorated
    // interval where one is expected
    static_assert(std::is_assignable<D&, double>::value && std::is_assignable<D&, int>::value
                  && std::is_assignable<D&, interval>::value && std::is_assignable<D&, std::reference_wrapper<interval>>::value,
                  "x = 2.0, x = 2, x = y");
    static_assert(!std::is_convertible<double, D>::value && !std::is_convertible<int, D>::value
                  && !std::is_convertible<interval, D>::value, "no implicit conversion to D");
    static_assert(!decltype(braces_add<D, double, double>(0))::value && !decltype(braces_max<D, double, double>(0))::value,
                  "x += {1.0, 2.0}, max(x, {1.0, 2.0})");
    static_assert(!std::is_constructible<D, std::initializer_list<double>>::value, "D({1.0, 2.0})");
    static_assert(std::is_constructible<D, double, double>::value && std::is_constructible<D, int, int>::value
                  && std::is_constructible<D, double>::value, "D(1.0, 2.0)");

    // Braces round decorated intervals copy them, and the containers are made
    // as before
    const D x(1.0, 2.0);
    const D copy{x};
    D assigned;
    assigned = {x};
    std::vector<D> v{x, copy};
    v.emplace_back(3.0, 4.0);
    v.resize(4);
    const std::array<D, 3> a = {{x, copy}};
    TEST_TRUE(has(copy, 1.0, 2.0, decoration::com) && has(assigned, 1.0, 2.0, decoration::com) && has(a[1], 1.0, 2.0, decoration::com));
    TEST_TRUE(has(v[1], 1.0, 2.0, decoration::com) && has(v[2], 3.0, 4.0, decoration::com) && has(v[3], -inf, inf, decoration::dac));
    TEST_TRUE(has(D{}, -inf, inf, decoration::dac) && has(a[2], -inf, inf, decoration::dac));
    TEST_TRUE(no_signal());

    // x = {} is Entire_dac, x = d and x = n what the constructors make, and
    // x = y of a bare y what new_dec() makes
    D z(3.0, 4.0);
    z = {};
    TEST_TRUE(has(z, -inf, inf, decoration::dac));
    z = 2.5;
    TEST_TRUE(has(z, 2.5, 2.5, decoration::com));
    z = 7;
    TEST_TRUE(has(z, 7.0, 7.0, decoration::com));
    enum number { three = 3 };
    z = three;
    TEST_TRUE(has(z, 3.0, 3.0, decoration::com));
    z = 9007199254740993LL; // 2^53 + 1
    TEST_TRUE(has(z, 9007199254740992.0, 9007199254740994.0, decoration::com));
    z = interval(1.0, 2.0);
    TEST_TRUE(has(z, 1.0, 2.0, decoration::com));
    z = interval(1.0, inf);
    TEST_TRUE(has(z, 1.0, inf, decoration::dac));
    z = interval::emptyset();
    TEST_TRUE(has(z, 1.0, 0.0, decoration::trv));
    z = user::wrapper();
    TEST_TRUE(has(z, 1.0, 2.0, decoration::com));
    TEST_TRUE(has(user::new_dec(user::wrapper()), 100.0, 101.0, decoration::com)); // the one not to be taken
    z = both();
    TEST_TRUE(has(z, 1.0, 2.0, decoration::trv));
    TEST_TRUE(no_signal());
    z = inf;
    TEST_TRUE(is_nai(z) && signals(1, 0, 0));
    reset();
  }

  // The decorated functions, templates that the braces leave aside, are the
  // ones called for a decorated interval in a program that opens std too and
  // for a class derived from it
  void test_overloads()
  {
    using namespace std;
    using namespace gaol;
    struct derived : decorated_interval {
      derived() : decorated_interval(1.0, 4.0) {}
    };
    const decorated_interval x = dv(1.0, 4.0, decoration::com), y = dv(2.0, 3.0, decoration::dac);
    const derived z;
    TEST_TRUE(has(min(x, y), 1.0, 3.0, decoration::dac) && has(max(x, y), 2.0, 4.0, decoration::dac));
    TEST_TRUE(has(sqrt(x), 1.0, 2.0, decoration::com) && has(abs(x), 1.0, 4.0, decoration::com));
    TEST_TRUE(has(sqrt(z), 1.0, 2.0, decoration::com) && has(nth_root(z, 2), 1.0, 2.0, decoration::com));
    TEST_TRUE(has(gaol::pow(z, 2), 1.0, 16.0, decoration::com) && has(gaol::pow(z, 2L), 1.0, 16.0, decoration::com));
    TEST_TRUE(has(gaol_ieee1788::pownRev(std::cref(x), 2L), -2.0, 2.0, decoration::trv) && gaol_ieee1788::isMember(2, std::cref(x)));
    // The bare functions, no templates, are still taken by their address
    interval (*const g)(const interval&) = &gaol::sqrt;
    TEST_TRUE(g(interval(1.0, 4.0)).set_eq(interval(1.0, 2.0)));
    TEST_TRUE(no_signal());
  }

  // Every function called without its namespace in a program that opens std,
  // for a decorated interval and for a class derived from it: no function of
  // std takes the call, and gaol::name() gives the same result
  void test_calls()
  {
    using namespace std;
    using namespace gaol;
    struct derived : decorated_interval {
      derived() : decorated_interval(0.25, 0.75) {}
    };
    const decorated_interval x = dv(0.25, 0.75, decoration::com), y = dv(2.0, 3.0, decoration::dac);
    const derived z;
#define GAOL_TEST_SAME(name, ...) \
    TEST_TRUE(same(name(__VA_ARGS__), gaol::name(__VA_ARGS__)))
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
    // The powers that gaol::pow() and gaol_ieee1788 call, which gaol has not
    TEST_TRUE(same(pow_standard(x, y), gaol_core::pow_standard(x, y)) && same(pow_standard(z, y), gaol_core::pow_standard(z, y)));
    TEST_TRUE(same(gaol_pow_hybrid(x, y), gaol_core::gaol_pow_hybrid(x, y))
              && same(gaol_pow_hybrid(z, y), gaol_core::gaol_pow_hybrid(z, y)));
    TEST_TRUE(same(gaol_pown_ll(x, 3LL), gaol_core::gaol_pown_ll(x, 3LL)) && same(gaol_pown_ll(z, 3LL), gaol_core::gaol_pown_ll(z, 3LL)));
    TEST_TRUE(same(gaol_pow_real(x, 0.5), gaol_core::gaol_pow_real(x, 0.5))
              && same(gaol_pow_real(z, 0.5), gaol_core::gaol_pow_real(z, 0.5)));
    GAOL_TEST_SAME(nth_root, x, 3); GAOL_TEST_SAME(nth_root, z, 3);
    GAOL_TEST_SAME(min, x, y); GAOL_TEST_SAME(max, x, y);
#undef GAOL_TEST_CALL_2
#undef GAOL_TEST_CALL
#undef GAOL_TEST_SAME
    TEST_TRUE(no_signal());
  }
};

GAOL_UNIT_MAIN(decorated_test, "decorated",
               GAOL_UNIT_TEST(test_type),
               GAOL_UNIT_TEST(test_management),
               GAOL_UNIT_TEST(test_constructors),
               GAOL_UNIT_TEST(test_arithmetic),
               GAOL_UNIT_TEST(test_sets_and_equality),
               GAOL_UNIT_TEST(test_double_parameters),
               GAOL_UNIT_TEST(test_integer_parameters),
               GAOL_UNIT_TEST(test_partial_functions),
               GAOL_UNIT_TEST(test_powers),
               GAOL_UNIT_TEST(test_pow),
               GAOL_UNIT_TEST(test_continuous_functions),
               GAOL_UNIT_TEST(test_tangents),
               GAOL_UNIT_TEST(test_atan2),
               GAOL_UNIT_TEST(test_steps),
               GAOL_UNIT_TEST(test_trivial),
               GAOL_UNIT_TEST(test_mul_rev_to_pair),
               GAOL_UNIT_TEST(test_numeric_and_boolean),
               GAOL_UNIT_TEST(test_invalid_operand),
               GAOL_UNIT_TEST(test_flush_to_zero),
               GAOL_UNIT_TEST(test_permitted_combinations),
               GAOL_UNIT_TEST(test_ieee1788_names),
               GAOL_UNIT_TEST(test_interval_parts),
               GAOL_UNIT_TEST(test_braces),
               GAOL_UNIT_TEST(test_overloads),
               GAOL_UNIT_TEST(test_calls))
