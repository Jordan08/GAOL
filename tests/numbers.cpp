/*-*-C++-*------------------------------------------------------------------
 * GAOL -- not Just Another Interval Library
 *--------------------------------------------------------------------------
 * Tests of GAOL v5: numbers, constants and constructors.
 *
 * An interval read from a number, textToInterval("0.1"), has to be the
 * tightest interval of doubles enclosing it, and the double itself when the
 * number is one, whatever the C library, and whether the processor flushes the
 * subnormals to zero or not. Each number is compared exactly with the bounds
 * read. The constants have to be the tightest intervals enclosing
 * pi, 2pi and pi/2, and the hexadecimal output to be read back bit for bit,
 * a zero bound as +0.
 * The constructors have to give the empty set where their arguments are not
 * an interval: an infinite lower bound of +oo, an upper bound of -oo, bounds
 * in the wrong order, and NaN bounds. The interval literals of IEEE 1788-2015
 * (9.7, 12.11) have to be read, whatever the case of their letters: [ ],
 * [empty], [entire], bounds left out or infinite, hexadecimal numbers and the
 * uncertain form 3.56?1. The numbers in base 16, 8 and 2, 0x10, 0o17 and
 * 0b101, with or without an exponent, have to be read as the tightest
 * enclosures too.
 *--------------------------------------------------------------------------
 * Copyright (c) 2026 ENSTA, France
 *
 * By: Jordan NININ (created 2026-09-20)
 *--------------------------------------------------------------------------
 * GAOL is a software distributed WITHOUT ANY WARRANTY. Read the associated
 * COPYING.LIB file for information.
 *--------------------------------------------------------------------------*/

// GCC 12 on 64-bit ARM processors (Debian 12: c++ 12.2.0, aarch64) miscompiles
// decimal_output() below at -O2 and -O3: the function ends up with the local
// array `precisions` read at the wrong address (the first precision is -1 or
// garbage, so "1e-" + std::to_string(precision) is "1e--1" and std::stol()
// throws), and constants() reads garbage pointers from its local table. The
// bug follows GCC's inlining, not this file or GAOL: no undefined behaviour
// shows with AddressSanitizer and UndefinedBehaviorSanitizer on x86-64, the
// test passes at -O1, at -O0 and on Debian 13 (GCC 14) on aarch64, and it
// passes at -O3 with -fno-inline-functions, -finline-limit=40 or
// --param max-inline-insns-single=20. The pragma turns off the inlining of
// functions that are not declared inline for this file, on that compiler and
// that architecture only.
//
// The same file made GCC 12.2 on aarch64 read `precisions` of decimal_output()
// wrong again (0 and 1074790400, the high word of a double, for 1 and 2), and
// the test hang, when the calls of textToInterval() with a C string chose the
// overloads of a C string (GAOL v5) rather than build a
// std::string at the call: the code around them changed, and the inlining with
// it. The calls below therefore build the std::string themselves, as they did,
// so that the code of this file is the one that passed. Checked with the cross
// compiler of Debian 12 (g++-aarch64-linux-gnu 12.2.0) and qemu-user: the test
// with the overloads called did not end in 280 s, the one below ends in 68 s.
#if defined(__GNUC__) && !defined(__clang__) && __GNUC__ == 12 && defined(__aarch64__)
#  pragma GCC optimize("no-inline-functions")
#endif

#include "gaol_tests.h"

#include <algorithm>
#include <cctype>
#include <chrono>
#include <clocale>
#include <cstdlib>
#include <exception>
#include <iomanip>
#include <ios>
#include <istream>
#include <limits>
#include <locale>
#include <ostream>
#include <streambuf>
#include <type_traits>
#if defined(_MSC_VER) && defined(_M_ARM64) && !GAOL_TESTS_FLUSH
#  include <float.h>
#endif

using namespace gaol;
using namespace gaol_tests;

namespace
{
  const int nb_random_values = 2000;

  // The smallest positive double, 2^-1074, written as a literal rather than as
  // std::numeric_limits<double>::denorm_min(), as gaol/core/gaol_interval_internal.h
  // and tests/expressions.cpp write it: with -frounding-math, GCC does not fold
  // the conversion of the long double __DBL_DENORM_MIN__ to a double, and GCC
  // 12.1 to 12.3 and 13.1 to 13.2 write the long double itself, 16 bytes, in a
  // constant initializer (doc/using.md). On aarch64, a list of doubles given
  // it, { 0.1, denorm_min(), -DBL_MAX } below, was written 8 bytes too long
  // and the constants after it in the section anchor were read 8 bytes too
  // early: the precisions { 1, 2, 4, 6, 15, 16, 17, 20 } of decimal_output()
  // were read { 0, 1074790400, 1, 2, 4, 6, 15, 16 }, and the test never ended
  // (the job Debian 12 Bookworm arm64 of containers.yml)
  const double denorm_min = 0x1p-1074;

  // The exact value of the number s, written as GAOL reads numbers: decimal
  // digits with an optional point and exponent
  Exact decimal(const std::string& s)
  {
    Natural n;
    long k = 0;
    bool fraction = false;
    std::size_t i = 0;
    for (; i < s.size() && s[i] != 'e' && s[i] != 'E'; ++i) {
      if (s[i] == '.') {
        fraction = true;
        continue;
      }
      n = n*Natural(10) + Natural(static_cast<std::uint64_t>(s[i] - '0'));
      if (fraction) {
        --k;
      }
    }
    if (i < s.size()) {
      k += std::stol(s.substr(i + 1));
    }
    // n*10^k = n*2^k*5^k. 5^13 = 1220703125 is the largest power of 5 that is
    // one digit of a Natural, and makes one product of thirteen (GAOL v5)
    Natural five_k(1);
    long j = (k < 0) ? -k : k;
    for (; j >= 13; j -= 13) {
      five_k = five_k*Natural(1220703125u);
    }
    for (; j > 0; --j) {
      five_k = five_k*Natural(5);
    }
    Dyadic scaled, power_of_five;
    scaled.sign = n.is_zero() ? 0 : 1;
    scaled.m = n;
    scaled.e = k;
    power_of_five.sign = 1;
    power_of_five.m = five_k;
    return (k >= 0) ? exact(scaled*power_of_five) : quotient(scaled, power_of_five);
  }

  /*
    The exact value of the number s writes in base 16, 8 or 2 (GAOL v5): after
    0x, 0o or 0b, digits with an optional point, and an optional exponent of 2
    after a p, as 0xff.8 (255.5), 0o17 (15), 0b101 (5) and 0b1.1p3 (12) are
  */
  Exact radix_number(const std::string& s)
  {
    const char prefix = static_cast<char>(std::tolower(static_cast<unsigned char>(s[1])));
    const std::uint64_t base = (prefix == 'x') ? 16 : ((prefix == 'o') ? 8 : 2);
    const long digit_bits = (prefix == 'x') ? 4 : ((prefix == 'o') ? 3 : 1);
    Natural n;
    long e = 0;
    bool fraction = false;
    std::size_t i = 2;
    for (; i < s.size() && s[i] != 'p' && s[i] != 'P'; ++i) {
      if (s[i] == '.') {
        fraction = true;
        continue;
      }
      const int c = std::tolower(static_cast<unsigned char>(s[i]));
      n = n*Natural(base) + Natural(static_cast<std::uint64_t>(c <= '9' ? c - '0' : c - 'a' + 10));
      if (fraction) {
        e -= digit_bits;
      }
    }
    if (i < s.size()) {
      e += std::stol(s.substr(i + 1));
    }
    Dyadic d;
    d.sign = n.is_zero() ? 0 : 1;
    d.m = n;
    d.e = e;
    return exact(d);
  }

  void expect_number(const std::string& name, const std::string& s)
  {
    const interval r = textToInterval(s);
    check(name, is_tightest_enclosure(r, decimal(s)), [&] { return "\"" + s + "\": " + hex(r); });
  }

  // s formatted by snprintf(); the formats of the callers are literals
#if defined(__GNUC__) || defined(__clang__)
#  pragma GCC diagnostic push
#  pragma GCC diagnostic ignored "-Wformat-nonliteral"
#endif
  std::string format(const char *f, double x)
  {
    std::vector<char> buffer(4096);
    std::snprintf(buffer.data(), buffer.size(), f, x);
    return buffer.data();
  }
#if defined(__GNUC__) || defined(__clang__)
#  pragma GCC diagnostic pop
#endif

  void numbers()
  {
    const char *const numbers[] = {
      "0", "0.0", "1", "2.5", "0.5", "0.25", ".5", "5.", "0.1", "0.3", "1.1", "3.14159", "000123.4500e-2",
      "1e22", "1e23", "1E+23", "9007199254740992", "9007199254740993", "18014398509481985",
      "123456789012345678901234567890", "1e308", "1.7976931348623157e308", "1.7976931348623159e308",
      "1e309", "1e400", "1e100000", "2.2250738585072014e-308", "1e-320", "4.9406564584124654e-324",
      "2.4703282292062327e-324", "2.4703282292062328e-324", "1e-400", "1e-100000",
      "0.1000000000000000055511151231257827021181583404541015625",
      "0.1000000000000000055511151231257827021181583404541015626",
      "0.1000000000000000055511151231257827021181583404541015624",
    };
    for (const char *s : numbers) {
      expect_number("textToInterval(number): the tightest enclosure of the number", s);
    }

    // Doubles written with 17 significant digits, and exactly, with up to 1100
    // digits after the point (fewer of those, which take longer)
    Random random;
    for (int i = 0; i < nb_random_values; ++i) {
      const double x = std::fabs(random.any()), y = random.positive(-30, 30);
      expect_number("textToInterval(number) for numbers of 17 significant digits", format("%.16e", x));
      expect_number("textToInterval(number) for numbers of 17 significant digits", format("%.16e", y));
      if (i % 10 == 0) {
        expect_number("textToInterval(number) for the decimal expansions of doubles", format("%.1100f", x));
        expect_number("textToInterval(number) for the decimal expansions of doubles", format("%.1100f", y));
      }
    }

    // Numbers in intervals and expressions
    const Exact tenth = decimal("0.1"), three_tenths = decimal("0.3");
    const Exact third = quotient(dyadic(1.0), dyadic(3.0));
    const struct { const char *s; Exact lo, hi; } expressions[] = {
      { "[0.1, 0.3]", tenth, three_tenths },
      { "[0.1]", tenth, tenth },
      { "-0.1", -tenth, -tenth },
      { "[-0.3, -0.1]", -three_tenths, -tenth },
      { "1/3", third, third },
      { "[0.3, 1/3]", three_tenths, third },
    };
    for (const auto& e : expressions) {
      const interval r = textToInterval(std::string(e.s));
      check("textToInterval(expression): the tightest enclosure", is_tightest_enclosure(r, e.lo, e.hi),
            [&] { return std::string("\"") + e.s + "\": " + hex(r); });
    }
    // Bounds in the wrong order: the empty set, as interval(2, 1) is
    check("textToInterval(\"[1/3, 0.3]\"): empty", textToInterval(std::string("[1/3, 0.3]")).is_empty(),
          [&] { return hex(textToInterval(std::string("[1/3, 0.3]"))); });
    const interval two = textToInterval(std::string(".1"), std::string("0.3"));
    check("textToInterval(number, number): the tightest enclosure", is_tightest_enclosure(two, tenth, three_tenths),
          [&] { return hex(two); });
    const interval sum = textToInterval(std::string("0.1+0.2"));
    check("textToInterval(\"0.1+0.2\") encloses 3/10", is_enclosure(sum, three_tenths), [&] { return hex(sum); });
  }

#if GAOL_TESTS_SET_FLUSH
  // Sets the modes that flush the subnormals to zero of bits, the others
  // cleared, for its lifetime, and restores them as it found them afterwards,
  // the rounding direction and the flags being left alone: the bits of the
  // control register of tests/gaol_tests.h, flush-to-zero and
  // denormals-are-zero of MXCSR on x86, FZ and FIZ of FPCR on 64-bit ARM, FZ
  // of FPSCR on 32-bit ARM, FZ and FIZ of FPCR with the NEON intervals of
  // Visual C++, and FZ through _controlfp_s() with its FPU intervals for
  // 64-bit ARM (GAOL v5)
  class Flushing
  {
    public:

      explicit Flushing(unsigned int bits)
        : saved_(flush_bits())
      {
        set_flush_bits(bits);
      }

      ~Flushing()
      {
        set_flush_bits(saved_);
      }

    private:

      const unsigned int saved_;
  };

  // The modes the processor honours, alone and together (flush_modes() of
  // tests/gaol_tests.h, which names the others on the standard output, once)
  const std::vector<FlushMode>& honoured_modes()
  {
    static const std::vector<FlushMode> modes = flush_modes();
    return modes;
  }

  // Whether the modes of bits make the operations and the comparisons read a
  // subnormal as 0, as denormals-are-zero on x86, and FZ and FIZ on ARM do
  // (flush-to-zero alone flushes the results): the least positive double is
  // then not above 0. The result of the comparison is written to volatile
  // memory before the modes are restored: GCC and Clang do not model the
  // control register, and made the comparison after the destructor of
  // Flushing otherwise, where the modes are not set anymore.
  bool reads_subnormals_as_zero(unsigned int bits)
  {
    volatile double least = denorm_min;
    volatile bool not_above_zero;
    {
      Flushing flushing(bits);
      not_above_zero = !(least > 0.0);
    }
    return not_above_zero;
  }

  // The modes the processor honours that read a subnormal as 0
  std::vector<FlushMode> zero_reading_modes()
  {
    std::vector<FlushMode> modes;
    for (const FlushMode& m : honoured_modes()) {
      if (reads_subnormals_as_zero(m.bits)) {
        modes.push_back(m);
      }
    }
    return modes;
  }
#endif

#if GAOL_TESTS_FLUSH
  // Whether the sum 2^-1060 + 0, by which GAOL checks the modes before it
  // writes, is 0 under the modes of bits: GAOL clears them only where it sees
  // them there, and an emulator could honour them in the comparisons and not
  // in the additions (GAOL v5). The sum goes to volatile memory, as the
  // comparison above.
  bool check_sees(unsigned int bits)
  {
    volatile double subnormal = 8.0947715414629834e-320, zero = 0.0;
    volatile double sum;
    {
      Flushing flushing(bits);
      sum = subnormal + zero;
    }
    return sum == 0.0;
  }
#endif

