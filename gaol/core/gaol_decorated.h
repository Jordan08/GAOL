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
  the functions of Table 9.1 and of Table 10.5 that GAOL has, the
  cancellative operations, the intersection and the union, which decorate
  their results trv (11.7.1), as the reverse functions do, under their names
  of GAOL and those of the standard in gaol_ieee1788. The numeric and the
  boolean functions take decorated intervals in gaol_ieee1788 alone: they
  discard the decorations and return NaN or false for NaI (11.7.2).
  They are written and read as the decorated literals of 12.11.4,
  "[1, 2]_com", by operator<<, exact_string(), operator>> and
  textToDecoratedInterval() of gaol and of gaol_ieee1788.

  The operators of the decorated intervals are those of marked_interval
  (gaol/core/gaol_marked_interval.h), and their functions those of the marked
  intervals (gaol/core/gaol_marked_functions.h).
*/

#ifndef GAOL_DECORATED_H
#define GAOL_DECORATED_H

#include <initializer_list>
#include <iosfwd>
#include <string>
#include <type_traits>
#include <utility>

#include "gaol/core/gaol_interval_core.h"
#include "gaol/core/gaol_marked_interval.h"
#include "gaol/core/gaol_marked_functions.h"

namespace gaol_core {

  /*!
    The decorations of 11.2, in their propagation order (ill < trv < def < dac
    < com), with the values of their octets in 14.4, so that the comparisons
    of the enumeration compare them in that order (GAOL v5). An int and not a
    type of one octet, as interval_exception: GCC may leave other bytes beside
    the byte of a narrower one in its register, which code built by Clang
    reads whole
  */
  enum class decoration : int {
    ill = 0,
    trv = 4,
    def = 8,
    dac = 12,
    com = 16
  };

  //! Writes the name of the decoration d, "com", "dac", "def", "trv" or "ill", to os (GAOL v5)
  GAOL_PUBLIC std::ostream& operator<<(std::ostream& os, decoration d);

  class decorated_interval;
  class total_interval;

} // namespace gaol_core

namespace gaol_detail {
  // The decorated interval x_d, for the code of GAOL, which only makes the
  // combinations 11.4 permits (GAOL v5)
  GAOL_INLINE gaol_core::decorated_interval make_decorated(const gaol_core::interval& x, gaol_core::decoration d);
  // Signals IntvlPartOfNaI, for decorated_interval::interval_part() (GAOL v5)
  GAOL_PUBLIC GAOL_COLD void signal_interval_part_of_nai();

  /*
    trv with the flag iota of the total intervals (gaol/core/gaol_iota.h, GAOL
    v5): a value of the octet below trv and above ill, so that the min rule of
    11.6 keeps it, as iota is kept by an operation whose input holds it.
    decoration_part() gives trv for it, and no program meets it otherwise
  */
  constexpr gaol_core::decoration decoration_trv_iota = static_cast<gaol_core::decoration>(3);

  // The smaller of two decorations in the propagation order (the min rule of 11.6)
  GAOL_INLINE gaol_core::decoration dec_min(gaol_core::decoration a, gaol_core::decoration b)
  {
    return b < a ? b : a;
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
    The rules of the decorations (gaol/core/gaol_marked_interval.h, GAOL v5):
    the min rule of 11.6 over the decorations of the inputs, and the local
    decoration of the operation, com or, where the result is unbounded, dac
    for one defined and continuous, dac, def or trv. Outside the domain, trv
    with iota; an intersection holds iota where both inputs do
  */
  struct decoration_mark {
    using type = gaol_core::decoration;
    static GAOL_INLINE type join(type a, type b) { return dec_min(a, b); }
    // NaI for a NaI, else the larger decoration, the one without iota: trv at
    // most, as not_point_function() makes it, holds iota where both do
    static GAOL_INLINE type meet(type a, type b)
    {
      return dec_min(a, b) == type::ill ? type::ill : (a < b ? b : a);
    }
    static GAOL_INLINE type continuous(type d, const gaol_core::interval& r) { return dec_continuous(d, r); }
    static GAOL_INLINE type jumps_at_bound(type d) { return dec_min(d, type::dac); }
    static GAOL_INLINE type discontinuous(type d) { return dec_min(d, type::def); }
    static GAOL_INLINE type outside_domain(type d) { return dec_min(d, decoration_trv_iota); }
    static GAOL_INLINE type not_point_function(type d) { return dec_min(d, type::trv); }
    static GAOL_INLINE type no_value(type d) { return dec_min(d, type::trv); }
    static GAOL_INLINE bool invalid(type d) { return d == type::ill; }
    static GAOL_INLINE bool holds_iota(type d) { return d == decoration_trv_iota; }
    // A new value is decorated as new_dec() does
    static GAOL_INLINE type constant(const gaol_core::interval& r) { return new_decoration(r); }
    // x + d for an infinite d or a NaN is NaI
    static GAOL_INLINE type no_number() { return type::ill; }
    // == compares the sets: iota in both or in neither (equal() of
    // gaol_ieee1788, 10.5.10, compares the interval parts alone)
    static GAOL_INLINE bool same(type a, type b) { return (a == decoration_trv_iota) == (b == decoration_trv_iota); }
  };
} // namespace gaol_detail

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

