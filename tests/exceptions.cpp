/*-*-C++-*------------------------------------------------------------------
 * GAOL -- not Just Another Interval Library
 *--------------------------------------------------------------------------
 * Tests of GAOL v5: the exceptions of IEEE 1788-2015 (12.1.3) and the
 * InvalidOperand mode (14.3).
 *
 * An operation of the standard returns a value and signals an exception
 * besides, by calling the handler the thread installed
 * (set_exception_handler()). The test installs a handler that counts the
 * exceptions of its thread, and checks for each case written below, by hand,
 * which exception it signals and how many times: UndefinedOperation once for
 * a constructor or a reader that fails, in both namespaces, and for nothing
 * else; PossiblyUndefinedOperation once for a literal whose order the reader
 * cannot decide; no exception for the calls of the library that give their
 * constructors the NaN bounds of an empty operand or the double of the
 * program, which are no constructions that fail. The values are those of the
 * intervals written in the cases, which the signal does not change, and
 * gaol::textToInterval() throws std::invalid_argument as before. The handler
 * is the thread's own and so is the InvalidOperand mode: two threads,
 * started together, each see their own (an atomic barrier makes them run at
 * once; a handler shared by the program passes the checks without it). The
 * handler runs in the rounding direction of the program, and may throw: the
 * exception reaches the program, in place of the value or of the error of
 * GAOL, and the direction is the one before the call. With the InvalidOperand
 * mode on, an operation given an object that holds no interval, which only the
 * lanes of a register make (the SSE2 and NEON intervals), signals once and
 * returns the empty set, false or NaN; is_empty(), left(), right() and
 * set_contains() signal nothing; with the mode off, nothing is signalled.
 *
 * The only program of the tests that starts threads (std::thread): the three
 * builds link it with the threads of the system (GAOL v5, see
 * tests/CMakeLists.txt).
 *--------------------------------------------------------------------------
 * Copyright (c) 2026 ENSTA, France
 *
 * By: Jordan NININ (created 2026-12-12)
 *--------------------------------------------------------------------------
 * GAOL is a software distributed WITHOUT ANY WARRANTY. Read the associated
 * COPYING.LIB file for information.
 *--------------------------------------------------------------------------*/

#include "gaol_tests.h"

#include <atomic>
#include <cfenv>
#include <cmath>
#include <istream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>

// std::thread, which libstdc++ has only when built with a thread model (the
// win32 one of MinGW-w64 before GCC 13 has none): the checks of the threads
// are left out there, and the program says so
#if !defined(__GLIBCXX__) || defined(_GLIBCXX_HAS_GTHREADS)
#  include <thread>
#  define GAOL_TESTS_THREADS 1
#else
#  define GAOL_TESTS_THREADS 0
#endif

#include "gaol/gaol_ieee1788.h"

using gaol::interval;
using gaol::interval_exception;
using namespace gaol_tests;

// A handler takes the exception by value, from a library that another compiler
// may have built: GCC and Clang agree on an int, not on a type of one byte
static_assert(std::is_same<std::underlying_type<interval_exception>::type, int>::value,
              "interval_exception is an int");

namespace
{
  const double inf = std::numeric_limits<double>::infinity();
  double nan_value() { return gaol_core::rnd_keep(std::numeric_limits<double>::quiet_NaN()); }
  double value(double d) { return gaol_core::rnd_keep(d); }

  // The exceptions the counting handler saw in this thread
  thread_local int signalled[4] = { 0, 0, 0, 0 };
  void counting_handler(interval_exception e)
  {
    const unsigned k = static_cast<unsigned>(e);
    if (k < 4) {
      ++signalled[k];
    }
  }
  void clear_signals()
  {
    for (int& n : signalled) {
      n = 0;
    }
  }

  // What a case signals: none, or one of the four exceptions, once
  enum Expected { none = -1, undefined = 0, possibly_undefined = 1, invalid_operand = 3 };

  std::string signals_text()
  {
    std::ostringstream text;
    text << "UndefinedOperation " << signalled[0] << ", PossiblyUndefinedOperation " << signalled[1]
         << ", IntvlPartOfNaI " << signalled[2] << ", InvalidOperand " << signalled[3];
    return text.str();
  }

  bool signals_are(Expected expected)
  {
    for (int k = 0; k < 4; ++k) {
      if (signalled[k] != (k == static_cast<int>(expected) ? 1 : 0)) {
        return false;
      }
    }
    return true;
  }

  // A case: run() computes the call, and returns whether its value (or the
  // exception it throws) is the one written
  struct Case
  {
    const char *name;
    Expected expected;
    bool (*run)();
  };

  template <std::size_t N>
  void check_cases(const std::string& group, const Case (&cases)[N])
  {
    const gaol::exception_handler previous = gaol::set_exception_handler(counting_handler);
    for (const Case& c : cases) {
      clear_signals();
      const bool right = c.run();
      check(group + ": the value", right, [&] { return std::string(c.name); });
      check(group + ": the exceptions signalled", signals_are(c.expected),
            [&] { return std::string(c.name) + ": " + signals_text(); });
    }
    gaol::set_exception_handler(previous);
  }

  bool same(const interval& x, double l, double r)
  {
    return !x.is_empty() && x.left() == l && x.right() == r;
  }

  // The doubles around 1/3, written out
  const double third_dn = 0x1.5555555555555p-2;
  const double third_up = 0x1.5555555555556p-2;

  // The constructors from numbers, in both namespaces
  const Case constructors[] = {
    { "interval(1, 2)", none, [] { return same(interval(value(1.0), value(2.0)), 1.0, 2.0); } },
    { "interval(2, 1)", undefined, [] { return interval(value(2.0), value(1.0)).is_empty(); } },
    { "interval(NAN, 1)", undefined, [] { return interval(nan_value(), value(1.0)).is_empty(); } },
    { "interval(1, NAN)", undefined, [] { return interval(value(1.0), nan_value()).is_empty(); } },
    { "interval(+oo, +oo)", undefined, [] { return interval(value(inf), value(inf)).is_empty(); } },
    { "interval(-oo, -oo)", undefined, [] { return interval(value(-inf), value(-inf)).is_empty(); } },
    { "interval(+oo, 1)", undefined, [] { return interval(value(inf), value(1.0)).is_empty(); } },
    { "interval(-oo, +oo)", none, [] { return interval(value(-inf), value(inf)).is_entire(); } },
    { "interval(-0, +0)", none, [] { return interval(value(-0.0), value(0.0)).is_zero(); } },
    { "interval(DBL_MAX, +oo)", none, [] {
        return same(interval(value(std::numeric_limits<double>::max()), value(inf)), std::numeric_limits<double>::max(), inf); } },
    { "interval(1)", none, [] { return same(interval(value(1.0)), 1.0, 1.0); } },
    { "interval(+oo)", undefined, [] { return interval(value(inf)).is_empty(); } },
    { "interval(-oo)", undefined, [] { return interval(value(-inf)).is_empty(); } },
    { "interval(NAN)", undefined, [] { return interval(nan_value()).is_empty(); } },
    { "x = 3", none, [] { interval x; x = value(3.0); return same(x, 3.0, 3.0); } },
    { "x = NAN", undefined, [] { interval x; x = nan_value(); return x.is_empty(); } },
    { "x = +oo", undefined, [] { interval x; x = value(inf); return x.is_empty(); } },
    { "interval(3, 2) of integers", undefined, [] { return interval(3, 2).is_empty(); } },
    { "interval(2^53 + 1, 2^53) of integers", undefined, [] { return interval(9007199254740993LL, 9007199254740992LL).is_empty(); } },
    { "interval(2^53 + 1) of an integer", none, [] { return same(interval(9007199254740993LL), 9007199254740992.0, 9007199254740994.0); } },
    { "centered_form(1, 0.5)", none, [] { return same(interval::centered_form(value(1.0), value(0.5)), 0.5, 1.5); } },
    { "centered_form(1, -1)", undefined, [] { return interval::centered_form(value(1.0), value(-1.0)).is_empty(); } },
    { "centered_form(NAN, 1)", undefined, [] { return interval::centered_form(nan_value(), value(1.0)).is_empty(); } },
    { "centered_form(1, NAN)", undefined, [] { return interval::centered_form(value(1.0), nan_value()).is_empty(); } },
    { "centered_form(+oo, -1), two causes, one signal", undefined, [] {
        return interval::centered_form(value(inf), value(-1.0)).is_empty(); } },
    { "gaol_ieee1788::numsToInterval(1, 2)", none, [] { return same(gaol_ieee1788::numsToInterval(value(1.0), value(2.0)), 1.0, 2.0); } },
    { "gaol_ieee1788::numsToInterval(+oo, -oo)", undefined, [] {
        return gaol_ieee1788::numsToInterval(value(inf), value(-inf)).is_empty(); } },
    { "gaol_ieee1788::numsToInterval(3, 2) of integers", undefined, [] { return gaol_ieee1788::numsToInterval(3, 2).is_empty(); } },
    { "gaol_ieee1788::centeredForm(0, -1)", undefined, [] { return gaol_ieee1788::centeredForm(value(0.0), value(-1.0)).is_empty(); } },
  };

