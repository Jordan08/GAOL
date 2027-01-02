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

  The operators of the total intervals are those of marked_interval
  (gaol/core/gaol_marked_interval.h), and their functions those of the marked
  intervals (gaol/core/gaol_marked_functions.h), with the rules of the flag,
  gaol_detail::iota_mark.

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
#include "gaol/core/gaol_marked_functions.h"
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
    // x + d for an infinite d or a NaN, which is no real number, is {iota}
    static GAOL_INLINE type no_number() { return true; }
    // == compares the sets: iota in both or in neither
    static GAOL_INLINE bool same(type a, type b) { return a == b; }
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
      Braces round numbers make no total_interval, as for decorated_interval
      (decided on 2026-12-28), nor do braces round an interval: total_interval
      x{y} does not compile and is written total_interval x(y) (decided on
      2026-12-30). x = {} assigns total_interval(), [-oo, +oo] without iota
    */
    total_interval(std::initializer_list<double>) = delete;
    // A template, whose T an empty list does not give: next to a second
    // constructor of a list, Clang found x = {} ambiguous
    template <class T, typename std::enable_if<std::is_convertible<const T&, interval>::value
                                               || std::is_convertible<const T&, decorated_interval>::value, int>::type = 0>
    total_interval(std::initializer_list<T>) = delete;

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
    //! x = n for an unscoped enumeration, the integer it promotes to
    template <class T, gaol_detail::if_unscoped_enum<T> = 0>
    total_interval& operator=(T n) { return *this = total_interval(+n); }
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

  GAOL_INLINE decorated_interval::decorated_interval(const total_interval& x)
    : decorated_interval(x.has_iota() ? with_iota(x.interval_part()) : new_dec(x.interval_part())) {}

} // namespace gaol_core

namespace gaol_detail {

  // As if_decorated, for the templates of an integer that take a total interval first
  template <class D>
  using if_iota = typename std::enable_if<std::is_convertible<const D&, const gaol_core::total_interval&>::value, int>::type;

  // What the total intervals have in the library: the exact text and the reverse functions
  namespace total {
  using gaol_core::total_interval;
  GAOL_PUBLIC std::string exact_string(const total_interval& x);
  // gaol_ieee1788::intervalToText() of a total interval
  GAOL_PUBLIC std::string interval_to_text(const total_interval& x);