    It is the marked interval whose mark is a decoration (see
    gaol/core/gaol_marked_interval.h), whose two members are the interval and
    the decoration.
  */
  class GAOL_PUBLIC decorated_interval
    : public marked_interval<decorated_interval, interval, gaol_detail::decoration_mark> {
  public:
    //! Entire_dac, newDec(Entire), the decorated entire() of 12.12.1
    decorated_interval() : marked_interval(interval(), decoration::dac) {}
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
      UndefinedOperation. A long double bound is taken as the number it is too.
      The other bound is an integer, a long double, a double or a float. The
      conversion of an integer beyond 2^53 to a double lost it:
      decorated_interval(2^53 + 1, 2^53 + 1) was [2^53 + 2]_com (GAOL v5)
    */
    template <class A, class B, gaol_detail::if_exact_bounds<A, B> = 0>
    decorated_interval(A l, B u)
      : decorated_interval(gaol_detail::bounds_in_order(l, u) ? gaol_detail::double_below(l) : GAOL_INFINITY,
                           gaol_detail::double_above(u)) {}
    //! [n]_com where n is a double, the tightest interval containing the integer n otherwise, decorated com, as interval(n) (GAOL v5)
    template <class T, gaol_detail::if_integer<T> = 0>
    explicit decorated_interval(T n) : marked_interval(interval(n), decoration::com) {}
    /*!
      A long double l, taken as the number it is (GAOL v5): new_dec() of
      interval(l), which contains it, [DBL_MAX, +oo]_dac or [-oo, -DBL_MAX]_dac
      for a finite l beyond the doubles; what decorated_interval(double) gives
      for an l that is a double, an infinity or a NaN. That constructor took l,
      converted to a double, so that decorated_interval(1 + 0x1p-60L) did not
      contain 1 + 2^-60. A template, which takes no other type: bool and the
      enumerations would be ambiguous between a double and a long double
    */
    template <class T, typename std::enable_if<std::is_same<T, long double>::value, int>::type = 0>
    explicit decorated_interval(T l);
    /*!
      Braces make bare intervals alone, never a decorated one:
      sqrt({1.0, 2.0}) is the sqrt() of interval(1.0, 2.0), and
      decorated_interval{1.0, 2.0}, x = {1.0, 2.0} or max(x, {1.0, 2.0}) do not
      compile, where decorated_interval(1.0, 2.0) does (GAOL v5). Braces round
      a decorated interval copy it where one is made or assigned,
      decorated_interval{} is decorated_interval(), and x = {} assigns it,
      Entire_dac (decided on 2026-12-28). The named functions, templates that
      deduce nothing from braces, take none: sqrt({x}) does not compile
    */
    decorated_interval(std::initializer_list<double>) = delete;
    // Nor do braces make one from another type, as a total_interval: x{t} and
    // x = {t} do not compile. A template, whose T an empty list does not give,
    // so that x{} and x = {} stay
    template <class T, typename std::enable_if<!std::is_convertible<const T&, decorated_interval>::value, int>::type = 0>
    decorated_interval(std::initializer_list<T>) = delete;

    /*!
      The interval part of x, with iota where x holds it, decorated trv then,
      and new_dec() of the interval part otherwise (GAOL v5). Without iota the
      decoration is that of a new input, as for x = y of a bare y: it says
      nothing of the computation that led to x, and a def turned into a total
      interval and back may come out com. Defined in gaol/core/gaol_iota.h
    */
    explicit decorated_interval(const total_interval& x);

    //! x U {iota}, decorated trv (GAOL v5, decided on 2026-12-30)
    GAOL_NODISCARD static decorated_interval with_iota(const interval& x);
    //! {iota}: the empty set and iota, decorated trv
    GAOL_NODISCARD static decorated_interval only_iota();

    /*!
      x = d assigns decorated_interval(d), and x = n decorated_interval(n), the
      tightest interval containing the integer n (GAOL v5, decided on
      2026-12-28). A template, whose type braces do not give, so that x = {}
      stays x = decorated_interval() and x = {2.0} does not compile
    */
    template <class T, typename std::enable_if<std::is_arithmetic<T>::value, int>::type = 0>
    decorated_interval& operator=(T n) { return *this = decorated_interval(n); }
    //! x = n for an unscoped enumeration, the integer it promotes to
    template <class T, gaol_detail::if_unscoped_enum<T> = 0>
    decorated_interval& operator=(T n) { return *this = decorated_interval(+n); }
    /*!
      x = y, y a bare interval, assigns new_dec(y) (GAOL v5, decided on
      2026-12-28), where the standard has newDec written out. A type that
      converts to a decorated interval too is assigned as one: its decoration
      would be lost otherwise
    */
    template <class T, typename std::enable_if<std::is_convertible<const T&, interval>::value
                                               && !std::is_convertible<const T&, decorated_interval>::value, int>::type = 0>
    decorated_interval& operator=(const T& y);

    /*!
      The interval part, intervalPart() of 11.5.2: for NaI, the empty set,
      after a signal of IntvlPartOfNaI (12.12.11)
    */
    GAOL_NODISCARD interval interval_part() const
    {
      if (GAOL_UNLIKELY(m_ == decoration::ill)) {
        gaol_detail::signal_interval_part_of_nai();
      }
      return x_;
    }
    //! The decoration part, decorationPart() of 11.5.2: ill for NaI
    GAOL_NODISCARD decoration decoration_part() const
    {
      // trv for trv with iota, 3, the others being multiples of 4
      return static_cast<decoration>((static_cast<unsigned>(m_) + 1u) & ~3u);
    }
    /*!
      Whether x holds iota, "not a number", beside its interval part (GAOL v5,
      gaol/core/gaol_iota.h): an operation that led to x was applied outside
      its domain. Its decoration is then trv. false for NaI
    */
    GAOL_NODISCARD bool has_iota() const { return m_ == gaol_detail::decoration_trv_iota; }
    //! Whether *this is NaI, isNaI() of 12.12.9
    GAOL_NODISCARD bool is_nai() const { return m_ == decoration::ill; }

  private:
    decorated_interval(const interval& x, decoration d) : marked_interval(x, d) {}
    friend struct gaol_detail::marked_access;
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
    x and com; NaI for ill, after a signal of UndefinedOperation (GAOL v5).
    Empty_trv too for an object that holds no interval, which new_dec() keeps
    as its interval part
  */
  GAOL_NODISCARD GAOL_PUBLIC decorated_interval set_dec(const interval& x, decoration d);
  //! NaI, the ill-formed decorated interval (11.3)
  GAOL_NODISCARD GAOL_INLINE decorated_interval nai();

} // namespace gaol_core

namespace gaol_detail {