  /*
    Numbers read with flush-to-zero and denormals-are-zero set (GAOL v5), as a
    program linked with -Ofast has them (crtfastmath.o), or which loads code
    that has them set. The reader compared each number with the doubles around
    it, taken as doubles, and with denormals-are-zero a subnormal is 0 in the
    comparisons and for std::frexp(): 1e-310 was above every subnormal, and
    read as [0x0.fffffffffffffp-1022, 0x1p-1022], the interval from the
    greatest subnormal to the least normal double, which does not enclose it,
    and 0 was equal to every subnormal, and read as the greatest one. The mode
    is set for the reading only, the exact arithmetic of the checks reading
    doubles as doubles too. Each mode the processor honours is set, alone and
    with the others: flush-to-zero and denormals-are-zero on x86, and on ARM,
    with GCC and Clang, FZ, which crtfastmath.o sets on ARM Linux, and FIZ
    (64-bit, Armv8.7), which read a subnormal as 0 too, and, with the FPU
    intervals of Visual C++ for 64-bit ARM, FZ set through _controlfp_s(),
    which GAOL does not clear there (GAOL v5: the test ran
    on x86 only). Nothing is
    checked where the tests cannot set the modes, nor with a mode the
    processor does not honour.
  */
  void subnormal_numbers()
  {
#if GAOL_TESTS_SET_FLUSH
    if (honoured_modes().empty()) {
      std::printf("No mode flushing the subnormals to zero is honoured: the reading of numbers with one is not checked\n");
      return;
    }
    // The exact value of the number read, or the exact bounds of the interval
    struct Text { std::string s; Exact lo, hi; };
    const auto number = [](const std::string& s) { return Text{ s, decimal(s), decimal(s) }; };
    // 2^-1075, half the least positive double, which is no double
    Dyadic half_least;
    half_least.sign = 1;
    half_least.m = Natural(1);
    half_least.e = -1075;
    std::vector<Text> texts = {
      number("0"),
      number("0.0"),
      number("1e-400"),                   // Below the least subnormal
      number("2.5e-324"),                 // Between 0 and the least subnormal, 4.94e-324
      number("5e-324"),                   // Between the two least subnormals
      number("1e-320"),
      number("1e-310"),
      number("1e-309"),
      number("2.2250738585072008e-308"),  // Below the greatest subnormal
      number("2.2250738585072011e-308"),  // Between it and the least normal double
      number("2.2250738585072014e-308"),  // Just above the least normal double
      number("1e-300"),
      { "-1e-310", -decimal("1e-310"), -decimal("1e-310") },
      { "[1e-310, 1e-309]", decimal("1e-310"), decimal("1e-309") },
      { "1?e-310", decimal("0.5e-310"), decimal("1.5e-310") },
      // Hexadecimal: the least subnormal, half the least normal double and the
      // greatest subnormal, which are doubles, and a number between the
      // greatest subnormal and the least normal double
      { "0x1p-1074", exact(0x1p-1074), exact(0x1p-1074) },
      { "0x0.8p-1022", exact(0x0.8p-1022), exact(0x0.8p-1022) },
      { "0x0.fffffffffffffp-1022", exact(0x0.fffffffffffffp-1022), exact(0x0.fffffffffffffp-1022) },
      { "0x1.fffffffffffffp-1023", exact(dyadic(0x1p-1022) - half_least), exact(dyadic(0x1p-1022) - half_least) },
    };
    // Subnormals and the least normal doubles, written with 17 digits, and
    // their exact decimal expansions, whose reading gives them back
    Random random;
    for (int i = 0; i < 100; ++i) {
      const double x = random.positive(-1023, -1023), y = random.positive(-1023, -1021);
      for (double d : { x, y }) {
        texts.push_back(number(format("%.16e", d)));
        texts.push_back(number(format("%.1100f", d)));
      }
    }
    for (const FlushMode& mode : honoured_modes()) {
      const std::string name = "textToInterval(number) with " + mode.name + ": the tightest enclosure";
      for (const auto& t : texts) {
        const interval r = evaluate(name, [&] { Flushing flushing(mode.bits); return textToInterval(t.s); },
                                    [&] { return t.s.substr(0, 40); });
        check(name, !r.is_empty() && is_tightest_enclosure(r, t.lo, t.hi),
              [&] { return "\"" + t.s.substr(0, 40) + "\": " + hex(r); });
      }
    }
#else
    std::printf("The tests cannot set the modes flushing the subnormals to zero: the reading of numbers with them is not checked\n");
#endif
  }

  /*
    The two bounds of <a, b> have to be the same double, which the reader
    tells by their bits under denormals-are-zero too (GAOL v5): it compared them
    as doubles, which two subnormals are equal as
    under the mode, and read <1e-310, 1e-309> as [1e-310, 1e-309], and
    <0x1p-1074, 0x1p-1073> as [2^-1074, 2^-1073], which it refuses without
    the mode. A refused string is the empty set of
    gaol_ieee1788::textToInterval(), with or without exceptions, and the
    std::invalid_argument of gaol::textToInterval(). With each mode the processor
    honours that reads a subnormal as 0: denormals-are-zero on x86, FZ and FIZ
    on ARM, FZ with the FPU intervals of Visual C++ for 64-bit ARM too (GAOL v5:
    denormals-are-zero alone, on x86).
  */
  void degenerate_subnormals()
  {
#if GAOL_TESTS_SET_FLUSH
    const std::vector<FlushMode> modes = zero_reading_modes();
    if (modes.empty()) {
      std::printf("No mode reading the subnormals as 0 is honoured: <a, b> of subnormals with one is not checked\n");
      return;
    }
    const char *const refused[] = {
      "<1e-310, 1e-309>", "<0x1p-1074, 0x1p-1073>", "<0, 0x1p-1074>", "<-0x1p-1074, 0x1p-1074>",
      "<0x0.fffffffffffffp-1022, 0x1p-1074>",
    };
    const double least = denorm_min;
    const struct { const char *text; interval value; } accepted[] = {
      { "<0x1p-1074, 0x1p-1074>", interval(least) },
      { "<-0x1p-1074, -0x1p-1074>", interval(-least) },
      { "<0x0.fffffffffffffp-1022, 0x0.fffffffffffffp-1022>", interval(0x0.fffffffffffffp-1022) },
      { "<-0, 0>", interval(-0.0, 0.0) },
    };
    for (const FlushMode& mode : modes) {
      for (const char *t : refused) {
        interval read;
#if GAOL_EXCEPTIONS_ENABLED
        bool threw = false;
#endif
        {
          Flushing flushing(mode.bits);
          read = gaol_ieee1788::textToInterval(t);
#if GAOL_EXCEPTIONS_ENABLED
          try {
            const interval x = textToInterval(std::string(t));
            (void)x;
          } catch (const std::invalid_argument&) {
            threw = true;
          }
#endif
        }
        check("<a, b> of two subnormals with " + mode.name + ": refused, as without it", read.is_empty(),
              [&] { return std::string(t) + ": " + hex(read); });
#if GAOL_EXCEPTIONS_ENABLED
        check("<a, b> of two subnormals with " + mode.name + ": std::invalid_argument", threw,
              [&] { return std::string(t); });
#endif
      }
      for (const auto& a : accepted) {
        interval read;
        {
          Flushing flushing(mode.bits);
          read = gaol_ieee1788::textToInterval(a.text);
        }
        check("<a, b> of the same subnormal with " + mode.name + ": read", read.set_eq(a.value),
              [&] { return std::string(a.text) + ": " + hex(read); });
      }
    }
#else
    std::printf("The tests cannot set the modes flushing the subnormals to zero: <a, b> of subnormals with them is not checked\n");
#endif
  }

  /*
    Intervals of subnormals written under denormals-are-zero, with the default
    16 digits, and read back once the mode is restored: they have to be read
    as intervals enclosing them (GAOL v5). A subnormal then compares equal to
    0: operator<< compared the bounds as doubles, and wrote [0, 5e-324],
    [5e-324] and [-5e-324, 0] as points, in angles, which the reader refused,
    or, as the literal [a] of a point, [0]. It compares their bits. With each
    mode the processor honours that reads a subnormal as 0, denormals-are-zero
    on x86, FZ and FIZ on ARM, where GAOL sees it (GAOL v5: denormals-are-zero
    alone, on x86). Not with the FPU intervals of
    Visual C++ for 64-bit ARM, where GAOL does not clear the modes, and writes a subnormal bound
    outward: subnormal_output_flush_not_cleared() below checks it there.
    The text has to be the one written without the mode too: operator<<
    clears it before it writes (GAOL v5). It wrote a
    subnormal bound rounded to nearest, [0, 4.940656458412465e-324] for
    [0, 5e-324], below the upper bound, and left it to the C library under
    the mode: the dtoa() of gdtoa, which the printf of FreeBSD and of macOS
    calls, tests the number against 0 first, and writes 0 for every subnormal
    under denormals-are-zero, and the Debug C runtime of Visual C++ reports a
    failed assertion of its own ("unexpected input value; log10 failed",
    cfout.cpp), the logarithm of the subnormal being taken under the mode,
    and then writes 0. This test skipped both, which it now checks.
  */
  void subnormal_output()
  {
#if GAOL_TESTS_FLUSH
    const std::vector<FlushMode> modes = zero_reading_modes();
    if (modes.empty()) {
      std::printf("No mode reading the subnormals as 0 is honoured: the output of subnormals with one is not checked\n");
      return;
    }
    const double least = denorm_min;
    const interval tiny[] = { interval(0.0, least), interval(-least, 0.0), interval(-0.0, least), interval(least),
                              interval(-least), interval(least, 2.0 * least), interval(21.0 * least, 22.0 * least) };
    const interval_format::format_t saved_format = interval::format();
    const std::streamsize saved_precision = interval::precision();
    interval::format(interval_format::bounds);
    interval::precision(16);
    for (const FlushMode& mode : modes) {
      if (!check_sees(mode.bits)) {
        std::printf("%s is honoured by the comparisons, not by the sum that GAOL checks it with: "
                    "the output of subnormals with it is not checked\n", mode.name.c_str());
        continue;
      }
      for (const interval& x : tiny) {
        std::ostringstream os;
        {
          Flushing flushing(mode.bits);
          os << x;
        }
        const std::string s = os.str();
        std::ostringstream plain;
        plain << x;
        check("operator<< of subnormals with " + mode.name + ", as without it", s == plain.str(),
              [&] { return hex(x) + " written " + s + " rather than " + plain.str(); });
        const std::string name = "operator<< of subnormals with " + mode.name + ", read back";
        const interval back = evaluate(name, [&] { return textToInterval(s); }, [&] { return hex(x) + " written " + s; });
        check(name + ": encloses them", back.set_contains(x), [&] { return hex(x) + " written " + s + " read " + hex(back); });
      }
    }
    interval::precision(saved_precision);
    interval::format(saved_format);
#else
    std::printf("GAOL does not clear the modes flushing the subnormals to zero, or the tests cannot set them: "
                "the output of subnormals with them, as without them, is not checked\n");
#endif
  }

  /*
    The FPU intervals of Visual C++ for 64-bit ARM (GAOL_SIMD=OFF), where GAOL
    cannot clear the modes that flush the subnormals to zero: a program that sets FZ itself (_controlfp_s(),
    _DN_FLUSH) has operator<< write a subnormal bound outward, as 2^-1022 away
    from zero and 0 toward it, without the C library, which may write it 0
    under the mode; it was written to nearest, below an upper bound (GAOL v5).
    Read back once the mode is cleared, the text of each
    bound has to be on its side of the bound, and the interval read to
    enclose the one written. The mode is checked first, with a product whose
    subnormal result it flushes.
  */
  void subnormal_output_flush_not_cleared()
  {
#if defined(_MSC_VER) && defined(_M_ARM64) && !GAOL_TESTS_FLUSH
    unsigned int saved = 0, ignored = 0;
    if (_controlfp_s(&saved, 0, 0) != 0) {
      std::printf("_controlfp_s() does not read the control word: the output of subnormals with FZ is not checked\n");
      return;
    }
    volatile double tiny = 1e-300, small = 1e-20;
    volatile double product;
    _controlfp_s(&ignored, _DN_FLUSH, _MCW_DN);
    product = tiny * small;
    _controlfp_s(&ignored, saved & _MCW_DN, _MCW_DN);
    if (product != 0.0) {
      std::printf("FZ, set by _controlfp_s(), is not honoured: the output of subnormals with it is not checked\n");
      return;
    }
    const double least = denorm_min;
    const interval tiny_intervals[] = { interval(0.0, least), interval(-least, 0.0), interval(least),
                                        interval(-least), interval(21.0 * least, 22.0 * least) };
    const std::streamsize saved_precision = interval::precision();
    const interval_format::format_t saved_format = interval::format();
    interval::format(interval_format::bounds);
    interval::precision(16);
    for (const interval& x : tiny_intervals) {
      std::ostringstream os;
      _controlfp_s(&ignored, _DN_FLUSH, _MCW_DN);
      os << x;
      _controlfp_s(&ignored, saved & _MCW_DN, _MCW_DN);
      const std::string s = os.str();
      const std::string name = "operator<< of subnormals with FZ set by the program (Visual C++, ARM64)";
      const auto describe = [&] { return hex(x) + " written " + s; };
      // "[l, r]", or "[a]" for both bounds
      const std::string inside = (s.size() >= 2) ? s.substr(1, s.size() - 2) : s;
      const std::size_t comma = inside.find(", ");
      const std::string lt = inside.substr(0, comma);
      const std::string rt = (comma == std::string::npos) ? lt : inside.substr(comma + 2);
      const interval lo = evaluate(name, [&] { return textToInterval(lt); }, describe);
      const interval hi = evaluate(name, [&] { return textToInterval(rt); }, describe);
      check(name + ": the lower bound written at most it", !lo.is_empty() && lo.right() <= x.left(), describe);
      check(name + ": the upper bound written at least it", !hi.is_empty() && hi.left() >= x.right(), describe);
      const interval back = evaluate(name, [&] { return textToInterval(s); }, describe);
      check(name + ", read back: encloses them", back.set_contains(x), [&] { return describe() + " read " + hex(back); });
    }
    interval::precision(saved_precision);
    interval::format(saved_format);
#else
    std::printf("Not the FPU intervals of Visual C++ for 64-bit ARM: the output of subnormals where GAOL cannot clear FZ is not checked\n");
#endif
  }

  void constants()
  {
    const double pi_below = 0x1.921fb54442d18p+1, pi_above = 0x1.921fb54442d19p+1;
    const struct { const char *name; interval r; double lo, hi; } constants[] = {
      { "interval::pi()", interval::pi(), pi_below, pi_above },
      { "interval::two_pi()", interval::two_pi(), pi_below*2.0, pi_above*2.0 },
      { "interval::half_pi()", interval::half_pi(), pi_below/2.0, pi_above/2.0 },
      { "textToInterval(\"pi\")", textToInterval(std::string("pi")), pi_below, pi_above },
      { "interval::zero()", interval::zero(), 0.0, 0.0 },
      { "interval::one()", interval::one(), 1.0, 1.0 },
      { "interval::minus_one_plus_one()", interval::minus_one_plus_one(), -1.0, 1.0 },
      { "interval::one_plus_infinity()", interval::one_plus_infinity(), 1.0, inf },
      { "interval::universe()", interval::universe(), -inf, inf },
      { "interval::positive()", interval::positive(), 0.0, inf },
      { "interval::negative()", interval::negative(), -inf, 0.0 },
      { "textToInterval(\"[dmax, inf]\")", textToInterval(std::string("[dmax, inf]")), std::numeric_limits<double>::max(), inf },
    };
    for (const auto& c : constants) {
      check(std::string(c.name) + ": the tightest enclosure", c.r.left() == c.lo && c.r.right() == c.hi,
            [&] { return hex(c.r); });
    }
    check("interval::emptyset(): empty", interval::emptyset().is_empty());
  }

