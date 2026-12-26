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

/*!
  \file   gaol_decorated.h
  \brief  The decorated intervals of IEEE 1788-2015 (Clause 11, 12.12; GAOL v5)

  A decorated interval is an interval and a decoration, which tells what the
  evaluation that gave the interval proved of the function evaluated over its
  inputs: com (defined, continuous, and bounded on bounded inputs), dac
  (defined and continuous), def (defined), trv (nothing) and ill (no
  interval, NaI). The decoration of the result of an operation is the
  smallest of the decorations of its inputs and of the decoration that the
  operation finds for itself over the interval parts of its inputs (the min
  rule of 11.6). The interval part of a result is the result of the bare
  operation on the interval parts.

  The operations of GAOL take decorated intervals under the names they have
  for bare ones, in gaol_core and gaol (gaol_ieee1788 adds the names of the
  standard): the arithmetic operators, with a double as an exact parameter
  (x + 2.0 as x + [2]_com, a double that is no finite number giving NaI)
  and an integer as the tightest interval containing it, decorated com,
  the functions of Table 9.1 and of Table 10.5 that GAOL has, the reverse
  functions, the cancellative operations, the intersection and the union,
  which decorate their results trv (11.7.1), and the numeric and boolean
  functions, which discard the decorations and return NaN or false for NaI
  (11.7.2). They are written and read as the decorated literals of 12.11.4,
  "[1, 2]_com", by operator<<, exact_string(), operator>> and
  textToDecoratedInterval() of gaol and of gaol_ieee1788.
*/

#ifndef GAOL_DECORATED_H
#define GAOL_DECORATED_H

#include <initializer_list>
#include <iosfwd>
#include <string>
#include <type_traits>
#include <utility>

#include "gaol/core/gaol_interval_core.h"

namespace gaol_core {

  /*!
    The decorations of 11.2, in their propagation order (ill < trv < def < dac
    < com), with the values of their octets in 14.4, so that the comparisons
    of the enumeration compare them in that order (GAOL v5)
  */
  enum class decoration : unsigned char {
    ill = 0,
    trv = 4,
    def = 8,
    dac = 12,
    com = 16
  };

  //! Writes the name of the decoration d, "com", "dac", "def", "trv" or "ill", to os (GAOL v5)
  GAOL_PUBLIC std::ostream& operator<<(std::ostream& os, decoration d);

  class decorated_interval;

} // namespace gaol_core

namespace gaol_detail {
  // The decorated interval x_d, for the code of GAOL, which only makes the
  // combinations 11.4 permits (GAOL v5)
  GAOL_INLINE gaol_core::decorated_interval make_decorated(const gaol_core::interval& x, gaol_core::decoration d);
  // The interval part of x, NaI or not, without the signal of
  // interval_part(), for the code of GAOL (GAOL v5)
  GAOL_INLINE const gaol_core::interval& part(const gaol_core::decorated_interval& x);
  // Signals IntvlPartOfNaI, for decorated_interval::interval_part() (GAOL v5)
  GAOL_PUBLIC GAOL_COLD void signal_interval_part_of_nai();
}

namespace gaol_core {

  /*!
    \brief A decorated interval of IEEE 1788-2015 (GAOL v5)

    An interval and a decoration, in this order: 32 bytes with the SSE2 and
    the NEON intervals, the interval taking 16 and being aligned on 16, and
    24 where it is aligned on 8, the SSE2 intervals kept as two doubles
    (GAOL_SSE2_UNALIGNED_STORAGE, 32-bit Visual C++) and the FPU intervals
    on x86-64. No constructor takes an interval and
    a decoration: set_dec() does, and corrects the combinations that 11.4
    forbids. NaI, the decorated interval that holds no interval, has the empty
    set as its interval part and ill as its decoration.
  */
  class GAOL_PUBLIC decorated_interval {
  public:
    //! Entire_dac, newDec(Entire), the decorated entire() of 12.12.1
    decorated_interval() : x_(), d_(decoration::dac) {}
    /*!
      d-numsToInterval(l, u) of 12.12.7: newDec(interval(l, u)) where the bare
      constructor succeeds, NaI otherwise (l > u, a NaN, l = +oo or u = -oo),
      after a signal of UndefinedOperation
    */
    decorated_interval(double l, double u);
    /*!
      [d, d]_com for a finite d; NaI for an infinite d or a NaN, after a
      signal of UndefinedOperation
    */
    explicit decorated_interval(double d);
    /*!
      d-numsToInterval(l, u) where a bound is an integer: newDec of the bare
      interval(l, u), which contains the integers given, NaI where it fails
      (l > u compared as the numbers they are, a NaN), after a signal of
      UndefinedOperation. The other bound is an integer, a double or a float:
      with a long double, both are converted to doubles, as for the bare
      constructor. The conversion of an integer beyond 2^53 to a
      double lost it: decorated_interval(2^53 + 1, 2^53 + 1) was
      [2^53 + 2]_com (GAOL v5)
    */
    template <class A, class B, gaol_detail::if_integer_bounds<A, B> = 0>
    decorated_interval(A l, B u)
      : decorated_interval(gaol_detail::bounds_in_order(l, u) ? gaol_detail::double_below(l) : GAOL_INFINITY,
                           gaol_detail::double_above(u)) {}
    //! [n]_com where n is a double, the tightest interval containing the integer n otherwise, decorated com, as interval(n) (GAOL v5)
    template <class T, gaol_detail::if_integer<T> = 0>
    explicit decorated_interval(T n) : x_(n), d_(decoration::com) {}
    /*!
      Braces make bare intervals alone, never a decorated one:
      sqrt({1.0, 2.0}) is the sqrt() of interval(1.0, 2.0), and
      decorated_interval{1.0, 2.0}, x = {1.0, 2.0} or max(x, {1.0, 2.0}) do not
      compile, where decorated_interval(1.0, 2.0) does (GAOL v5). Braces round
      a decorated interval copy it, and decorated_interval{} is
      decorated_interval()
    */
    decorated_interval(std::initializer_list<double>) = delete;
    decorated_interval& operator=(std::initializer_list<double>) = delete;