  GAOL_INLINE gaol_core::decorated_interval make_decorated(const gaol_core::interval& x, gaol_core::decoration d)
  {
    return make_marked<gaol_core::decorated_interval>(x, d);
  }

  /*
    For the templates of an integer that take a decorated interval first
    (GAOL v5): D is deduced from it, a decorated_interval or a type that
    converts to a reference to one, and nothing is deduced from braces, which
    leave the call to the bare function
  */
  template <class D>
  using if_decorated = typename std::enable_if<std::is_convertible<const D&, const gaol_core::decorated_interval&>::value, int>::type;

  // The decorated functions that stay in the library: the texts
  namespace dec {
  using gaol_core::decorated_interval;
  GAOL_PUBLIC std::string exact_string(const decorated_interval& x);
  GAOL_PUBLIC std::string interval_to_text(const decorated_interval& x);

  // The reverse functions (gaol/core/gaol_marked_reverse.cpp)
  GAOL_PUBLIC decorated_interval sqr_rel(const decorated_interval& c, const decorated_interval& x);
  GAOL_PUBLIC decorated_interval sqrt_rel(const decorated_interval& c, const decorated_interval& x);
  GAOL_PUBLIC decorated_interval rsqrt_rel(const decorated_interval& c, const decorated_interval& x);
  GAOL_PUBLIC decorated_interval inverse_rel(const decorated_interval& c, const decorated_interval& x);
  GAOL_PUBLIC decorated_interval invabs_rel(const decorated_interval& c, const decorated_interval& x);
  GAOL_PUBLIC decorated_interval exp_rel(const decorated_interval& c, const decorated_interval& x);
  GAOL_PUBLIC decorated_interval exp2_rel(const decorated_interval& c, const decorated_interval& x);
  GAOL_PUBLIC decorated_interval exp10_rel(const decorated_interval& c, const decorated_interval& x);
  GAOL_PUBLIC decorated_interval expm1_rel(const decorated_interval& c, const decorated_interval& x);
  GAOL_PUBLIC decorated_interval exp2m1_rel(const decorated_interval& c, const decorated_interval& x);
  GAOL_PUBLIC decorated_interval exp10m1_rel(const decorated_interval& c, const decorated_interval& x);
  GAOL_PUBLIC decorated_interval log_rel(const decorated_interval& c, const decorated_interval& x);
  GAOL_PUBLIC decorated_interval log2_rel(const decorated_interval& c, const decorated_interval& x);
  GAOL_PUBLIC decorated_interval log10_rel(const decorated_interval& c, const decorated_interval& x);
  GAOL_PUBLIC decorated_interval log1p_rel(const decorated_interval& c, const decorated_interval& x);
  GAOL_PUBLIC decorated_interval log2p1_rel(const decorated_interval& c, const decorated_interval& x);
  GAOL_PUBLIC decorated_interval log10p1_rel(const decorated_interval& c, const decorated_interval& x);
  GAOL_PUBLIC decorated_interval sin_rel(const decorated_interval& c, const decorated_interval& x);
  GAOL_PUBLIC decorated_interval cos_rel(const decorated_interval& c, const decorated_interval& x);
  GAOL_PUBLIC decorated_interval tan_rel(const decorated_interval& c, const decorated_interval& x);
  GAOL_PUBLIC decorated_interval asin_rel(const decorated_interval& c, const decorated_interval& x);
  GAOL_PUBLIC decorated_interval acos_rel(const decorated_interval& c, const decorated_interval& x);
  GAOL_PUBLIC decorated_interval atan_rel(const decorated_interval& c, const decorated_interval& x);
  GAOL_PUBLIC decorated_interval sinpi_rel(const decorated_interval& c, const decorated_interval& x);
  GAOL_PUBLIC decorated_interval cospi_rel(const decorated_interval& c, const decorated_interval& x);
  GAOL_PUBLIC decorated_interval tanpi_rel(const decorated_interval& c, const decorated_interval& x);
  GAOL_PUBLIC decorated_interval asinpi_rel(const decorated_interval& c, const decorated_interval& x);
  GAOL_PUBLIC decorated_interval acospi_rel(const decorated_interval& c, const decorated_interval& x);
  GAOL_PUBLIC decorated_interval atanpi_rel(const decorated_interval& c, const decorated_interval& x);
  GAOL_PUBLIC decorated_interval sinh_rel(const decorated_interval& c, const decorated_interval& x);
  GAOL_PUBLIC decorated_interval cosh_rel(const decorated_interval& c, const decorated_interval& x);
  GAOL_PUBLIC decorated_interval tanh_rel(const decorated_interval& c, const decorated_interval& x);
  GAOL_PUBLIC decorated_interval asinh_rel(const decorated_interval& c, const decorated_interval& x);
  GAOL_PUBLIC decorated_interval acosh_rel(const decorated_interval& c, const decorated_interval& x);
  GAOL_PUBLIC decorated_interval atanh_rel(const decorated_interval& c, const decorated_interval& x);
  GAOL_PUBLIC decorated_interval sign_rel(const decorated_interval& c, const decorated_interval& x);
  GAOL_PUBLIC decorated_interval ceil_rel(const decorated_interval& c, const decorated_interval& x);
  GAOL_PUBLIC decorated_interval floor_rel(const decorated_interval& c, const decorated_interval& x);
  GAOL_PUBLIC decorated_interval trunc_rel(const decorated_interval& c, const decorated_interval& x);
  GAOL_PUBLIC decorated_interval round_ties_to_even_rel(const decorated_interval& c, const decorated_interval& x);
  GAOL_PUBLIC decorated_interval round_ties_to_away_rel(const decorated_interval& c, const decorated_interval& x);
  GAOL_PUBLIC decorated_interval erf_rel(const decorated_interval& c, const decorated_interval& x);
  GAOL_PUBLIC decorated_interval erfc_rel(const decorated_interval& c, const decorated_interval& x);
  GAOL_PUBLIC decorated_interval add_rel(const decorated_interval& z, const decorated_interval& y, const decorated_interval& x);
  GAOL_PUBLIC decorated_interval sub_rel_x(const decorated_interval& z, const decorated_interval& y, const decorated_interval& x);
  GAOL_PUBLIC decorated_interval sub_rel_y(const decorated_interval& z, const decorated_interval& x, const decorated_interval& y);
  GAOL_PUBLIC decorated_interval div_rel(const decorated_interval& z, const decorated_interval& y, const decorated_interval& x);
  GAOL_PUBLIC decorated_interval div_rel_x(const decorated_interval& z, const decorated_interval& y, const decorated_interval& x);
  GAOL_PUBLIC decorated_interval div_rel_y(const decorated_interval& z, const decorated_interval& x, const decorated_interval& y);
  GAOL_PUBLIC decorated_interval max_rel(const decorated_interval& z, const decorated_interval& y, const decorated_interval& x);
  GAOL_PUBLIC decorated_interval min_rel(const decorated_interval& z, const decorated_interval& y, const decorated_interval& x);
  GAOL_PUBLIC decorated_interval atan2_rel_y(const decorated_interval& z, const decorated_interval& x, const decorated_interval& y);
  GAOL_PUBLIC decorated_interval atan2_rel_x(const decorated_interval& z, const decorated_interval& y, const decorated_interval& x);
  GAOL_PUBLIC decorated_interval atan2pi_rel_y(const decorated_interval& z, const decorated_interval& x, const decorated_interval& y);
  GAOL_PUBLIC decorated_interval atan2pi_rel_x(const decorated_interval& z, const decorated_interval& y, const decorated_interval& x);
  GAOL_PUBLIC decorated_interval pow_rel(const decorated_interval& z, const decorated_interval& y, const decorated_interval& x);
  GAOL_PUBLIC decorated_interval pow_exponent_rel(const decorated_interval& z, const decorated_interval& h, const decorated_interval& y);
  GAOL_PUBLIC decorated_interval pow_standard_rel(const decorated_interval& z, const decorated_interval& y, const decorated_interval& x);
  GAOL_PUBLIC decorated_interval pow_standard_exponent_rel(const decorated_interval& z, const decorated_interval& h, const decorated_interval& y);
  GAOL_PUBLIC decorated_interval hypot_rel(const decorated_interval& z, const decorated_interval& y, const decorated_interval& x);
  GAOL_PUBLIC decorated_interval compoundm1_rel(const decorated_interval& z, const decorated_interval& y, const decorated_interval& x);
  GAOL_PUBLIC decorated_interval compoundm1_exponent_rel(const decorated_interval& z, const decorated_interval& h, const decorated_interval& y);
  GAOL_PUBLIC decorated_interval fma_rel(const decorated_interval& z, const decorated_interval& b, const decorated_interval& d, const decorated_interval& a);
  GAOL_PUBLIC decorated_interval fma_addend_rel(const decorated_interval& z, const decorated_interval& a, const decorated_interval& b, const decorated_interval& d);
  GAOL_PUBLIC decorated_interval nth_root_rel(const decorated_interval& c, long long q, const decorated_interval& x);
  GAOL_PUBLIC decorated_interval pown_rel(const decorated_interval& c, long long q, const decorated_interval& x);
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

