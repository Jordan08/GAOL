/*-*-C++-*------------------------------------------------------------------
 * GAOL -- not Just Another Interval Library
 *--------------------------------------------------------------------------
 * Tests of GAOL v5: what they have in common.
 *
 * The tests check the bounds GAOL computes against the exact results of the
 * operations, independently of GAOL and of the floating-point environment:
 * the exact results are computed with integers, or were computed with 2000
 * bits of precision (tests/elementary_values.py, tests/reverse_values.py),
 * 3000 (tests/atan2_rel_values.py) or 5000
 * (tests/extended_precision_values.py); the bounds of the table of pow in
 * tests/ieee1788.cpp, taken from the code, were checked against the powers
 * computed with 500 bits (tests/tools/pow/checkrows.py). A bound is right
 * when it is on the right side of the exact result, and as tight as it can
 * be when no double between it and the exact result is.
 *
 * They follow the tests Codac (https://github.com/codac-team/codac) makes of
 * the rounding of its intervals, which are GAOL's
 * (tests/core/domains/interval/codac2_tests_Interval_rounding.cpp, Jordan
 * Ninin): the same generator of random doubles (xorshift64, the same seed, but
 * drawing the exponent, the sign and then the mantissa where Codac draws the
 * mantissa, the exponent and the sign), tighter checks, and almost the same
 * list of operations after which the rounding direction has to be upward
 * still. tests/test_ibex_codac.cpp has the operations and the points of that
 * test of Codac that these tests lack.
 *--------------------------------------------------------------------------
 * Copyright (c) 2026 ENSTA, France
 *
 * By: Jordan NININ (created 2026-09-20)
 *--------------------------------------------------------------------------
 * GAOL is a software distributed WITHOUT ANY WARRANTY. Read the associated
 * COPYING.LIB file for information.
 *--------------------------------------------------------------------------*/

#ifndef GAOL_TESTS_H
#define GAOL_TESTS_H

#include <cfenv>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <exception>
#include <limits>
#include <locale>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#include "gaol/gaol"
#if GAOL_SOFT_FMA
// The header of the sources of GAOL, not installed: the tests are built in the
// tree, or with -I<the sources> (.github/scripts/tests.sh gives it)
#  include "gaol/math/gaol_fma.h"
#endif

// The tests write the smallest positive double as the literal 0x1p-1074, not as
// std::numeric_limits<double>::denorm_min(): with -frounding-math, GCC 12.1 to
// 12.3 and 13.1 to 13.2 write the long double of that value, 16 bytes on
// aarch64, in a list, an array or a table of constants, and the constants after
// it are then read 8 bytes too early (tests/numbers.cpp, doc/using.md; GAOL v5)

// 1 with Visual C++ and the NEON intervals, whose tests read and write FPCR
// through _ReadStatusReg() and _WriteStatusReg(), where GCC and Clang have
// the instructions mrs and msr in an asm statement (GAOL v5)
#if GAOL_NEON_MSVC && GAOL_USING_NEON_INSTRUCTIONS
#  include <intrin.h>
#  define GAOL_TESTS_FPCR_MSVC 1
#else
#  define GAOL_TESTS_FPCR_MSVC 0
#endif

// The modes that flush the subnormal numbers to zero, which the tests set and
// clear themselves, apart from GAOL (GAOL v5): flush-to-zero and
// denormals-are-zero of MXCSR on x86 processors, FZ and FIZ of FPCR on 64-bit
// ARM processors, FZ of FPSCR on 32-bit ARM processors with a floating-point
// unit (the last two with GCC and Clang, whose asm reads and writes them; FPCR
// with Visual C++ and the NEON intervals too).
// GAOL_TESTS_FLUSH is 1 there, where GAOL clears the modes too
// (GAOL_RND_FLUSH_BITS of gaol/gaol_fpu.h), and 0 elsewhere.
// GAOL_TESTS_SET_FLUSH is 1 where the tests can set the modes: there, and with
// the FPU intervals of Visual C++ for 64-bit ARM, where they set FZ through
// _controlfp_s(), and where GAOL does not clear it (GAOL v5).
#if defined(__SSE2__) || defined(_M_X64) || (defined(_M_IX86_FP) && _M_IX86_FP >= 2)
#  include <xmmintrin.h>
#  define GAOL_TESTS_FLUSH 1
#elif (defined(__aarch64__) || (defined(__arm__) && defined(__ARM_FP))) && (defined(__GNUC__) || defined(__clang__))
#  define GAOL_TESTS_FLUSH 1
#elif GAOL_TESTS_FPCR_MSVC
#  define GAOL_TESTS_FLUSH 1
#else
#  define GAOL_TESTS_FLUSH 0
#endif
#if defined(_MSC_VER) && defined(_M_ARM64) && !GAOL_TESTS_FLUSH
#  include <float.h>
#  define GAOL_TESTS_CONTROLFP_FLUSH 1
#  define GAOL_TESTS_SET_FLUSH 1
#else
#  define GAOL_TESTS_CONTROLFP_FLUSH 0
#  define GAOL_TESTS_SET_FLUSH GAOL_TESTS_FLUSH
#endif

