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

} // namespace gaol_core

namespace gaol_detail {

  // As if_decorated, for the templates of an integer that take a total interval first
  template <class D>
  using if_iota = typename std::enable_if<std::is_convertible<const D&, const gaol_core::total_interval&>::value, int>::type;

  // The exact text of a total interval, in the library
  namespace total {
  using gaol_core::total_interval;
  GAOL_PUBLIC std::string exact_string(const total_interval& x);
  // gaol_ieee1788::intervalToText() of a total interval
  GAOL_PUBLIC std::string interval_to_text(const total_interval& x);
  } // namespace total

} // namespace gaol_detail

namespace gaol_core {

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