  // The readers, on texts whose reading succeeds: the literals that hold no
  // interval give the empty set and UndefinedOperation, without a throw, the
  // undecided ones their interval and PossiblyUndefinedOperation
  const Case gaol_readings[] = {
    { "\"[1, 2]\"", none, [] { return same(gaol::textToInterval("[1, 2]"), 1.0, 2.0); } },
    { "\"[empty]\"", none, [] { return gaol::textToInterval("[empty]").is_empty(); } },
    { "\"[]\"", none, [] { return gaol::textToInterval("[]").is_empty(); } },
    { "\"[entire]\"", none, [] { return gaol::textToInterval("[entire]").is_entire(); } },
    { "\"sqrt(-1)\", an expression whose value is empty", none, [] { return gaol::textToInterval("sqrt(-1)").is_empty(); } },
    { "\"[1, 2] + [empty]\"", none, [] { return gaol::textToInterval("[1, 2] + [empty]").is_empty(); } },
    { "\"integer([0.2, 0.8])\"", none, [] { return gaol::textToInterval("integer([0.2, 0.8])").is_empty(); } },
    { "\"[1.00000000000000001, 1.00000000000000002]\", decided", none, [] {
        return same(gaol::textToInterval("[1.00000000000000001, 1.00000000000000002]"), 1.0, 0x1.0000000000001p+0); } },
    { "\"<1, 1>\"", none, [] { return same(gaol::textToInterval("<1, 1>"), 1.0, 1.0); } },
    { "\"[2, 1]\"", undefined, [] { return gaol::textToInterval("[2, 1]").is_empty(); } },
    { "\"[+inf]\"", undefined, [] { return gaol::textToInterval("[+inf]").is_empty(); } },
    { "\"[-inf]\"", undefined, [] { return gaol::textToInterval("[-inf]").is_empty(); } },
    { "\"[inf, inf]\"", undefined, [] { return gaol::textToInterval("[inf, inf]").is_empty(); } },
    { "\"[1, -inf]\"", undefined, [] { return gaol::textToInterval("[1, -inf]").is_empty(); } },
    { "\"[1.00000000000000002, 1.00000000000000001]\", decided above", undefined, [] {
        return gaol::textToInterval("[1.00000000000000002, 1.00000000000000001]").is_empty(); } },
    { "\"[2, 1] + 1\", a literal inside an expression", undefined, [] { return gaol::textToInterval("[2, 1] + 1").is_empty(); } },
    { "\"sin([2, 1])\"", undefined, [] { return gaol::textToInterval("sin([2, 1])").is_empty(); } },
    { "\"[2, 1] + [3, 2]\", two literals, one signal", undefined, [] { return gaol::textToInterval("[2, 1] + [3, 2]").is_empty(); } },
    { "\"[1/3, 1/3]\", undecided", possibly_undefined, [] { return same(gaol::textToInterval("[1/3, 1/3]"), third_dn, third_up); } },
    { "\"[1e400, 1e401]\", undecided", possibly_undefined, [] {
        return same(gaol::textToInterval("[1e400, 1e401]"), std::numeric_limits<double>::max(), inf); } },
    { "\"[1e400, inf]\", decided by the written infinity", none, [] {
        return same(gaol::textToInterval("[1e400, inf]"), std::numeric_limits<double>::max(), inf); } },
    { "\"[-infinity, -1e400]\", decided by the written infinity", none, [] {
        return same(gaol::textToInterval("[-infinity, -1e400]"), -inf, -std::numeric_limits<double>::max()); } },
    { "\"[pi, 3.14159265358979323846]\", undecided", possibly_undefined, [] {
        return same(gaol::textToInterval("[pi, 3.14159265358979323846]"), gaol_core::gaol_pi_dn, gaol_core::gaol_pi_up); } },
    { "\"[1/3, 1/3] + [1/3, 1/3]\", two undecided, one signal", possibly_undefined, [] {
        return !gaol::textToInterval("[1/3, 1/3] + [1/3, 1/3]").is_empty(); } },
    { "\"[2, 1] + [1/3, 1/3]\", UndefinedOperation rather than PossiblyUndefinedOperation", undefined, [] {
        return gaol::textToInterval("[2, 1] + [1/3, 1/3]").is_empty(); } },
    { "textToInterval(\"1\", \"2\")", none, [] { return same(gaol::textToInterval("1", "2"), 1.0, 2.0); } },
    { "textToInterval(\"2\", \"1\")", undefined, [] { return gaol::textToInterval("2", "1").is_empty(); } },
    { "textToInterval(\"[empty]\", \"[1, 2]\")", undefined, [] { return gaol::textToInterval("[empty]", "[1, 2]").is_empty(); } },
    { "textToInterval(\"[2, 1]\", \"[3, 1]\"), three causes, one signal", undefined, [] {
        return gaol::textToInterval("[2, 1]", "[3, 1]").is_empty(); } },
    { "textToInterval(\"[1/3, 1/3]\", \"1\")", possibly_undefined, [] { return same(gaol::textToInterval("[1/3, 1/3]", "1"), third_dn, 1.0); } },
  };