#if defined(_MSC_VER) && defined(_DEBUG)
#  include <crtdbg.h>
#endif

namespace gaol_tests
{
  const double inf = std::numeric_limits<double>::infinity();

  //---------------------------------------------------------------------------
  // Reporting
  //---------------------------------------------------------------------------

  struct Tally
  {
    long checks = 0;
    long failures = 0;
  };

  inline std::map<std::string, Tally>& tallies()
  {
    static std::map<std::string, Tally> t;
    return t;
  }

  // The number of failures described for each name: 5, or the value of the
  // environment variable GAOL_TESTS_FAILURES_SHOWN
  inline long failures_shown()
  {
    static const long n = std::getenv("GAOL_TESTS_FAILURES_SHOWN") ? std::atol(std::getenv("GAOL_TESTS_FAILURES_SHOWN")) : 5;
    return n;
  }

  // Counts a check named name, and prints the description describe() gives of
  // the first failures of each name
  template<class Describe>
  bool check(const std::string& name, bool ok, const Describe& describe)
  {
    Tally& t = tallies()[name];
    ++t.checks;
    if (!ok) {
      if (t.failures < failures_shown()) {
        std::printf("FAILED %s: %s\n", name.c_str(), std::string(describe()).c_str());
      }
      ++t.failures;
    }
    return ok;
  }

  inline bool check(const std::string& name, bool ok)
  {
    return check(name, ok, [] { return std::string(); });
  }

  inline std::map<std::string, int>& largest_distances()
  {
    static std::map<std::string, int> d;
    return d;
  }

  // Checks that bounds are no more than limit doubles away from the tightest
  // ones, distance being the number of doubles between them, and records the
  // largest distance of each name
  template<class Describe>
  bool check_distance(const std::string& name, int distance, int limit, const Describe& describe)
  {
    int& largest = largest_distances()[name];
    if (distance > largest) {
      largest = distance;
    }
    return check(name + ": no more than " + std::to_string(limit) + " doubles from the tightest bounds",
                 distance <= limit, describe);
  }

  /*
    What an exception of GAOL says. GAOL throws the exceptions of the
    standard library, std::invalid_argument and std::domain_error, whose
    what() is "file:line: explanation" (GAOL_ERROR of gaol/gaol_common.h; GAOL
    v5), the file being a name without directories. The first colon followed
    by digits and by a colon and a blank ends the file name. A text of another
    form has no file, and 0 for its line: it is the explanation whole.
  */
  struct exception_text {
    std::string file;
    long line = 0;
    std::string explanation;
  };

  inline exception_text split_what(const std::exception& e)
  {
    const std::string text = e.what();
    for (std::size_t p = text.find(':'); p != std::string::npos; p = text.find(':', p + 1)) {
      std::size_t q = p + 1;
      while (q < text.size() && text[q] >= '0' && text[q] <= '9') {
        ++q;
      }
      if (q > p + 1 && text.compare(q, 2, ": ") == 0) {
        exception_text t;
        t.file = text.substr(0, p);
        t.line = std::stol(text.substr(p + 1, q - p - 1));
        t.explanation = text.substr(q + 2);
        return t;
      }
    }
    exception_text t;
    t.explanation = text;
    return t;
  }

  // The explanation of an exception of GAOL, without its file and its line
  inline std::string explanation(const std::exception& e)
  {
    return split_what(e).explanation;
  }

  // f(), or the empty set, with a failure of the check named name, when it
  // throws an exception
  template<class F, class Describe>
  gaol::interval evaluate(const std::string& name, const F& f, const Describe& describe)
  {
    try {
      return f();
    } catch (const std::exception& e) {
      check(name + ": no exception", false, [&] { return std::string(describe()) + ": " + e.what(); });
    } catch (...) {
      check(name + ": no exception", false, describe);
    }
    return gaol::interval::emptyset();
  }

#if defined(_MSC_VER) && defined(_DEBUG)
  /*
    The Debug C runtime of Visual C++ reports a failed assertion, of its own
    or of the checked iterators of its library, and an invalid parameter, in
    a dialog box, which waits for a click that never comes on a machine of the
    CI: the test hangs until ctest stops it at 300 s, and its output, which is
    buffered, is lost. The reports are written to stderr instead, where the
    test goes on, and counted: summary() makes a failure of them.
  */
  inline long& debug_runtime_reports()
  {
    static long n = 0;
    return n;
  }