  template <class T, typename std::enable_if<std::is_same<T, long double>::value, int>::type>
  GAOL_INLINE decorated_interval::decorated_interval(T l)
    : decorated_interval(gaol_detail::integer_is_double(l) ? decorated_interval(gaol_detail::double_of_integer(l))
                                                            : new_dec(interval(l))) {}

  GAOL_INLINE decorated_interval decorated_interval::with_iota(const interval& x)
  {
    // new_dec() takes an object that holds no interval as the empty set
    return decorated_interval(new_dec(x).interval_part(), gaol_detail::decoration_trv_iota);
  }

  GAOL_INLINE decorated_interval decorated_interval::only_iota()
  {
    return decorated_interval(interval::emptyset(), gaol_detail::decoration_trv_iota);
  }

  template <class T, typename std::enable_if<std::is_convertible<const T&, interval>::value
                                             && !std::is_convertible<const T&, decorated_interval>::value, int>::type>
  GAOL_INLINE decorated_interval& decorated_interval::operator=(const T& y)
  {
    const interval& bare = y;
    // Qualified: a new_dec() of the namespace of T would be found otherwise
    return *this = gaol_core::new_dec(bare);
  }

  /*
    The two-output division of 12.12.3, the numeric functions of 12.12.8 and
    the boolean functions of 12.12.9 of the decorated intervals are in
    gaol_ieee1788, under the names of the standard, with their bare versions
    (gaol/gaol_ieee1788.h)
  */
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