  // The constructors: the empty set where their arguments are not an interval,
  // as in IBEX, IEEE 1788-2015 having no interval [+oo, +oo] nor [-oo, -oo]
  void constructors()
  {
    const double nan = std::numeric_limits<double>::quiet_NaN();
    const double largest = std::numeric_limits<double>::max();
    const struct { const char *name; interval r; } empty[] = {
      { "interval(+oo)", interval(inf) },
      { "interval(-oo)", interval(-inf) },
      { "interval(+oo, +oo)", interval(inf, inf) },
      { "interval(-oo, -oo)", interval(-inf, -inf) },
      { "interval(+oo, 1)", interval(inf, 1.) },
      { "interval(1, -oo)", interval(1., -inf) },
      { "interval(2, 1)", interval(2., 1.) },
      { "interval(NaN)", interval(nan) },
      { "interval(NaN, 1)", interval(nan, 1.) },
      { "interval(1, NaN)", interval(1., nan) },
    };
    for (const auto& c : empty) {
      check(std::string(c.name) + ": empty", c.r.is_empty(), [&] { return hex(c.r); });
    }
    interval to_infinity(1., 2.);
    to_infinity = inf;
    check("[x] = +oo: empty", to_infinity.is_empty(), [&] { return hex(to_infinity); });
    interval to_minus_infinity(1., 2.);
    to_minus_infinity = -inf;
    check("[x] = -oo: empty", to_minus_infinity.is_empty(), [&] { return hex(to_minus_infinity); });

    // The intervals with one infinite bound are unchanged
    const struct { const char *name; interval r; double lo, hi; } kept[] = {
      { "interval(-oo, 1)", interval(-inf, 1.), -inf, 1. },
      { "interval(1, +oo)", interval(1., inf), 1., inf },
      { "interval(-oo, +oo)", interval(-inf, inf), -inf, inf },
      { "interval(1)", interval(1.), 1., 1. },
      { "interval(-0., 0.)", interval(-0., 0.), -0., 0. },
      { "interval(-dmax, dmax)", interval(-largest, largest), -largest, largest },
    };
    for (const auto& c : kept) {
      check(std::string(c.name) + ": kept", !c.r.is_empty() && c.r.left() == c.lo && c.r.right() == c.hi,
            [&] { return hex(c.r); });
    }
    check("midpoint([1, +oo])", interval(1., inf).midpoint() == largest);
    check("midpoint([-oo, 1])", interval(-inf, 1.).midpoint() == -largest);

    /* No constructor from one string (GAOL v5): any const char*, nullptr
       included, converted to an interval, and interval(0) was ambiguous */
    static_assert(!std::is_constructible<interval, const char*>::value, "no interval(const char*)");
    static_assert(!std::is_convertible<const char*, interval>::value, "no conversion from const char*");
    static_assert(!std::is_constructible<interval, std::nullptr_t>::value, "no interval(nullptr)");
    static_assert(!std::is_convertible<std::nullptr_t, interval>::value, "no conversion from nullptr");
    const interval zero(0);
    check("interval(0) with an int: [0, 0]", !zero.is_empty() && zero.left() == 0. && zero.right() == 0.,
          [&] { return hex(zero); });

    /* No constructor from two strings either (GAOL v5): textToInterval(sl,
       sr) reads them, and interval(0, 0) is [0] */
    static_assert(!std::is_constructible<interval, const char*, const char*>::value, "no interval(const char*, const char*)");
    const interval zero_zero(0, 0);
    check("interval(0, 0) with ints: [0, 0]", !zero_zero.is_empty() && zero_zero.left() == 0. && zero_zero.right() == 0.,
          [&] { return hex(zero_zero); });
  }

  // The interval literals of IEEE 1788-2015 (9.7, 12.11): GAOL read neither
  // [entire], [ ], the bounds left out, infinity, the hexadecimal numbers nor
  // the uncertain form, and the case of the letters mattered
  void ieee_literals()
  {
    const Exact third = quotient(dyadic(1.0), dyadic(3.0));
    // The examples of Tables 9.4 and 12.1, and others
    const struct { const char *s; Exact lo, hi; } tightest[] = {
      { "[1.e-3, 1.1e-3]", decimal("1.e-3"), decimal("1.1e-3") },
      { "[-0x1.3p-1, 2/3]", exact(-0x1.3p-1), quotient(dyadic(2.0), dyadic(3.0)) },
      { "[3.56]", decimal("3.56"), decimal("3.56") },
      { "3.56?1", decimal("3.55"), decimal("3.57") },
      { "3.56?1e2", decimal("355"), decimal("357") },
      { "3.560?2", decimal("3.558"), decimal("3.562") },
      { "3.56?", decimal("3.555"), decimal("3.565") },
      { "3.560?2u", decimal("3.560"), decimal("3.562") },
      { "-10?", -decimal("10.5"), -decimal("9.5") },
      { "-10?u", -decimal("10.0"), -decimal("9.5") },
      { "-10?12", -decimal("22"), decimal("2") },
      { "0.1?1", decimal("0"), decimal("0.2") },
      { "+.5?D", decimal(".45"), decimal(".5") },
      { "1.?3E-400", -decimal("2e-400"), decimal("4e-400") },
      { "1?e400", decimal("0.5e400"), decimal("1.5e400") },
      { "[0x1.00000000000001p0]", exact(dyadic(1.0) + dyadic(0x1p-56)), exact(dyadic(1.0) + dyadic(0x1p-56)) },
      { "[0X.8P1, 0xAp-1]", exact(1.0), exact(5.0) },
      { "[0x.2P0, 1/3]", exact(0.125), third },
    };
    for (const auto& c : tightest) {
      const interval r = evaluate(std::string("textToInterval(\"") + c.s + "\")", [&] { return textToInterval(std::string(c.s)); },
                                  [] { return std::string(); });
      check("IEEE 1788 literals: the tightest enclosure", !r.is_empty() && is_tightest_enclosure(r, c.lo, c.hi),
            [&] { return std::string("\"") + c.s + "\": " + hex(r); });
    }

    const double largest = std::numeric_limits<double>::max();
    const struct { const char *s; double lo, hi; bool empty; } exactly[] = {
      { "[ ]", 0., 0., true },
      { "[]", 0., 0., true },
      { "[empty]", 0., 0., true },
      { "[ Empty ]", 0., 0., true },
      { "[EMPTY]", 0., 0., true },
      { "[entire]", -inf, inf, false },
      { "[ Entire ]", -inf, inf, false },
      { "[,]", -inf, inf, false },
      { "[1,]", 1., inf, false },
      { "[, 2]", -inf, 2., false },
      { "[0x1.3p-1,]", 0x1.3p-1, inf, false },
      { "[1, inf]", 1., inf, false },
      { "[1,Inf]", 1., inf, false },
      { "[-INFINITY, +infinity]", -inf, inf, false },
      { "[-Inf, 2]", -inf, 2., false },
      { "[1e309, inf]", largest, inf, false },
      { "-10??u", -10., inf, false },
      { "-10??d", -inf, -10., false },
      { "-10??", -inf, inf, false },
      { "[0x1p-1074]", 0x1p-1074, 0x1p-1074, false },
      { "[0x1.fffffffffffffp1023]", largest, largest, false },
      { "[0x1.fffffffffffff8p1023]", largest, inf, false },
      // numsToInterval has no value for a lower bound +oo nor an upper bound
      // -oo (10.5.8): these are the empty set
      { "[inf]", 0., 0., true },
      { "[-inf]", 0., 0., true },
      { "[inf, inf]", 0., 0., true },
      { "[-inf, -inf]", 0., 0., true },
      { "[+inf,]", 0., 0., true },
      { "[, -Infinity]", 0., 0., true },
      { "[2, 1]", 0., 0., true },
      { "[0x2p0, 1/1]", 0., 0., true },
    };
    for (const auto& c : exactly) {
      const interval r = evaluate(std::string("textToInterval(\"") + c.s + "\")", [&] { return textToInterval(std::string(c.s)); },
                                  [] { return std::string(); });
      check("IEEE 1788 literals: exact", c.empty ? r.is_empty() : (!r.is_empty() && r.left() == c.lo && r.right() == c.hi),
            [&] { return std::string("\"") + c.s + "\": " + hex(r); });
    }

    // Not literals of IEEE 1788 (12.11.3): std::invalid_argument
    /* An uncertain number is an interval literal of its own, not a bound:
       [5?1], and the uncertain numbers as bounds in the other forms, which
       the grammar reading every string as an expression accepted (GAOL v5) */
#if GAOL_EXCEPTIONS_ENABLED
    // Without exceptions (configure --disable-exceptions, meson
    // -Denable-exception=false), a text the reader refuses ends the program
    const char *const invalid[] = { "[5?1]", "[1 000 000]", "[ganz]", "[entire!comment]", "5???u", "[1,2,3]", "3.56?1?",
                                    "[5?1, 6]", "[1, 3.56?1]", "[3.56?1,]", "[,3.56?1]", "[- 3.56?1]" };
    for (const char *s : invalid) {
      bool threw = false;
      try {
        const interval x = textToInterval(std::string(s));
        (void)x;
      } catch (std::invalid_argument&) {
        threw = true;
      } catch (...) {
      }
      check("IEEE 1788 literals: std::invalid_argument for what is not one", threw, [&] { return std::string(s); });
    }
#endif

    // Doubles written in hexadecimal, with 13 digits after the point, are read
    // exactly; with a 14th digit 8, half a unit above them, as the tightest
    // interval
    Random random;
    for (int i = 0; i < nb_random_values; ++i) {
      const double x = random(-1000, 1000);
      const std::string s = format("%.13a", x);
      const interval r = textToInterval("[" + s + "]");
      check("textToInterval(\"[hexadecimal double]\"): the double", r.left() == x && r.right() == x,
            [&] { return s + ": " + hex(r); });
      std::string t = s;
      t.insert(t.find_first_of("pP"), "8");
      const Dyadic half_unit = dyadic(std::ldexp(x < 0.0 ? -1.0 : 1.0, std::ilogb(x) - 53));
      const interval u = textToInterval("[" + t + "]");
      check("textToInterval(\"[hexadecimal number]\"): the tightest enclosure",
            is_tightest_enclosure(u, exact(dyadic(x) + half_unit)), [&] { return t + ": " + hex(u); });
    }
  }

  // textToInterval(s), or the empty set with a failure of the check when it throws
  interval read_text(const std::string& s)
  {
    return evaluate("textToInterval(number in base 16, 8 or 2)", [&] { return textToInterval(s); },
                    [&] { return "\"" + s + "\""; });
  }

  /*
    The numbers in base 16, 8 and 2 (GAOL v5): 0x10 is 16, 0xff.8 is 255.5,
    0o17 is 15, 0b101 is 5 and 0b1.1p3 is 12, with an exponent after a p or
    without. Hexadecimal numbers needed the exponent, and no number in octal
    or binary was read: the 0 of 0x10, of 0o17 and of 0b101 was a number, and
    what followed a name that no function has. A number that begins with 0 is
    still decimal, 010 being 10 as IEEE 1788-2015 (9.7.2) has it: octal
    numbers are written 0o10, as in Python, and 010 would have been 8 in C.
  */
  void radix_numbers()
  {
    // Each number is the tightest enclosure of what it writes, which the
    // test computes from its digits: beyond 2^64, beyond 2^1024 and below
    // 2^-1074, with leading zeros, and with the case of the letters changed
    const char *const tightest[] = {
      "0x0", "0x1", "0x10", "0XFF", "0xff.8", "0x.8", "0x1.", "0x1.8", "0x1p-3", "0x1.8p1", "0xAbC.dEfP-2", "0x00000010",
      "0x20000000000001", "0xFFFFFFFFFFFFFFFF", "0x1FFFFFFFFFFFFFFFF", "0xFFFFFFFFFFFFFFFFF",
      "0x123456789abcdef0123456789abcdef", "0x1.00000000000008", "0x1.00000000000007ffffff", "0x1.000000000000080001",
      "0x1p1023", "0x1p1024", "0x1p-1075", "0x1p100000", "0x1p-100000", "0x0.0000000000001p-1022",
      "0o0", "0o7", "0o17", "0O777", "0o7.4", "0o.4", "0o17.", "0o17p2", "0O1P-3", "0o00000017", "0o1.7p3",
      "0o1p-1074", "0o1p-1075", "0o7p-1076", "0o1p1023", "0o1p1024", "0o1p100000", "0o1p-100000",
      "0b0", "0b1", "0b101", "0B11", "0b1.1", "0b.1", "0b101.", "0b101p2", "0B1P-3", "0b00000101", "0b1.1p3",
      "0b1p-1074", "0b1p-1075", "0b11p-1076", "0b1p1023", "0b1p1024", "0b1p100000", "0b1p-100000",
    };
    // Around 2^53, 2^65 and 1, where a double is a unit of the last place
    // apart: 2^65 - 1, 2^53 + 1, 1 + 2^-52 (the next double after 1), 1 + 2^-53
    // (half way to it), and just above and below that
    const std::string around[] = {
      "0b" + std::string(65, '1'), "0b1" + std::string(52, '0') + "1", "0b1." + std::string(51, '0') + "1",
      "0b1." + std::string(52, '0') + "1", "0b1." + std::string(52, '0') + "11", "0b1." + std::string(52, '0') + "01",
      "0b" + std::string(53, '1'), "0b" + std::string(54, '1'),
      "0o" + std::string(22, '7'), "0o2" + std::string(17, '0') + "1", "0o1." + std::string(17, '0') + "1",
      "0o1." + std::string(17, '0') + "4", "0o1." + std::string(17, '0') + "3" + std::string(40, '7'),
    };
    const auto expect_radix_number = [](const std::string& s) {
      const interval r = read_text(s);
      check("textToInterval(number in base 16, 8 or 2): the tightest enclosure", !r.is_empty() && is_tightest_enclosure(r, radix_number(s)),
            [&] { return "\"" + s + "\": " + hex(r); });
    };
    for (const char *s : tightest) {
      expect_radix_number(s);
    }
    for (const std::string& s : around) {
      expect_radix_number(s);
    }

    // Values known apart from the test, so that it does not repeat a mistake
    // of its own: the doubles themselves
    const struct { const char *s; double x; } exactly[] = {
      { "0x10", 16. }, { "0xA", 10. }, { "0xa0", 160. }, { "0xff.8", 255.5 }, { "0x.8", 0.5 }, { "0x1.8", 1.5 },
      { "0x1p3", 8. }, { "0xFFFFFFFFFFFFF800", 0x1.fffffffffffffp63 },
      { "0o17", 15. }, { "0O777", 511. }, { "0o7.4", 7.5 }, { "0o.1", 0.125 }, { "0o10p-3", 1. }, { "0o0", 0. },
      { "0o1p-1074", 0x1p-1074 }, { "0o400000000000000000", 0x1p53 },
      { "0b101", 5. }, { "0b1.1", 1.5 }, { "0b101p2", 20. }, { "0b.01", 0.25 }, { "0b1p-1074", 0x1p-1074 },
      { "0b1.0000000000000000000000000000000000000000000000000001", 0x1.0000000000001p0 },
      // Decimal, as before: a leading 0 does not make an octal number
      { "010", 10. }, { "0010.5", 10.5 }, { "007", 7. },
    };
    for (const auto& c : exactly) {
      const interval r = read_text(c.s);
      check("textToInterval(number in base 16, 8 or 2): the double", !r.is_empty() && r.left() == c.x && r.right() == c.x,
            [&] { return std::string("\"") + c.s + "\": " + hex(r); });
    }

    // In intervals and in expressions, wherever a number may stand
    const struct { const char *s; double lo, hi; } composed[] = {
      { "[0x10]", 16., 16. }, { "[0b11, 0x10]", 3., 16. }, { "[-0x1.8, 0b10]", -1.5, 2. }, { "[0b1,]", 1., inf },
      { "[0o10, 0x10]", 8., 16. }, { "0o17 + 0x1 + 0b1", 17., 17. }, { "0x10 + 0b101", 21., 21. }, { "-0x10", -16., -16. }, { "0x10/0b100", 4., 4. }, { "0b11*[0x1, 0b10]", 3., 6. },
      { "[007, 010]", 7., 10. },
    };
    for (const auto& c : composed) {
      const interval r = read_text(c.s);
      check("textToInterval(numbers in base 16, 8 or 2, in an interval or an expression)",
            !r.is_empty() && r.left() == c.lo && r.right() == c.hi, [&] { return std::string("\"") + c.s + "\": " + hex(r); });
    }
    const interval hexa_ieee = evaluate("gaol_ieee1788::textToInterval(number in base 16, 8 or 2)",
                                        [] { return gaol_ieee1788::textToInterval("[0o20, 0b101p2]"); }, [] { return "[0o20, 0b101p2]"; });
    check("gaol_ieee1788::textToInterval reads them too", !hexa_ieee.is_empty() && hexa_ieee.left() == 16. && hexa_ieee.right() == 20.,
          [&] { return hex(hexa_ieee); });

#if GAOL_EXCEPTIONS_ENABLED
    // Without exceptions, a text the reader refuses ends the program
    const char *const invalid[] = { "0x", "0b", "0b2", "0b12", "0b1.1.1", "0x1g", "0xg", "0b1p", "0b1p+", "0x1p", "0x1.p", "[0x10 0x10]",
                                    "0x1 0x1", "0b1?1", "0b-1", "0x 10", "0b 101", "0o", "0o8", "0o78", "0o1p", "0o1.1.1", "0o 17", "0o-1" };
    for (const char *s : invalid) {
      bool threw = false;
      try {
        const interval x = textToInterval(std::string(s));
        (void)x;
      } catch (std::invalid_argument&) {
        threw = true;
      } catch (...) {
      }
      check("textToInterval(number in base 16, 8 or 2): std::invalid_argument for what is not one", threw, [&] { return std::string(s); });
    }
#endif

    // Random integers, written in hexadecimal, octal and binary, are read as
    // the tightest enclosures of the same number, and so are long ones
    Random random;
    for (int i = 0; i < nb_random_values; ++i) {
      const std::uint64_t n = random.bits() >> random.integer(0, 63);
      char hexa[32], octa[32];
      std::snprintf(hexa, sizeof hexa, "0x%llx", static_cast<unsigned long long>(n));
      std::snprintf(octa, sizeof octa, "0o%llo", static_cast<unsigned long long>(n));
      std::string bin = "0b";
      for (int b = 63; b >= 0; --b) {
        bin += ((n >> b) & 1u) ? '1' : '0';
      }
      Dyadic d;
      d.sign = (n == 0) ? 0 : 1;
      d.m = Natural(n);
      for (const std::string& s : { std::string(hexa), std::string(octa), bin }) {
        const interval r = read_text(s);
        check("textToInterval(integer in base 16, 8 or 2): the tightest enclosure", is_tightest_enclosure(r, exact(d)),
              [&] { return s + ": " + hex(r); });
      }
      const int base_kind = i % 3; // 0: hexadecimal, 1: octal, 2: binary
      std::string longer = (base_kind == 0) ? "0x" : ((base_kind == 1) ? "0o" : "0b");
      const int digits = random.integer(1, 300);
      for (int j = 0; j < digits; ++j) {
        longer += "0123456789abcdef"[random.integer(0, (base_kind == 0) ? 15 : ((base_kind == 1) ? 7 : 1))];
      }
      if (random.integer(0, 1) == 1) {
        longer += "p" + std::to_string(random.integer(-1200, 1200));
      }
      const interval r = read_text(longer);
      check("textToInterval(long number in base 16, 8 or 2): the tightest enclosure", is_tightest_enclosure(r, radix_number(longer)),
            [&] { return longer + ": " + hex(r); });
    }
  }

