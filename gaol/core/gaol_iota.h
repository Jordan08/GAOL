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

/*!
  \file   gaol_iota.h
  \brief  The total intervals: an interval and the flag iota (GAOL v5)

  A function applied outside its domain has no value there: sqrt(-1) is no
  number. Total interval arithmetic (P. Filiol, T. Bollengier, L. Jaulin and
  J.-C. Le Lann, "A new interval arithmetic to generate the complementary of
  contractors", https://webperso.ensta.fr/jaulin/paper_iota.pdf) adds one
  element to the real numbers, iota, "not a number", with f(iota) = iota and
  f(x) = iota outside the domain of f. A total interval is then an interval,
  or an interval and iota: the image of [x] by f is f([x] inter dom f), with
  iota where [x] holds iota or is not inside dom f.

  total_interval is that pair. Its interval part is what the bare function
  gives; has_iota() tells whether an operation that led to it was applied
  outside its domain, or whether it was made with iota. A decorated interval
  holds the flag too (decorated_interval::has_iota()), in a value of its
  decoration below trv. iota is no part of IEEE 1788-2015.

  This file is included by gaol/gaol_interval.h.
*/

#ifndef GAOL_IOTA_H
#define GAOL_IOTA_H

#include <initializer_list>
#include <istream>
#include <ostream>
#include <string>
#include <type_traits>

#include "gaol/core/gaol_marked_interval.h"
#include "gaol/core/gaol_decorated.h"

namespace gaol_core {
  class total_interval;
} // namespace gaol_core

namespace gaol_detail {
  /*
    The rules of the flag iota (gaol/core/gaol_marked_interval.h, GAOL v5): an
    operation keeps the iota of its inputs, adds it where they leave its
    domain, and an intersection holds it where both inputs do. Continuity does
    not count
  */
  struct iota_mark {
    using type = bool;
    static GAOL_INLINE type join(type a, type b) { return a || b; }
    static GAOL_INLINE type meet(type a, type b) { return a && b; }
    static GAOL_INLINE type continuous(type m, const gaol_core::interval&) { return m; }
    static GAOL_INLINE type jumps_at_bound(type m) { return m; }
    static GAOL_INLINE type discontinuous(type m) { return m; }
    static GAOL_INLINE type outside_domain(type) { return true; }
    static GAOL_INLINE type not_point_function(type m) { return m; }
    static GAOL_INLINE type no_value(type m) { return m; }
    static GAOL_INLINE bool invalid(type) { return false; }
  };
} // namespace gaol_detail

namespace gaol_core {