  /*
    The reverse (relational) functions of the decorated intervals (GAOL v5):
    that of the interval parts, decorated trv, and NaI where an argument is NaI
    (12.12.4, 11.7.1); the iota of the arguments is not used. The names are
    those of the bare reverses (gaol/core/gaol_interval_core.h). They are
    compiled in the library, and called by templates here, which braces cannot
    deduce: the bare function takes them
  */
#define GAOL_DECORATED_REVERSE(name) \
  template <int = 0> \
  GAOL_NODISCARD GAOL_INLINE decorated_interval name(const decorated_interval& c, const decorated_interval& x) \
  { return gaol_detail::dec::name(c, x); }
#define GAOL_DECORATED_REVERSE_2(name, y, x) \
  template <int = 0> \
  GAOL_NODISCARD GAOL_INLINE decorated_interval name(const decorated_interval& c, const decorated_interval& y, \
                                                     const decorated_interval& x) \
  { return gaol_detail::dec::name(c, y, x); }
#define GAOL_DECORATED_REVERSE_3(name, a, b, x) \
  template <int = 0> \
  GAOL_NODISCARD GAOL_INLINE decorated_interval name(const decorated_interval& c, const decorated_interval& a, \
                                                     const decorated_interval& b, const decorated_interval& x) \
  { return gaol_detail::dec::name(c, a, b, x); }

