/*-*-C++-*------------------------------------------------------------------
 * GAOL -- not Just Another Interval Library
 *--------------------------------------------------------------------------
 * Copyright (c) 2001 Swiss Federal Institute of Technology, Switzerland
 * Copyright (c) 2002-2006 Laboratoire d'Informatique de
 *                         Nantes-Atlantique, France
 * Copyright (c) 2026 ENSTA, France
 *
 * By: Frederic Goualard, Jordan NININ
 *--------------------------------------------------------------------------
 * GAOL is a software distributed WITHOUT ANY WARRANTY. Read the associated
 * COPYING.LIB file for information.
 *--------------------------------------------------------------------------*/

// GAOL 4's unit test check/assignment.cpp, run with the checks of unit_tests.h
// rather than CppUnit (GAOL v5)
#include "unit_tests.h"

#include <type_traits>
#include <utility>

using namespace gaol;

namespace {

  // Whether x op {} compiles for an x of type T, and x op {1.0, 2.0}
#define GAOL_TEST_BRACES(name, op) \
  template <class T> auto name##_empty(int) -> decltype(void(std::declval<T&>() op {}), std::true_type()); \
  template <class T> std::false_type name##_empty(...); \
  template <class T> auto name##_values(int) -> decltype(void(std::declval<T&>() op {1.0, 2.0}), std::true_type()); \
  template <class T> std::false_type name##_values(...); \
  static_assert(!decltype(name##_empty<interval>(0))::value, "x " #op " {} does not compile"); \
  static_assert(decltype(name##_values<interval>(0))::value, "x " #op " {1.0, 2.0} does");

  GAOL_TEST_BRACES(add, +=)
  GAOL_TEST_BRACES(sub, -=)
  GAOL_TEST_BRACES(mul, *=)
  GAOL_TEST_BRACES(div, /=)
  GAOL_TEST_BRACES(rem, %=)
  GAOL_TEST_BRACES(meet, &=)
  GAOL_TEST_BRACES(join, |=)
#undef GAOL_TEST_BRACES

} // namespace

class assignment_test {
public:
  void setUp() {
  }
  void tearDown() {
  }

  // --> Beginning of tests

  void test_assignment() {
      interval x(-5,10);
      interval y;

      y = x;
      TEST_SEQ(x,y);
  }

  void test_arithmetic_assignment() {
      interval x(-5,4);
      interval y(2,3);

      x += y;
      TEST_SEQ(x,interval(-3,7));
      x -= y;
      TEST_SEQ(x,interval(-6,5));
      x *= y;
      TEST_SEQ(x,interval(-18,15));
      x /= y;
      TEST_SEQ(x,interval(-9,7.5));
      x = interval(-12,12);
      x /= interval(-6,23);
      TEST_SEQ(x,interval::universe());
      x = interval(-12,12);
      x /= interval::zero();
      TEST_EMPTY(x);
      x = interval::universe();
      x /= interval::zero();
      TEST_EMPTY(x);
      x = interval(-12,12);
      x %= interval(-6,23);
      TEST_SEQ(x,interval::universe());
      x = interval(-12,12);
      x %= interval::zero();
      TEST_SEQ(x,interval::universe());
      x = interval::universe();
      x %= interval::zero();
      TEST_SEQ(x,interval::universe());

  }

  void test_logic_assignment() {
      interval x(-5,4);

      x |= interval(-2,8);
      TEST_SEQ(x,interval(-5,8));
      x |= interval(10,12);
      TEST_SEQ(x,interval(-5,12));
      x |= interval(-13,-8);
      TEST_SEQ(x,interval(-13,12));
      x &= interval(-15,-1);
      TEST_SEQ(x,interval(-13,-1));
      x = interval(-5,6);
      x |= interval::emptyset();
      TEST_SEQ(x,interval(-5,6));
      x &= interval::emptyset();
      TEST_EMPTY(x);
      x = interval(-5,6);
      x &= interval::universe();
      TEST_SEQ(x,interval(-5,6));
      x |= interval::universe();
      TEST_SEQ(x,interval::universe());
  }

  // =, &= and |= with a double: interval(d), empty for an infinite d or a
  // NaN, interval(double) being explicit (GAOL v5)
  void test_double_assignment() {
      interval x(-5,4);

      x = 1234.5;
      TEST_SEQ(x,interval(1234.5,1234.5));
      x = 0;
      TEST_SEQ(x,interval::zero());
      x = GAOL_INFINITY;
      TEST_EMPTY(x);
      x = interval(-5,4);
      x = std::numeric_limits<double>::quiet_NaN();
      TEST_EMPTY(x);

      x = interval(-5,4);
      x |= 7.0;
      TEST_SEQ(x,interval(-5,7));
      x |= -GAOL_INFINITY;
      TEST_SEQ(x,interval(-5,7));
      x &= 2.0;
      TEST_SEQ(x,interval(2,2));
      x &= 3.0;
      TEST_EMPTY(x);
      x |= 3.0;
      TEST_SEQ(x,interval(3,3));
      x &= GAOL_INFINITY;
      TEST_EMPTY(x);
  }

  // =, &= and |= with an integer: interval(n), the tightest interval
  // containing it, the two doubles around 2^53 + 1, which the double 2^53
  // did not contain (GAOL v5)
  void test_integer_assignment() {
      const double two53 = std::ldexp(1.0, 53);
      const volatile long long n = 9007199254740993LL; // 2^53 + 1
      interval x(-5,4);

      x = n;
      TEST_TRUE(x.left() == two53 && x.right() == two53 + 2);
      x = 3;
      TEST_SEQ(x,interval(3.0));
      x = 7u;
      TEST_SEQ(x,interval(7.0));
      x = interval(0.0, two53);
      x |= n;
      TEST_TRUE(x.left() == 0 && x.right() == two53 + 2);
      x &= n;
      TEST_TRUE(x.left() == two53 && x.right() == two53 + 2);
      // [0, 2^53] does not contain 2^53 + 1, though it contains a double of
      // interval(n): x &= n is interval(n) or the empty set
      x = interval(0.0, two53);
      x &= n;
      TEST_EMPTY(x);
      x = interval(-2.0, 2.0);
      x &= -1;
      TEST_SEQ(x,interval(-1.0));
      x &= 5;
      TEST_EMPTY(x);
  }

  // x = {} is the entire set, as interval x = {} is, where it was [0]; a list
  // holding values is assigned as before (GAOL v5)
  void test_braces_assignment() {
      interval x(-5,4);
      x = {};
      TEST_SEQ(x,interval::universe());
      const interval built = {};
      TEST_SEQ(x,built);

      // One value in braces, which Clang reports: what is checked here
#if defined(__clang__)
#  pragma clang diagnostic push
#  pragma clang diagnostic ignored "-Wbraced-scalar-init"
#endif
      x = {2.5};
#if defined(__clang__)
#  pragma clang diagnostic pop
#endif
      TEST_SEQ(x,interval(2.5));
      x = {1.0, 2.0};
      TEST_SEQ(x,interval(1.0, 2.0));
      x = {3, 4};
      TEST_SEQ(x,interval(3.0, 4.0));
      x = {built};
      TEST_SEQ(x,built);

      // Braces that hold braces are assigned as before x = {} changed
#if defined(__clang__)
#  pragma clang diagnostic push
#  pragma clang diagnostic ignored "-Wbraced-scalar-init"
#endif
      x = {{}, {}};
      TEST_SEQ(x,interval(0.0));
      x = {{1.0}, {2.0}};
      TEST_SEQ(x,interval(1.0, 2.0));
#if defined(__clang__)
#  pragma clang diagnostic pop
#endif
  }

  // <-- End of tests
};

GAOL_UNIT_MAIN(assignment_test, "assignment",
               GAOL_UNIT_TEST(test_assignment),
               GAOL_UNIT_TEST(test_arithmetic_assignment),
               GAOL_UNIT_TEST(test_logic_assignment),
               GAOL_UNIT_TEST(test_double_assignment),
               GAOL_UNIT_TEST(test_integer_assignment),
               GAOL_UNIT_TEST(test_braces_assignment))