  // The reverse functions (gaol/core/gaol_marked_reverse.cpp)
  GAOL_PUBLIC total_interval sqr_rel(const total_interval& c, const total_interval& x);
  GAOL_PUBLIC total_interval sqrt_rel(const total_interval& c, const total_interval& x);
  GAOL_PUBLIC total_interval rsqrt_rel(const total_interval& c, const total_interval& x);
  GAOL_PUBLIC total_interval inverse_rel(const total_interval& c, const total_interval& x);
  GAOL_PUBLIC total_interval invabs_rel(const total_interval& c, const total_interval& x);
  GAOL_PUBLIC total_interval exp_rel(const total_interval& c, const total_interval& x);
  GAOL_PUBLIC total_interval exp2_rel(const total_interval& c, const total_interval& x);
  GAOL_PUBLIC total_interval exp10_rel(const total_interval& c, const total_interval& x);
  GAOL_PUBLIC total_interval expm1_rel(const total_interval& c, const total_interval& x);
  GAOL_PUBLIC total_interval exp2m1_rel(const total_interval& c, const total_interval& x);
  GAOL_PUBLIC total_interval exp10m1_rel(const total_interval& c, const total_interval& x);
  GAOL_PUBLIC total_interval log_rel(const total_interval& c, const total_interval& x);
  GAOL_PUBLIC total_interval log2_rel(const total_interval& c, const total_interval& x);
  GAOL_PUBLIC total_interval log10_rel(const total_interval& c, const total_interval& x);
  GAOL_PUBLIC total_interval log1p_rel(const total_interval& c, const total_interval& x);
  GAOL_PUBLIC total_interval log2p1_rel(const total_interval& c, const total_interval& x);
  GAOL_PUBLIC total_interval log10p1_rel(const total_interval& c, const total_interval& x);
  GAOL_PUBLIC total_interval sin_rel(const total_interval& c, const total_interval& x);
  GAOL_PUBLIC total_interval cos_rel(const total_interval& c, const total_interval& x);
  GAOL_PUBLIC total_interval tan_rel(const total_interval& c, const total_interval& x);
  GAOL_PUBLIC total_interval asin_rel(const total_interval& c, const total_interval& x);
  GAOL_PUBLIC total_interval acos_rel(const total_interval& c, const total_interval& x);
  GAOL_PUBLIC total_interval atan_rel(const total_interval& c, const total_interval& x);
  GAOL_PUBLIC total_interval sinpi_rel(const total_interval& c, const total_interval& x);
  GAOL_PUBLIC total_interval cospi_rel(const total_interval& c, const total_interval& x);
  GAOL_PUBLIC total_interval tanpi_rel(const total_interval& c, const total_interval& x);
  GAOL_PUBLIC total_interval asinpi_rel(const total_interval& c, const total_interval& x);
  GAOL_PUBLIC total_interval acospi_rel(const total_interval& c, const total_interval& x);
  GAOL_PUBLIC total_interval atanpi_rel(const total_interval& c, const total_interval& x);
  GAOL_PUBLIC total_interval sinh_rel(const total_interval& c, const total_interval& x);
  GAOL_PUBLIC total_interval cosh_rel(const total_interval& c, const total_interval& x);
  GAOL_PUBLIC total_interval tanh_rel(const total_interval& c, const total_interval& x);
  GAOL_PUBLIC total_interval asinh_rel(const total_interval& c, const total_interval& x);
  GAOL_PUBLIC total_interval acosh_rel(const total_interval& c, const total_interval& x);
  GAOL_PUBLIC total_interval atanh_rel(const total_interval& c, const total_interval& x);
  GAOL_PUBLIC total_interval sign_rel(const total_interval& c, const total_interval& x);
  GAOL_PUBLIC total_interval ceil_rel(const total_interval& c, const total_interval& x);
  GAOL_PUBLIC total_interval floor_rel(const total_interval& c, const total_interval& x);
  GAOL_PUBLIC total_interval trunc_rel(const total_interval& c, const total_interval& x);
  GAOL_PUBLIC total_interval round_ties_to_even_rel(const total_interval& c, const total_interval& x);
  GAOL_PUBLIC total_interval round_ties_to_away_rel(const total_interval& c, const total_interval& x);
  GAOL_PUBLIC total_interval erf_rel(const total_interval& c, const total_interval& x);
  GAOL_PUBLIC total_interval erfc_rel(const total_interval& c, const total_interval& x);
  GAOL_PUBLIC total_interval add_rel(const total_interval& c, const total_interval& y, const total_interval& x);
  GAOL_PUBLIC total_interval sub_rel_x(const total_interval& c, const total_interval& y, const total_interval& x);
  GAOL_PUBLIC total_interval sub_rel_y(const total_interval& c, const total_interval& x, const total_interval& y);
  GAOL_PUBLIC total_interval div_rel(const total_interval& c, const total_interval& y, const total_interval& x);
  GAOL_PUBLIC total_interval div_rel_x(const total_interval& c, const total_interval& y, const total_interval& x);
  GAOL_PUBLIC total_interval div_rel_y(const total_interval& c, const total_interval& x, const total_interval& y);
  GAOL_PUBLIC total_interval max_rel(const total_interval& c, const total_interval& y, const total_interval& x);
  GAOL_PUBLIC total_interval min_rel(const total_interval& c, const total_interval& y, const total_interval& x);
  GAOL_PUBLIC total_interval atan2_rel_y(const total_interval& c, const total_interval& x, const total_interval& y);
  GAOL_PUBLIC total_interval atan2_rel_x(const total_interval& c, const total_interval& y, const total_interval& x);
  GAOL_PUBLIC total_interval atan2pi_rel_y(const total_interval& c, const total_interval& x, const total_interval& y);
  GAOL_PUBLIC total_interval atan2pi_rel_x(const total_interval& c, const total_interval& y, const total_interval& x);
  GAOL_PUBLIC total_interval pow_rel(const total_interval& c, const total_interval& y, const total_interval& x);
  GAOL_PUBLIC total_interval pow_exponent_rel(const total_interval& c, const total_interval& h, const total_interval& y);
  GAOL_PUBLIC total_interval pow_standard_rel(const total_interval& c, const total_interval& y, const total_interval& x);
  GAOL_PUBLIC total_interval pow_standard_exponent_rel(const total_interval& c, const total_interval& h, const total_interval& y);
  GAOL_PUBLIC total_interval hypot_rel(const total_interval& c, const total_interval& y, const total_interval& x);
  GAOL_PUBLIC total_interval compoundm1_rel(const total_interval& c, const total_interval& y, const total_interval& x);
  GAOL_PUBLIC total_interval compoundm1_exponent_rel(const total_interval& c, const total_interval& h, const total_interval& y);
  GAOL_PUBLIC total_interval fma_rel(const total_interval& c, const total_interval& b, const total_interval& d, const total_interval& a);
  GAOL_PUBLIC total_interval fma_addend_rel(const total_interval& c, const total_interval& a, const total_interval& b, const total_interval& d);
  GAOL_PUBLIC total_interval nth_root_rel(const total_interval& c, long long q, const total_interval& x);
  GAOL_PUBLIC total_interval pown_rel(const total_interval& c, long long q, const total_interval& x);
  } // namespace total