  inline int __cdecl count_report(int type, char*, int*)
  {
    debug_runtime_reports() += (type != _CRT_WARN) ? 1 : 0;
    return 0; // Reported as _CrtSetReportMode() says
  }

  inline int __cdecl count_wide_report(int type, wchar_t*, int*)
  {
    debug_runtime_reports() += (type != _CRT_WARN) ? 1 : 0;
    return 0;
  }

  struct DebugRuntimeReports
  {
    DebugRuntimeReports()
    {
      const int types[] = { _CRT_WARN, _CRT_ERROR, _CRT_ASSERT };
      for (int type : types) {
        _CrtSetReportMode(type, _CRTDBG_MODE_FILE);
        _CrtSetReportFile(type, _CRTDBG_FILE_STDERR);
      }
      _CrtSetReportHook2(_CRT_RPTHOOK_INSTALL, count_report);
      _CrtSetReportHookW2(_CRT_RPTHOOK_INSTALL, count_wide_report);
      _set_abort_behavior(0, _WRITE_ABORT_MSG | _CALL_REPORTFAULT);
    }
  };

  const DebugRuntimeReports debug_runtime_reports_to_stderr;
#endif

  // Prints the number of checks and failures of each name, and the largest
  // distances from the tightest bounds, or, with only_failed, only the names
  // that failed, then the total, and returns the exit status of the test
  inline int summary(bool only_failed = false)
  {
#if defined(_MSC_VER) && defined(_DEBUG)
    check("the Debug C runtime of Visual C++ reports no assertion and no error", debug_runtime_reports() == 0,
          [] { return std::to_string(debug_runtime_reports()) + " reports, written to stderr"; });
#endif
    for (const auto& d : largest_distances()) {
      if (!only_failed) {
        std::printf("%-60s at most %d doubles from the tightest bounds\n", d.first.c_str(), d.second);
      }
    }
    long checks = 0, failures = 0;
    for (const auto& t : tallies()) {
      if (!only_failed || t.second.failures != 0) {
        std::printf("%-60s %8ld checks, %ld failed\n", t.first.c_str(), t.second.checks, t.second.failures);
      }
      checks += t.second.checks;
      failures += t.second.failures;
    }
    std::printf("%ld checks, %ld failed\n", checks, failures);
    return failures == 0 ? 0 : 1;
  }

  // In the C locale: a test that sets a global locale writing a decimal comma
  // got 0x1,4p+2 in its messages
  inline std::string hex(double x)
  {
    std::ostringstream s;
    s.imbue(std::locale::classic());
    s << std::hexfloat << x;
    return s.str();
  }

  inline std::string hex(const gaol::interval& x)
  {
    return "[" + hex(x.left()) + ", " + hex(x.right()) + "]";
  }

  //---------------------------------------------------------------------------
  // Rounding
  //---------------------------------------------------------------------------

  // Sets rounding to nearest for its lifetime, and restores the rounding
  // direction it found afterwards
  class RoundingToNearest
  {
    public:

      RoundingToNearest()
        : saved_(std::fegetround())
      {
        std::fesetround(FE_TONEAREST);
      }

      ~RoundingToNearest()
      {
        std::fesetround(saved_);
      }

    private:

      const int saved_;
  };

  /*
    The nearest integer to x, halfway values away from zero, with no round() of
    the C library (GAOL v5): |x| is cut at its integer part by floor() and a
    difference that are both exact (0 <= |x| - floor(|x|) < 1), compared with
    1/2, then given its sign by copysign(), so that a zero keeps it. None of
    these operations is rounded, so the result does not depend on the rounding
    direction, and the round() of mingw-w64's own math library, which does,
    is not the reference of what checks it.
  */
  inline double reference_round_away(double x)
  {
    if (!(std::fabs(x) < 0x1p52)) {
      return x; // an integer already, or an infinity or a NaN
    }
    const double a = std::fabs(x);
    const double f = std::floor(a);
    const double d = a - f; // exact
    return std::copysign(d >= 0.5 ? f + 1.0 : f, x); // f + 1 <= 2^52, exact
  }