    /*!
      The interval part, intervalPart() of 11.5.2: for NaI, the empty set,
      after a signal of IntvlPartOfNaI (12.12.11)
    */
    GAOL_NODISCARD interval interval_part() const
    {
      if (GAOL_UNLIKELY(d_ == decoration::ill)) {
        gaol_detail::signal_interval_part_of_nai();
      }
      return x_;
    }
    //! The decoration part, decorationPart() of 11.5.2: ill for NaI
    GAOL_NODISCARD decoration decoration_part() const { return d_; }
    //! Whether *this is NaI, isNaI() of 12.12.9
    GAOL_NODISCARD bool is_nai() const { return d_ == decoration::ill; }

  private:
    interval x_;
    decoration d_;

    decorated_interval(const interval& x, decoration d) : x_(x), d_(d) {}
    friend decorated_interval gaol_detail::make_decorated(const gaol_core::interval& x, gaol_core::decoration d);
    friend const interval& gaol_detail::part(const gaol_core::decorated_interval& x);
  };

  /*!
    newDec(x) of 11.5.1: x_com for a nonempty bounded x, x_dac for an
    unbounded one, Empty_trv for the empty set; trv too for an object that
    holds no interval, and Empty_trv after a signal of InvalidOperand where
    the mode of the thread asks for it (set_invalid_operand_mode())
  */
  GAOL_NODISCARD GAOL_INLINE decorated_interval new_dec(const interval& x);
  /*!
    setDec(x, d) of 11.5.2: x_d, but for the combinations that 11.4 forbids:
    Empty_trv for the empty set and def, dac or com, x_dac for an unbounded
    x and com; NaI for ill, after a signal of UndefinedOperation (GAOL v5)
  */
  GAOL_NODISCARD GAOL_PUBLIC decorated_interval set_dec(const interval& x, decoration d);
  //! NaI, the ill-formed decorated interval (11.3)
  GAOL_NODISCARD GAOL_INLINE decorated_interval nai();

} // namespace gaol_core

namespace gaol_detail {

  GAOL_INLINE gaol_core::decorated_interval make_decorated(const gaol_core::interval& x, gaol_core::decoration d)
  {
    return gaol_core::decorated_interval(x, d);
  }

  GAOL_INLINE const gaol_core::interval& part(const gaol_core::decorated_interval& x)
  {
    return x.x_;
  }

  /*
    For the templates of an integer that take a decorated interval first
    (GAOL v5): D is deduced from it, a decorated_interval or a type that
    converts to a reference to one, and nothing is deduced from braces, which
    leave the call to the bare function
  */
  template <class D>
  using if_decorated = typename std::enable_if<std::is_convertible<const D&, const gaol_core::decorated_interval&>::value, int>::type;

  // The smaller of two decorations in the propagation order (the min rule of 11.6)
  GAOL_INLINE gaol_core::decoration dec_min(gaol_core::decoration a, gaol_core::decoration b)
  {
    return b < a ? b : a;
  }