  namespace marked {

    /*
      x % y of total intervals: the z with z t in x for a t of y, iota among
      them, that is div_rel(x, y, [-oo, +oo] U {iota}) (GAOL v5). It holds
      iota where x does; where x and y both do, every z is a solution, t = iota
      giving iota; and it is empty where y holds no value. The interval parts
      divided and the iota of the two joined, as for the decorated intervals,
      lost solutions in the second case and added iota where y alone holds it
    */
    GAOL_INLINE gaol_core::total_interval relational_division(const gaol_core::total_interval& x,
                                                              const gaol_core::total_interval& y)
    {
      return total::div_rel(x, y, gaol_core::total_interval::with_iota(gaol_core::interval()));
    }

  } // namespace marked

} // namespace gaol_detail

namespace gaol_core {

  /*
    The reverse (relational) functions of the total intervals (GAOL v5), under
    the names of the bare ones (gaol/core/gaol_interval_core.h). Each one
    contracts its last argument, x: the hull of the t of x for which the
    constraint holds, iota among them.

    The iota of a result is that of x, where c holds iota; a function is
    applied to iota, or outside its domain, only there
    (gaol_marked_reverse.cpp gives the rules). So
      add_rel([5], [1] U {iota}, [0, 10] U {iota}) is [4],
      add_rel([5] U {iota}, [1] U {iota}, [0, 10] U {iota}) is
      [0, 10] U {iota}, every x giving iota with y = iota,
    and sqr_rel([-1, 2] U {iota}, [-2, 9]) is [-2, 4].

    They are compiled in the library, and called by templates here, which
    braces cannot deduce: the bare function takes them
  */
#define GAOL_TOTAL_REVERSE(name) \
  template <int = 0> \
  GAOL_NODISCARD GAOL_INLINE total_interval name(const total_interval& c, const total_interval& x) \
  { return gaol_detail::total::name(c, x); }
#define GAOL_TOTAL_REVERSE_2(name, y, x) \
  template <int = 0> \
  GAOL_NODISCARD GAOL_INLINE total_interval name(const total_interval& c, const total_interval& y, const total_interval& x) \
  { return gaol_detail::total::name(c, y, x); }
#define GAOL_TOTAL_REVERSE_3(name, a, b, x) \
  template <int = 0> \
  GAOL_NODISCARD GAOL_INLINE total_interval name(const total_interval& c, const total_interval& a, const total_interval& b, \
                                                 const total_interval& x) \
  { return gaol_detail::total::name(c, a, b, x); }