  // fma(a, b, c) as CORE-MATH and GAOL compute it (GAOL v5): __builtin_fma, the
  // instruction with -mfma at every level of optimization, where std::fma is a
  // call of the fma() of the C library without optimization, and that of Cygwin
  // is not correctly rounded; gaol_fma() where GAOL_SOFT_FMA says that the
  // library's fma() is wrong and the build has no instruction
  inline double fma_as_gaol(double a, double b, double c)
  {
#if GAOL_SOFT_FMA
    return ::gaol_fma(a, b, c);
#elif defined(__GNUC__)
    return __builtin_fma(a, b, c);
#else
    return std::fma(a, b, c);
#endif
  }

  // fma(a, b, c) by the instruction where the build has it, and by the C library
  // otherwise, whatever GAOL_SOFT_FMA says (GAOL v5): the reference gaol_fma() is
  // compared with in tests/core_math.cpp, where the platform has the instruction
  // or a library whose fma() is right
  inline double fma_reference(double a, double b, double c)
  {
#if defined(__GNUC__)
    return __builtin_fma(a, b, c);
#else
    return std::fma(a, b, c);
#endif
  }

  // The doubles next to x, computed rounding to nearest (nextafter() was found
  // by IBEX to crash on ARM64 macOS when not rounding to nearest)
  inline double next_double(double x)
  {
    RoundingToNearest nearest;
    return std::nextafter(x, inf);
  }

  inline double previous_double(double x)
  {
    RoundingToNearest nearest;
    return std::nextafter(x, -inf);
  }

#if GAOL_TESTS_SET_FLUSH
  //---------------------------------------------------------------------------
  // The modes that flush the subnormals to zero (GAOL v5)
  //---------------------------------------------------------------------------

  // The bits of the control register that set them: flush-to-zero (bit 15),
  // which flushes the subnormal results, and denormals-are-zero (bit 6), which
  // reads the subnormal operands as zeros, of MXCSR; FZ (bit 24), which flushes
  // both, and FIZ (bit 0, Armv8.7), which flushes the operands, of FPCR; FZ
  // (bit 24) of FPSCR. With _controlfp_s(), the bit of FZ in FPCR stands for
  // its _DN_FLUSH.
#  if GAOL_TESTS_CONTROLFP_FLUSH
  const unsigned int all_flush_bits = 0x1000000u;
#  elif defined(__SSE2__) || defined(_M_X64) || (defined(_M_IX86_FP) && _M_IX86_FP >= 2)
  const unsigned int all_flush_bits = 0x8040u;
#  elif defined(__aarch64__) || GAOL_TESTS_FPCR_MSVC
  const unsigned int all_flush_bits = 0x1000001u;
#  else
  const unsigned int all_flush_bits = 0x1000000u;
#  endif

  // The bits of all_flush_bits set in the control register
  inline unsigned int flush_bits()
  {
#  if GAOL_TESTS_CONTROLFP_FLUSH
    unsigned int control = 0;
    _controlfp_s(&control, 0, 0);
    return ((control & _MCW_DN) == _DN_FLUSH) ? all_flush_bits : 0u;
#  elif defined(__SSE2__) || defined(_M_X64) || (defined(_M_IX86_FP) && _M_IX86_FP >= 2)
    return _mm_getcsr() & all_flush_bits;
#  elif GAOL_TESTS_FPCR_MSVC
    return static_cast<unsigned int>(_ReadStatusReg(ARM64_FPCR)) & all_flush_bits;
#  elif defined(__aarch64__)
    unsigned long long fpcr;
    __asm__ __volatile__ ("mrs %0, fpcr" : "=r" (fpcr));
    return static_cast<unsigned int>(fpcr) & all_flush_bits;
#  else
    unsigned int fpscr;
    __asm__ __volatile__ ("vmrs %0, fpscr" : "=r" (fpscr));
    return fpscr & all_flush_bits;
#  endif
  }

  // Sets the bits of all_flush_bits that bits has, and clears the others,
  // leaving the rest of the control register alone
  inline void set_flush_bits(unsigned int bits)
  {
#  if GAOL_TESTS_CONTROLFP_FLUSH
    unsigned int ignored = 0;
    _controlfp_s(&ignored, ((bits & all_flush_bits) != 0u) ? _DN_FLUSH : _DN_SAVE, _MCW_DN);
#  elif defined(__SSE2__) || defined(_M_X64) || (defined(_M_IX86_FP) && _M_IX86_FP >= 2)
    _mm_setcsr((_mm_getcsr() & ~all_flush_bits) | bits);
#  elif GAOL_TESTS_FPCR_MSVC
    const unsigned long long fpcr = static_cast<unsigned long long>(_ReadStatusReg(ARM64_FPCR));
    _ReadWriteBarrier();
    _WriteStatusReg(ARM64_FPCR, static_cast<__int64>((fpcr & ~static_cast<unsigned long long>(all_flush_bits)) | bits));
    _ReadWriteBarrier();
#  elif defined(__aarch64__)
    unsigned long long fpcr;
    __asm__ __volatile__ ("mrs %0, fpcr" : "=r" (fpcr));
    fpcr = (fpcr & ~static_cast<unsigned long long>(all_flush_bits)) | bits;
    __asm__ __volatile__ ("msr fpcr, %0" : : "r" (fpcr) : "memory");
#  else
    unsigned int fpscr;
    __asm__ __volatile__ ("vmrs %0, fpscr" : "=r" (fpscr));
    fpscr = (fpscr & ~all_flush_bits) | bits;
    __asm__ __volatile__ ("vmsr fpscr, %0" : : "r" (fpscr) : "memory");
#  endif
  }