  /*
    Whether r has an infinite bound (GAOL v5): with the SSE2 and the NEON
    intervals, whose stored bounds are <-l, r>, whether a lane is +oo, one
    comparison of the two lanes at once, quiet (cmpeqpd raises nothing on the
    quiet NaN of the empty set) or on their bits; on the bits of the bounds
    with the FPU intervals
  */
  GAOL_INLINE bool dec_unbounded(const gaol_core::interval& r)
  {
#if GAOL_USING_SSE2_INSTRUCTIONS
    return _mm_movemask_pd(_mm_cmpeq_pd(r.get_xmminterval(), _mm_set1_pd(GAOL_INFINITY))) != 0;
#elif GAOL_USING_NEON_INSTRUCTIONS
    const uint64x2_t infinite = vceqq_u64(vreinterpretq_u64_f64(r.get_neoninterval()), vdupq_n_u64(0x7ff0000000000000ULL));
    return (vgetq_lane_u64(infinite, 0) | vgetq_lane_u64(infinite, 1)) != 0u;
#else
    return bound_bits(r.left()) == 0xfff0000000000000ULL || bound_bits(r.right()) == 0x7ff0000000000000ULL;
#endif
  }

  /*
    newDec's decoration of x (11.5.1): com for a nonempty bounded x, dac for an
    unbounded one, trv for the empty set and for an object that holds no
    interval (GAOL v5). is_empty() does not tell all of these: it is false for
    the lanes of [+oo, +oo], and for subnormal bounds in the wrong order in a
    mode that reads them as zeros, and an operation given such an object while
    the InvalidOperand mode is on returns the empty set, which 11.4 lets be
    decorated trv only. Two bounds that l < r tells apart are those of an
    interval; the others are read as bits, which no mode changes: a point,
    whose bits are the same, holds a number if it is finite, and the rest,
    [-0, 0] or two subnormals read as zeros, is compared as bounds
  */
  GAOL_INLINE gaol_core::decoration new_decoration(const gaol_core::interval& x)
  {
    const double l = x.left(), r = x.right();
    if (opaque_less(l, r)) {
      return dec_unbounded(x) ? gaol_core::decoration::dac : gaol_core::decoration::com;
    }
    const bool holds = bound_bits(l) == bound_bits(r) ? (bound_bits(l) << 1) < 0xffe0000000000000ULL
                                                      : bound_less_equal(l, r);
    return holds ? gaol_core::decoration::com : gaol_core::decoration::trv;
  }

  /*
    The decoration of the result r of an operation defined and continuous
    over its inputs, d being the smallest of their decorations: com becomes
    dac where r is unbounded (the overflow of 11.9). Inputs decorated com are
    bounded and nonempty, and an empty input has trv or ill already (11.4)
  */
  GAOL_INLINE gaol_core::decoration dec_continuous(gaol_core::decoration d, const gaol_core::interval& r)
  {
    if (d == gaol_core::decoration::com && dec_unbounded(r)) {
      d = gaol_core::decoration::dac;
    }
    return d;
  }

  /*
    The decoration of the result r of an operation, d being the smallest of
    the decorations of its inputs, and inside whether its inputs lie inside
    its domain, where it is continuous: trv where they do not
  */
  GAOL_INLINE gaol_core::decoration dec_partial(gaol_core::decoration d, bool inside, const gaol_core::interval& r)
  {
    return inside ? dec_continuous(d, r) : dec_min(d, gaol_core::decoration::trv);
  }

  // Whether the double d is a finite number, which a decorated operation takes
  // as the exact parameter [d]_com (GAOL v5: NaI otherwise)
  GAOL_INLINE bool dec_parameter(double d)
  {
    return (bound_bits(d) & 0x7ff0000000000000ULL) != 0x7ff0000000000000ULL;
  }

  // Whether the nonempty interval x does not hold 0, on the bounds compared as
  // bounds, which no flush to zero changes (GAOL v5)
  GAOL_INLINE bool dec_without_zero(const gaol_core::interval& x)
  {
    return bound_greater(x.left(), 0.0) || bound_less(x.right(), 0.0);
  }