  /*!
    \brief A total interval: an interval, and iota or not (GAOL v5)

    The interval and the flag, 32 bytes with the SSE2 and the NEON intervals.
    A total interval made from numbers, from a bare interval or from a
    decorated one without iota does not hold iota: only_iota() and
    with_iota() make one that does, and the operations do.
  */
  class GAOL_PUBLIC total_interval
    : public marked_interval<total_interval, interval, gaol_detail::iota_mark> {
  public:
    //! [-oo, +oo], without iota
    total_interval() : marked_interval(interval(), false) {}
    //! x, without iota
    explicit total_interval(const interval& x) : marked_interval(x, false) {}
    //! interval(l, u), without iota: the empty set where it is, after its signal of UndefinedOperation
    total_interval(double l, double u) : marked_interval(interval(l, u), false) {}
    //! interval(d), without iota
    explicit total_interval(double d) : marked_interval(interval(d), false) {}
    //! interval(l, u) where a bound is an integer, without iota
    template <class A, class B, gaol_detail::if_integer_bounds<A, B> = 0>
    total_interval(A l, B u) : marked_interval(interval(l, u), false) {}
    //! interval(n) of an integer n, without iota
    template <class T, gaol_detail::if_integer<T> = 0>
    explicit total_interval(T n) : marked_interval(interval(n), false) {}
    /*!
      The interval part of x, with iota where x holds it. For NaI, the empty
      set without iota, after the signal of IntvlPartOfNaI that its interval
      part gives
    */
    explicit total_interval(const decorated_interval& x) : marked_interval(x.interval_part(), x.has_iota()) {}
    /*!
      Braces round numbers make no total_interval, as for decorated_interval;
      total_interval x{y}, y an interval, is the explicit total_interval x(y).
      x = {} assigns total_interval(), [-oo, +oo] without iota (decided on
      2026-12-28)
    */
    total_interval(std::initializer_list<double>) = delete;

    /*!
      x = d and x = n assign total_interval(d) and total_interval(n), x = y, y a
      bare interval, total_interval(y), without iota, and x = d, d a decorated
      interval, total_interval(d), its interval part and its iota (GAOL v5,
      decided on 2026-12-28). Templates, whose types braces do not give, so
      that x = {} stays x = total_interval() and x = {2.0} does not compile. A
      type that converts to a decorated interval too is assigned as one
    */
    template <class T, typename std::enable_if<std::is_arithmetic<T>::value, int>::type = 0>
    total_interval& operator=(T n) { return *this = total_interval(n); }
    template <class T, typename std::enable_if<std::is_convertible<const T&, decorated_interval>::value
                                               && !std::is_convertible<const T&, total_interval>::value, int>::type = 0>
    total_interval& operator=(const T& y)
    {
      const decorated_interval& d = y;
      return *this = total_interval(d);
    }
    template <class T, typename std::enable_if<std::is_convertible<const T&, interval>::value
                                               && !std::is_convertible<const T&, decorated_interval>::value
                                               && !std::is_convertible<const T&, total_interval>::value, int>::type = 0>
    total_interval& operator=(const T& y)
    {
      const interval& bare = y;
      return *this = total_interval(bare);
    }

    //! x U {iota}
    GAOL_NODISCARD static total_interval with_iota(const interval& x) { return total_interval(x, true); }
    //! {iota}: the empty set and iota
    GAOL_NODISCARD static total_interval only_iota() { return total_interval(interval::emptyset(), true); }

    //! The interval part: the real numbers of *this
    GAOL_NODISCARD interval interval_part() const { return x_; }
    //! Whether *this holds iota
    GAOL_NODISCARD bool has_iota() const { return m_; }

  private:
    total_interval(const interval& x, bool iota) : marked_interval(x, iota) {}
    friend struct gaol_detail::marked_access;
  };

} // namespace gaol_core

namespace gaol_detail {

  // As if_decorated, for the templates of an integer that take a total interval first
  template <class D>
  using if_iota = typename std::enable_if<std::is_convertible<const D&, const gaol_core::total_interval&>::value, int>::type;