  // Whether the modes of bits, set, make 2^-1060 + 0 or 1e-300*1e-20 a zero:
  // an emulator may keep the bits without honouring them. The inexact product
  // is not the probe of GAOL, which an exact sum makes: a processor flushing
  // only the inexact subnormal results would have its mode tried, and the
  // test fail, rather than skip it. The results are written to volatile
  // memory before the modes are restored, the compilers not modelling the
  // control register.
  inline bool flush_honoured(unsigned int bits)
  {
    volatile double subnormal = 0x1p-1060, zero = 0.0, tiny = 1e-300, small = 1e-20;
    volatile double sum, product;
    const unsigned int saved = flush_bits();
    set_flush_bits(bits);
    const bool kept = flush_bits() == bits;
    sum = subnormal + zero;
    product = tiny*small;
    set_flush_bits(saved);
    return kept && (sum == 0.0 || product == 0.0);
  }

  struct FlushMode
  {
    std::string name;
    unsigned int bits;
  };

  // The modes of the processor, alone and together, that it honours (FIZ, whose
  // bit is reserved before Armv8.7, where it has it); the others are named on
  // the standard output
  inline std::vector<FlushMode> flush_modes()
  {
#  if GAOL_TESTS_CONTROLFP_FLUSH
    const std::vector<FlushMode> all = { { "FZ", 0x1000000u } };
#  elif defined(__SSE2__) || defined(_M_X64) || (defined(_M_IX86_FP) && _M_IX86_FP >= 2)
    const std::vector<FlushMode> all = { { "flush-to-zero", 0x8000u }, { "denormals-are-zero", 0x0040u },
                                         { "flush-to-zero and denormals-are-zero", 0x8040u } };
#  elif defined(__aarch64__) || GAOL_TESTS_FPCR_MSVC
    const std::vector<FlushMode> all = { { "FZ", 0x1000000u }, { "FIZ", 0x1u }, { "FZ and FIZ", 0x1000001u } };
#  else
    const std::vector<FlushMode> all = { { "FZ", 0x1000000u } };
#  endif
    std::vector<FlushMode> modes;
    for (const FlushMode& m : all) {
      if (flush_honoured(m.bits)) {
        modes.push_back(m);
      } else {
        std::printf("The processor does not flush the subnormals with %s: not checked\n", m.name.c_str());
      }
    }
    return modes;
  }
#endif

  //---------------------------------------------------------------------------
  // Exact arithmetic
  //---------------------------------------------------------------------------

  // A natural number, as digits in base 2^32, least significant first, with no
  // leading zero digit (0 has no digit)
  class Natural
  {
    public:

      Natural() {}

      explicit Natural(std::uint64_t n)
      {
        for (; n != 0; n >>= 32) {
          d_.push_back(static_cast<std::uint32_t>(n));
        }
      }

      bool is_zero() const
      {
        return d_.empty();
      }

      friend Natural operator*(const Natural& a, const Natural& b)
      {
        Natural p;
        if (a.is_zero() || b.is_zero()) {
          return p;
        }
        // Pointers to the digits, and resize() rather than assign(): without
        // optimization, each operator[] and each size() of the vectors is a
        // call or more, as is each digit that assign() writes with the
        // libstdc++ of GCC 15, and the coverage build (GAOL_COVERAGE) counts
        // them with locked instructions (-fprofile-update=atomic). numbers
        // spent four fifths of its time in these products (GAOL v5)
        const std::size_t na = a.d_.size(), nb = b.d_.size();
        p.d_.resize(na + nb);
        const std::uint32_t *const da = a.d_.data();
        const std::uint32_t *const db = b.d_.data();
        std::uint32_t *const dp = p.d_.data();
        for (std::size_t i = 0; i < na; ++i) {
          std::uint64_t carry = 0;
          for (std::size_t j = 0; j < nb; ++j) {
            const std::uint64_t t = static_cast<std::uint64_t>(da[i])*db[j] + dp[i+j] + carry;
            dp[i+j] = static_cast<std::uint32_t>(t);
            carry = t >> 32;
          }
          dp[i+nb] = static_cast<std::uint32_t>(carry);
        }
        p.trim();
        return p;
      }