  const Case ieee1788_readings[] = {
    { "\"[1, 2]\"", none, [] { return same(gaol_ieee1788::textToInterval("[1, 2]"), 1.0, 2.0); } },
    { "\"[empty]\"", none, [] { return gaol_ieee1788::textToInterval("[empty]").is_empty(); } },
    { "\"[2, 1]\"", undefined, [] { return gaol_ieee1788::textToInterval("[2, 1]").is_empty(); } },
    { "\"[+infinity]\"", undefined, [] { return gaol_ieee1788::textToInterval("[+infinity]").is_empty(); } },
    { "\"foo\", no literal", undefined, [] { return gaol_ieee1788::textToInterval("foo").is_empty(); } },
    { "\"\", no literal", undefined, [] { return gaol_ieee1788::textToInterval("").is_empty(); } },
    { "\"[nai]\", no bare literal", undefined, [] { return gaol_ieee1788::textToInterval("[nai]").is_empty(); } },
    { "\"[1, 2]_com\", no bare literal", undefined, [] { return gaol_ieee1788::textToInterval("[1, 2]_com").is_empty(); } },
    { "\"<0.1, 0.1>\", refused by the reader", undefined, [] { return gaol_ieee1788::textToInterval("<0.1, 0.1>").is_empty(); } },
    { "\"rootn(8, 1.5)\", refused by the reader", undefined, [] { return gaol_ieee1788::textToInterval("rootn(8, 1.5)").is_empty(); } },
    { "\"[1/3, 1/3]\"", possibly_undefined, [] { return same(gaol_ieee1788::textToInterval("[1/3, 1/3]"), third_dn, third_up); } },
    { "exactToInterval(\"[0x1p+0, 0x1p-1]\")", undefined, [] { return gaol_ieee1788::exactToInterval("[0x1p+0, 0x1p-1]").is_empty(); } },
    { "exactToInterval(\"[0x1p-1, 0x1p+0]\")", none, [] { return same(gaol_ieee1788::exactToInterval("[0x1p-1, 0x1p+0]"), 0.5, 1.0); } },
    { "parse_interval(\"[2, 1]\")", undefined, [] {
        interval x(value(5.0)); return gaol_core::parse_interval("[2, 1]", x) && x.is_empty(); } },
    { "parse_interval(\"foo\")", undefined, [] {
        interval x(value(5.0)); return !gaol_core::parse_interval("foo", x) && same(x, 5.0, 5.0); } },
    { "parse_interval(nullptr)", undefined, [] {
        interval x(value(5.0)); return !gaol_core::parse_interval(nullptr, x) && same(x, 5.0, 5.0); } },
    { "operator>> of \"[2, 1]\"", undefined, [] {
        std::istringstream in("[2, 1]\n"); interval x; in >> x; return !in.fail() && x.is_empty(); } },
    { "operator>> at the end of the input", none, [] {
        std::istringstream in(""); interval x(value(5.0)); in >> x; return in.fail() && same(x, 5.0, 5.0); } },
  };

  /*
    The calls of the library that give the constructor the NaN bounds of an
    empty operand, bounds in the wrong order or the double of the program on
    purpose: no constructor of the program fails, nothing is signalled
  */
  const Case silent_calls[] = {
    { "integer([0.2, 0.8])", none, [] { return gaol::integer(interval(value(0.2), value(0.8))).is_empty(); } },
    { "[1, 2].inflate(-1)", none, [] { return interval(value(1.0), value(2.0)).inflate(value(-1.0)).is_empty(); } },
    { "split() of the empty set", none, [] {
        interval l, r; interval::emptyset().split(l, r); return l.is_empty() && r.is_empty(); } },
    { "split_left() and split_right() of the empty set", none, [] {
        return interval::emptyset().split_left().is_empty() && interval::emptyset().split_right().is_empty(); } },
    { "max(empty, [1]), min([1], empty)", none, [] {
        return gaol::max(interval::emptyset(), interval(value(1.0))).is_empty()
          && gaol::min(interval(value(1.0)), interval::emptyset()).is_empty(); } },
    { "floor, ceil, trunc of the empty set", none, [] {
        return gaol::floor(interval::emptyset()).is_empty() && gaol::ceil(interval::emptyset()).is_empty()
          && gaol::trunc(interval::emptyset()).is_empty(); } },
    { "pow_rel([0.5, 0.6], [1], [2, 3])", none, [] {
        return gaol::pow_rel(interval(value(0.5), value(0.6)), interval(value(1.0)), interval(value(2.0), value(3.0))).is_empty(); } },
    { "pow_exponent_rel([4, 5], [2, 3], [-1, 0.5])", none, [] {
        return gaol::pow_exponent_rel(interval(value(4.0), value(5.0)), interval(value(2.0), value(3.0)),
                                      interval(value(-1.0), value(0.5))).is_empty(); } },
    { "x &= +oo, x |= +oo", none, [] {
        interval x(value(1.0), value(2.0)), y = x; x &= value(inf); y |= value(inf); return x.is_empty() && same(y, 1.0, 2.0); } },
    { "+oo + x, x - NAN", none, [] {
        const interval x(value(1.0), value(2.0)); return (value(inf) + x).is_empty() && (x - nan_value()).is_empty(); } },
    { "x <= NAN, NAN < x", none, [] {
        const interval x(value(1.0), value(2.0)); return (x <= nan_value()) && (nan_value() < x); } },
    { "gaol::pow(x, +oo)", none, [] { return gaol::pow(interval(value(1.0), value(2.0)), value(inf)).is_empty(); } },
    { "gaol_ieee1788::pow(x, +oo)", none, [] { return gaol_ieee1788::pow(interval(value(1.0), value(2.0)), value(inf)).is_empty(); } },
    { "sqrt([-2, -1]), the empty set computed", none, [] { return gaol::sqrt(interval(value(-2.0), value(-1.0))).is_empty(); } },
  };

#if GAOL_EXCEPTIONS_ENABLED
  // The readers that throw: gaol keeps std::invalid_argument for a text that
  // is no expression, and the errors of the reader, after the signal
  template <class Error, class F>
  bool throws(F f)
  {
    try {
      f();
    } catch (const Error&) {
      return true;
    } catch (...) {
      return false;
    }
    return false;
  }

  const Case gaol_failed_readings[] = {
    { "\"foo\"", undefined, [] { return throws<std::invalid_argument>([] { (void)gaol::textToInterval("foo"); }); } },
    { "\"[1,\"", undefined, [] { return throws<std::invalid_argument>([] { (void)gaol::textToInterval("[1,"); }); } },
    { "\"\"", undefined, [] { return throws<std::invalid_argument>([] { (void)gaol::textToInterval(""); }); } },
    { "\"<0.1, 0.1>\"", undefined, [] { return throws<std::invalid_argument>([] { (void)gaol::textToInterval("<0.1, 0.1>"); }); } },
    { "\"sin(1, 2)\"", undefined, [] { return throws<std::invalid_argument>([] { (void)gaol::textToInterval("sin(1, 2)"); }); } },
    { "\"nth_root(8, 1.5)\"", undefined, [] { return throws<std::domain_error>([] { (void)gaol::textToInterval("nth_root(8, 1.5)"); }); } },
    { "a null pointer", undefined, [] {
        return throws<std::invalid_argument>([] { (void)gaol::textToInterval(static_cast<const char*>(nullptr)); }); } },
    { "textToInterval(\"foo\", \"1\")", undefined, [] { return throws<std::invalid_argument>([] { (void)gaol::textToInterval("foo", "1"); }); } },
    { "textToInterval(\"1\", \"foo\")", undefined, [] { return throws<std::invalid_argument>([] { (void)gaol::textToInterval("1", "foo"); }); } },
    { "textToInterval(\"[2, 1]\", \"foo\"), one signal", undefined, [] {
        return throws<std::invalid_argument>([] { (void)gaol::textToInterval("[2, 1]", "foo"); }); } },
    { "textToInterval(nullptr, \"1\")", undefined, [] {
        return throws<std::invalid_argument>([] { (void)gaol::textToInterval(static_cast<const char*>(nullptr), "1"); }); } },
    { "gaol_ieee1788::textToInterval(nullptr)", undefined, [] {
        return throws<std::invalid_argument>([] { (void)gaol_ieee1788::textToInterval(static_cast<const char*>(nullptr)); }); } },
    { "operator>> of \"foo\"", undefined, [] {
        std::istringstream in("foo\n"); interval x; return throws<std::invalid_argument>([&] { in >> x; }) && x.is_empty(); } },
    { "operator>> of \"<0.1, 0.1>\"", undefined, [] {
        std::istringstream in("<0.1, 0.1>\n"); interval x; return throws<std::invalid_argument>([&] { in >> x; }) && x.is_empty(); } },
    { "parse_interval(\"<0.1, 0.1>\")", undefined, [] {
        interval x; return throws<std::invalid_argument>([&] { (void)gaol_core::parse_interval("<0.1, 0.1>", x); }); } },
  };
#endif