  // The decorated functions of the library, which the templates of gaol_core
  // below call and describe (GAOL v5)
  namespace dec {
  using gaol_core::decorated_interval;
  GAOL_PUBLIC decorated_interval inverse(const decorated_interval& x);
  GAOL_PUBLIC decorated_interval sqr(const decorated_interval& x);
  GAOL_PUBLIC decorated_interval sqrt(const decorated_interval& x);
  GAOL_PUBLIC decorated_interval fma(const decorated_interval& x, const decorated_interval& y, const decorated_interval& z);
  GAOL_PUBLIC decorated_interval gaol_pown_ll(const decorated_interval& x, long long e);
  GAOL_PUBLIC decorated_interval pow_standard(const decorated_interval& x, const decorated_interval& y);
  GAOL_PUBLIC decorated_interval gaol_pow_hybrid(const decorated_interval& x, const decorated_interval& y);
  GAOL_PUBLIC decorated_interval gaol_pow_real(const decorated_interval& x, double p);
  GAOL_PUBLIC decorated_interval exp(const decorated_interval& x);
  GAOL_PUBLIC decorated_interval exp2(const decorated_interval& x);
  GAOL_PUBLIC decorated_interval exp10(const decorated_interval& x);
  GAOL_PUBLIC decorated_interval expm1(const decorated_interval& x);
  GAOL_PUBLIC decorated_interval exp2m1(const decorated_interval& x);
  GAOL_PUBLIC decorated_interval exp10m1(const decorated_interval& x);
  GAOL_PUBLIC decorated_interval log(const decorated_interval& x);
  GAOL_PUBLIC decorated_interval log2(const decorated_interval& x);
  GAOL_PUBLIC decorated_interval log10(const decorated_interval& x);
  GAOL_PUBLIC decorated_interval log1p(const decorated_interval& x);
  GAOL_PUBLIC decorated_interval log2p1(const decorated_interval& x);
  GAOL_PUBLIC decorated_interval log10p1(const decorated_interval& x);
  GAOL_PUBLIC decorated_interval compoundm1(const decorated_interval& x, const decorated_interval& y);
  GAOL_PUBLIC decorated_interval sin(const decorated_interval& x);
  GAOL_PUBLIC decorated_interval cos(const decorated_interval& x);
  GAOL_PUBLIC decorated_interval tan(const decorated_interval& x);
  GAOL_PUBLIC decorated_interval asin(const decorated_interval& x);
  GAOL_PUBLIC decorated_interval acos(const decorated_interval& x);
  GAOL_PUBLIC decorated_interval atan(const decorated_interval& x);
  GAOL_PUBLIC decorated_interval atan2(const decorated_interval& y, const decorated_interval& x);
  GAOL_PUBLIC decorated_interval sinpi(const decorated_interval& x);
  GAOL_PUBLIC decorated_interval cospi(const decorated_interval& x);
  GAOL_PUBLIC decorated_interval tanpi(const decorated_interval& x);
  GAOL_PUBLIC decorated_interval asinpi(const decorated_interval& x);
  GAOL_PUBLIC decorated_interval acospi(const decorated_interval& x);
  GAOL_PUBLIC decorated_interval atanpi(const decorated_interval& x);
  GAOL_PUBLIC decorated_interval atan2pi(const decorated_interval& y, const decorated_interval& x);
  GAOL_PUBLIC decorated_interval sinh(const decorated_interval& x);
  GAOL_PUBLIC decorated_interval cosh(const decorated_interval& x);
  GAOL_PUBLIC decorated_interval tanh(const decorated_interval& x);
  GAOL_PUBLIC decorated_interval asinh(const decorated_interval& x);
  GAOL_PUBLIC decorated_interval acosh(const decorated_interval& x);
  GAOL_PUBLIC decorated_interval atanh(const decorated_interval& x);
  GAOL_PUBLIC decorated_interval sign(const decorated_interval& x);
  GAOL_PUBLIC decorated_interval ceil(const decorated_interval& x);
  GAOL_PUBLIC decorated_interval floor(const decorated_interval& x);
  GAOL_PUBLIC decorated_interval trunc(const decorated_interval& x);
  GAOL_PUBLIC decorated_interval round_ties_to_even(const decorated_interval& x);
  GAOL_PUBLIC decorated_interval round_ties_to_away(const decorated_interval& x);
  GAOL_PUBLIC decorated_interval abs(const decorated_interval& x);
  GAOL_PUBLIC decorated_interval min(const decorated_interval& x, const decorated_interval& y);
  GAOL_PUBLIC decorated_interval max(const decorated_interval& x, const decorated_interval& y);
  GAOL_PUBLIC decorated_interval hypot(const decorated_interval& x, const decorated_interval& y);
  GAOL_PUBLIC decorated_interval rsqrt(const decorated_interval& x);
  GAOL_PUBLIC decorated_interval erf(const decorated_interval& x);
  GAOL_PUBLIC decorated_interval erfc(const decorated_interval& x);
  GAOL_PUBLIC decorated_interval cancel_minus(const decorated_interval& x, const decorated_interval& y);
  GAOL_PUBLIC decorated_interval cancel_plus(const decorated_interval& x, const decorated_interval& y);
  GAOL_PUBLIC decorated_interval integer(const decorated_interval& x);
  GAOL_PUBLIC std::string exact_string(const decorated_interval& x);
  GAOL_PUBLIC std::string interval_to_text(const decorated_interval& x);
  } // namespace dec

} // namespace gaol_detail

namespace gaol_core {