  // The functions of the total intervals of the library, which the templates
  // of gaol_core below call (GAOL v5)
  namespace total {
  using gaol_core::total_interval;
  GAOL_PUBLIC total_interval inverse(const total_interval& x);
  GAOL_PUBLIC total_interval sqr(const total_interval& x);
  GAOL_PUBLIC total_interval sqrt(const total_interval& x);
  GAOL_PUBLIC total_interval fma(const total_interval& x, const total_interval& y, const total_interval& z);
  GAOL_PUBLIC total_interval gaol_pown_ll(const total_interval& x, long long e);
  GAOL_PUBLIC total_interval pow_standard(const total_interval& x, const total_interval& y);
  GAOL_PUBLIC total_interval gaol_pow_hybrid(const total_interval& x, const total_interval& y);
  GAOL_PUBLIC total_interval gaol_pow_real(const total_interval& x, double p);
  GAOL_PUBLIC total_interval exp(const total_interval& x);
  GAOL_PUBLIC total_interval exp2(const total_interval& x);
  GAOL_PUBLIC total_interval exp10(const total_interval& x);
  GAOL_PUBLIC total_interval expm1(const total_interval& x);
  GAOL_PUBLIC total_interval exp2m1(const total_interval& x);
  GAOL_PUBLIC total_interval exp10m1(const total_interval& x);
  GAOL_PUBLIC total_interval log(const total_interval& x);
  GAOL_PUBLIC total_interval log2(const total_interval& x);
  GAOL_PUBLIC total_interval log10(const total_interval& x);
  GAOL_PUBLIC total_interval log1p(const total_interval& x);
  GAOL_PUBLIC total_interval log2p1(const total_interval& x);
  GAOL_PUBLIC total_interval log10p1(const total_interval& x);
  GAOL_PUBLIC total_interval compoundm1(const total_interval& x, const total_interval& y);
  GAOL_PUBLIC total_interval sin(const total_interval& x);
  GAOL_PUBLIC total_interval cos(const total_interval& x);
  GAOL_PUBLIC total_interval tan(const total_interval& x);
  GAOL_PUBLIC total_interval asin(const total_interval& x);
  GAOL_PUBLIC total_interval acos(const total_interval& x);
  GAOL_PUBLIC total_interval atan(const total_interval& x);
  GAOL_PUBLIC total_interval atan2(const total_interval& y, const total_interval& x);
  GAOL_PUBLIC total_interval sinpi(const total_interval& x);
  GAOL_PUBLIC total_interval cospi(const total_interval& x);
  GAOL_PUBLIC total_interval tanpi(const total_interval& x);
  GAOL_PUBLIC total_interval asinpi(const total_interval& x);
  GAOL_PUBLIC total_interval acospi(const total_interval& x);
  GAOL_PUBLIC total_interval atanpi(const total_interval& x);
  GAOL_PUBLIC total_interval atan2pi(const total_interval& y, const total_interval& x);
  GAOL_PUBLIC total_interval sinh(const total_interval& x);
  GAOL_PUBLIC total_interval cosh(const total_interval& x);
  GAOL_PUBLIC total_interval tanh(const total_interval& x);
  GAOL_PUBLIC total_interval asinh(const total_interval& x);
  GAOL_PUBLIC total_interval acosh(const total_interval& x);
  GAOL_PUBLIC total_interval atanh(const total_interval& x);
  GAOL_PUBLIC total_interval sign(const total_interval& x);
  GAOL_PUBLIC total_interval ceil(const total_interval& x);
  GAOL_PUBLIC total_interval floor(const total_interval& x);
  GAOL_PUBLIC total_interval trunc(const total_interval& x);
  GAOL_PUBLIC total_interval round_ties_to_even(const total_interval& x);
  GAOL_PUBLIC total_interval round_ties_to_away(const total_interval& x);
  GAOL_PUBLIC total_interval abs(const total_interval& x);
  GAOL_PUBLIC total_interval min(const total_interval& x, const total_interval& y);
  GAOL_PUBLIC total_interval max(const total_interval& x, const total_interval& y);
  GAOL_PUBLIC total_interval hypot(const total_interval& x, const total_interval& y);
  GAOL_PUBLIC total_interval rsqrt(const total_interval& x);
  GAOL_PUBLIC total_interval erf(const total_interval& x);
  GAOL_PUBLIC total_interval erfc(const total_interval& x);
  GAOL_PUBLIC total_interval cancel_minus(const total_interval& x, const total_interval& y);
  GAOL_PUBLIC total_interval cancel_plus(const total_interval& x, const total_interval& y);
  GAOL_PUBLIC total_interval integer(const total_interval& x);
  GAOL_PUBLIC std::string exact_string(const total_interval& x);
  } // namespace total

} // namespace gaol_detail

namespace gaol_core {

  // The sum, the difference, the product, the quotient and -x
  GAOL_NODISCARD GAOL_INLINE total_interval operator+(const total_interval& x, const total_interval& y)
  {
    return gaol_detail::marked::add(x, y);
  }

  GAOL_NODISCARD GAOL_INLINE total_interval operator-(const total_interval& x, const total_interval& y)
  {
    return gaol_detail::marked::sub(x, y);
  }

  GAOL_NODISCARD GAOL_INLINE total_interval operator*(const total_interval& x, const total_interval& y)
  {
    return gaol_detail::marked::mul(x, y);
  }

  GAOL_NODISCARD GAOL_INLINE total_interval operator/(const total_interval& x, const total_interval& y)
  {
    return gaol_detail::marked::div(x, y);
  }

  GAOL_NODISCARD GAOL_INLINE total_interval operator-(const total_interval& x)
  {
    return gaol_detail::marked::neg(x);
  }