  // The handler and the mode of the interface
  void check_interface()
  {
    check("no handler at the start of the program", gaol::get_exception_handler() == nullptr);
    check("set_exception_handler() returns the previous handler, none at first",
          gaol::set_exception_handler(counting_handler) == nullptr);
    check("get_exception_handler() returns the handler installed", gaol::get_exception_handler() == counting_handler);
    check("set_exception_handler() returns the handler it replaces",
          gaol::set_exception_handler(nullptr) == counting_handler);
    clear_signals();
    const interval x(value(2.0), value(1.0));
    check("without a handler nothing is called", x.is_empty() && signals_are(none), [] { return signals_text(); });
    check("the InvalidOperand mode is off at the start", !gaol::get_invalid_operand_mode());
    check("set_invalid_operand_mode(true) returns the previous state", !gaol::set_invalid_operand_mode(true));
    check("get_invalid_operand_mode() after it", gaol::get_invalid_operand_mode());
    check("set_invalid_operand_mode(true) again", gaol::set_invalid_operand_mode(true));
    check("set_invalid_operand_mode(false) returns true", gaol::set_invalid_operand_mode(false));
    check("the mode is off again", !gaol::get_invalid_operand_mode());
    // gaol_ieee1788 names the same handler and the same mode
    gaol_ieee1788::set_exception_handler(counting_handler);
    gaol_ieee1788::set_invalid_operand_mode(true);
    check("gaol_ieee1788 installs the handler and the mode of gaol",
          gaol::get_exception_handler() == counting_handler && gaol::get_invalid_operand_mode());
    gaol::set_exception_handler(nullptr);
    gaol::set_invalid_operand_mode(false);
    const std::string names[] = { "UndefinedOperation", "PossiblyUndefinedOperation", "IntvlPartOfNaI", "InvalidOperand" };
    for (unsigned k = 0; k < 4; ++k) {
      std::ostringstream text;
      text << static_cast<interval_exception>(k);
      check("operator<< writes the name of 12.1.3", text.str() == names[k], [&] { return text.str(); });
    }
    std::ostringstream other;
    other << static_cast<interval_exception>(7);
    check("operator<< of a value that is no exception", other.str() == "interval_exception(7)", [&] { return other.str(); });
  }

#if GAOL_TESTS_THREADS
  /*
    Two threads meeting: each arrives, and waits until both have, at each
    of the points the count reaches 2, 4... (an atomic counter, which the
    two threads of a test share)
  */
  void meet(std::atomic<int>& arrived, int point)
  {
    arrived.fetch_add(1);
    while (arrived.load() < 2*point) {
      std::this_thread::yield();
    }
  }

  /*
    The handler and the mode of each thread: two threads start, each waits for
    the other to have installed its own before it signals, and for the other
    to have signalled before it removes it, so that a handler or a mode shared
    by the program would be seen by the other
  */
  void check_threads()
  {
    std::atomic<int> arrived(0);
    int first[4] = { 0, 0, 0, 0 }, second[4] = { 0, 0, 0, 0 };
    bool second_had_none = false;
    std::thread a([&] {
      gaol::set_exception_handler(counting_handler);
      clear_signals();
      meet(arrived, 1);
      const interval x(value(2.0), value(1.0));
      static_cast<void>(x);
      for (int k = 0; k < 4; ++k) {
        first[k] = signalled[k];
      }
      meet(arrived, 2);
      gaol::set_exception_handler(nullptr);
    });
    std::thread b([&] {
      second_had_none = gaol::get_exception_handler() == nullptr;
      clear_signals();
      meet(arrived, 1);
      const interval x(value(2.0), value(1.0));
      static_cast<void>(x);
      for (int k = 0; k < 4; ++k) {
        second[k] = signalled[k];
      }
      meet(arrived, 2);
    });
    a.join();
    b.join();
    check("threads: the handler of a thread is called for its signals",
          first[0] == 1 && first[1] == 0 && first[3] == 0, [&] { return "UndefinedOperation " + std::to_string(first[0]); });
    check("threads: a thread starts with no handler", second_had_none);
    check("threads: the handler of a thread is not called for the signals of another",
          second[0] == 0 && second[1] == 0 && second[3] == 0, [&] { return "UndefinedOperation " + std::to_string(second[0]); });
    // The main thread's handler is not the handler of the threads it starts
    gaol::set_exception_handler(counting_handler);
    bool new_thread_had_none = false;
    std::thread c([&] { new_thread_had_none = gaol::get_exception_handler() == nullptr; });
    c.join();
    check("threads: a thread does not inherit the handler of the one that starts it", new_thread_had_none);
    gaol::set_exception_handler(nullptr);
  }
#endif // GAOL_TESTS_THREADS

  // The rounding direction the handler sees: that of the program
  thread_local int direction_seen = -1;
  void direction_handler(interval_exception)
  {
    direction_seen = std::fegetround();
  }

  void check_direction(const char* name, int direction, void (*call)())
  {
    const gaol::exception_handler previous = gaol::set_exception_handler(direction_handler);
    std::fesetround(direction);
    direction_seen = -1;
    call();
    const int after = std::fegetround();
    std::fesetround(FE_UPWARD);
    gaol::set_exception_handler(previous);
    check("the handler runs in the rounding direction of the program", direction_seen == direction,
          [&] { return std::string(name) + ": " + std::to_string(direction_seen) + " for " + std::to_string(direction); });
    check("the direction of the program after a signal", after == direction,
          [&] { return std::string(name) + ": " + std::to_string(after); });
  }

#if GAOL_USING_SSE2_INSTRUCTIONS || GAOL_USING_NEON_INSTRUCTIONS
  // An interval of the lanes given, <-l, r>, checked as the register
  // constructor checks them, or not at all
  // The two signaling NaN are made from their bits, never as doubles: a
  // double returned on the x87 unit (32-bit x86, a call at -O0) is loaded
  // there, which quietens it
#  if GAOL_USING_SSE2_INSTRUCTIONS
  interval lanes(double lane0, double lane1) { return interval(_mm_set_pd(lane1, lane0)); }
  interval raw_lanes(double lane0, double lane1) { return interval(_mm_set_pd(lane1, lane0), gaol_detail::unchecked_bounds); }
  interval signaling_lanes()
  {
    return interval(_mm_castsi128_pd(_mm_set_epi32(0x7ff40000, 0, 0x7ff40000, 0)), gaol_detail::unchecked_bounds);
  }
#  else
  interval lanes(double lane0, double lane1) { return interval(vsetq_lane_f64(lane1, vdupq_n_f64(lane0), 1)); }
  interval raw_lanes(double lane0, double lane1) { return interval(vsetq_lane_f64(lane1, vdupq_n_f64(lane0), 1), gaol_detail::unchecked_bounds); }
  interval signaling_lanes()
  {
    return interval(vreinterpretq_f64_u64(vdupq_n_u64(0x7ff4000000000000ull)), gaol_detail::unchecked_bounds);
  }
#  endif