      friend Natural operator+(const Natural& a, const Natural& b)
      {
        const Natural& longer = (a.d_.size() >= b.d_.size()) ? a : b;
        const Natural& shorter = (a.d_.size() >= b.d_.size()) ? b : a;
        Natural s;
        s.d_.resize(longer.d_.size());
        std::uint64_t carry = 0;
        for (std::size_t i = 0; i < longer.d_.size(); ++i) {
          const std::uint64_t t = static_cast<std::uint64_t>(longer.d_[i])
            + (i < shorter.d_.size() ? shorter.d_[i] : 0u) + carry;
          s.d_[i] = static_cast<std::uint32_t>(t);
          carry = t >> 32;
        }
        if (carry != 0) {
          s.d_.push_back(static_cast<std::uint32_t>(carry));
        }
        return s;
      }

      // a - b, with a >= b
      friend Natural operator-(const Natural& a, const Natural& b)
      {
        Natural s;
        s.d_.resize(a.d_.size());
        std::int64_t borrow = 0;
        for (std::size_t i = 0; i < a.d_.size(); ++i) {
          std::int64_t t = static_cast<std::int64_t>(a.d_[i])
            - (i < b.d_.size() ? static_cast<std::int64_t>(b.d_[i]) : 0) - borrow;
          borrow = (t < 0) ? 1 : 0;
          if (t < 0) {
            t += static_cast<std::int64_t>(1) << 32;
          }
          s.d_[i] = static_cast<std::uint32_t>(t);
        }
        s.trim();
        return s;
      }

      // n*2^e, with e >= 0
      Natural shifted_left(long e) const
      {
        Natural s(*this);
        if (s.is_zero()) {
          return s;
        }
        const unsigned int bits = static_cast<unsigned int>(e % 32);
        if (bits != 0) {
          std::uint32_t carry = 0;
          for (std::size_t i = 0; i < s.d_.size(); ++i) {
            const std::uint32_t d = s.d_[i];
            s.d_[i] = (d << bits) | carry;
            carry = d >> (32 - bits);
          }
          if (carry != 0) {
            s.d_.push_back(carry);
          }
        }
        s.d_.insert(s.d_.begin(), static_cast<std::size_t>(e / 32), 0u);
        return s;
      }

      // The sign of a - b
      friend int compare(const Natural& a, const Natural& b)
      {
        if (a.d_.size() != b.d_.size()) {
          return (a.d_.size() < b.d_.size()) ? -1 : 1;
        }
        for (std::size_t i = a.d_.size(); i-- > 0; ) {
          if (a.d_[i] != b.d_[i]) {
            return (a.d_[i] < b.d_[i]) ? -1 : 1;
          }
        }
        return 0;
      }

    private:

      void trim()
      {
        while (!d_.empty() && d_.back() == 0) {
          d_.pop_back();
        }
      }

      std::vector<std::uint32_t> d_;
  };

  // A dyadic number, sign*m*2^e, which any finite double is exactly
  struct Dyadic
  {
    int sign = 0; // -1, 0 or 1
    Natural m;
    long e = 0;
  };

  // x, finite, exactly
  inline Dyadic dyadic(double x)
  {
    Dyadic r;
    if (x == 0.0) {
      return r;
    }
    r.sign = (x < 0.0) ? -1 : 1;
    int ex;
    const double f = std::frexp(std::fabs(x), &ex); // |x| = f*2^ex, f of 53 bits at most
    r.m = Natural(static_cast<std::uint64_t>(std::ldexp(f, 53)));
    r.e = static_cast<long>(ex) - 53;
    return r;
  }

  inline Dyadic operator-(Dyadic a)
  {
    a.sign = -a.sign;
    return a;
  }

  inline Dyadic operator*(const Dyadic& a, const Dyadic& b)
  {
    Dyadic p;
    if (a.sign == 0 || b.sign == 0) {
      return p;
    }
    p.sign = a.sign*b.sign;
    p.m = a.m*b.m;
    p.e = a.e + b.e;
    return p;
  }