  GAOL_NODISCARD GAOL_INLINE total_interval operator+(const total_interval& x)
  {
    return x;
  }

  /*
    The operators with a double d (GAOL v5): {iota} for an infinite d or a
    NaN, which is no real number; x / 0.0 has no value, iota for an x that is
    not empty
  */
  GAOL_NODISCARD GAOL_PUBLIC total_interval operator+(const total_interval& x, double d);
  GAOL_NODISCARD GAOL_PUBLIC total_interval operator+(double d, const total_interval& x);
  GAOL_NODISCARD GAOL_PUBLIC total_interval operator-(const total_interval& x, double d);
  GAOL_NODISCARD GAOL_PUBLIC total_interval operator-(double d, const total_interval& x);
  GAOL_NODISCARD GAOL_PUBLIC total_interval operator*(const total_interval& x, double d);
  GAOL_NODISCARD GAOL_PUBLIC total_interval operator*(double d, const total_interval& x);
  GAOL_NODISCARD GAOL_PUBLIC total_interval operator/(const total_interval& x, double d);
  GAOL_NODISCARD GAOL_PUBLIC total_interval operator/(double d, const total_interval& x);

  GAOL_INLINE total_interval& operator+=(total_interval& x, const total_interval& y) { return x = x + y; }
  GAOL_INLINE total_interval& operator-=(total_interval& x, const total_interval& y) { return x = x - y; }
  GAOL_INLINE total_interval& operator*=(total_interval& x, const total_interval& y) { return x = x * y; }
  GAOL_INLINE total_interval& operator/=(total_interval& x, const total_interval& y) { return x = x / y; }
  GAOL_INLINE total_interval& operator+=(total_interval& x, double d) { return x = x + d; }
  GAOL_INLINE total_interval& operator-=(total_interval& x, double d) { return x = x - d; }
  GAOL_INLINE total_interval& operator*=(total_interval& x, double d) { return x = x * d; }
  GAOL_INLINE total_interval& operator/=(total_interval& x, double d) { return x = x / d; }
  // x += {} and the like do not compile, as on a decorated interval
  total_interval& operator+=(total_interval& x, std::initializer_list<gaol_detail::empty_braces>) = delete;
  total_interval& operator-=(total_interval& x, std::initializer_list<gaol_detail::empty_braces>) = delete;
  total_interval& operator*=(total_interval& x, std::initializer_list<gaol_detail::empty_braces>) = delete;
  total_interval& operator/=(total_interval& x, std::initializer_list<gaol_detail::empty_braces>) = delete;

  // The operators with an integer, as those of decorated_interval
  template <class T, gaol_detail::if_integer<T> = 0>
  GAOL_NODISCARD GAOL_INLINE total_interval operator+(const total_interval& x, T n)
  {
    return gaol_detail::integer_is_double(n) ? x + gaol_detail::double_of_integer(n) : x + total_interval(n);
  }
  template <class T, gaol_detail::if_integer<T> = 0>
  GAOL_NODISCARD GAOL_INLINE total_interval operator+(T n, const total_interval& x)
  {
    return x + n;
  }
  template <class T, gaol_detail::if_integer<T> = 0>
  GAOL_NODISCARD GAOL_INLINE total_interval operator-(const total_interval& x, T n)
  {
    return gaol_detail::integer_is_double(n) ? x - gaol_detail::double_of_integer(n) : x - total_interval(n);
  }
  template <class T, gaol_detail::if_integer<T> = 0>
  GAOL_NODISCARD GAOL_INLINE total_interval operator-(T n, const total_interval& x)
  {
    return gaol_detail::integer_is_double(n) ? gaol_detail::double_of_integer(n) - x : total_interval(n) - x;
  }
  template <class T, gaol_detail::if_integer<T> = 0>
  GAOL_NODISCARD GAOL_INLINE total_interval operator*(const total_interval& x, T n)
  {
    return gaol_detail::integer_is_double(n) ? x * gaol_detail::double_of_integer(n) : x * total_interval(n);
  }
  template <class T, gaol_detail::if_integer<T> = 0>
  GAOL_NODISCARD GAOL_INLINE total_interval operator*(T n, const total_interval& x)
  {
    return x * n;
  }
  template <class T, gaol_detail::if_integer<T> = 0>
  GAOL_NODISCARD GAOL_INLINE total_interval operator/(const total_interval& x, T n)
  {
    return gaol_detail::integer_is_double(n) ? x / gaol_detail::double_of_integer(n) : x / total_interval(n);
  }
  template <class T, gaol_detail::if_integer<T> = 0>
  GAOL_NODISCARD GAOL_INLINE total_interval operator/(T n, const total_interval& x)
  {
    return gaol_detail::integer_is_double(n) ? gaol_detail::double_of_integer(n) / x : total_interval(n) / x;
  }
  template <class T, gaol_detail::if_integer<T> = 0>
  GAOL_INLINE total_interval& operator+=(total_interval& x, T n) { return x = x + n; }
  template <class T, gaol_detail::if_integer<T> = 0>
  GAOL_INLINE total_interval& operator-=(total_interval& x, T n) { return x = x - n; }
  template <class T, gaol_detail::if_integer<T> = 0>
  GAOL_INLINE total_interval& operator*=(total_interval& x, T n) { return x = x * n; }
  template <class T, gaol_detail::if_integer<T> = 0>
  GAOL_INLINE total_interval& operator/=(total_interval& x, T n) { return x = x / n; }