  /*
    The register constructor fails for the lanes <-inf, r> and <-l, -inf>, of
    l = +oo or r = -oo, and signals then. It does not check the order of the
    bounds, and the constructor of GAOL, with the tag unchecked_bounds, checks
    nothing
  */
  const Case register_constructor[] = {
    { "the lanes of [1, 2]", none, [] { return same(lanes(value(-1.0), value(2.0)), 1.0, 2.0); } },
    { "the lanes of [-oo, +oo]", none, [] { return same(lanes(value(inf), value(inf)), -inf, inf); } },
    { "the lanes of the empty set", none, [] { return lanes(nan_value(), nan_value()).is_empty(); } },
    { "the lanes of [2, 1], the order not checked", none, [] {
        const interval x = lanes(value(-2.0), value(1.0)); return x.left() == 2.0 && x.right() == 1.0; } },
    { "the lanes of [+oo, +oo]", undefined, [] { return lanes(value(-inf), value(inf)).is_empty(); } },
    { "the lanes of [-oo, -oo]", undefined, [] { return lanes(value(inf), value(-inf)).is_empty(); } },
    { "the lanes of [+oo, 1]", undefined, [] { return lanes(value(-inf), value(1.0)).is_empty(); } },
    { "the lanes of [1, -oo]", undefined, [] { return lanes(value(-1.0), value(-inf)).is_empty(); } },
    { "the lanes of [+oo, +oo], unchecked", none, [] { return raw_lanes(value(-inf), value(inf)).right() == inf; } },
  };

  struct Invalid
  {
    const char *name;
    interval (*make)();
  };

  // The objects that hold no interval: bounds in the wrong order, one NaN
  // bound, [+oo, +oo] and [-oo, -oo], two signaling NaN
  const Invalid invalid_objects[] = {
    { "[2, 1]", [] { return lanes(value(-2.0), value(1.0)); } },
    { "[-0, NaN]", [] { return lanes(value(0.0), nan_value()); } },
    { "[NaN, 1]", [] { return lanes(nan_value(), value(1.0)); } },
    { "[+oo, +oo]", [] { return raw_lanes(value(-inf), value(inf)); } },
    { "[-oo, -oo]", [] { return raw_lanes(value(inf), value(-inf)); } },
    { "two signaling NaN", [] { return signaling_lanes(); } },
  };

  // An operation and whether its value is the one for an invalid operand
  struct InvalidCase
  {
    const char *name;
    bool (*run)(const interval& bad);
  };

  bool is_nan(double d) { return std::isnan(d); }

  const InvalidCase invalid_cases[] = {
    { "bad + y", [](const interval& b) { return (b + interval(value(1.0), value(2.0))).is_empty(); } },
    { "y - bad", [](const interval& b) { return (interval(value(1.0), value(2.0)) - b).is_empty(); } },
    { "bad * y", [](const interval& b) { return (b * interval(value(1.0), value(2.0))).is_empty(); } },
    { "y / bad", [](const interval& b) { return (interval(value(1.0), value(2.0)) / b).is_empty(); } },
    { "bad % y", [](const interval& b) { return (b % interval(value(1.0), value(2.0))).is_empty(); } },
    { "bad + 1", [](const interval& b) { return (b + value(1.0)).is_empty(); } },
    { "2 * bad", [](const interval& b) { return (value(2.0) * b).is_empty(); } },
    { "x += bad", [](const interval& b) { interval x(value(1.0), value(2.0)); x += b; return x.is_empty(); } },
    { "bad &= 3", [](const interval& b) { interval x = b; x &= 3; return x.is_empty(); } },
    { "bad & y", [](const interval& b) { return (b & interval(value(1.0), value(2.0))).is_empty(); } },
    { "bad | y", [](const interval& b) { return (b | interval(value(1.0), value(2.0))).is_empty(); } },
    { "hull(y, bad)", [](const interval& b) { return gaol::hull(interval(value(1.0), value(2.0)), b).is_empty(); } },
    { "-bad", [](const interval& b) { return (-b).is_empty(); } },
    { "+bad", [](const interval& b) { return (+b).is_empty(); } },
    { "sqr(bad)", [](const interval& b) { return gaol::sqr(b).is_empty(); } },
    { "inverse(bad)", [](const interval& b) { return gaol::inverse(b).is_empty(); } },
    { "sign(bad)", [](const interval& b) { return gaol::sign(b).is_empty(); } },
    { "sqrt(bad)", [](const interval& b) { return gaol::sqrt(b).is_empty(); } },
    { "exp(bad)", [](const interval& b) { return gaol::exp(b).is_empty(); } },
    { "sin(bad)", [](const interval& b) { return gaol::sin(b).is_empty(); } },
    { "pow(bad, 3)", [](const interval& b) { return gaol::pow(b, 3).is_empty(); } },
    { "pow(bad, y)", [](const interval& b) { return gaol::pow(b, interval(value(1.0), value(2.0))).is_empty(); } },
    { "nth_root(bad, 3)", [](const interval& b) { return gaol::nth_root(b, 3).is_empty(); } },
    { "nth_root_rel(y, 2^40, bad), an order beyond the ints", [](const interval& b) {
        return gaol::nth_root_rel(interval(value(1.0), value(2.0)), 1LL << 40, b).is_empty(); } },
    { "gaol_ieee1788::pownRev(bad, -2^40)", [](const interval& b) { return gaol_ieee1788::pownRev(b, -(1LL << 40)).is_empty(); } },
    { "sqr_rel(y, bad), a reverse of one argument", [](const interval& b) {
        const interval y(value(1.0), value(2.0)); return gaol::sqr_rel(y, b).is_empty(); } },
    { "add_rel(y, bad, y), a reverse of two arguments", [](const interval& b) {
        const interval y(value(1.0), value(2.0)); return gaol::add_rel(y, b, y).is_empty(); } },
    { "fma_rel(y, y, y, bad), a reverse of three arguments", [](const interval& b) {
        const interval y(value(1.0), value(2.0)); return gaol::fma_rel(y, y, y, b).is_empty(); } },
    { "pown_rel(bad, 2^40, y), a reverse of an integer", [](const interval& b) {
        const interval y(value(1.0), value(2.0)); return gaol::pown_rel(b, 1LL << 40, y).is_empty(); } },
    { "atan2(y, bad)", [](const interval& b) { return gaol::atan2(interval(value(1.0), value(2.0)), b).is_empty(); } },
    { "div_rel(y, bad, y)", [](const interval& b) {
        const interval y(value(1.0), value(2.0)); return gaol::div_rel(y, b, y).is_empty(); } },
    { "fma(bad, y, y)", [](const interval& b) {
        const interval y(value(1.0), value(2.0)); return gaol::fma(b, y, y).is_empty(); } },
    { "bad == y", [](const interval& b) { return !(b == interval(value(1.0), value(2.0))); } },
    { "bad != y", [](const interval& b) { return !(b != interval(value(1.0), value(2.0))); } },
    { "bad <= 1", [](const interval& b) { return !(b <= value(1.0)); } },
    { "lexicographic_less(bad, y)", [](const interval& b) { return !gaol::lexicographic_less()(b, interval(value(1.0), value(2.0))); } },
    { "chi(bad)", [](const interval& b) { return is_nan(gaol::chi(b)); } },
    { "hausdorff(bad, y)", [](const interval& b) { return is_nan(gaol::hausdorff(b, interval(value(1.0), value(2.0)))); } },
    { "operator<<", [](const interval& b) { std::ostringstream text; text << b; return text.str() == "[empty]"; } },
    { "gaol_ieee1788::intervalToText(bad)", [](const interval& b) { return gaol_ieee1788::intervalToText(b) == "[empty]"; } },
    { "gaol_ieee1788::intervalToExact(bad)", [](const interval& b) { return gaol_ieee1788::intervalToExact(b) == "[empty]"; } },
    { "gaol_ieee1788::inf(bad)", [](const interval& b) { return is_nan(gaol_ieee1788::inf(b)); } },
    { "gaol_ieee1788::wid(bad)", [](const interval& b) { return is_nan(gaol_ieee1788::wid(b)); } },
    { "gaol_ieee1788::midRad(bad)", [](const interval& b) { double m = 0.0, r = 0.0; gaol_ieee1788::midRad(b, m, r); return is_nan(m) && is_nan(r); } },
    { "gaol_ieee1788::isEmpty(bad)", [](const interval& b) { return !gaol_ieee1788::isEmpty(b); } },
    { "gaol_ieee1788::subset(bad, y)", [](const interval& b) { return !gaol_ieee1788::subset(b, interval(value(1.0), value(2.0))); } },
    { "gaol_ieee1788::isMember(1, bad)", [](const interval& b) { return !gaol_ieee1788::isMember(value(1.0), b); } },
    { "gaol_ieee1788::overlap(bad, y)", [](const interval& b) {
        return gaol_ieee1788::overlap(b, interval(value(1.0), value(2.0))) == gaol::overlapping_state::bothEmpty; } },
    { "gaol_ieee1788::mulRevToPair(bad, y)", [](const interval& b) {
        const std::pair<interval, interval> p = gaol_ieee1788::mulRevToPair(b, interval(value(1.0), value(2.0)));
        return p.first.is_empty() && p.second.is_empty(); } },
  };