  GAOL_INLINE decorated_interval nai()
  {
    return gaol_detail::make_decorated(interval::emptyset(), decoration::ill);
  }

  GAOL_INLINE decorated_interval new_dec(const interval& x)
  {
    if (gaol_detail::invalid_operand(x)) {
      return gaol_detail::make_decorated(interval::emptyset(), decoration::trv);
    }
    return gaol_detail::make_decorated(x, gaol_detail::new_decoration(x));
  }

  // The sum, the difference and the product, defined and continuous everywhere (Table 9.1)
  GAOL_NODISCARD GAOL_INLINE decorated_interval operator+(const decorated_interval& x, const decorated_interval& y)
  {
    const interval r = gaol_detail::part(x) + gaol_detail::part(y);
    return gaol_detail::make_decorated(r, gaol_detail::dec_continuous(gaol_detail::dec_min(x.decoration_part(), y.decoration_part()), r));
  }

  GAOL_NODISCARD GAOL_INLINE decorated_interval operator-(const decorated_interval& x, const decorated_interval& y)
  {
    const interval r = gaol_detail::part(x) - gaol_detail::part(y);
    return gaol_detail::make_decorated(r, gaol_detail::dec_continuous(gaol_detail::dec_min(x.decoration_part(), y.decoration_part()), r));
  }

  GAOL_NODISCARD GAOL_INLINE decorated_interval operator*(const decorated_interval& x, const decorated_interval& y)
  {
    const interval r = gaol_detail::part(x) * gaol_detail::part(y);
    return gaol_detail::make_decorated(r, gaol_detail::dec_continuous(gaol_detail::dec_min(x.decoration_part(), y.decoration_part()), r));
  }

  // The quotient, defined where y does not hold 0 (Table 9.1)
  GAOL_NODISCARD GAOL_INLINE decorated_interval operator/(const decorated_interval& x, const decorated_interval& y)
  {
    // The domain tested before the quotient, in the modes of the program (see
    // gaol_decorated.cpp)
    const bool inside = gaol_detail::dec_without_zero(gaol_detail::part(y));
    const interval r = gaol_detail::part(x) / gaol_detail::part(y);
    return gaol_detail::make_decorated(r, gaol_detail::dec_partial(gaol_detail::dec_min(x.decoration_part(), y.decoration_part()),
                                                                   inside, r));
  }

  //! -x, defined and continuous everywhere
  GAOL_NODISCARD GAOL_INLINE decorated_interval operator-(const decorated_interval& x)
  {
    return gaol_detail::make_decorated(-gaol_detail::part(x), x.decoration_part());
  }

  //! +x: x
  GAOL_NODISCARD GAOL_INLINE decorated_interval operator+(const decorated_interval& x)
  {
    return x;
  }

  /*
    The operators with a double d, the exact parameter [d]_com (GAOL v5): NaI
    for an infinite d or a NaN; x / 0.0 is Empty_trv, the quotient having no
    value at all
  */
  GAOL_NODISCARD GAOL_PUBLIC decorated_interval operator+(const decorated_interval& x, double d);
  GAOL_NODISCARD GAOL_PUBLIC decorated_interval operator+(double d, const decorated_interval& x);
  GAOL_NODISCARD GAOL_PUBLIC decorated_interval operator-(const decorated_interval& x, double d);
  GAOL_NODISCARD GAOL_PUBLIC decorated_interval operator-(double d, const decorated_interval& x);
  GAOL_NODISCARD GAOL_PUBLIC decorated_interval operator*(const decorated_interval& x, double d);
  GAOL_NODISCARD GAOL_PUBLIC decorated_interval operator*(double d, const decorated_interval& x);
  GAOL_NODISCARD GAOL_PUBLIC decorated_interval operator/(const decorated_interval& x, double d);
  GAOL_NODISCARD GAOL_PUBLIC decorated_interval operator/(double d, const decorated_interval& x);

  GAOL_INLINE decorated_interval& operator+=(decorated_interval& x, const decorated_interval& y) { return x = x + y; }
  GAOL_INLINE decorated_interval& operator-=(decorated_interval& x, const decorated_interval& y) { return x = x - y; }
  GAOL_INLINE decorated_interval& operator*=(decorated_interval& x, const decorated_interval& y) { return x = x * y; }
  GAOL_INLINE decorated_interval& operator/=(decorated_interval& x, const decorated_interval& y) { return x = x / y; }
  GAOL_INLINE decorated_interval& operator+=(decorated_interval& x, double d) { return x = x + d; }
  GAOL_INLINE decorated_interval& operator-=(decorated_interval& x, double d) { return x = x - d; }
  GAOL_INLINE decorated_interval& operator*=(decorated_interval& x, double d) { return x = x * d; }
  GAOL_INLINE decorated_interval& operator/=(decorated_interval& x, double d) { return x = x / d; }