  // The hexadecimal output gives the bits of the bounds
  // Expressions read again and again, and expressions GAOL cannot compute or
  // read: GAOL's parser did not free their nodes, which LeakSanitizer reports
  // in the tests built with it, and the null node it gives nth_root() and
  // pow() for an exponent it cannot use was deleted with the expression
  void expressions()
  {
    const char *const valid[] = { "sin(1)+cos(2)*2", "[-(1+2), exp(1)/3]", "(pi+1)*(pi-1)", "-[1,2]/tan(1)",
                                  "pow(2, 3)+pow(2, -2)+pow(2, 0)+pow(2, 0.5)", "nth_root(8, 3)+sqrt(4)",
                                  "[cosh(1), sinh(2)+tanh(1)]", "<1+1, 2>", "[1,]+[,2]", "[-inf, log(2)]",
                                  "1+pow(2, atan2(1,1))", "(1+2)*pow(1+2, atan2(1,1)+1)-3" };
    for (const char *s : valid) {
      const interval first = textToInterval(std::string(s));
      bool same = true;
      for (int i = 0; i < 100; ++i) {
        const interval r = textToInterval(std::string(s));
        same = same && r.left() == first.left() && r.right() == first.right();
      }
      check("textToInterval(expression) read again: the same interval", same, [&] { return std::string(s); });
    }
#if GAOL_EXCEPTIONS_ENABLED
    // Without exceptions, a text the reader refuses ends the program
    const char *const invalid[] = { "nth_root(8, 1.5)", "nth_root(8, 1.5)+1", "[nth_root(8, 1.5), 2]",
                                    "sin(1)+", "[sin(1), cos(", "(1+2", "[1, 2*(3+4]", "pow(2, 1)+*3",
                                    "<1, 2>", "exp(1) exp(2)", "nth_root([1,2], 1.5)",
                                    "[1+nth_root(8, atan2(1,1)), 2]", "atan2(1)", "atan2(1, 2, 3)" };
    for (int i = 0; i < 10; ++i) {
      for (const char *s : invalid) {
        bool threw = false;
        try {
          const interval x = textToInterval(std::string(s));
          (void)x;
        } catch (...) {
          threw = true;
        }
        check("textToInterval(expression) not computed: an exception", threw, [&] { return std::string(s); });
      }
    }
#endif
    // atan2(y, x) in expressions: 4 atan2(1, 1) is the tightest enclosure of
    // pi, and atan2(0, 0), which has no value, is empty
    const interval four_angles = textToInterval(std::string("4*atan2(1, 1)")), none = textToInterval(std::string("atan2(0, 0)")),
      cut = textToInterval(std::string("atan2([-1, 1], -1)"));
    check("textToInterval(\"4*atan2(1, 1)\"): the tightest enclosure of pi", four_angles.set_eq(interval::pi()),
          [&] { return hex(four_angles); });
    check("textToInterval(\"atan2(0, 0)\"): empty", none.is_empty(), [&] { return hex(none); });
    check("textToInterval(\"atan2([-1, 1], -1)\"): [-pi, pi]", cut.left() == -interval::pi().right()
          && cut.right() == interval::pi().right(), [&] { return hex(cut); });
    const interval r = textToInterval(std::string("1+2"));
    check("textToInterval(expression) after expressions not computed", r.left() == 3.0 && r.right() == 3.0,
          [&] { return hex(r); });
  }

  /*
    The exact text representation of IEEE 1788-2015 (13.4): written in
    hexadecimal and read again, an interval has to give the same bounds, bit
    for bit, which is the recovery requirement of that subclause, but for the
    sign of a zero bound, written 0x0p+0, the zero of 13.4.1 (== does not
    tell -0 from +0). GAOL wrote the sixteen digits of each double instead,
    which is no interval literal and which the parser refused (GAOL v5).
  */
  void hexadecimal_output()
  {
    const interval_format::format_t saved = interval::format();
    interval::format(interval_format::hexa);
    const auto round_trip = [&](const interval& x, const char *what) {
      std::ostringstream s;
      s << x;
      bool same = false;
      try {
        const interval y = textToInterval(s.str());
        same = x.is_empty() ? y.is_empty()
                            : (!y.is_empty() && y.left() == x.left() && y.right() == x.right());
      } catch (...) {
        same = false;
      }
      check("operator<< in hexadecimal, read again: the same bounds", same,
            [&] { return std::string(what) + " " + hex(x) + " written " + s.str(); });
    };
    Random random;
    for (int i = 0; i < nb_random_values; ++i) {
      round_trip(hull(random.any(), random.any()), "random");
    }
    /* The values the form has to write apart, or whose digits it has to keep
       all of: the empty set, the infinite bounds, the signed zeros, the
       subnormals and the largest doubles */
    const double max_double = std::numeric_limits<double>::max();
    const double smallest = denorm_min;
    round_trip(interval::emptyset(), "empty");
    round_trip(interval::universe(), "entire");
    round_trip(interval(1.0, GAOL_INFINITY), "[1, +oo]");
    round_trip(interval(-GAOL_INFINITY, -1.0), "[-oo, -1]");
    round_trip(interval(-0.0, 0.0), "[-0, 0]");
    round_trip(interval(smallest, 4.0 * smallest), "subnormal");
    round_trip(interval(-max_double, max_double), "[-MAX, MAX]");
    round_trip(interval::pi(), "pi");
    // Point intervals, which this format writes [a], as the decimal one does
    round_trip(interval(0.1), "[0.1]");
    round_trip(interval(-1.0 / 3.0), "[-1/3]");
    round_trip(interval(smallest), "[smallest]");
    round_trip(interval(max_double), "[MAX]");
    // The texts themselves: a point interval [a], a point interval of zero
    // [0x0p+0] whatever the signs of its bounds, the set {0}, and a zero bound
    // 0x0p+0 whatever its sign (GAOL v5: [0x1.8p+0, 0x1.8p+0], [-0x0p+0,
    // 0x0p+0] for interval::zero() with the SSE2 intervals, and [-0x0p+0,
    // 0x1p+0] for [-0, 1])
    const struct { interval x; const char *text; } texts[] = {
      { interval(1.5), "[0x1.8p+0]" }, { interval(-0.5), "[-0x1p-1]" }, { interval(smallest), "[0x0.0000000000001p-1022]" },
      { interval(-0.0, 0.0), "[0x0p+0]" }, { interval(-0.0), "[0x0p+0]" }, { interval::zero(), "[0x0p+0]" },
      { interval(0.0), "[0x0p+0]" }, { interval(1.0, 2.0), "[0x1p+0, 0x1p+1]" }, { interval(-0.0, 1.0), "[0x0p+0, 0x1p+0]" },
    };
    for (const auto& t : texts) {
      std::ostringstream s;
      s << t.x;
      check("operator<< in hexadecimal: [a] for a point interval, [0x0p+0] for a zero", s.str() == t.text
            && exact_string(t.x) == t.text, [&] { return hex(t.x) + " written " + s.str() + " rather than " + t.text; });
    }
    interval::format(saved);
  }

  // The exact value of the bound s that operator<< wrote, with its sign
  Exact written(const std::string& s)
  {
    return (s[0] == '-') ? -decimal(s.substr(1)) : decimal(s[0] == '+' ? s.substr(1) : s);
  }

  // The unit of the last digit of the number s that the stream wrote with the
  // flags and the precision given: 10^-precision in the fixed format, and
  // 10^(e - precision) in the scientific one, e being the power of ten of the
  // first digit of s that is not a zero, or 10^(e + 1 - precision) in the
  // general one, which writes that many significant digits
  Exact unit_of(const std::string& s, std::ios_base::fmtflags flags, int precision)
  {
    const std::ios_base::fmtflags floatfield = flags & std::ios_base::floatfield;
    if (floatfield == std::ios_base::fixed) {
      return decimal("1e-" + std::to_string(precision));
    }
    const std::size_t exponent = s.find('e');
    const std::string mantissa = s.substr(0, exponent);
    const std::size_t point = std::min(mantissa.find('.'), mantissa.size()), first = mantissa.find_first_of("123456789");
    long e = (exponent == std::string::npos) ? 0 : std::stol(s.substr(exponent + 1));
    if (first != std::string::npos) {
      e += (first < point) ? static_cast<long>(point - first) - 1 : -static_cast<long>(first - point);
    }
    const long significant = (floatfield == std::ios_base::scientific) ? precision + 1 : std::max(precision, 1);
    return decimal("1e" + std::to_string(e + 1 - significant));
  }

  // The interval [l, r] written by operator<< with the flags and the precision
  // given has to enclose [l, r], whatever the C library does of the rounding
  // direction in its decimal conversions (issue #3), and each bound has to be
  // less than one unit of its last digit away, unit_of()
  void expect_output(const std::string& name, double l, double r, std::ios_base::fmtflags flags, int precision)
  {
    std::ostringstream os;
    os.flags(flags);
    interval::precision(precision);
    os << interval(l, r);
    const std::string s = os.str();
    const std::size_t comma = s.find(", ");
    const auto describe = [&] { return hex(interval(l, r)) + " with the precision " + std::to_string(precision) + " written " + s; };
    // A point interval that the digits write exactly is written [a], a
    // standing for both bounds
    const bool point = (l == r && comma == std::string::npos);
    if (!check(name + ": two bounds, or one for a point", s.size() >= 3 && s[0] == '[' && s[s.size() - 1] == ']'
               && (point || s.size() >= comma + 4), describe)) {
      return;
    }
    const std::string sl = point ? s.substr(1, s.size() - 2) : s.substr(1, comma - 1);
    const std::string sr = point ? sl : s.substr(comma + 2, s.size() - comma - 3);
    const Exact vl = written(sl), vr = written(sr);
    check(name + ": encloses the interval", compare(l, vl) >= 0 && compare(r, vr) <= 0, describe);

    const std::string bounds[2] = { sl, sr };
    const Exact values[2] = { vl, vr };
    const double doubles[2] = { l, r };
    for (int i = 0; i < 2; ++i) {
      const Exact unit = unit_of(bounds[i], flags, precision);
      // In the scientific and general formats, a bound that is not 0 is not
      // written as 0 (the unit of a text of 0 is no relative one): the fixed
      // format has no digit for a bound below its unit
      if ((flags & std::ios_base::floatfield) != std::ios_base::fixed && doubles[i] != 0.0) {
        check(name + ": a bound that is not 0 is not written as 0", values[i].num.sign != 0, describe);
      }
      // vl + unit > l, and vr - unit < r
      const bool tight = (doubles[i] == 0.0) ? compare(0.0, values[i]) == 0
                         : ((i == 0) ? compare(l, vl + unit) < 0 : compare(r, vr + (-unit)) > 0);
      check(name + ": less than one unit of the last digit away", tight, describe);
    }
  }

  /*
    The point interval given, written by operator<< with the flags and the
    precision given, has to be read back by textToInterval(), as an interval
    enclosing it (GAOL v5). GAOL wrote every point interval <a, b>, the text
    of its double rounded downward and upward, which the reader takes for the
    same double only: <0.1, 0.1000000000000001> was refused, and the text of
    interval(0.1) read back as the empty set with textToInterval() of IEEE
    1788-2015. A point interval that the digits write exactly is written [a],
    the literal of the standard for a point, a being the double itself, and is
    read back as the point; the others are written [l, r], neither bound being
    the point, which encloses it. A zero is written [0], the text of +0,
    whatever the signs of its bounds: [-0, 0], which interval::zero() and
    x - x are with the SSE2 intervals, [0, 0] and [-0, -0] are the same set.
    The angles <a, a>, which GAOL v5 wrote for the points written exactly
    before, and which the reader takes, are no literal of the standard.
  */
  void expect_point_output(const interval& point, std::ios_base::fmtflags flags, int precision)
  {
    const std::string name = "operator<< of a point interval";
    const double x = point.left();
    std::ostringstream os;
    os.flags(flags);
    interval::precision(precision);
    os << point;
    const std::string s = os.str();
    const auto describe = [&] { return hex(point) + " with the precision " + std::to_string(precision) + " written " + s; };
    const interval back = evaluate(name + ", read back", [&] { return textToInterval(s); }, describe);
    check(name + ", read back: encloses the point", back.set_contains(point), describe);
    if (!check(name + ": in square brackets", s.size() >= 3 && s[0] == '[' && s[s.size() - 1] == ']', describe)) {
      return;
    }
    const std::size_t comma = s.find(", ");
    if (x == 0.0) {
      check(name + " of zero: [0], without a sign", comma == std::string::npos && s[1] != '-', describe);
    }
    if (comma == std::string::npos) {
      check(name + " written [a]: a is the point", compare(x, written(s.substr(1, s.size() - 2))) == 0, describe);
      check(name + " written [a]: read back as the point", back.left() == x && back.right() == x,
            [&] { return describe() + " read " + hex(back); });
    } else {
      // Two bounds only where the digits cannot write the point, the text of
      // each being then on its side of it
      const Exact vl = written(s.substr(1, comma - 1)), vr = written(s.substr(comma + 2, s.size() - comma - 3));
      check(name + " written [l, r]: neither bound is the point", compare(x, vl) > 0 && compare(x, vr) < 0, describe);
    }
  }