  void check_invalid_operands()
  {
    const gaol::exception_handler previous = gaol::set_exception_handler(counting_handler);
    for (const Invalid& o : invalid_objects) {
      const interval bad = o.make();
      for (const InvalidCase& c : invalid_cases) {
        // The mode off: nothing signalled, whatever the value
        gaol::set_invalid_operand_mode(false);
        clear_signals();
        static_cast<void>(c.run(bad));
        check("InvalidOperand mode off: nothing signalled", signals_are(none),
              [&] { return std::string(o.name) + ", " + c.name + ": " + signals_text(); });
        // The mode on: one signal, and the value for an invalid operand
        gaol::set_invalid_operand_mode(true);
        clear_signals();
        const bool right = c.run(bad);
        gaol::set_invalid_operand_mode(false);
        check("InvalidOperand mode on: the value for an invalid operand", right,
              [&] { return std::string(o.name) + ", " + c.name; });
        check("InvalidOperand mode on: InvalidOperand signalled once", signals_are(invalid_operand),
              [&] { return std::string(o.name) + ", " + c.name + ": " + signals_text(); });
      }
      // These member functions read no mode (inflate() and the conversion to a
      // std::string do, through the operators they call)
      gaol::set_invalid_operand_mode(true);
      clear_signals();
      static_cast<void>(bad.is_empty());
      static_cast<void>(bad.left());
      static_cast<void>(bad.right());
      static_cast<void>(bad.set_contains(value(1.0)));
      gaol::set_invalid_operand_mode(false);
      check("InvalidOperand mode on: is_empty(), left(), right(), set_contains() signal nothing", signals_are(none),
            [&] { return std::string(o.name) + ": " + signals_text(); });
    }
    // Two invalid operands: one signal for the operation
    gaol::set_invalid_operand_mode(true);
    clear_signals();
    const interval both = invalid_objects[0].make() + invalid_objects[1].make();
    gaol::set_invalid_operand_mode(false);
    check("InvalidOperand mode on: two invalid operands, one signal", both.is_empty() && signals_are(invalid_operand),
          [] { return signals_text(); });
    gaol::set_exception_handler(previous);
  }

  /*
    Each reverse function of each kind of interval, the invalid object in each
    argument in turn (GAOL v5): one signal and the empty set, without iota for
    total intervals, and not NaI for decorated ones
  */
  template <class T> T of_bare(const interval& x) { return T(x); }
  template <> gaol::decorated_interval of_bare<gaol::decorated_interval>(const interval& x) { return gaol::new_dec(x); }

  bool nothing(const interval& r) { return r.is_empty(); }
  bool nothing(const gaol::decorated_interval& r) { return !r.is_nai() && r.interval_part().is_empty(); }
  bool nothing(const gaol::total_interval& r) { return r.interval_part().is_empty() && !r.has_iota(); }

  // The arguments of a reverse: the invalid object at the place bad_at, [1, 2] elsewhere, made with the mode off
  template <class T>
  struct Arguments {
    T at[4];
    Arguments(const interval& bad, int bad_at)
    {
      for (int i = 0; i < 4; ++i) {
        at[i] = of_bare<T>(i == bad_at ? bad : interval(value(1.0), value(2.0)));
      }
      gaol::set_invalid_operand_mode(true);
      clear_signals();
    }
  };

  template <class T>
  void one_signal(const char* name, int bad_at, const T& r)
  {
    gaol::set_invalid_operand_mode(false);
    check("InvalidOperand mode on: a reverse function signals once and gives the empty set",
          nothing(r) && signals_are(invalid_operand),
          [&] { return std::string(name) + ", argument " + std::to_string(bad_at + 1) + ": " + signals_text(); });
  }

  template <class T>
  void bad_1(const char* name, T (*rel)(const T&, const T&), const interval& bad)
  {
    for (int i = 0; i < 2; ++i) {
      const Arguments<T> a(bad, i);
      one_signal(name, i, rel(a.at[0], a.at[1]));
    }
  }
  template <class T>
  void bad_2(const char* name, T (*rel)(const T&, const T&, const T&), const interval& bad)
  {
    for (int i = 0; i < 3; ++i) {
      const Arguments<T> a(bad, i);
      one_signal(name, i, rel(a.at[0], a.at[1], a.at[2]));
    }
  }
  template <class T>
  void bad_3(const char* name, T (*rel)(const T&, const T&, const T&, const T&), const interval& bad)
  {
    for (int i = 0; i < 4; ++i) {
      const Arguments<T> a(bad, i);
      one_signal(name, i, rel(a.at[0], a.at[1], a.at[2], a.at[3]));
    }
  }

#define GAOL_BAD(n, name) \
  bad_##n<interval>(#name " of bare intervals", &gaol::name, bad); \
  bad_##n<gaol::decorated_interval>(#name " of decorated intervals", &gaol::name, bad); \
  bad_##n<gaol::total_interval>(#name " of total intervals", &gaol::name, bad)
#define GAOL_BAD_1(name) GAOL_BAD(1, name)
#define GAOL_BAD_2(name) GAOL_BAD(2, name)
#define GAOL_BAD_3(name) GAOL_BAD(3, name)