  /*
    The operators with an integer n, in either order (GAOL v5): with the
    double n where it is one for certain (every int), with the decorated
    interval(n), the tightest interval containing n decorated com,
    otherwise, as the bare operators do (interval::operator+=(T))
  */
  template <class T, gaol_detail::if_integer<T> = 0>
  GAOL_NODISCARD GAOL_INLINE decorated_interval operator+(const decorated_interval& x, T n)
  {
    return gaol_detail::integer_is_double(n) ? x + gaol_detail::double_of_integer(n) : x + decorated_interval(n);
  }
  template <class T, gaol_detail::if_integer<T> = 0>
  GAOL_NODISCARD GAOL_INLINE decorated_interval operator+(T n, const decorated_interval& x)
  {
    return x + n;
  }
  template <class T, gaol_detail::if_integer<T> = 0>
  GAOL_NODISCARD GAOL_INLINE decorated_interval operator-(const decorated_interval& x, T n)
  {
    return gaol_detail::integer_is_double(n) ? x - gaol_detail::double_of_integer(n) : x - decorated_interval(n);
  }
  template <class T, gaol_detail::if_integer<T> = 0>
  GAOL_NODISCARD GAOL_INLINE decorated_interval operator-(T n, const decorated_interval& x)
  {
    return gaol_detail::integer_is_double(n) ? gaol_detail::double_of_integer(n) - x : decorated_interval(n) - x;
  }
  template <class T, gaol_detail::if_integer<T> = 0>
  GAOL_NODISCARD GAOL_INLINE decorated_interval operator*(const decorated_interval& x, T n)
  {
    return gaol_detail::integer_is_double(n) ? x * gaol_detail::double_of_integer(n) : x * decorated_interval(n);
  }
  template <class T, gaol_detail::if_integer<T> = 0>
  GAOL_NODISCARD GAOL_INLINE decorated_interval operator*(T n, const decorated_interval& x)
  {
    return x * n;
  }
  template <class T, gaol_detail::if_integer<T> = 0>
  GAOL_NODISCARD GAOL_INLINE decorated_interval operator/(const decorated_interval& x, T n)
  {
    return gaol_detail::integer_is_double(n) ? x / gaol_detail::double_of_integer(n) : x / decorated_interval(n);
  }
  template <class T, gaol_detail::if_integer<T> = 0>
  GAOL_NODISCARD GAOL_INLINE decorated_interval operator/(T n, const decorated_interval& x)
  {
    return gaol_detail::integer_is_double(n) ? gaol_detail::double_of_integer(n) / x : decorated_interval(n) / x;
  }
  template <class T, gaol_detail::if_integer<T> = 0>
  GAOL_INLINE decorated_interval& operator+=(decorated_interval& x, T n) { return x = x + n; }
  template <class T, gaol_detail::if_integer<T> = 0>
  GAOL_INLINE decorated_interval& operator-=(decorated_interval& x, T n) { return x = x - n; }
  template <class T, gaol_detail::if_integer<T> = 0>
  GAOL_INLINE decorated_interval& operator*=(decorated_interval& x, T n) { return x = x * n; }
  template <class T, gaol_detail::if_integer<T> = 0>
  GAOL_INLINE decorated_interval& operator/=(decorated_interval& x, T n) { return x = x / n; }

  /*
    Braces make bare intervals alone (GAOL v5). {1.0, 2.0} could make a
    decorated_interval as well as an interval, and sqrt({1.0, 2.0}) was
    ambiguous. The decorated functions that share the name of a bare one are
    therefore templates whose parameter does nothing: of two functions that
    suit a call as well, C++ takes the one that is no template, the bare one. A
    call with a decorated interval leaves no choice, the bare functions taking
    none, and max(x, {1.0, 2.0}) finds the deleted constructor. A class of
    their own for the operands, which braces could not make either, would not
    do: min(x, y) would convert to it and lose to std::min(), which converts
    nothing, in a program that opens std. The operators stay plain functions,
    braces being no operand of theirs. These templates call the functions of
    the library, in gaol_detail::dec.
  */
#define GAOL_DECORATED_FUNCTION(name) \
  template <int = 0> \
  GAOL_NODISCARD GAOL_INLINE decorated_interval name(const decorated_interval& x) { return gaol_detail::dec::name(x); }
#define GAOL_DECORATED_FUNCTION_2(name, x, y) \
  template <int = 0> \
  GAOL_NODISCARD GAOL_INLINE decorated_interval name(const decorated_interval& x, const decorated_interval& y) \
  { return gaol_detail::dec::name(x, y); }