  GAOL_TOTAL_REVERSE(sqr_rel)
  GAOL_TOTAL_REVERSE(sqrt_rel)
  GAOL_TOTAL_REVERSE(rsqrt_rel)
  GAOL_TOTAL_REVERSE(inverse_rel)
  GAOL_TOTAL_REVERSE(invabs_rel)
  GAOL_TOTAL_REVERSE(exp_rel)
  GAOL_TOTAL_REVERSE(exp2_rel)
  GAOL_TOTAL_REVERSE(exp10_rel)
  GAOL_TOTAL_REVERSE(expm1_rel)
  GAOL_TOTAL_REVERSE(exp2m1_rel)
  GAOL_TOTAL_REVERSE(exp10m1_rel)
  GAOL_TOTAL_REVERSE(log_rel)
  GAOL_TOTAL_REVERSE(log2_rel)
  GAOL_TOTAL_REVERSE(log10_rel)
  GAOL_TOTAL_REVERSE(log1p_rel)
  GAOL_TOTAL_REVERSE(log2p1_rel)
  GAOL_TOTAL_REVERSE(log10p1_rel)
  GAOL_TOTAL_REVERSE(sin_rel)
  GAOL_TOTAL_REVERSE(cos_rel)
  GAOL_TOTAL_REVERSE(tan_rel)
  GAOL_TOTAL_REVERSE(asin_rel)
  GAOL_TOTAL_REVERSE(acos_rel)
  GAOL_TOTAL_REVERSE(atan_rel)
  GAOL_TOTAL_REVERSE(sinpi_rel)
  GAOL_TOTAL_REVERSE(cospi_rel)
  GAOL_TOTAL_REVERSE(tanpi_rel)
  GAOL_TOTAL_REVERSE(asinpi_rel)
  GAOL_TOTAL_REVERSE(acospi_rel)
  GAOL_TOTAL_REVERSE(atanpi_rel)
  GAOL_TOTAL_REVERSE(sinh_rel)
  GAOL_TOTAL_REVERSE(cosh_rel)
  GAOL_TOTAL_REVERSE(tanh_rel)
  GAOL_TOTAL_REVERSE(asinh_rel)
  GAOL_TOTAL_REVERSE(acosh_rel)
  GAOL_TOTAL_REVERSE(atanh_rel)
  GAOL_TOTAL_REVERSE(sign_rel)
  GAOL_TOTAL_REVERSE(ceil_rel)
  GAOL_TOTAL_REVERSE(floor_rel)
  GAOL_TOTAL_REVERSE(trunc_rel)
  GAOL_TOTAL_REVERSE(round_ties_to_even_rel)
  GAOL_TOTAL_REVERSE(round_ties_to_away_rel)
  GAOL_TOTAL_REVERSE(erf_rel)
  GAOL_TOTAL_REVERSE(erfc_rel)
  GAOL_TOTAL_REVERSE_2(add_rel, y, x)
  GAOL_TOTAL_REVERSE_2(sub_rel_x, y, x)
  GAOL_TOTAL_REVERSE_2(sub_rel_y, x, y)
  GAOL_TOTAL_REVERSE_2(div_rel, y, x)
  GAOL_TOTAL_REVERSE_2(div_rel_x, y, x)
  GAOL_TOTAL_REVERSE_2(div_rel_y, x, y)
  GAOL_TOTAL_REVERSE_2(max_rel, y, x)
  GAOL_TOTAL_REVERSE_2(min_rel, y, x)
  GAOL_TOTAL_REVERSE_2(atan2_rel_y, x, y)
  GAOL_TOTAL_REVERSE_2(atan2_rel_x, y, x)
  GAOL_TOTAL_REVERSE_2(atan2pi_rel_y, x, y)
  GAOL_TOTAL_REVERSE_2(atan2pi_rel_x, y, x)
  GAOL_TOTAL_REVERSE_2(pow_rel, y, x)
  GAOL_TOTAL_REVERSE_2(pow_exponent_rel, h, y)
  GAOL_TOTAL_REVERSE_2(pow_standard_rel, y, x)
  GAOL_TOTAL_REVERSE_2(pow_standard_exponent_rel, h, y)
  GAOL_TOTAL_REVERSE_2(hypot_rel, y, x)
  GAOL_TOTAL_REVERSE_2(compoundm1_rel, y, x)
  GAOL_TOTAL_REVERSE_2(compoundm1_exponent_rel, h, y)
  GAOL_TOTAL_REVERSE_3(fma_rel, b, d, a)
  GAOL_TOTAL_REVERSE_3(fma_addend_rel, a, b, d)
  //! {t in x | t^q is in c}, the reverse of pown(x, q), as that of a bare interval
  template <class D, class T, gaol_detail::if_iota<D> = 0, gaol_detail::if_integer<T> = 0>
  GAOL_NODISCARD GAOL_INLINE total_interval nth_root_rel(const D& c, T q, const total_interval& x)
  { return gaol_detail::total::nth_root_rel(c, gaol_detail::integer_as_long_long(q), x); }
  //! {t in x | nth_root(t, q) is in c}, the reverse of nth_root(x, q)
  template <class D, class T, gaol_detail::if_iota<D> = 0, gaol_detail::if_integer<T> = 0>
  GAOL_NODISCARD GAOL_INLINE total_interval pown_rel(const D& c, T q, const total_interval& x)
  { return gaol_detail::total::pown_rel(c, gaol_detail::integer_as_long_long(q), x); }
  // q an unscoped enumeration: the integer it promotes to, as an int or a
  // longer type (no +q, which an operator+ of the enumeration would take, and
  // this function again)
  template <class D, class T, gaol_detail::if_iota<D> = 0, gaol_detail::if_unscoped_enum<T> = 0>
  GAOL_NODISCARD GAOL_INLINE total_interval nth_root_rel(const D& c, T q, const total_interval& x)
  { return nth_root_rel(c, +static_cast<typename std::underlying_type<T>::type>(q), x); }
  template <class D, class T, gaol_detail::if_iota<D> = 0, gaol_detail::if_unscoped_enum<T> = 0>
  GAOL_NODISCARD GAOL_INLINE total_interval pown_rel(const D& c, T q, const total_interval& x)
  { return pown_rel(c, +static_cast<typename std::underlying_type<T>::type>(q), x); }

#undef GAOL_TOTAL_REVERSE
#undef GAOL_TOTAL_REVERSE_2
#undef GAOL_TOTAL_REVERSE_3

  /*!
    Writes x: its interval part as operator<< writes an interval, then
    " U {iota}" where it holds iota, "[0, 2] U {iota}", "[empty] U {iota}"
  */
  GAOL_PUBLIC std::ostream& operator<<(std::ostream& os, const total_interval& x);
  /*!
    Reads a total interval, written on a line, from is, as operator>> does an
    interval: what textToTotalInterval() reads, iota of an expression
    included. The errors are those of a bare reading
  */
  GAOL_PUBLIC std::istream& operator>>(std::istream& is, total_interval& x);
  //! exact_string() of the interval part, followed by " U {iota}" where x holds iota
  template <int = 0>
  GAOL_NODISCARD GAOL_INLINE std::string exact_string(const total_interval& x) { return gaol_detail::total::exact_string(x); }

} // namespace gaol_core

#endif /* GAOL_IOTA_H */