  // nth_root_rel() and pown_rel(), of an order 3
  template <class T>
  void bad_integer(const interval& bad)
  {
    for (int i = 0; i < 2; ++i) {
      {
        const Arguments<T> a(bad, i);
        one_signal("nth_root_rel", i, gaol::nth_root_rel(a.at[0], 3, a.at[1]));
      }
      const Arguments<T> a(bad, i);
      one_signal("pown_rel", i, gaol::pown_rel(a.at[0], 3, a.at[1]));
    }
  }

  void check_one_invalid_reverses(const interval& bad)
  {
    GAOL_BAD_1(sqr_rel); GAOL_BAD_1(sqrt_rel); GAOL_BAD_1(rsqrt_rel); GAOL_BAD_1(inverse_rel);
    GAOL_BAD_1(invabs_rel); GAOL_BAD_1(exp_rel); GAOL_BAD_1(exp2_rel); GAOL_BAD_1(exp10_rel);
    GAOL_BAD_1(expm1_rel); GAOL_BAD_1(exp2m1_rel); GAOL_BAD_1(exp10m1_rel); GAOL_BAD_1(log_rel);
    GAOL_BAD_1(log2_rel); GAOL_BAD_1(log10_rel); GAOL_BAD_1(log1p_rel); GAOL_BAD_1(log2p1_rel);
    GAOL_BAD_1(log10p1_rel); GAOL_BAD_1(sin_rel); GAOL_BAD_1(cos_rel); GAOL_BAD_1(tan_rel);
    GAOL_BAD_1(asin_rel); GAOL_BAD_1(acos_rel); GAOL_BAD_1(atan_rel); GAOL_BAD_1(sinpi_rel);
    GAOL_BAD_1(cospi_rel); GAOL_BAD_1(tanpi_rel); GAOL_BAD_1(asinpi_rel); GAOL_BAD_1(acospi_rel);
    GAOL_BAD_1(atanpi_rel); GAOL_BAD_1(sinh_rel); GAOL_BAD_1(cosh_rel); GAOL_BAD_1(tanh_rel);
    GAOL_BAD_1(asinh_rel); GAOL_BAD_1(acosh_rel); GAOL_BAD_1(atanh_rel); GAOL_BAD_1(sign_rel);
    GAOL_BAD_1(ceil_rel); GAOL_BAD_1(floor_rel); GAOL_BAD_1(trunc_rel); GAOL_BAD_1(round_ties_to_even_rel);
    GAOL_BAD_1(round_ties_to_away_rel); GAOL_BAD_1(erf_rel); GAOL_BAD_1(erfc_rel);
    GAOL_BAD_2(add_rel); GAOL_BAD_2(sub_rel_x); GAOL_BAD_2(sub_rel_y); GAOL_BAD_2(div_rel);
    GAOL_BAD_2(div_rel_x); GAOL_BAD_2(div_rel_y); GAOL_BAD_2(max_rel); GAOL_BAD_2(min_rel);
    GAOL_BAD_2(atan2_rel_y); GAOL_BAD_2(atan2_rel_x); GAOL_BAD_2(atan2pi_rel_y); GAOL_BAD_2(atan2pi_rel_x);
    GAOL_BAD_2(pow_rel); GAOL_BAD_2(pow_exponent_rel); GAOL_BAD_2(pow_standard_rel);
    GAOL_BAD_2(pow_standard_exponent_rel); GAOL_BAD_2(hypot_rel); GAOL_BAD_2(compoundm1_rel);
    GAOL_BAD_2(compoundm1_exponent_rel);
    GAOL_BAD_3(fma_rel); GAOL_BAD_3(fma_addend_rel);
    bad_integer<interval>(bad);
    bad_integer<gaol::decorated_interval>(bad);
    bad_integer<gaol::total_interval>(bad);
  }

  void check_invalid_operands_of_reverses()
  {
    const gaol::exception_handler previous = gaol::set_exception_handler(counting_handler);
    for (const Invalid& o : invalid_objects) {
      check_one_invalid_reverses(o.make());
    }
    gaol::set_exception_handler(previous);
  }

#  if GAOL_TESTS_THREADS
  /*
    The mode of each thread: the first turns it on, the second keeps it off;
    the operation of the first signals and returns the empty set, that of the
    second signals nothing and computes as with the mode off everywhere
  */
  void check_mode_threads()
  {
    const interval bad = invalid_objects[0].make(), y(value(1.0), value(2.0));
    const interval off_everywhere = bad + y;
    std::atomic<int> arrived(0);
    bool first_empty = false, first_once = false, second_none = false, second_off = false;
    interval second_result;
    std::thread a([&] {
      gaol::set_exception_handler(counting_handler);
      gaol::set_invalid_operand_mode(true);
      clear_signals();
      meet(arrived, 1);
      first_empty = (bad + y).is_empty();
      first_once = signals_are(invalid_operand);
      meet(arrived, 2);
      gaol::set_invalid_operand_mode(false);
      gaol::set_exception_handler(nullptr);
    });
    std::thread b([&] {
      gaol::set_exception_handler(counting_handler);
      clear_signals();
      meet(arrived, 1);
      second_off = !gaol::get_invalid_operand_mode();
      second_result = bad + y;
      second_none = signals_are(none);
      meet(arrived, 2);
      gaol::set_exception_handler(nullptr);
    });
    a.join();
    b.join();
    check("threads: the InvalidOperand mode of a thread checks its operations", first_empty && first_once);
    check("threads: a thread starts with the mode off", second_off);
    check("threads: the mode of a thread does not check the operations of another",
          second_none && hex(second_result) == hex(off_everywhere),
          [&] { return hex(second_result) + " for " + hex(off_everywhere); });
  }
#  endif // GAOL_TESTS_THREADS
#endif // GAOL_USING_SSE2_INSTRUCTIONS || GAOL_USING_NEON_INSTRUCTIONS

#if GAOL_EXCEPTIONS_ENABLED
  // A handler that throws an exception of the program
  struct thrown_by_handler {};
  void throwing_handler(interval_exception)
  {
    throw thrown_by_handler();
  }
  void invalid_argument_handler(interval_exception)
  {
    throw std::invalid_argument("thrown by the handler");
  }

  // f() throws the exception of the handler, and leaves the rounding direction
  // of the program as it was
  template <class F>
  void check_throwing(const char* name, int direction, F f)
  {
    const gaol::exception_handler previous = gaol::set_exception_handler(throwing_handler);
    std::fesetround(direction);
    bool thrown = false;
    try {
      f();
    } catch (const thrown_by_handler&) {
      thrown = true;
    } catch (...) {
    }
    const int after = std::fegetround();
    std::fesetround(FE_UPWARD);
    gaol::set_exception_handler(previous);
    check("the exception the handler throws reaches the program", thrown, [&] { return std::string(name); });
    check("the direction of the program after the exception of the handler", after == direction,
          [&] { return std::string(name) + ": " + std::to_string(after); });
  }
#endif

  /*
    The direction the program runs in: upward without GAOL_PRESERVE_ROUNDING,
    which GAOL leaves after its operations, to nearest with it, which GAOL
    restores after each
  */
#if GAOL_PRESERVE_ROUNDING
  const int program_direction = FE_TONEAREST;
#else
  const int program_direction = FE_UPWARD;
#endif
}