  /*
    The functions of Table 9.1 and of Table 10.5 that GAOL has, under GAOL's
    names (GAOL v5): the interval part is the result of the bare function,
    the decoration the min rule of 11.6 with the strongest local decoration
    (12.12.2)
  */
  GAOL_DECORATED_FUNCTION(inverse)
  GAOL_DECORATED_FUNCTION(sqr)
  GAOL_DECORATED_FUNCTION(sqrt)
  template <int = 0>
  GAOL_NODISCARD GAOL_INLINE decorated_interval fma(const decorated_interval& x, const decorated_interval& y, const decorated_interval& z)
  { return gaol_detail::dec::fma(x, y, z); }
  //! x^e, pown of Table 9.1
  template <int = 0>
  GAOL_NODISCARD GAOL_INLINE decorated_interval gaol_pown_ll(const decorated_interval& x, long long e) { return gaol_detail::dec::gaol_pown_ll(x, e); }
  //! pow of Table 9.1, gaol_ieee1788::pow() (pow_standard())
  GAOL_DECORATED_FUNCTION_2(pow_standard, x, y)
  /*!
    GAOL's pow, gaol::pow(x, y): decorated as the function it computes, the
    integer power for a point integer y, the standard pow otherwise, where
    x = 0 and y = 0 has the value 1 of the integer power, so that pow over
    [0, 1] x [0, 1] is defined but not continuous: def (GAOL v5)
  */
  GAOL_DECORATED_FUNCTION_2(gaol_pow_hybrid, x, y)
  //! gaol::pow(x, p) of a double p: the integer power for an integer p, the standard pow otherwise
  template <int = 0>
  GAOL_NODISCARD GAOL_INLINE decorated_interval gaol_pow_real(const decorated_interval& x, double p) { return gaol_detail::dec::gaol_pow_real(x, p); }
  /*!
    rootn of Table 10.5, for an integer q of any type: defined everywhere for
    an odd q > 0, on [0, +oo] for an even one, where x does not hold 0 for an
    odd q < 0, on (0, +oo] for an even one; nth_root(x, 0) is Empty_trv, as
    GAOL's nth_root(x, 0) is empty
  */
  template <class D, class T, gaol_detail::if_decorated<D> = 0, gaol_detail::if_integer<T> = 0>
  GAOL_NODISCARD GAOL_INLINE decorated_interval nth_root(const D& operand, T q)
  {
    const decorated_interval& x = operand;
    const interval& a = gaol_detail::part(x);
    if (q == 0) {
      // The empty set, by the bare function, which checks its operand
      return x.is_nai() ? nai() : gaol_detail::make_decorated(nth_root(a, q), decoration::trv);
    }
    const bool odd = (q % 2) != 0;
    const bool inside = !gaol_detail::integer_is_negative(q) ? (odd || gaol_detail::bound_greater_equal(a.left(), 0.0))
                        : (odd ? gaol_detail::dec_without_zero(a) : gaol_detail::bound_greater(a.left(), 0.0));
    const interval r = nth_root(a, q);
    return gaol_detail::make_decorated(r, gaol_detail::dec_partial(x.decoration_part(), inside, r));
  }

  GAOL_DECORATED_FUNCTION(exp)
  GAOL_DECORATED_FUNCTION(exp2)
  GAOL_DECORATED_FUNCTION(exp10)
  GAOL_DECORATED_FUNCTION(expm1)
  GAOL_DECORATED_FUNCTION(exp2m1)
  GAOL_DECORATED_FUNCTION(exp10m1)
  GAOL_DECORATED_FUNCTION(log)
  GAOL_DECORATED_FUNCTION(log2)
  GAOL_DECORATED_FUNCTION(log10)
  GAOL_DECORATED_FUNCTION(log1p)
  GAOL_DECORATED_FUNCTION(log2p1)
  GAOL_DECORATED_FUNCTION(log10p1)
  GAOL_DECORATED_FUNCTION_2(compoundm1, x, y)

  GAOL_DECORATED_FUNCTION(sin)
  GAOL_DECORATED_FUNCTION(cos)
  GAOL_DECORATED_FUNCTION(tan)
  GAOL_DECORATED_FUNCTION(asin)
  GAOL_DECORATED_FUNCTION(acos)
  GAOL_DECORATED_FUNCTION(atan)
  GAOL_DECORATED_FUNCTION_2(atan2, y, x)
  GAOL_DECORATED_FUNCTION(sinpi)
  GAOL_DECORATED_FUNCTION(cospi)
  GAOL_DECORATED_FUNCTION(tanpi)
  GAOL_DECORATED_FUNCTION(asinpi)
  GAOL_DECORATED_FUNCTION(acospi)
  GAOL_DECORATED_FUNCTION(atanpi)
  GAOL_DECORATED_FUNCTION_2(atan2pi, y, x)
  GAOL_DECORATED_FUNCTION(sinh)
  GAOL_DECORATED_FUNCTION(cosh)
  GAOL_DECORATED_FUNCTION(tanh)
  GAOL_DECORATED_FUNCTION(asinh)
  GAOL_DECORATED_FUNCTION(acosh)
  GAOL_DECORATED_FUNCTION(atanh)

