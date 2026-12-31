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
  their signals, the min rule of 11.6 and the decorations of the operators,
  com becoming dac on overflow (11.9), NaI through them; and the braces, which
  make bare intervals alone.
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

  }

  // The intersection, the union and the relational division, which are no
  // interval extensions (11.7.1): trv, NaI for a NaI input
  void test_trivial()
  {
    const decorated_interval a = dv(1.0, 3.0, decoration::com);
    const decorated_interval b = dv(2.0, 4.0, decoration::dac);
    TEST_TRUE(has(a & b, 2.0, 3.0, decoration::trv));
    TEST_TRUE(has(a | b, 1.0, 4.0, decoration::trv));
    TEST_TRUE(dec(a % b) == decoration::trv);
    TEST_TRUE(has(empty_trv() | a, 1.0, 3.0, decoration::trv));
    TEST_TRUE(is_nai(gaol::nai() | a) && is_nai(a | gaol::nai()));
    TEST_TRUE(no_signal());
  }

  // Braces make bare intervals alone: no braces make a decorated interval of
  // numbers
  void test_braces()
  {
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
};

GAOL_UNIT_MAIN(decorated_test, "decorated",
               GAOL_UNIT_TEST(test_type),
               GAOL_UNIT_TEST(test_management),
               GAOL_UNIT_TEST(test_constructors),
               GAOL_UNIT_TEST(test_arithmetic),
               GAOL_UNIT_TEST(test_sets_and_equality),
               GAOL_UNIT_TEST(test_double_parameters),
               GAOL_UNIT_TEST(test_integer_parameters),
               GAOL_UNIT_TEST(test_trivial),
               GAOL_UNIT_TEST(test_braces))