  void decimal_output()
  {
    const interval_format::format_t saved_format = interval::format();
    const std::streamsize saved_precision = interval::precision();
    interval::format(interval_format::bounds);
    const std::ios_base::fmtflags general = std::ios_base::fmtflags(), scientific = std::ios_base::scientific,
      fixed = std::ios_base::fixed, showpoint = std::ios_base::showpoint;
    const int precisions[] = { 1, 2, 4, 6, 15, 16, 17, 20 };

    // Bounds a unit of the last digit from a power of ten, where a digit moved
    // outward changes the number of digits or the exponent, and those of the
    // issue
    const double special[] = {
      2.0/3.0, 123456.789, 0.1, 0.3, 1.0, 10.0, 1e6, 1e-5, 0.5, 9.5, 0.95, 99.5, 999999.5, 999999.7, 1000000.3,
      9.9999995, 0.99999996, 0.000999999997, 0.0001, 0.00010000001, 99999.97, 1e22, 1e23, 9.999999999999999e22,
      0x1.fffffffffffffp-1, 0x1.0000000000001p+0, 0x1.fffffffffffffp+1023, 0x1p-1022, 0x0.0000000000001p-1022,
      123456789012345678.0, 0.001, 0.00099999999999999, 5e-324, 1.5, 2.5, 1e15, 1e16, 1e17, 9999999999999998.0,
    };
    for (double x : special) {
      for (int p : precisions) {
        for (std::ios_base::fmtflags flags : { general, general | showpoint, scientific, fixed }) {
          if (flags == fixed && (std::fabs(x) > 1e30 || std::fabs(x) < 1e-30)) {
            continue; // Hundreds of digits
          }
          expect_output("operator<< in decimal, near powers of ten", x, x, flags, p);
          expect_output("operator<< in decimal, near powers of ten", -x, -x, flags, p);
          expect_output("operator<< in decimal, near powers of ten", -x, x, flags, p);
        }
      }
    }

    // The text of a point interval is read back, and encloses it, whatever the
    // precision: the digits write some of the points exactly (1, 0.5, 1e22,
    // and the doubles with few digits, from the precision that holds them),
    // and not the others (0.1, 1/3, all of them with a precision of 1)
    const std::ios_base::fmtflags point_flags[] = { general, general | showpoint, scientific, fixed,
                                                    general | std::ios_base::showpos,
                                                    scientific | std::ios_base::uppercase };
    for (double x : special) {
      for (int p = 1; p <= 25; ++p) {
        for (std::ios_base::fmtflags flags : point_flags) {
          if (flags == fixed && (std::fabs(x) > 1e30 || std::fabs(x) < 1e-30)) {
            continue; // Hundreds of digits
          }
          expect_point_output(interval(x), flags, p);
          expect_point_output(interval(-x), flags, p);
        }
      }
    }
    const interval zeros[] = { interval(0.0), interval(-0.0), interval(-0.0, 0.0), interval(0.0, -0.0),
                               interval::zero(), interval(1.0) - interval(1.0) };
    for (const interval& z : zeros) {
      for (int p : precisions) {
        for (std::ios_base::fmtflags flags : point_flags) {
          expect_point_output(z, flags, p);
        }
      }
    }
    // With all their digits, the digits write every double: the largest
    // doubles in the fixed format, and the subnormals and the least normal
    // double with 1074 digits after the point, are written [a] and read back
    // as the point itself, where the C++ library writes them exactly (the text
    // of a stream of its own compared with the exact value of the double)
    const double max_double = std::numeric_limits<double>::max(), smallest = denorm_min;
    const struct { double x; std::ios_base::fmtflags flags; int precision; } all_digits[] = {
      { max_double, fixed, 0 }, { -max_double, fixed, 2 }, { max_double, scientific, 308 },
      { smallest, fixed, 1074 }, { -smallest, fixed, 1074 }, { 3.0 * smallest, fixed, 1080 },
      { 0x0.fffffffffffffp-1022, fixed, 1074 }, { 0x1p-1022, fixed, 1074 }, { -0x1p-1022, scientific, 714 },
    };
    for (const auto& a : all_digits) {
      std::ostringstream plain;
      plain.imbue(std::locale::classic());
      plain.flags(a.flags);
      plain.precision(a.precision);
      plain << a.x;
      if (compare(a.x, written(plain.str())) != 0) {
        std::printf("The C++ library does not write %a exactly with %d digits: its text [a] is not checked\n",
                    a.x, a.precision);
        continue;
      }
      expect_point_output(interval(a.x), a.flags, a.precision);
      std::ostringstream os;
      os.flags(a.flags);
      interval::precision(a.precision);
      os << interval(a.x);
      check("operator<< of a point interval with all its digits: [a], a being its double", os.str() == "[" + plain.str() + "]",
            [&] { return hex(interval(a.x)) + " with the precision " + std::to_string(a.precision) + " written " + os.str(); });
    }

    // The forms of the manual: [a] where the digits write the point, and the
    // bounds of any other interval where they do not; the infinities are no
    // points
    interval::precision(16);
    const struct { const char *name; interval x; const char *text; } forms[] = {
      { "interval(4)", interval(4.0), "[4]" },
      { "interval(0.5)", interval(0.5), "[0.5]" },
      { "interval(-1024)", interval(-1024.0), "[-1024]" },
      { "interval::zero()", interval::zero(), "[0]" },
      { "interval(-0.0)", interval(-0.0), "[0]" },
      { "interval(0.0, -0.0)", interval(0.0, -0.0), "[0]" },
      { "interval(+oo)", interval(GAOL_INFINITY), "[empty]" },
      { "interval(-oo)", interval(-GAOL_INFINITY), "[empty]" },
      { "interval(0.1)", interval(0.1), "[0.1, 0.1000000000000001]" },
      { "interval(-0.1)", interval(-0.1), "[-0.1000000000000001, -0.1]" },
      { "the double nearest 1/3", interval(0x1.5555555555555p-2), "[0.3333333333333333, 0.3333333333333334]" },
      { "the double nearest 2/3", interval(0x1.5555555555555p-1), "[0.6666666666666666, 0.6666666666666667]" },
      { "interval(1, 2)", interval(1.0, 2.0), "[1, 2]" },
    };
    for (const auto& f : forms) {
      std::ostringstream os;
      os << f.x;
      check(std::string("operator<< of ") + f.name + ": the form of the manual", os.str() == f.text,
            [&] { return "\"" + os.str() + "\" rather than \"" + f.text + "\""; });
    }
    // The angles that GAOL wrote for a point interval are still read, as the
    // point
    const struct { const char *text; double x; } angles[] = {
      { "<4, 4>", 4.0 }, { "<0.5, 0.5>", 0.5 }, { "<-1024, -1024>", -1024.0 }, { "<-0, 0>", 0.0 }, { "<0, 0>", 0.0 },
      { "<1e+22, 1e+22>", 1e22 },
    };
    for (const auto& a : angles) {
      const std::string name = "textToInterval() of the angles GAOL wrote for a point interval";
      const interval back = evaluate(name, [&] { return textToInterval(std::string(a.text)); }, [&] { return std::string(a.text); });
      check(name + ": the point", back.left() == a.x && back.right() == a.x,
            [&] { return std::string(a.text) + " read " + hex(back); });
    }

    Random random;
    for (int i = 0; i < nb_random_values; ++i) {
      const interval x = hull(random.any(), random.any());
      const double a = random.uniform(-1000.0, 1000.0), b = random.uniform(-1.0, 1.0);
      const interval y = hull(a, b);
      const int p = precisions[i % 8];
      expect_output("operator<< in decimal, general format", x.left(), x.right(), (i % 2 == 0) ? general : general | showpoint, p);
      expect_output("operator<< in decimal, general format", y.left(), y.right(), general, p);
      expect_output("operator<< in decimal, scientific format", x.left(), x.right(), scientific, p);
      expect_output("operator<< in decimal, scientific format", y.left(), y.right(), scientific, p);
      expect_output("operator<< in decimal, fixed format", y.left(), y.right(), fixed, p);
      // What is written is read back as an interval enclosing the one written
      std::ostringstream os;
      interval::precision(p);
      os << y;
      const interval back = textToInterval(os.str());
      check("textToInterval(text written by operator<<): encloses the interval", back.set_contains(y),
            [&] { return hex(y) + " written " + os.str() + " read " + hex(back); });
    }

    // The format writing once the digits both bounds start with, 1.25~[0, 67]
    // being [1.250, 1.2567]: the two numbers it stands for have to enclose
    // the interval too, the right bound keeping its digits when the left one
    // ends with zeros
    interval::format(interval_format::agreeing);
    const auto expect_agreeing = [&](double l, double r, int p) {
      std::ostringstream os;
      interval::precision(p);
      os << interval(l, r);
      const std::string s = os.str();
      const auto describe = [&] { return hex(interval(l, r)) + " with the precision " + std::to_string(p) + " written " + s; };
      const std::size_t tilde = s.find("~[");
      std::string sl = s, sr = s;
      if (s[0] == '[') { // As the format of the bounds, tested above
        return;
      }
      if (tilde != std::string::npos) {
        const std::size_t comma = s.find(", ", tilde);
        if (!check("operator<< with agreeing digits: two bounds", comma != std::string::npos && s[s.size() - 1] == ']'
                   && comma > tilde + 2 && s.size() > comma + 3, describe)) {
          return;
        }
        sl = s.substr(0, tilde) + s.substr(tilde + 2, comma - tilde - 2);
        sr = s.substr(0, tilde) + s.substr(comma + 2, s.size() - comma - 3);
      }
      check("operator<< with agreeing digits: encloses the interval", compare(l, written(sl)) >= 0
            && compare(r, written(sr)) <= 0, describe);
    };
    expect_agreeing(1.25, 1.2567, 5);
    expect_agreeing(100.0, 100.47, 5);
    expect_agreeing(1.2340, 1.2399, 5);
    expect_agreeing(1.5, 1.5078125, 16);
    expect_agreeing(0.1, 0.1, 16);
    expect_agreeing(1.5, 1.5, 6);
    expect_agreeing(150000000.0, 150000010.0, 4);
    expect_agreeing(1e-5, 2e-5, 5);
    expect_agreeing(-1.2567, -1.25, 5);
    expect_agreeing(-100.47, -100.0, 5);
    for (int i = 0; i < nb_random_values; ++i) {
      const double a = random.positive(-30, 30), w = std::ldexp(random.uniform(0.0, 1.0), -(i % 40));
      if (i % 2 == 0) {
        expect_agreeing(a, a*(1.0 + w), precisions[i % 8]);
      } else {
        expect_agreeing(-a*(1.0 + w), -a, precisions[i % 8]);
      }
    }
    /* The digits are shared between two bounds finite, not 0 and of the same
       sign, written with as many digits before the point and the same
       exponent, that share their first digit that is not 0; the other
       intervals are written as the format of the bounds writes them (GAOL v5:
       the test r > 10 l wrote [1, 10] 1~[., 0.], the 1 of 10 taken for the 1
       of 1, [1, 2] ~[1., 2.], interval::zero() ~[-0., 0.] with the SSE2
       intervals, and every interval with a negative bound with its bounds) */
    const struct { interval x; int precision; const char *text; } agreeing[] = {
      { interval(1.0, 10.0), 16, "[1, 10]" }, { interval(1.0, 2.0), 16, "[1, 2]" }, { interval(-2.0, -1.0), 16, "[-2, -1]" },
      { interval::zero(), 16, "[0]" }, { interval(-0.0), 16, "[0]" }, { interval(0.0, 1.0), 16, "[0, 1]" },
      { interval(-1.0, 1.0), 16, "[-1, 1]" }, { interval(1.0, GAOL_INFINITY), 16, "[1, inf]" },
      { interval(1.25, 1.2567), 5, "1.25~[0, 67]" }, { interval(-1.2567, -1.25), 5, "-1.25~[67, 0]" },
      { interval(-4.0), 16, "-4.000000000000000" }, { interval(4.0), 16, "4.000000000000000" },
      { interval(-0.1), 16, "-0.100000000000000~[1, 0]" }, { interval(9.5, 10.5), 3, "[9.5, 10.5]" },
    };
    for (const auto& a : agreeing) {
      std::ostringstream os;
      interval::precision(a.precision);
      os << a.x;
      check("operator<< with agreeing digits only where the bounds line up, as the format of the bounds otherwise",
            os.str() == a.text, [&] { return hex(a.x) + " written " + os.str() + " rather than " + a.text; });
    }
    interval::precision(saved_precision);
    interval::format(saved_format);
  }

  /*
    operator<< leaves the stream as it found it, the text written apart, and
    std::setw and the adjustment of the stream apply to the whole interval
    (GAOL v5): it set the precision of the stream to interval::precision() for
    good, the doubles written afterwards getting 16 digits, and wrote the '['
    apart, which std::setw padded alone.
  */
  void stream_output()
  {
    const interval_format::format_t saved_format = interval::format();
    const std::streamsize saved_precision = interval::precision();
    interval::format(interval_format::bounds);
    interval::precision(16);
    {
      std::ostringstream os;
      os.precision(3);
      os << interval(1.0, 2.0);
      check("operator<< leaves the precision of the stream", os.precision() == 3,
            [&] { return "the precision is " + std::to_string(os.precision()); });
    }
    const auto expect_text = [](const std::string& name, const std::string& got, const std::string& expected) {
      check(name, got == expected, [&] { return "\"" + got + "\" rather than \"" + expected + "\""; });
    };
    {
      std::ostringstream os;
      os << '|' << std::setw(8) << interval(1.0, 2.0) << '|' << interval(3.0, 4.0) << '|';
      expect_text("operator<< pads the whole interval to std::setw, once", os.str(), "|  [1, 2]|[3, 4]|");
    }
    {
      std::ostringstream os;
      os << '|' << std::left << std::setfill('.') << std::setw(8) << interval(1.0, 2.0) << '|';
      expect_text("operator<< pads the whole interval to std::setw, adjusted to the left", os.str(), "|[1, 2]..|");
    }
    interval::precision(saved_precision);
    interval::format(saved_format);
  }

  // A locale of C++ whose decimal point is a colon and whose digits are grouped by three: a stream that
  // has it writes 617 900:875
  struct grouping_punct : std::numpunct<char>
  {
    char do_decimal_point() const override { return ':'; }
    char do_thousands_sep() const override { return ' '; }
    std::string do_grouping() const override { return "\3"; }
  };

  // A locale of C++ whose decimal point is a comma, which needs no locale installed: a stream that has it
  // writes 0,5
  struct comma_punct : std::numpunct<char>
  {
    char do_decimal_point() const override { return ','; }
  };