  GAOL_DECORATED_FUNCTION(sign)
  GAOL_DECORATED_FUNCTION(ceil)
  GAOL_DECORATED_FUNCTION(floor)
  GAOL_DECORATED_FUNCTION(trunc)
  GAOL_DECORATED_FUNCTION(round_ties_to_even)
  GAOL_DECORATED_FUNCTION(round_ties_to_away)
  GAOL_DECORATED_FUNCTION(abs)
  GAOL_DECORATED_FUNCTION_2(min, x, y)
  GAOL_DECORATED_FUNCTION_2(max, x, y)
  GAOL_DECORATED_FUNCTION_2(hypot, x, y)
  GAOL_DECORATED_FUNCTION(rsqrt)
  GAOL_DECORATED_FUNCTION(erf)
  GAOL_DECORATED_FUNCTION(erfc)

  /*
    The operations that are not interval extensions of point functions,
    decorated trv (11.7.1), NaI for a NaI input: the intersection and the
    union, cancel_minus() and cancel_plus(), integer() and the relational
    division % of GAOL (GAOL v5)
  */
  GAOL_NODISCARD GAOL_PUBLIC decorated_interval operator&(const decorated_interval& x, const decorated_interval& y);
  GAOL_NODISCARD GAOL_PUBLIC decorated_interval operator|(const decorated_interval& x, const decorated_interval& y);
  GAOL_DECORATED_FUNCTION_2(cancel_minus, x, y)
  GAOL_DECORATED_FUNCTION_2(cancel_plus, x, y)
  GAOL_DECORATED_FUNCTION(integer)
  GAOL_NODISCARD GAOL_PUBLIC decorated_interval operator%(const decorated_interval& x, const decorated_interval& y);

#undef GAOL_DECORATED_FUNCTION
#undef GAOL_DECORATED_FUNCTION_2

  /*
    The two-output division of 12.12.3, the numeric functions of 12.12.8 and
    the boolean functions of 12.12.9 of the decorated intervals are in
    gaol_ieee1788, under the names of the standard, with their bare versions
    (gaol/gaol_ieee1788.h)
  */
  //! equal() of 10.5.10: the same interval parts, false for NaI
  GAOL_NODISCARD GAOL_PUBLIC bool operator==(const decorated_interval& x, const decorated_interval& y);
  //! The negation of ==, false for NaI as the other comparisons are
  GAOL_NODISCARD GAOL_PUBLIC bool operator!=(const decorated_interval& x, const decorated_interval& y);

  /*!
    Writes x (GAOL v5): its interval part as operator<< writes an interval, in
    the format of the intervals (interval::format()), and its decoration after
    it, "[1, 2]_com", "[empty]_trv"; "[nai]" for NaI. The width of os applies
    to the whole. In the bounds format, the default one, and in the hexa one,
    the text is a decorated literal of IEEE 1788-2015 (12.11.4), which
    operator>> and textToDecoratedInterval() read.
  */
  GAOL_PUBLIC std::ostream& operator<<(std::ostream& os, const decorated_interval& x);
  /*!
    Reads a decorated interval, written on a line, from is (GAOL v5), as
    operator>> does an interval: the blanks before the line are skipped, and at
    the end of the input failbit is set and x is left as it was. The line is
    read as gaol::textToDecoratedInterval() reads a text. One that gives NaI,
    but for "[nai]", sets failbit and signals UndefinedOperation, x being NaI,
    and throws no error of GAOL: "[2, 1]", which operator>> of an interval
    reads as the empty set, and a line that is no expression, for which it
    throws std::invalid_argument.
  */
  GAOL_PUBLIC std::istream& operator>>(std::istream& is, decorated_interval& x);
  /*!
    The exact text of x (GAOL v5): exact_string() of its interval part,
    followed by its decoration, "[0x1p+0, 0x1p+1]_com"; "[nai]" for NaI.
    textToDecoratedInterval() reads it back as x, a zero bound but for its
    sign.
  */
  template <int = 0>
  GAOL_NODISCARD GAOL_INLINE std::string exact_string(const decorated_interval& x) { return gaol_detail::dec::exact_string(x); }

} // namespace gaol_core

#endif /* GAOL_DECORATED_H */