  inline Dyadic operator+(const Dyadic& a, const Dyadic& b)
  {
    if (a.sign == 0) {
      return b;
    }
    if (b.sign == 0) {
      return a;
    }
    Dyadic s;
    s.e = (a.e < b.e) ? a.e : b.e;
    const Natural ma = a.m.shifted_left(a.e - s.e), mb = b.m.shifted_left(b.e - s.e);
    if (a.sign == b.sign) {
      s.sign = a.sign;
      s.m = ma + mb;
    } else {
      const int c = compare(ma, mb);
      if (c == 0) {
        return Dyadic();
      }
      s.sign = (c > 0) ? a.sign : b.sign;
      s.m = (c > 0) ? ma - mb : mb - ma;
    }
    return s;
  }

  inline Dyadic operator-(const Dyadic& a, const Dyadic& b)
  {
    return a + (-b);
  }

  // The sign of a - b
  inline int compare(const Dyadic& a, const Dyadic& b)
  {
    return (a - b).sign;
  }

  // A rational number, num/den with den > 0: the exact result of an operation
  struct Exact
  {
    Dyadic num;
    Dyadic den;
  };

  inline Exact exact(const Dyadic& d)
  {
    Exact r;
    r.num = d;
    r.den = dyadic(1.0);
    return r;
  }

  inline Exact exact(double x)
  {
    return exact(dyadic(x));
  }

  // n/d, with d != 0
  inline Exact quotient(const Dyadic& n, const Dyadic& d)
  {
    Exact r;
    r.num = (d.sign < 0) ? -n : n;
    r.den = (d.sign < 0) ? -d : d;
    return r;
  }

  inline Exact operator-(const Exact& a)
  {
    Exact r(a);
    r.num = -a.num;
    return r;
  }

  inline Exact operator+(const Exact& a, const Exact& b)
  {
    return quotient(a.num*b.den + b.num*a.den, a.den*b.den);
  }

  inline Exact operator*(const Exact& a, const Exact& b)
  {
    return quotient(a.num*b.num, a.den*b.den);
  }

  // The sign of a - b
  inline int compare(const Exact& a, const Exact& b)
  {
    return compare(a.num*b.den, b.num*a.den);
  }

  // The sign of x - v, x being a double, infinite or not
  inline int compare(double x, const Exact& v)
  {
    if (x == inf) {
      return 1;
    }
    if (x == -inf) {
      return -1;
    }
    return compare(dyadic(x)*v.den, v.num);
  }

  inline const Exact& min(const std::vector<Exact>& values)
  {
    std::size_t k = 0;
    for (std::size_t i = 1; i < values.size(); ++i) {
      if (compare(values[i], values[k]) < 0) {
        k = i;
      }
    }
    return values[k];
  }

  inline const Exact& max(const std::vector<Exact>& values)
  {
    std::size_t k = 0;
    for (std::size_t i = 1; i < values.size(); ++i) {
      if (compare(values[i], values[k]) > 0) {
        k = i;
      }
    }
    return values[k];
  }

  // x^n, x being finite and n >= 0
  inline Exact power(double x, int n)
  {
    Dyadic p = dyadic(1.0);
    const Dyadic d = dyadic(x);
    for (int i = 0; i < n; ++i) {
      p = p*d;
    }
    return exact(p);
  }

  //---------------------------------------------------------------------------
  // Bounds
  //---------------------------------------------------------------------------

  inline bool is_lower_bound(double l, const Exact& v)
  {
    return compare(l, v) <= 0;
  }

  inline bool is_upper_bound(double u, const Exact& v)
  {
    return compare(u, v) >= 0;
  }

  // l <= v, and no double above l is
  inline bool is_tightest_lower_bound(double l, const Exact& v)
  {
    return is_lower_bound(l, v) && !is_lower_bound(next_double(l), v);
  }

  // u >= v, and no double below u is
  inline bool is_tightest_upper_bound(double u, const Exact& v)
  {
    return is_upper_bound(u, v) && !is_upper_bound(previous_double(u), v);
  }

  // Whether [x] is the tightest interval of doubles enclosing [lo, hi]
  inline bool is_tightest_enclosure(const gaol::interval& x, const Exact& lo, const Exact& hi)
  {
    return is_tightest_lower_bound(x.left(), lo) && is_tightest_upper_bound(x.right(), hi);
  }

  inline bool is_tightest_enclosure(const gaol::interval& x, const Exact& v)
  {
    return is_tightest_enclosure(x, v, v);
  }

  inline bool is_enclosure(const gaol::interval& x, const Exact& lo, const Exact& hi)
  {
    return is_lower_bound(x.left(), lo) && is_upper_bound(x.right(), hi);
  }

  inline bool is_enclosure(const gaol::interval& x, const Exact& v)
  {
    return is_enclosure(x, v, v);
  }