  /*
    operator<< under the settings of the stream (GAOL v5): the flags showpoint,
    showpos, uppercase, fixed and scientific, the fill and the adjustment, and
    the locale. The text of an interval used to be written in a stream of its
    own, and is now made in a character string, which is much faster: the
    expected texts are those the stream gave, but for std::internal. It padded
    the text before its digits as std::right does, where GAOL 4 put the fill
    after the sign of the midpoint written by the width and center formats, and
    does again, for the whole text: "-1.5" in a width of 8 is "-****1.5", and
    the bounds, which start with '[', are padded before it, and the fill goes
    after the 0x of the hexadecimal floating-point format. The fixed format
    writes an infinity in lower case, as the conversion %f of the standard
    does (a stream of libc++, which uses %F, wrote INF). The bounds are written in the C locale whatever the locale of the
    stream, with a decimal point and no grouping, so that the reader reads
    them back (GAOL v5: "[1234:5, 1234567:25]" under this locale, and a
    decimal comma, which the reader takes for the comma between two bounds);
    the midpoint and the radius of the width format with the decimal point
    and the grouping of the locale, both (GAOL v5: the radius was not
    grouped), the radius without a sign under showpos (GAOL v5:
    "+2 (+/- +1)"), and a midpoint 0 as 0 (GAOL v5: -0 for [-2u, u]).
  */
  void stream_settings()
  {
    const interval_format::format_t saved_format = interval::format();
    const std::streamsize saved_precision = interval::precision();
    typedef std::ios_base ios;
    const ios::fmtflags general = ios::fmtflags(), fixed = ios::fixed, scientific = ios::scientific,
      uppercase = ios::uppercase, showpos = ios::showpos, showpoint = ios::showpoint, left = ios::left,
      right = ios::right, internal = ios::internal;
    const double infinity = std::numeric_limits<double>::infinity();
    const interval_format::format_t bounds = interval_format::bounds, width = interval_format::width,
      center = interval_format::center, agreeing = interval_format::agreeing;
    const interval halves(0.5, 2.5), from_zero(0.0, infinity), to_zero(-infinity, 0.0), negative(-2.0, -1.0),
      one_two(1.0, 2.0), one_one_and_half(1.0, 1.5), large(1234.5, 1234567.25), close(1.25, 1.2567);
    const struct {
      interval x;
      interval_format::format_t format;
      int precision;
      ios::fmtflags flags;
      int width;
      char fill;
      int locale; // 0: the C locale, 1: grouping_punct, 2: comma_punct
      const char *expected;
    } cases[] = {
      { halves, bounds, 0, general, 0, ' ', 0, "[0.5, 3]" },
      { halves, bounds, 0, fixed, 0, ' ', 0, "[0, 3]" },
      { halves, bounds, 0, fixed | showpoint, 0, ' ', 0, "[0., 3.]" },
      { halves, bounds, 1, scientific | uppercase, 0, ' ', 0, "[5.0E-01, 2.5E+00]" },
      { halves, bounds, 3, fixed | showpos, 0, ' ', 0, "[+0.500, +2.500]" },
      { from_zero, bounds, 2, fixed | uppercase, 0, ' ', 0, "[0.00, inf]" },
      { from_zero, bounds, 2, scientific | uppercase, 0, ' ', 0, "[0.00E+00, INF]" },
      { to_zero, bounds, 3, showpos, 0, ' ', 0, "[-inf, +0]" },
      { interval(-0.0, 0.0), bounds, 3, showpoint, 0, ' ', 0, "[0.00]" },
      { large, bounds, 16, general, 0, ' ', 1, "[1234.5, 1234567.25]" },
      { large, center, 16, general, 0, ' ', 1, "617 900:875" },
      { large, width, 3, general, 0, ' ', 1, "6:18e+05 (+/- 6:17e+05)" },
      { one_two, center, 5, showpos, 0, ' ', 0, "+1.5" },
      { one_two, width, 16, general, 0, ' ', 0, "1.5 (+/- 0.5)" },
      { one_one_and_half, width, 3, scientific | uppercase, 0, ' ', 0, "1.250E+00 (+/- 2.500E-01)" },
      { close, agreeing, 5, general, 0, ' ', 0, "1.25~[0, 67]" },
      { close, agreeing, 5, internal, 16, '.', 0, "....1.25~[0, 67]" },
      { negative, center, 16, right, 8, '*', 0, "****-1.5" },
      { negative, center, 16, left, 8, '*', 0, "-1.5****" },
      { negative, center, 16, internal, 8, '*', 0, "-****1.5" },
      { negative, bounds, 16, internal, 12, '*', 0, "****[-2, -1]" },
      { one_two, width, 16, showpos | internal, 20, '.', 0, "+......1.5 (+/- 0.5)" },
      { one_two, center, 16, showpos | internal, 6, '0', 0, "+001.5" },
      { interval(3.0), center, 16, showpos | internal, 10, ' ', 0, "+        3" },
      { interval::emptyset(), center, 16, showpos | internal, 10, '*', 0, "***[empty]" },
      { large, width, 16, general, 0, ' ', 1, "617 900:875 (+/- 616 666:375)" },
      { one_two, width, 16, showpos, 0, ' ', 0, "+1.5 (+/- 0.5)" },
      { interval(-std::ldexp(1.0, -1073), std::ldexp(1.0, -1074)), width, 16, general, 0, ' ', 0,
        "0 (+/- 9.881312916824931e-324)" },
      { interval(-2.5), bounds, 16, general, 0, ' ', 2, "[-2.5]" },
      { interval(0.25, 0.5), bounds, 16, general, 0, ' ', 2, "[0.25, 0.5]" },
      { interval(0.0), bounds, 0, fixed | showpoint, 0, ' ', 2, "[0.]" },
      { interval(0.1, 0.3), width, 16, general, 0, ' ', 2, "0,2 (+/- 0,1000000000000001)" },
      { interval(0.1, 0.3), center, 3, general, 0, ' ', 2, "0,2" },
    };
    for (const auto& c : cases) {
      std::ostringstream os;
      if (c.locale == 1) {
        os.imbue(std::locale(std::locale::classic(), new grouping_punct));
      } else if (c.locale == 2) {
        os.imbue(std::locale(std::locale::classic(), new comma_punct));
      }
      os.flags(c.flags);
      os.fill(c.fill);
      interval::precision(c.precision);
      interval::format(c.format);
      os << '|' << std::setw(c.width) << c.x << '|';
      const std::string expected = std::string("|") + c.expected + "|";
      check("operator<< under the flags, the fill and the locale of the stream", os.str() == expected,
            [&] { return "\"" + os.str() + "\" rather than \"" + expected + "\""; });
      check("operator<< leaves the flags, the fill and the precision of the stream, and its width 0",
            os.flags() == c.flags && os.fill() == c.fill && os.precision() == 6 && os.width() == 0,
            [&] { return std::string("\"") + c.expected + "\""; });
    }
    // std::internal after the 0x of the hexadecimal floating-point format of
    // the stream, whose digits the C++ library writes (they differ between
    // libraries): the text expected is that of the library, the fill after 0x
    interval::format(center);
    interval::precision(6);
    for (const double c : { 1.5, -1.5 }) {
      std::ostringstream library;
      library << std::hexfloat << c;
      const std::string digits = library.str();
      const std::size_t at = digits.find("0x") + 2;
      std::ostringstream os;
      os.flags(fixed | scientific | internal);
      os.fill('*');
      os << std::setw(static_cast<int>(digits.size()) + 4) << interval(c);
      const std::string expected = digits.substr(0, at) + "****" + digits.substr(at);
      check("operator<< under std::internal: the fill after the 0x of the hexadecimal format of the stream",
            os.str() == expected, [&] { return "\"" + os.str() + "\" rather than \"" + expected + "\""; });
    }
    interval::precision(saved_precision);
    interval::format(saved_format);
  }

  // A locale of C++ whose digits are grouped by one or two, as unm_US of the C library of GNU groups them by two
  struct short_groups_punct : std::numpunct<char>
  {
    explicit short_groups_punct(char size) : groups(1, size) {}
    char do_thousands_sep() const override { return '.'; }
    std::string do_grouping() const override { return groups; }
    std::string groups;
  };

  /*
    The texts of the intervals under a global locale that groups the digits,
    set by the program: those of the C locale (GAOL v5). The exponent that the
    rounding outward of a bound writes again, 9.99e-300 below 1e-299, was
    written by a stream, which had the global locale: "3.00" for 300 by groups
    of two, and "3.0.0" by groups of one, and what the reader made of it did not
    contain the interval.
  */
  void grouping_global_locale()
  {
    const interval_format::format_t saved_format = interval::format();
    const std::streamsize saved_precision = interval::precision();
    interval::format(interval_format::bounds);
    std::vector<interval> values;
    for (int e = -323; e <= 308; e += (e < -290 || (e > -12 && e < 12) || e > 290) ? 1 : 13) {
      const interval power = textToInterval("1e" + std::to_string(e));
      values.push_back(power);
      values.push_back(-power);
      values.push_back(interval(power.left(), std::numeric_limits<double>::max()));
      values.push_back(power * interval(0.99999, 1.00001));
    }
    // The precisions and the flags of the texts, then the exact ones and those of gaol_ieee1788
    const std::ios_base::fmtflags flags[] = { std::ios_base::fmtflags(), std::ios_base::scientific, std::ios_base::fixed };
    const auto texts = [&] {
      std::vector<std::string> all;
      for (const interval& x : values) {
        for (const int precision : { 1, 2, 5, 16, 17, 25 }) {
          for (const std::ios_base::fmtflags f : flags) {
            if (f == std::ios_base::fixed && x.right() > 1e10) {
              continue; // hundreds of digits, and no exponent
            }
            interval::precision(precision);
            std::ostringstream os;
            os.imbue(std::locale::classic());
            os.flags(f);
            os << x;
            all.push_back(os.str());
          }
        }
        all.push_back(exact_string(x));
        all.push_back(gaol_ieee1788::intervalToText(x));
      }
      return all;
    };
    const std::vector<std::string> expected = texts();
    for (const char size : { '\1', '\2' }) {
      const std::locale before = std::locale::global(std::locale(std::locale::classic(), new short_groups_punct(size)));
      const std::vector<std::string> got = texts();
      std::ostringstream grouped;
      grouped << 300;
      std::locale::global(before);
      check("the test groups the digits of a stream by the global locale", grouped.str() == (size == '\1' ? "3.0.0" : "3.00"),
            [&] { return grouped.str(); });
      for (std::size_t i = 0; i < expected.size(); ++i) {
        check("the text of an interval under a global locale that groups the digits by one or two", got[i] == expected[i],
              [&] { return "\"" + got[i] + "\" rather than \"" + expected[i] + "\""; });
      }
    }
    interval::precision(saved_precision);
    interval::format(saved_format);
  }

  // What while (in >> x) reads from text, and how it ends
  struct loop_result
  {
    std::vector<interval> read;   // The intervals, in the order they were read
    std::string ended;            // The exception that ended the loop, if any
    bool fail = false, eof = false;   // The state of the stream at the end
  };

  std::string ended_by(const std::exception_ptr& e)
  {
    if (!e) {
      return "no exception";
    }
    try {
      std::rethrow_exception(e);
#if GAOL_EXCEPTIONS_ENABLED
    } catch (const std::invalid_argument&) {
      return "std::invalid_argument";
#endif
    } catch (const std::ios_base::failure&) {
      return "std::ios_base::failure";
    } catch (...) {
      return "another exception";
    }
  }

  // while (in >> x) over text, on a stream that throws on the bits of mask,
  // and that skips the blanks unless noskipws
  loop_result read_intervals(const std::string& text, std::ios_base::iostate mask = std::ios_base::goodbit,
                             bool noskipws = false)
  {
    std::istringstream in(text);
    if (noskipws) {
      in >> std::noskipws;
    }
    in.exceptions(mask);
    loop_result r;
    std::exception_ptr e;
    try {
      interval x;
      while (in >> x) {
        r.read.push_back(x);
      }
    } catch (...) {
      e = std::current_exception();
    }
    r.ended = ended_by(e);
    r.fail = in.fail();
    r.eof = in.eof();
    return r;
  }

  // The same over doubles, the model of what a stream does at the end of its input
  loop_result read_doubles(const std::string& text, std::ios_base::iostate mask)
  {
    std::istringstream in(text);
    in.exceptions(mask);
    loop_result r;
    std::exception_ptr e;
    try {
      double d;
      while (in >> d) {
        r.read.push_back(interval(d));
      }
    } catch (...) {
      e = std::current_exception();
    }
    r.ended = ended_by(e);
    r.fail = in.fail();
    r.eof = in.eof();
    return r;
  }

  std::string describe(const loop_result& r)
  {
    std::string s = std::to_string(r.read.size()) + " read";
    for (const interval& x : r.read) {
      s += " " + hex(x);
    }
    return s + ", " + r.ended + (r.fail ? ", failbit" : "") + (r.eof ? ", eofbit" : "");
  }

  // r is the intervals [a0, b0], [a1, b1]... in that order (expected holds
  // a0, b0, a1, b1...), and ended with the end of the input: no exception,
  // failbit and eofbit
  bool ended_at_the_end(const loop_result& r, const std::vector<double>& expected)
  {
    if (r.read.size()*2 != expected.size() || r.ended != "no exception" || !r.fail || !r.eof) {
      return false;
    }
    for (std::size_t i = 0; i < r.read.size(); ++i) {
      if (r.read[i].left() != expected[2*i] || r.read[i].right() != expected[2*i + 1]) {
        return false;
      }
    }
    return true;
  }

  // in >> d >> x over text, d and x starting at -1 and [7, 8]
  struct pair_result
  {
    double d = -1.0;
    interval x = interval(7.0, 8.0);
    std::string ended;
    bool fail = false, eof = false;
  };

  pair_result read_number_and_interval(const std::string& text)
  {
    std::istringstream in(text);
    pair_result r;
    std::exception_ptr e;
    try {
      in >> r.d >> r.x;
    } catch (...) {
      e = std::current_exception();
    }
    r.ended = ended_by(e);
    r.fail = in.fail();
    r.eof = in.eof();
    return r;
  }

  std::string describe(const pair_result& r)
  {
    return "d = " + hex(r.d) + ", x = " + hex(r.x) + ", " + r.ended + (r.fail ? ", failbit" : "") +
           (r.eof ? ", eofbit" : "");
  }

  // A stream buffer with a put area, that notes that it was flushed: the
  // stream tied to an input has something to flush
  class flush_noted : public std::streambuf
  {
  public:
    flush_noted()
    {
      setp(area, area + sizeof(area));
    }

    bool flushed = false;

  protected:
    int sync() override
    {
      flushed = true;
      setp(area, area + sizeof(area));
      return 0;
    }

  private:
    char area[64];
  };

  // The text of an input, given one character at a time, that notes whether
  // the buffer of the tied stream was flushed when it was first asked for a
  // character
  class input_noted : public std::streambuf
  {
  public:
    input_noted(const flush_noted& tied_buffer, const std::string& content) : tied(tied_buffer), text(content) {}

    bool asked = false, flushed_before = false;

  protected:
    int_type underflow() override
    {
      if (!asked) {
        asked = true;
        flushed_before = tied.flushed;
      }
      if (next == text.size()) {
        return traits_type::eof();
      }
      current = text[next++];
      setg(&current, &current, &current + 1);
      return traits_type::to_int_type(current);
    }

  private:
    const flush_noted& tied;
    std::string text;
    std::size_t next = 0;
    char current = 0;
  };