  /*
    The functions, under GAOL's names: the interval part is the result of the
    bare function, iota that of the inputs, and iota where they leave the
    domain. Templates, so that braces make bare intervals alone (see
    gaol/core/gaol_decorated.h)
  */
#define GAOL_TOTAL_FUNCTION(name) \
  template <int = 0> \
  GAOL_NODISCARD GAOL_INLINE total_interval name(const total_interval& x) { return gaol_detail::total::name(x); }
#define GAOL_TOTAL_FUNCTION_2(name, x, y) \
  template <int = 0> \
  GAOL_NODISCARD GAOL_INLINE total_interval name(const total_interval& x, const total_interval& y) \
  { return gaol_detail::total::name(x, y); }

  GAOL_TOTAL_FUNCTION(inverse)
  GAOL_TOTAL_FUNCTION(sqr)
  GAOL_TOTAL_FUNCTION(sqrt)
  template <int = 0>
  GAOL_NODISCARD GAOL_INLINE total_interval fma(const total_interval& x, const total_interval& y, const total_interval& z)
  { return gaol_detail::total::fma(x, y, z); }
  template <int = 0>
  GAOL_NODISCARD GAOL_INLINE total_interval gaol_pown_ll(const total_interval& x, long long e) { return gaol_detail::total::gaol_pown_ll(x, e); }
  GAOL_TOTAL_FUNCTION_2(pow_standard, x, y)
  GAOL_TOTAL_FUNCTION_2(gaol_pow_hybrid, x, y)
  template <int = 0>
  GAOL_NODISCARD GAOL_INLINE total_interval gaol_pow_real(const total_interval& x, double p) { return gaol_detail::total::gaol_pow_real(x, p); }
  template <class D, class T, gaol_detail::if_iota<D> = 0, gaol_detail::if_integer<T> = 0>
  GAOL_NODISCARD GAOL_INLINE total_interval nth_root(const D& operand, T q)
  {
    const total_interval& x = operand;
    return gaol_detail::marked::nth_root(x, q);
  }

  GAOL_TOTAL_FUNCTION(exp)
  GAOL_TOTAL_FUNCTION(exp2)
  GAOL_TOTAL_FUNCTION(exp10)
  GAOL_TOTAL_FUNCTION(expm1)
  GAOL_TOTAL_FUNCTION(exp2m1)
  GAOL_TOTAL_FUNCTION(exp10m1)
  GAOL_TOTAL_FUNCTION(log)
  GAOL_TOTAL_FUNCTION(log2)
  GAOL_TOTAL_FUNCTION(log10)
  GAOL_TOTAL_FUNCTION(log1p)
  GAOL_TOTAL_FUNCTION(log2p1)
  GAOL_TOTAL_FUNCTION(log10p1)
  GAOL_TOTAL_FUNCTION_2(compoundm1, x, y)