  GAOL_DECORATED_REVERSE(sqr_rel)
  GAOL_DECORATED_REVERSE(sqrt_rel)
  GAOL_DECORATED_REVERSE(rsqrt_rel)
  GAOL_DECORATED_REVERSE(inverse_rel)
  GAOL_DECORATED_REVERSE(invabs_rel)
  GAOL_DECORATED_REVERSE(exp_rel)
  GAOL_DECORATED_REVERSE(exp2_rel)
  GAOL_DECORATED_REVERSE(exp10_rel)
  GAOL_DECORATED_REVERSE(expm1_rel)
  GAOL_DECORATED_REVERSE(exp2m1_rel)
  GAOL_DECORATED_REVERSE(exp10m1_rel)
  GAOL_DECORATED_REVERSE(log_rel)
  GAOL_DECORATED_REVERSE(log2_rel)
  GAOL_DECORATED_REVERSE(log10_rel)
  GAOL_DECORATED_REVERSE(log1p_rel)
  GAOL_DECORATED_REVERSE(log2p1_rel)
  GAOL_DECORATED_REVERSE(log10p1_rel)
  GAOL_DECORATED_REVERSE(sin_rel)
  GAOL_DECORATED_REVERSE(cos_rel)
  GAOL_DECORATED_REVERSE(tan_rel)
  GAOL_DECORATED_REVERSE(asin_rel)
  GAOL_DECORATED_REVERSE(acos_rel)
  GAOL_DECORATED_REVERSE(atan_rel)
  GAOL_DECORATED_REVERSE(sinpi_rel)
  GAOL_DECORATED_REVERSE(cospi_rel)
  GAOL_DECORATED_REVERSE(tanpi_rel)
  GAOL_DECORATED_REVERSE(asinpi_rel)
  GAOL_DECORATED_REVERSE(acospi_rel)
  GAOL_DECORATED_REVERSE(atanpi_rel)
  GAOL_DECORATED_REVERSE(sinh_rel)
  GAOL_DECORATED_REVERSE(cosh_rel)
  GAOL_DECORATED_REVERSE(tanh_rel)
  GAOL_DECORATED_REVERSE(asinh_rel)
  GAOL_DECORATED_REVERSE(acosh_rel)
  GAOL_DECORATED_REVERSE(atanh_rel)
  GAOL_DECORATED_REVERSE(sign_rel)
  GAOL_DECORATED_REVERSE(ceil_rel)
  GAOL_DECORATED_REVERSE(floor_rel)
  GAOL_DECORATED_REVERSE(trunc_rel)
  GAOL_DECORATED_REVERSE(round_ties_to_even_rel)
  GAOL_DECORATED_REVERSE(round_ties_to_away_rel)
  GAOL_DECORATED_REVERSE(erf_rel)
  GAOL_DECORATED_REVERSE(erfc_rel)
  GAOL_DECORATED_REVERSE_2(add_rel, y, x)
  GAOL_DECORATED_REVERSE_2(sub_rel_x, y, x)
  GAOL_DECORATED_REVERSE_2(sub_rel_y, x, y)
  GAOL_DECORATED_REVERSE_2(div_rel, y, x)
  GAOL_DECORATED_REVERSE_2(div_rel_x, y, x)
  GAOL_DECORATED_REVERSE_2(div_rel_y, x, y)
  GAOL_DECORATED_REVERSE_2(max_rel, y, x)
  GAOL_DECORATED_REVERSE_2(min_rel, y, x)
  GAOL_DECORATED_REVERSE_2(atan2_rel_y, x, y)
  GAOL_DECORATED_REVERSE_2(atan2_rel_x, y, x)
  GAOL_DECORATED_REVERSE_2(atan2pi_rel_y, x, y)
  GAOL_DECORATED_REVERSE_2(atan2pi_rel_x, y, x)
  GAOL_DECORATED_REVERSE_2(pow_rel, y, x)
  GAOL_DECORATED_REVERSE_2(pow_exponent_rel, h, y)
  GAOL_DECORATED_REVERSE_2(pow_standard_rel, y, x)
  GAOL_DECORATED_REVERSE_2(pow_standard_exponent_rel, h, y)
  GAOL_DECORATED_REVERSE_2(hypot_rel, y, x)
  GAOL_DECORATED_REVERSE_2(compoundm1_rel, y, x)
  GAOL_DECORATED_REVERSE_2(compoundm1_exponent_rel, h, y)
  GAOL_DECORATED_REVERSE_3(fma_rel, b, d, a)
  GAOL_DECORATED_REVERSE_3(fma_addend_rel, a, b, d)
  //! {t in x | t^q is in c}, the reverse of pown(x, q), as that of a bare interval
  template <class D, class T, gaol_detail::if_decorated<D> = 0, gaol_detail::if_integer<T> = 0>
  GAOL_NODISCARD GAOL_INLINE decorated_interval nth_root_rel(const D& c, T q, const decorated_interval& x)
  { return gaol_detail::dec::nth_root_rel(c, gaol_detail::integer_as_long_long(q), x); }
  //! {t in x | nth_root(t, q) is in c}, the reverse of nth_root(x, q)
  template <class D, class T, gaol_detail::if_decorated<D> = 0, gaol_detail::if_integer<T> = 0>
  GAOL_NODISCARD GAOL_INLINE decorated_interval pown_rel(const D& c, T q, const decorated_interval& x)
  { return gaol_detail::dec::pown_rel(c, gaol_detail::integer_as_long_long(q), x); }
  // q an unscoped enumeration: the integer it promotes to
  template <class D, class T, gaol_detail::if_decorated<D> = 0, gaol_detail::if_unscoped_enum<T> = 0>
  GAOL_NODISCARD GAOL_INLINE decorated_interval nth_root_rel(const D& c, T q, const decorated_interval& x)
  { return nth_root_rel(c, +static_cast<typename std::underlying_type<T>::type>(q), x); }
  template <class D, class T, gaol_detail::if_decorated<D> = 0, gaol_detail::if_unscoped_enum<T> = 0>
  GAOL_NODISCARD GAOL_INLINE decorated_interval pown_rel(const D& c, T q, const decorated_interval& x)
  { return pown_rel(c, +static_cast<typename std::underlying_type<T>::type>(q), x); }

#undef GAOL_DECORATED_REVERSE
#undef GAOL_DECORATED_REVERSE_2
#undef GAOL_DECORATED_REVERSE_3

} // namespace gaol_core

#endif /* GAOL_DECORATED_H */