  /*
    The width and center formats write the midpoint c and the radius w of
    IEEE 1788-2015 (12.12.8), midpoint() and rad(): [c-w, c+w] contains the
    interval, w being the smallest double that makes it so, written rounded
    upward to the digits of the precision, and c rounded to nearest (GAOL
    v5). GAOL wrote (l+r)/2 and (r-l)/2, both rounded to nearest: c and w did
    not contain the interval ([1, 1+2^-52] was "1 (+/- 1.11e-16)", whose
    radius stops short of the upper bound), w was 0 for [0, 5e-324], l+r
    overflowed for [1e308, 1.7e308], written "inf (+/- 3.5e+307)", and the
    point interval 0.1 was written 0.1000000000000001, as the center was
    rounded upward there. The empty set is [empty] in every format, as the
    manual says: these two formats wrote "empty", which is no literal of the
    standard (12.11.3).
  */
  void width_and_center_output()
  {
    const interval_format::format_t saved_format = interval::format();
    const std::streamsize saved_precision = interval::precision();
    const std::ios_base::fmtflags general = std::ios_base::fmtflags(), scientific = std::ios_base::scientific,
      fixed = std::ios_base::fixed, showpoint = std::ios_base::showpoint, showpos = std::ios_base::showpos;
    const int precisions[] = { 1, 2, 4, 6, 15, 16, 17, 20 };
    const double smallest = denorm_min, largest = std::numeric_limits<double>::max();

    const auto is_infinite_text = [](const std::string& s) { return s == "inf" || s == "+inf"; };
    // Whether s is a decimal number, a sign, digits with a point and an exponent, and not inf or nan
    const auto is_decimal_text = [](const std::string& s) {
      std::size_t i = (!s.empty() && (s[0] == '+' || s[0] == '-')) ? 1 : 0, digits = 0;
      for (; i < s.size() && (std::isdigit(static_cast<unsigned char>(s[i])) || s[i] == '.'); ++i) {
        digits += (s[i] != '.') ? 1 : 0;
      }
      if (digits == 0) {
        return false;
      }
      if (i < s.size() && s[i] == 'e') {
        ++i;
        i += (i < s.size() && (s[i] == '+' || s[i] == '-')) ? 1 : 0;
        std::size_t exponent = 0;
        for (; i < s.size() && std::isdigit(static_cast<unsigned char>(s[i])); ++i) {
          ++exponent;
        }
        return exponent > 0 && i == s.size();
      }
      return i == s.size();
    };

    const auto expect_width = [&](const interval& x, std::ios_base::fmtflags flags, int p) {
      const std::string name = "operator<< in the width format";
      const double l = x.left(), r = x.right(), m = x.midpoint(), rad = x.rad();
      const auto write = [&](interval_format::format_t format) {
        std::ostringstream os;
        os.flags(flags);
        interval::precision(p);
        interval::format(format);
        os << x;
        return os.str();
      };
      const std::string s = write(interval_format::width), centered = write(interval_format::center);
      const auto describe = [&] { return hex(x) + " with the precision " + std::to_string(p) + " written " + s; };
      const std::size_t sep = s.find(" (+/- ");
      if (l == r) {
        check(name + " of a point interval: the center alone, as the center format writes it",
              sep == std::string::npos && s == centered, describe);
      } else {
        if (!check(name + ": the center, then the radius", sep != std::string::npos && s[s.size() - 1] == ')', describe)) {
          return;
        }
        const std::string sc = s.substr(0, sep), sw = s.substr(sep + 6, s.size() - sep - 7);
        check("operator<< in the center format: the center of the width format", centered == sc,
              [&] { return describe() + ", and " + centered + " in the center format"; });
        if (!check(name + ": the center is a number", is_decimal_text(sc), describe)) {
          return;
        }
        if (std::isinf(rad)) {
          check(name + " of an unbounded interval: an infinite radius", is_infinite_text(sw), describe);
        } else {
          if (!check(name + ": the radius is a number", is_decimal_text(sw), describe)) {
            return;
          }
          const Exact vw = written(sw), unit_w = unit_of(sw, flags, p);
          // [c-w, c+w] contains the interval, c being the midpoint, and w is
          // at least half its width, whatever the center
          check(name + ": [midpoint-radius, midpoint+radius] contains the interval",
                compare(l, exact(m) + (-vw)) >= 0 && compare(r, exact(m) + vw) <= 0, describe);
          check(name + ": the radius is at least half the width",
                compare(quotient(dyadic(r) - dyadic(l), dyadic(2.0)), vw) <= 0, describe);
          check(name + ": the radius is rad() rounded upward, less than one unit of its last digit",
                compare(rad, vw) <= 0 && compare(rad, vw + (-unit_w)) > 0, describe);
          check(name + ": a radius written for an interval that is not a point is not 0", compare(0.0, vw) < 0, describe);
        }
        // The center is written rounded to nearest by the C library
        const Exact vc = written(sc), half_unit_c = unit_of(sc, flags, p)*decimal("0.5");
        check(name + ": the center is the midpoint rounded to nearest, at most half a unit of its last digit away",
              (m == 0.0) ? compare(0.0, vc) == 0 : (compare(m, vc + half_unit_c) <= 0 && compare(m, vc + (-half_unit_c)) >= 0),
              describe);
      }
    };

    const double eps_above_one = next_double(1.0);
    const interval specials[] = {
      interval(1.0, eps_above_one), interval(previous_double(1.0), 1.0), interval(0.0, smallest),
      interval(-smallest, smallest), interval(smallest, 2.0*smallest), interval(1e-310, 3e-310),
      interval(0x1p-1022, 0x1.0000000000001p-1022), interval(1e308, 1.7e308), interval(-largest, largest),
      interval(-largest, 1e308), interval(previous_double(largest), largest), interval(0.1, 0.3),
      interval::pi(), interval(1.0, 3.0), interval(-1.0, 2.0), interval(9.999999999999998, 10.0),
      interval(4.0, 5.0), interval(3.452, 3.453), interval(0.1), interval(1.0), interval(-0.0, 0.0),
      interval(smallest), interval(-largest), interval(1e22, 1e23),
      interval(-inf, 3.0), interval(3.0, inf), interval(-inf, -1e300), interval(0.0, inf), interval::universe(),
    };
    const std::ios_base::fmtflags all_flags[] = { general, general | showpoint, scientific, fixed, general | showpos };
    const auto expect_each_flag = [&](const interval& x) {
      const double magnitude = std::fmax(std::fabs(x.left()), std::fabs(x.right()));
      const bool extreme = (magnitude > 1e30 && std::isfinite(magnitude)) || (x.rad() < 1e-30 && x.rad() > 0.0)
                           || (magnitude < 1e-30 && magnitude > 0.0);
      for (int p : precisions) {
        for (std::ios_base::fmtflags flags : all_flags) {
          if (flags == fixed && extreme) {
            continue; // Hundreds of digits
          }
          expect_width(x, flags, p);
        }
      }
    };
    for (const interval& x : specials) {
      expect_each_flag(x);
    }
    // 300 random draws take a few seconds in an optimized build, and much
    // longer in the builds that do not define NDEBUG, with their checked
    // iterators and, in the jobs of the continuous integration, the
    // sanitizers: those draw 30 (numbers takes 235 s with them on macOS
    // x86_64 with GCC, ASan and UBSan). The Debug builds of Visual C++ that
    // went past the 300 s of the test were waiting on a dialog box of their
    // C runtime, which #58 removed, not on the draws.
#ifdef NDEBUG
    const int nb_random_draws = 300;
#else
    const int nb_random_draws = 30;
#endif
    Random random;
    for (int i = 0; i < nb_random_draws; ++i) {
      // Drawn one at a time, so that every compiler checks the same
      // intervals: the order in which the arguments of a call are evaluated
      // is unspecified. The order kept is the one of GCC.
      const double a = random.any();
      const double b = random.any();
      const double c = random.any();
      const double v = random.uniform(-1.0, 1.0);
      const double u = random.uniform(-1000.0, 1000.0);
      expect_each_flag(hull(b, c));
      expect_each_flag(hull(u, v));
      if (std::isfinite(a) && a != largest) {
        expect_each_flag(interval(a, next_double(a)));
      }
    }

    // The forms of the manual, and the values that were wrong
    interval::precision(16);
    const struct { const char *name; interval x; const char *width, *center; } forms[] = {
      { "[4, 5]", interval(4.0, 5.0), "4.5 (+/- 0.5)", "4.5" },
      { "[1, 3]", interval(1.0, 3.0), "2 (+/- 1)", "2" },
      { "[1, 1+2^-52]", interval(1.0, eps_above_one), "1 (+/- 2.220446049250314e-16)", "1" },
      { "[0, 5e-324]", interval(0.0, smallest), "0 (+/- 4.940656458412466e-324)", "0" },
      { "pi", interval::pi(), "3.141592653589793 (+/- 4.440892098500627e-16)", "3.141592653589793" },
      { "interval(0.1)", interval(0.1), "0.1", "0.1" },
      { "interval(4)", interval(4.0), "4", "4" },
      { "interval(-0, 0)", interval(-0.0, 0.0), "0", "0" },
      { "[-oo, 3]", interval(-inf, 3.0), "-1.797693134862316e+308 (+/- inf)", "-1.797693134862316e+308" },
      { "[3, +oo]", interval(3.0, inf), "1.797693134862316e+308 (+/- inf)", "1.797693134862316e+308" },
      { "[-oo, +oo]", interval::universe(), "0 (+/- inf)", "0" },
      { "[-MAX, MAX]", interval(-largest, largest), "0 (+/- 1.797693134862316e+308)", "0" },
    };
    for (const auto& f : forms) {
      std::ostringstream w, c;
      interval::format(interval_format::width);
      w << f.x;
      interval::format(interval_format::center);
      c << f.x;
      check(std::string("operator<< in the width format of ") + f.name + ": the form expected", w.str() == f.width,
            [&] { return "\"" + w.str() + "\" rather than \"" + f.width + "\""; });
      check(std::string("operator<< in the center format of ") + f.name + ": the form expected", c.str() == f.center,
            [&] { return "\"" + c.str() + "\" rather than \"" + f.center + "\""; });
    }

    // The empty set is [empty] in every format
    const struct { const char *name; interval_format::format_t format; } formats[] = {
      { "bounds", interval_format::bounds }, { "width", interval_format::width },
      { "center", interval_format::center }, { "hexa", interval_format::hexa },
      { "agreeing", interval_format::agreeing },
    };
    for (const auto& f : formats) {
      interval::format(f.format);
      std::ostringstream os;
      os << interval::emptyset();
      const std::string as_string = interval::emptyset();
      check(std::string("operator<< in the ") + f.name + " format: the empty set is [empty]", os.str() == "[empty]",
            [&] { return "\"" + os.str() + "\""; });
      check(std::string("the conversion to string in the ") + f.name + " format: the empty set is [empty]",
            as_string == "[empty]", [&] { return "\"" + as_string + "\""; });
    }
    interval::precision(saved_precision);
    interval::format(saved_format);
  }

  /*
    operator>> reads an interval from a line. At the end of the input it sets
    failbit, leaves the interval as it was and throws nothing, as for a double,
    so that while (in >> x) ends there (GAOL v5): it threw std::invalid_argument
    and emptied the interval, and such a loop always ended with an exception.
    A line that is no interval sets failbit, then throws std::invalid_argument.
    The blanks before the line, the end of the previous line included, are
    skipped, as before a number: a blank line was read as the empty text, which
    is no interval, so that a file ending with an empty line, or "in >> d >> x"
    over "1.5\n[1, 2]\n", threw std::invalid_argument (GAOL v5).
    Before that, the sentry of any extraction is constructed: a stream that is
    not good is not read, nothing is consumed from it, and the stream tied to
    the input is flushed before the first character is read.
  */
  void stream_input()
  {
    {
      std::istringstream in("[1, 2]\n[3, 4]\n");
      interval x;
      int n = 0;
      bool threw = false;
      try {
        while (in >> x) {
          ++n;
        }
      } catch (...) {
        threw = true;
      }
      check("operator>>: while (in >> x) reads each line, and stops at the end of the input",
            !threw && n == 2 && x.left() == 3.0 && x.right() == 4.0,
            [&] { return std::to_string(n) + " read" + (threw ? ", then an exception, " : ", ") + hex(x); });
    }
    {
      std::istringstream in("");
      interval x(1.0, 2.0);
      bool threw = false;
      try {
        in >> x;
      } catch (...) {
        threw = true;
      }
      check("operator>> at the end of the input: failbit, the interval unchanged, nothing thrown",
            !threw && in.fail() && x.left() == 1.0 && x.right() == 2.0,
            [&] { return std::string(threw ? "threw, " : "") + (in.fail() ? "failbit, " : "no failbit, ") + hex(x); });
    }
#if GAOL_EXCEPTIONS_ENABLED
    // A line the reader refuses: std::invalid_argument where GAOL raises
    // exceptions; without them, the error ends the program
    {
      std::istringstream in("[1, 2\n");
      interval x(1.0, 2.0);
      bool threw = false;
      try {
        in >> x;
      } catch (const std::invalid_argument&) {
        threw = true;
      }
      check("operator>> of a line that is no interval: failbit, then std::invalid_argument",
            threw && in.fail() && x.is_empty(),
            [&] { return std::string(threw ? "threw, " : "nothing thrown, ") + (in.fail() ? "failbit, " : "no failbit, ") + hex(x); });
    }
    // The same where the reader throws as it reads, rather than refusing the
    // line at its end: the degenerate interval of two numbers that differ
    {
      std::istringstream in("<3, 4>\n");
      interval x(5.0, 6.0);
      bool threw = false;
      try {
        in >> x;
      } catch (const std::invalid_argument&) {
        threw = true;
      }
      check("operator>> of a line the reader refuses as it reads it: failbit, then std::invalid_argument",
            threw && in.fail() && x.is_empty(),
            [&] { return std::string(threw ? "threw, " : "nothing thrown, ") + (in.fail() ? "failbit, " : "no failbit, ") + hex(x); });
    }
    // A stream whose exceptions include failbit gets std::invalid_argument, the
    // error of the line, rather than std::ios_base::failure
    {
      std::istringstream in("[1, 2\n");
      in.exceptions(std::ios_base::failbit);
      interval x(1.0, 2.0);
      bool format_error = false;
      try {
        in >> x;
      } catch (const std::invalid_argument&) {
        format_error = true;
      } catch (...) {
      }
      check("operator>> of a line that is no interval, on a stream throwing on failbit: std::invalid_argument",
            format_error && in.fail(), [&] { return std::string(format_error ? "std::invalid_argument" : "another exception"); });
    }
#endif

    // Blank lines: a file ending with an empty line, and blank lines, or lines
    // of blanks, before and between the intervals, whatever their line ends
    struct { const char *name; const char *text; std::vector<double> expected; } const blanks[] = {
      { "lines with blanks before the interval", "  [1, 2]\n\t[3, 4]\n", { 1.0, 2.0, 3.0, 4.0 } },
      { "an empty line at the end", "[1, 2]\n[3, 4]\n\n", { 1.0, 2.0, 3.0, 4.0 } },
      { "several empty lines at the end", "[1, 2]\n[3, 4]\n\n\n\n", { 1.0, 2.0, 3.0, 4.0 } },
      { "an empty line between two intervals", "[1, 2]\n\n[3, 4]\n", { 1.0, 2.0, 3.0, 4.0 } },
      { "a line of blanks between two intervals", "[1, 2]\n  \t \n[3, 4]\n", { 1.0, 2.0, 3.0, 4.0 } },
      { "empty lines before the first interval", "\n\n[1, 2]\n[3, 4]", { 1.0, 2.0, 3.0, 4.0 } },
      { "blank lines and a line of blanks at the end", "[1, 2]\n[3, 4]\n\n   \n", { 1.0, 2.0, 3.0, 4.0 } },
      { "blanks after the last interval, with no line end", "[1, 2]\n[3, 4]   ", { 1.0, 2.0, 3.0, 4.0 } },
      { "empty lines with the line ends of Windows", "[1, 2]\r\n\r\n[3, 4]\r\n\r\n", { 1.0, 2.0, 3.0, 4.0 } },
      { "only empty lines", "\n\n", { } },
      { "only blanks", "  \t\n \n", { } },
    };
    for (const auto& b : blanks) {
      for (int noskipws = 0; noskipws < 2; ++noskipws) {
        // std::noskipws stops the blanks before a number, not the reading of the lines
        const loop_result r = read_intervals(b.text, std::ios_base::goodbit, noskipws != 0);
        check(std::string("while (in >> x) over ") + b.name + (noskipws ? ", with std::noskipws" : "") +
              ": the intervals, then the end of the input",
              ended_at_the_end(r, b.expected), [&] { return describe(r); });
      }
    }
    {
      // Nothing to read: x is left as it was, as at the end of an empty stream
      std::istringstream in("\n  \n");
      interval x(1.0, 2.0);
      bool threw = false;
      try {
        in >> x;
      } catch (...) {
        threw = true;
      }
      check("operator>> over blank lines only: failbit, the interval unchanged, nothing thrown",
            !threw && in.fail() && x.left() == 1.0 && x.right() == 2.0,
            [&] { return std::string(threw ? "threw, " : "") + (in.fail() ? "failbit, " : "no failbit, ") + hex(x); });
    }
#if GAOL_EXCEPTIONS_ENABLED
    // Lines that are no interval: std::invalid_argument where GAOL raises
    // exceptions; without them, the error ends the program
    // An interval written on two lines is two lines, of which the first is no interval
    {
      const loop_result r = read_intervals("\n[1,\n2]\n");
      check("operator>> of an interval spread over two lines: failbit, then std::invalid_argument",
            r.read.empty() && r.ended == "std::invalid_argument" && r.fail, [&] { return describe(r); });
    }
    // A line that is no interval is refused after the blank lines that precede it
    {
      const loop_result r = read_intervals("[1, 2]\n\n\n[3, 4\n[5, 6]\n");
      check("operator>> of a line that is no interval after blank lines: the intervals before, then std::invalid_argument",
            r.read.size() == 1 && r.read[0].left() == 1.0 && r.read[0].right() == 2.0 &&
            r.ended == "std::invalid_argument" && r.fail,
            [&] { return describe(r); });
    }
#endif

    // GAOL leaves the rounding direction upward, and the C runtime of Windows reads 1.5 in that
    // direction one double above (1.5 + 2^-52) where glibc reads it exactly: what these checks are
    // about is where the stream stops, so a double that is read is taken for the number when it is
    // that number or the double above
    const auto is_number = [](double read, double number) { return read == number || read == std::nextafter(number, GAOL_INFINITY); };
    // "in >> d >> x": the interval is read from the next line when the number
    // ends its line, as a second number would be
    struct { const char *name; const char *text; double d; double left, right; bool read, eof; } const after_number[] = {
      { "1.5 [1, 2]\\n", "1.5 [1, 2]\n", 1.5, 1.0, 2.0, true, false },
      { "1.5\\n[1, 2]\\n", "1.5\n[1, 2]\n", 1.5, 1.0, 2.0, true, false },
      { "1.5\\n\\n\\n[1, 2]\\n", "1.5\n\n\n[1, 2]\n", 1.5, 1.0, 2.0, true, false },
      { "1.5 \\n  \\n[1, 2]", "1.5 \n  \n[1, 2]", 1.5, 1.0, 2.0, true, true },
      // Nothing left for the interval: failbit, x as it was, nothing thrown
      { "1.5\\n", "1.5\n", 1.5, 7.0, 8.0, false, true },
      { "1.5\\n\\n", "1.5\n\n", 1.5, 7.0, 8.0, false, true },
      { "1.5", "1.5", 1.5, 7.0, 8.0, false, true },
    };
    for (const auto& a : after_number) {
      const pair_result r = read_number_and_interval(a.text);
      check(std::string("in >> d >> x over \"") + a.name + "\": " + (a.read ? "d and x read" : "d read, then the end of the input"),
            is_number(r.d, a.d) && r.x.left() == a.left && r.x.right() == a.right && r.ended == "no exception" &&
            r.fail == !a.read && r.eof == a.eof,
            [&] { return describe(r); });
    }
    {
      // The other way round: an interval, the empty lines, a number
      std::istringstream in("[1, 2]\n\n\n1.5\n");
      interval x;
      double d = -1.0;
      in >> x >> d;
      check("in >> x >> d over \"[1, 2]\\n\\n\\n1.5\\n\": both read",
            !in.fail() && x.left() == 1.0 && x.right() == 2.0 && is_number(d, 1.5),
            [&] { return hex(x) + ", d = " + hex(d) + (in.fail() ? ", failbit" : ""); });
    }

    // The end of the input as for a double, on a stream throwing on nothing, on
    // failbit, or on badbit and failbit: while (in >> x) over the intervals ends
    // as while (in >> d) does over the numbers, at the end, with the same
    // exception and state
    {
      const std::ios_base::iostate masks[] = { std::ios_base::goodbit, std::ios_base::failbit,
                                                std::ios_base::badbit | std::ios_base::failbit };
      for (const std::ios_base::iostate mask : masks) {
        const loop_result x = read_intervals("[1, 1]\n\n[2, 2]\n\n", mask);
        const loop_result d = read_doubles("1\n\n2\n\n", mask);
        check(std::string("while (in >> x) ends as while (in >> d) does, with exceptions() ") +
              (mask == std::ios_base::goodbit ? "none" : (mask == std::ios_base::failbit ? "failbit" : "badbit and failbit")),
              x.read.size() == 2 && x.read.size() == d.read.size() && x.ended == d.ended && x.fail == d.fail &&
              x.eof == d.eof,
              [&] { return describe(x) + " against " + describe(d); });
      }
    }

    // A stream that already failed is not read: nothing is thrown, and the
    // intervals are read again once its state is cleared
    {
      std::istringstream in("\n[1, 2]\n");
      in.setstate(std::ios_base::failbit);
      interval x(5.0, 6.0);
      bool threw = false;
      try {
        in >> x;
      } catch (...) {
        threw = true;
      }
      const bool unread = !threw && in.fail() && x.left() == 5.0 && x.right() == 6.0;
      in.clear();
      try {
        in >> x;
      } catch (...) {
        threw = true;
      }
      check("operator>> on a stream in failbit state reads nothing, and reads on after clear()",
            unread && !threw && !in.fail() && x.left() == 1.0 && x.right() == 2.0,
            [&] { return std::string(unread ? "read on after clear(): " : "read or threw: ") + hex(x) + (threw ? ", threw" : ""); });
    }
    // ... and nothing is consumed from its buffer: std::ws reads the buffer whatever the state of
    // the stream (libstdc++ before GCC 12), and would skip the blank lines that the next read then
    // does not find
    for (const std::ios_base::iostate bit : { std::ios_base::failbit, std::ios_base::badbit }) {
      std::istringstream in("\n\n[1, 2]\nrest\n");
      in.setstate(bit);
      interval x(5.0, 6.0);
      bool threw = false;
      try {
        in >> x;
      } catch (...) {
        threw = true;
      }
      const bool unread = !threw && in.fail() && x.left() == 5.0 && x.right() == 6.0;
      in.clear();
      std::string line;
      std::getline(in, line);
      check(std::string("operator>> on a stream in ") + (bit == std::ios_base::failbit ? "failbit" : "badbit") +
            " state consumes nothing: the first line is still there after clear()",
            unread && line.empty(),
            [&] { return std::string(unread ? "unread, " : "read or threw, ") + "the first line is \"" + line + "\""; });
    }

    // The stream tied to the input, cout for cin, is flushed before the first character is asked
    // for, for an interval as for a number: the prompt has to show before the user types. The
    // flush is required only where the put area is not empty, hence the text written on it.
    {
      const auto flushed_first = [](bool number) {
        flush_noted prompt;
        std::ostream out(&prompt);
        input_noted input(prompt, number ? "1.5\n" : "[1, 2]\n");
        std::istream in(&input);
        in.tie(&out);
        out << "x = ";
        if (number) {
          double d = 0.0;
          in >> d;
        } else {
          interval x;
          in >> x;
        }
        return input.asked && input.flushed_before;
      };
      if (flushed_first(true)) {
        check("operator>> flushes the stream tied to the input before it reads, as for a number",
              flushed_first(false));
      } else {
        std::printf("This library does not flush the stream tied to the input before it reads a number: "
                    "the flush before an interval is not checked\n");
      }
    }
  }