  // The number of doubles strictly between the bound and the tightest bound,
  // the bound being a lower bound, respectively an upper bound (limit + 1 when
  // there are more than limit)
  inline int doubles_below_tightest(double l, const Exact& v, int limit)
  {
    int n = 0;
    double t = next_double(l);
    while (is_lower_bound(t, v) && n <= limit) {
      ++n;
      t = next_double(t);
    }
    return n;
  }

  inline int doubles_above_tightest(double u, const Exact& v, int limit)
  {
    int n = 0;
    double t = previous_double(u);
    while (is_upper_bound(t, v) && n <= limit) {
      ++n;
      t = previous_double(t);
    }
    return n;
  }

  //---------------------------------------------------------------------------
  // Random doubles
  //---------------------------------------------------------------------------

  // A deterministic generator (xorshift64)
  class Random
  {
    public:

      std::uint64_t bits()
      {
        state_ ^= state_ << 13;
        state_ ^= state_ >> 7;
        state_ ^= state_ << 17;
        return state_;
      }

      // An integer from lo to hi
      int integer(int lo, int hi)
      {
        return lo + static_cast<int>(bits() % static_cast<std::uint64_t>(hi - lo + 1));
      }

      // A double with a random sign and mantissa, and an exponent from emin to
      // emax, from -1023 to 1023 (exponents()): -1023 gives the subnormal
      // doubles and zero, which subnormal() draws of every length
      double operator()(int emin, int emax)
      {
        exponents(emin, emax);
        // The exponent, the sign, then the mantissa in make(), drawn one at a
        // time: the order in which the arguments of a call are evaluated is
        // unspecified, and GCC and Clang drew different doubles from
        // make(bits() & 1u, ...). The order kept is the one of GCC.
        const std::uint64_t biased_exponent = static_cast<std::uint64_t>(1023 + integer(emin, emax));
        const std::uint64_t sign = bits() & 1u;
        return make(sign, biased_exponent);
      }

      // A positive double with a random mantissa and an exponent from emin to
      // emax, as above
      double positive(int emin, int emax)
      {
        exponents(emin, emax);
        return make(0u, static_cast<std::uint64_t>(1023 + integer(emin, emax)));
      }

      // A subnormal double with a random sign and from 1 to 52 significant
      // bits, each number of bits as likely: from 2^-1074 to the double below
      // 2^-1022 at every scale, where the mantissas of operator() at the
      // exponent -1023, drawn over 52 bits, have 46 bits or more 127 times
      // in 128
      double subnormal()
      {
        // The number of bits, the sign, then the mantissa, one at a time as
        // in operator()
        const int length = integer(1, 52);
        const std::uint64_t sign = bits() & 1u;
        const std::uint64_t top = static_cast<std::uint64_t>(1) << (length - 1);
        const std::uint64_t b = (sign << 63) | top | (bits() & (top - 1u));
        double x;
        std::memcpy(&x, &b, sizeof x);
        return x;
      }

      // Any finite double, subnormal ones included, with a random sign,
      // mantissa and exponent
      double any()
      {
        // Drawn one at a time, as in operator()
        const std::uint64_t biased_exponent = bits() % 2047u;
        const std::uint64_t sign = bits() & 1u;
        return make(sign, biased_exponent);
      }

      // A double from lo to hi, about
      double uniform(double lo, double hi)
      {
        return lo + (hi - lo)*std::ldexp(static_cast<double>(bits() >> 11), -53);
      }

    private:

      // The biased exponent 1023 + e is 11 bits wide and 2047 is that of the
      // infinities and NaN: e from -1023 to 1023. An exponent outside spilled
      // into the sign and gave other doubles (rnd(-1074, 1023) drew normal
      // ones of exponent 974 to 1023 for -1074 to -1025, and an infinity or a
      // NaN for -1024): the program stops rather than draw them (GAOL v5)
      static void exponents(int emin, int emax)
      {
        if (emin < -1023 || emax > 1023 || emin > emax) {
          std::fprintf(stderr, "Random: the exponents from %d to %d are not within -1023 to 1023\n", emin, emax);
          std::abort();
        }
      }

      double make(std::uint64_t sign, std::uint64_t biased_exponent)
      {
        const std::uint64_t b = (sign << 63) | (biased_exponent << 52) | (bits() & 0x000FFFFFFFFFFFFFull);
        double x;
        std::memcpy(&x, &b, sizeof x);
        return x;
      }

      std::uint64_t state_ = 0x9E3779B97F4A7C15ull;
  };

  // The interval of doubles a and b, whatever their order
  inline gaol::interval hull(double a, double b)
  {
    return (a < b) ? gaol::interval(a, b) : gaol::interval(b, a);
  }
}

#endif /* GAOL_TESTS_H */