  GAOL_TOTAL_FUNCTION(sin)
  GAOL_TOTAL_FUNCTION(cos)
  GAOL_TOTAL_FUNCTION(tan)
  GAOL_TOTAL_FUNCTION(asin)
  GAOL_TOTAL_FUNCTION(acos)
  GAOL_TOTAL_FUNCTION(atan)
  GAOL_TOTAL_FUNCTION_2(atan2, y, x)
  GAOL_TOTAL_FUNCTION(sinpi)
  GAOL_TOTAL_FUNCTION(cospi)
  GAOL_TOTAL_FUNCTION(tanpi)
  GAOL_TOTAL_FUNCTION(asinpi)
  GAOL_TOTAL_FUNCTION(acospi)
  GAOL_TOTAL_FUNCTION(atanpi)
  GAOL_TOTAL_FUNCTION_2(atan2pi, y, x)
  GAOL_TOTAL_FUNCTION(sinh)
  GAOL_TOTAL_FUNCTION(cosh)
  GAOL_TOTAL_FUNCTION(tanh)
  GAOL_TOTAL_FUNCTION(asinh)
  GAOL_TOTAL_FUNCTION(acosh)
  GAOL_TOTAL_FUNCTION(atanh)

  GAOL_TOTAL_FUNCTION(sign)
  GAOL_TOTAL_FUNCTION(ceil)
  GAOL_TOTAL_FUNCTION(floor)
  GAOL_TOTAL_FUNCTION(trunc)
  GAOL_TOTAL_FUNCTION(round_ties_to_even)
  GAOL_TOTAL_FUNCTION(round_ties_to_away)
  GAOL_TOTAL_FUNCTION(abs)
  GAOL_TOTAL_FUNCTION_2(min, x, y)
  GAOL_TOTAL_FUNCTION_2(max, x, y)
  GAOL_TOTAL_FUNCTION_2(hypot, x, y)
  GAOL_TOTAL_FUNCTION(rsqrt)
  GAOL_TOTAL_FUNCTION(erf)
  GAOL_TOTAL_FUNCTION(erfc)

  // x & y holds iota where both do, x | y where one does
  GAOL_NODISCARD GAOL_PUBLIC total_interval operator&(const total_interval& x, const total_interval& y);
  GAOL_NODISCARD GAOL_PUBLIC total_interval operator|(const total_interval& x, const total_interval& y);
  GAOL_TOTAL_FUNCTION_2(cancel_minus, x, y)
  GAOL_TOTAL_FUNCTION_2(cancel_plus, x, y)
  GAOL_TOTAL_FUNCTION(integer)
  GAOL_NODISCARD GAOL_PUBLIC total_interval operator%(const total_interval& x, const total_interval& y);

#undef GAOL_TOTAL_FUNCTION
#undef GAOL_TOTAL_FUNCTION_2

  //! The same set: the same interval parts, and iota in both or in neither
  GAOL_NODISCARD GAOL_PUBLIC bool operator==(const total_interval& x, const total_interval& y);
  GAOL_NODISCARD GAOL_PUBLIC bool operator!=(const total_interval& x, const total_interval& y);

  /*!
    Writes x: its interval part as operator<< writes an interval, then
    " U {iota}" where it holds iota, "[0, 2] U {iota}", "[empty] U {iota}"
  */
  GAOL_PUBLIC std::ostream& operator<<(std::ostream& os, const total_interval& x);
  /*!
    Reads a total interval, written on a line, from is, as operator>> does an
    interval: an interval as operator>> reads one, or an interval literal
    followed by "U {iota}". The errors are those of a bare reading
  */
  GAOL_PUBLIC std::istream& operator>>(std::istream& is, total_interval& x);
  //! exact_string() of the interval part, followed by " U {iota}" where x holds iota
  template <int = 0>
  GAOL_NODISCARD GAOL_INLINE std::string exact_string(const total_interval& x) { return gaol_detail::total::exact_string(x); }

} // namespace gaol_core

#endif /* GAOL_IOTA_H */