  // An istream without buffer, which std::ws would read whatever the state of
  // the stream, and crash (libstdc++ before GCC 12): it is the last test, since
  // a crash ends the program
  void stream_without_buffer()
  {
    std::istream in(nullptr);
    interval x(1.0, 2.0);
    bool threw = false;
    try {
      in >> x;
    } catch (...) {
      threw = true;
    }
    check("operator>> on a stream without buffer: failbit and badbit, the interval unchanged, nothing thrown",
          !threw && in.fail() && in.bad() && x.left() == 1.0 && x.right() == 2.0,
          [&] { return std::string(threw ? "threw, " : "") + (in.fail() ? "failbit, " : "no failbit, ") +
                       (in.bad() ? "badbit, " : "no badbit, ") + hex(x); });
  }

  /*
    Numbers whose exponent has 7 digits or more and whose significand has a
    million zeros after its point, so that they are doubles (GAOL v5): the
    exponent was kept below 100000, and 1 written so was compared as
    10^-900001, which the reader, bracketing the number from the double
    strtod() gives, turned into [0, 2^-1074]. Exactly 1 each, and [0.5, 1.5]
    in the uncertain form.
  */
  void long_exponents()
  {
    const std::string zeros(1000000, '0');
    const auto expect_one = [](const std::string& name, const std::string& s) {
      const interval x = textToInterval(s);
      check(name, x.left() == 1.0 && x.right() == 1.0, [&] { return hex(x); });
    };
    expect_one("textToInterval(0.<a million zeros>1e1000001) is 1", "0." + zeros + "1e1000001");
    expect_one("textToInterval(0x0.<300000 zeros>1p1200004) is 1", "0x0." + zeros.substr(0, 300000) + "1p1200004");
    const interval u = textToInterval("0." + zeros + "1?e1000001");
    check("textToInterval(0.<a million zeros>1?e1000001) is [0.5, 1.5]", u.left() == 0.5 && u.right() == 1.5,
          [&] { return hex(u); });
  }

  // A number of some thousands of characters, and the tightest interval of
  // doubles enclosing it, which is known without reading it: 1.5 followed by
  // zeros is 1.5, and followed by zeros and a 1, is between 1.5 and the next
  // double
  struct Long_number
  {
    std::string text;
    double left, right;
  };

  std::vector<Long_number> long_numbers(std::size_t n)
  {
    const std::string zeros(n, '0'), nines(n, '9'), digits = std::to_string(n);
    const double dmax = std::numeric_limits<double>::max(), dmin = denorm_min;
    return {
      { "1.5" + zeros, 1.5, 1.5 },
      { "1.5" + zeros + "1", 1.5, next_double(1.5) },
      { "1." + nines, previous_double(2.0), 2.0 },
      { "1" + zeros + "e-" + digits, 1.0, 1.0 },
      { "15" + zeros + "e-" + std::to_string(n + 1), 1.5, 1.5 },
      { "0." + zeros + "1e" + digits, previous_double(0.1), 0.1 }, // 0.1 is above 1/10
      { "0x1." + zeros + "8p0", 1.0, next_double(1.0) },
      { "0x1.8" + zeros + "p1", 3.0, 3.0 },
      { "1" + zeros, dmax, inf },
      { "0." + zeros + "1", 0.0, dmin },
      // The uncertain form: half a unit of the last place, then one unit
      { "1.5" + zeros + "?", previous_double(1.5), next_double(1.5) },
      { "1.5" + zeros + "?1", previous_double(1.5), next_double(1.5) },
    };
  }

  // The long number that took the longest to read under a locale writing a
  // decimal comma (20000 characters)
  Long_number slowest_long_number()
  {
    return { "1.5" + std::string(20000, '0') + "1", 1.5, next_double(1.5) };
  }

  void check_long_number(const std::string& where, const Long_number& l)
  {
    const interval x = textToInterval(l.text);
    check("textToInterval(long number) " + where + ": the tightest enclosure", x.left() == l.left && x.right() == l.right,
          [&] { return "\"" + l.text.substr(0, 12) + "...\" of " + std::to_string(l.text.size()) + " characters: " + hex(x); });
  }

  void check_long_numbers(const std::string& where)
  {
    for (const Long_number& l : long_numbers(5000)) {
      check_long_number(where, l);
    }
    check_long_number(where, slowest_long_number());
  }

  // The least time, in seconds, that three readings of the text s take
  double reading_time(const std::string& s)
  {
    double least = inf;
    for (int i = 0; i < 3; ++i) {
      const auto start = std::chrono::steady_clock::now();
      static_cast<void>(textToInterval(s));
      const std::chrono::duration<double> elapsed = std::chrono::steady_clock::now() - start;
      if (elapsed.count() < least) {
        least = elapsed.count();
      }
    }
    return least;
  }

  /*
    Long numbers, under the C locale: the reading takes the digits apart once,
    for the comparisons with the doubles around the number (GAOL v5).
  */
  void long_numbers_c_locale()
  {
    check_long_numbers("under the C locale");
  }

  /*
    Numbers read, and exact texts written, under a locale writing a decimal
    comma, which a program sets with setlocale(LC_ALL, "") (GAOL v5): strtod()
    stops there at the '.' of "0.1" and gives 0, from which the reader moved
    one double at a time, about 4.6e18 of them, and never returned; and
    exact_string() wrote the '.' of printf("%a") as a comma,
    "[0x1,8p+0, 0x1,4p+1]", which cannot be read back. The reader then
    compared the number with about 125 doubles, and read its text again for
    each of them, in a time quadratic in the length of the text: seconds for
    20000 characters, where the C locale, which needs two comparisons, took a
    twentieth of a second. The long numbers have to be read as under the C
    locale, and in about the same time: the reading under the C locale is
    timed on the same machine, and the one under the comma locale has to take
    at most 10 times as long, and 50 ms more, a margin that a slow or a busy
    machine does not exhaust (the fault made it 50 times as long). Nothing is
    checked where no such locale is installed.
  */
  void comma_locale()
  {
    const char *const current = std::setlocale(LC_NUMERIC, nullptr);
    const std::string saved = (current != nullptr) ? current : "C";
    const char *const names[] = { "fr_FR.UTF-8", "fr_FR.utf8", "de_DE.UTF-8", "de_DE.utf8", "French_France.1252", "fr_FR" };
    const char *comma = nullptr;
    for (const char *name : names) {
      if (std::setlocale(LC_NUMERIC, name) != nullptr && std::localeconv()->decimal_point[0] == ',') {
        comma = name;
        break;
      }
    }
    if (comma == nullptr) {
      std::setlocale(LC_NUMERIC, saved.c_str());
      std::printf("No locale writing a decimal comma: the reading and the writing under such a locale are not checked\n");
      return;
    }
    const std::string text = exact_string(interval(1.5, 2.5));
    check("exact_string() under a locale writing a decimal comma", text == "[0x1.8p+0, 0x1.4p+1]",
          [&] { return std::string(comma) + ": " + text; });
    for (const char *s : { "0.1", "1.5", "2.5e-3", "123.456", "0.1000000000000000055511151231257827021181583404541015625" }) {
      expect_number("textToInterval(number) under a locale writing a decimal comma", s);
    }
    const interval three = textToInterval(std::string("0x1.8p1"));
    check("textToInterval(\"0x1.8p1\") under a locale writing a decimal comma", three.left() == 3.0 && three.right() == 3.0,
          [&] { return hex(three); });
    for (double x : { 0.1, denorm_min, -std::numeric_limits<double>::max() }) {
      const interval y = textToInterval(exact_string(interval(x)));
      check("exact_string() read back under a locale writing a decimal comma", y.left() == x && y.right() == x,
            [&] { return exact_string(interval(x)) + " read " + hex(y); });
    }
    check_long_numbers("under a locale writing a decimal comma");
    const std::string slowest = slowest_long_number().text;
    std::setlocale(LC_NUMERIC, "C");
    const double in_c = reading_time(slowest);
    std::setlocale(LC_NUMERIC, comma);
    const double in_comma = reading_time(slowest);
    // The times written under the C locale: std::to_string() writes them as
    // printf("%f") does, with the decimal comma of that locale ("2,112549 s")
    std::setlocale(LC_NUMERIC, "C");
    check("textToInterval(long number) under a locale writing a decimal comma: the time of the C locale", in_comma <= 10*in_c + 0.05,
          [&] { return std::string(comma) + ": " + std::to_string(in_comma) + " s, against " + std::to_string(in_c) + " s under the C locale"; });
    std::setlocale(LC_NUMERIC, saved.c_str());
  }
}

int main()
{
  gaol::init();
  numbers();
  subnormal_numbers();
  degenerate_subnormals();
  subnormal_output();
  subnormal_output_flush_not_cleared();
  constants();
  constructors();
  ieee_literals();
  radix_numbers();
  expressions();
  hexadecimal_output();
  decimal_output();
  stream_output();
  stream_settings();
  grouping_global_locale();
  width_and_center_output();
  stream_input();
  long_exponents();
  long_numbers_c_locale();
  comma_locale();
  // The failures written so far, which a crash would lose in the buffer of
  // stdout where it is a pipe, as under ctest (GAOL v5)
  std::fflush(stdout);
  stream_without_buffer();
  const int status = summary();
  gaol::cleanup();
  return status;
}