int main()
{
  std::fesetround(FE_UPWARD);
  check_interface();
  check_cases("constructors", constructors);
  check_cases("gaol::textToInterval()", gaol_readings);
  check_cases("the other readers", ieee1788_readings);
  check_cases("the library, which builds its intervals silently", silent_calls);
#if GAOL_USING_SSE2_INSTRUCTIONS || GAOL_USING_NEON_INSTRUCTIONS
  check_cases("the register constructor", register_constructor);
#endif
#if GAOL_EXCEPTIONS_ENABLED
  check_cases("the readings that throw", gaol_failed_readings);
#endif
#if GAOL_TESTS_THREADS
  check_threads();
#else
  std::printf("No std::thread in this C++ library: the threads are not checked\n");
#endif

  check_direction("interval(2, 1)", program_direction, [] { static_cast<void>(interval(value(2.0), value(1.0))); });
  check_direction("gaol_ieee1788::textToInterval(\"[2, 1] + 1\")", program_direction,
                  [] { static_cast<void>(gaol_ieee1788::textToInterval("[2, 1] + 1")); });
  check_direction("gaol_ieee1788::textToInterval(\"[1/3, 1/3]\")", program_direction,
                  [] { static_cast<void>(gaol_ieee1788::textToInterval("[1/3, 1/3]")); });

#if GAOL_USING_SSE2_INSTRUCTIONS || GAOL_USING_NEON_INSTRUCTIONS
  check_invalid_operands();
  check_invalid_operands_of_reverses();
#  if GAOL_TESTS_THREADS
  check_mode_threads();
#  endif
  gaol::set_invalid_operand_mode(true);
  check_direction("bad + y, the InvalidOperand mode on", program_direction,
                  [] { static_cast<void>(invalid_objects[0].make() + interval(value(1.0), value(2.0))); });
  check_direction("sin(bad), the InvalidOperand mode on", program_direction,
                  [] { static_cast<void>(gaol::sin(invalid_objects[0].make())); });
  gaol::set_invalid_operand_mode(false);
#else
  // No object of the FPU intervals holds no interval: the mode signals
  // nothing for the operations on intervals
  {
    const gaol::exception_handler previous = gaol::set_exception_handler(counting_handler);
    gaol::set_invalid_operand_mode(true);
    clear_signals();
    const interval x(value(1.0), value(2.0));
    const bool right = same(x + x, 2.0, 4.0) && same(gaol::sqr(x), 1.0, 4.0) && x == x && !gaol::exp(x).is_empty();
    gaol::set_invalid_operand_mode(false);
    gaol::set_exception_handler(previous);
    check("InvalidOperand mode on: valid operands, nothing signalled", right && signals_are(none),
          [] { return signals_text(); });
  }
#endif
  // Valid operands with the mode on, every kind
  {
    const gaol::exception_handler previous = gaol::set_exception_handler(counting_handler);
    gaol::set_invalid_operand_mode(true);
    clear_signals();
    const interval x(value(1.0), value(2.0));
    const bool right = same(x + x, 2.0, 4.0) && same(x * x, 1.0, 4.0) && same(x / x, 0.5, 2.0) && (x & x) == x
                       && !(x < x) && gaol_ieee1788::inf(x) == 1.0 && !gaol::sin(x).is_empty();
    gaol::set_invalid_operand_mode(false);
    gaol::set_exception_handler(previous);
    check("InvalidOperand mode on: valid operands, their values and nothing signalled", right && signals_are(none),
          [] { return signals_text(); });
  }

#if GAOL_EXCEPTIONS_ENABLED
  check_throwing("interval(2, 1)", program_direction, [] { static_cast<void>(interval(value(2.0), value(1.0))); });
  check_throwing("interval::centered_form(1, -1)", program_direction,
                 [] { static_cast<void>(interval::centered_form(value(1.0), value(-1.0))); });
  check_throwing("gaol::textToInterval(\"foo\"), in place of std::invalid_argument", program_direction,
                 [] { static_cast<void>(gaol::textToInterval("foo")); });
  check_throwing("gaol::textToInterval(\"<0.1, 0.1>\")", program_direction,
                 [] { static_cast<void>(gaol::textToInterval("<0.1, 0.1>")); });
  check_throwing("gaol_ieee1788::textToInterval(\"[2, 1] + 1\")", program_direction,
                 [] { static_cast<void>(gaol_ieee1788::textToInterval("[2, 1] + 1")); });
  check_throwing("gaol_ieee1788::textToInterval(\"[1/3, 1/3]\")", program_direction,
                 [] { static_cast<void>(gaol_ieee1788::textToInterval("[1/3, 1/3]")); });
  check_throwing("operator>> of \"[2, 1]\"", program_direction,
                 [] { std::istringstream in("[2, 1]\n"); interval x; in >> x; });
  {
    // operator>> sets the interval and the stream before the signal, so that
    // they are the same with a handler that throws, for a text that is no
    // expression as for an error of the reader
    gaol::set_exception_handler(throwing_handler);
    for (const char* text : { "foo\n", "<0.1, 0.1>\n" }) {
      std::istringstream in(text);
      interval x(value(5.0));
      bool thrown = false;
      try {
        in >> x;
      } catch (const thrown_by_handler&) {
        thrown = true;
      }
      check("operator>> sets the interval and the stream before a handler that throws",
            thrown && x.is_empty() && in.fail(), [&] { return std::string(text); });
    }
    gaol::set_exception_handler(nullptr);
  }
  check_throwing("parse_interval(\"[2, 1]\")", program_direction,
                 [] { interval x; static_cast<void>(gaol_core::parse_interval("[2, 1]", x)); });
#  if GAOL_USING_SSE2_INSTRUCTIONS || GAOL_USING_NEON_INSTRUCTIONS
  gaol::set_invalid_operand_mode(true);
  check_throwing("bad + y, the InvalidOperand mode on", program_direction,
                 [] { static_cast<void>(invalid_objects[0].make() + interval(value(1.0), value(2.0))); });
  check_throwing("sin(bad), the InvalidOperand mode on", program_direction,
                 [] { static_cast<void>(gaol::sin(invalid_objects[0].make())); });
  check_throwing("bad == y, the InvalidOperand mode on", program_direction,
                 [] { static_cast<void>(invalid_objects[0].make() == interval(value(1.0), value(2.0))); });
  gaol::set_invalid_operand_mode(false);
#  endif
  {
    // gaol_ieee1788::textToInterval() catches std::invalid_argument for a
    // string the reader refuses, not the one of the handler, which it calls
    // after that catch
    gaol::set_exception_handler(invalid_argument_handler);
    // A text that is no expression, and one the reader refuses with
    // std::invalid_argument, which textToInterval() catches
    for (const char* text : { "foo", "<0.1, 0.1>" }) {
      bool reached = false;
      try {
        static_cast<void>(gaol_ieee1788::textToInterval(text));
      } catch (const std::invalid_argument& e) {
        reached = std::string(e.what()) == "thrown by the handler";
      }
      check("the std::invalid_argument of the handler reaches the program through gaol_ieee1788::textToInterval()",
            reached, [&] { return std::string(text); });
    }
    gaol::set_exception_handler(nullptr);
  }
#endif

  const int status = summary();
  gaol::cleanup();
  return status;
}
