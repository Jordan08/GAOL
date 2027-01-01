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
  \file   gaol_marked_interval.h
  \brief  An interval and a mark, what the decorated intervals are built on
  (GAOL v5)

  A marked interval is an interval and a mark, which the operations compute
  beside the interval. GAOL has two: decorated_interval
  (gaol/core/gaol_decorated.h), whose mark is a decoration, and total_interval
  (gaol/core/gaol_iota.h), whose mark says whether it holds iota. A class of
  marked intervals derives from marked_interval<itself, type of the interval, rules of the
  mark>, and adds no data: it is the interval and the mark, in this order,
  without any virtual function.

  Each operation is written once for all the marked intervals, on the rules of
  their mark. The operators, min() and max() are friends of the base, here:
  found by argument-dependent lookup, plain functions that convert their
  arguments, and, for min() and max(), ones that win over std::min() and
  std::max() in a program that opens std. The members of interval that read a
  value are members of the base too, so that code written once with them takes
  interval and the marked intervals. The named functions are templates of
  gaol_core over marked_interval, in gaol/core/gaol_marked_functions.h: they
  take a marked interval or a class derived from one, but no type that only
  converts to one, and nothing is deduced from braces, which leave a call such
  as sqrt({1.0, 2.0}) to the bare function.

  The rules of a mark, a class Mark, say what the mark of a result is, from
  those of the inputs and from what the operation finds of itself over their
  interval parts:

  - Mark::type, the type of the mark;
  - join(a, b), the mark of the inputs of an operation, from those of two of
    them;
  - meet(a, b), that of the inputs of an intersection, which holds what both
    hold;
  - no_value(m), that of an operation an input of which is empty, where it is
    not inside the domain: nothing is outside it, and nothing is added;
  - continuous(m, r), the mark of the result r of an operation defined and
    continuous over its inputs, of mark m;
  - jumps_at_bound(m), of one that is continuous over them, but not at a
    bound of one (ceil() over [1.1, 2]);
  - discontinuous(m), of one that is defined over them, but not continuous;
  - outside_domain(m), of one whose inputs leave its domain;
  - not_point_function(m), of one that is no interval extension of a point
    function (the intersection);
  - invalid(m), whether m says that there is no interval (NaI);
  - holds_iota(m), whether m says that the set holds iota beside its interval
    part;
  - constant(r), the mark of a new value of interval part r, which mid() and
    width_enclosure() give;
  - no_number(), the mark of the empty set that an operand that is no real
    number gives (x + d for an infinite d or a NaN);
  - same(a, b), whether marks a and b leave two equal interval parts equal.
*/

#ifndef GAOL_MARKED_INTERVAL_H
#define GAOL_MARKED_INTERVAL_H

#include <initializer_list>

#include "gaol/core/gaol_interval_core.h"

/* GAOL_MARKED_BODY: a generic function of the marked intervals, inlined where
   it is called: the bare function it calls, and what it computes of the mark
   beside it (GAOL v5) */
#if defined(__GNUC__)
#  define GAOL_MARKED_BODY inline __attribute__((always_inline))
#else
#  define GAOL_MARKED_BODY __forceinline
#endif

namespace gaol_core {
  template <class Derived, class I, class Mark> class marked_interval;
}

namespace gaol_detail {

  // What reaches the members of the marked intervals, for the code of GAOL: a
  // class that derives from marked_interval declares it a friend
  struct marked_access {
    template <class D, class I, class M>
    static GAOL_INLINE const I& part(const gaol_core::marked_interval<D, I, M>& x) { return x.x_; }
    template <class D, class I, class M>
    static GAOL_INLINE typename M::type mark(const gaol_core::marked_interval<D, I, M>& x) { return x.m_; }
    template <class D>
    static GAOL_INLINE D make(const typename D::interval_type& x, typename D::mark_type m) { return D(x, m); }
  };

  // The interval part of x, without the signal that the class of x may give
  template <class D, class I, class M>
  GAOL_INLINE const I& part(const gaol_core::marked_interval<D, I, M>& x) { return marked_access::part(x); }

  // The mark of x
  template <class D, class I, class M>
  GAOL_INLINE typename M::type mark_of(const gaol_core::marked_interval<D, I, M>& x) { return marked_access::mark(x); }

  // The marked interval of class D of x and m, for the code of GAOL, which
  // only makes the combinations that D permits
  template <class D>
  GAOL_INLINE D make_marked(const typename D::interval_type& x, typename D::mark_type m) { return marked_access::make<D>(x, m); }

  // The result r of a function defined and continuous everywhere, m being the
  // mark of its inputs
  template <class D>
  GAOL_INLINE D continuous_result(typename D::mark_type m, const typename D::interval_type& r)
  {
    return make_marked<D>(r, D::mark_rules::continuous(m, r));
  }

  // What the test of the domain of a function tells of its inputs: inside it,
  // outside, or that one of them is empty, which leaves nothing to test
  enum class domain_test { inside, outside, no_value };

  // The result r of a function of inputs of mark m, continuous where they lie
  // inside its domain, which test tells
  template <class D>
  GAOL_INLINE D partial_result(typename D::mark_type m, domain_test test, const typename D::interval_type& r)
  {
    return make_marked<D>(r, test == domain_test::inside ? D::mark_rules::continuous(m, r)
                             : test == domain_test::outside ? D::mark_rules::outside_domain(m) : D::mark_rules::no_value(m));
  }

  // What an operand that is no real number gives
  template <class D>
  GAOL_INLINE D no_number_result()
  {
    return make_marked<D>(D::interval_type::emptyset(), D::mark_rules::no_number());
  }

  // Whether the nonempty interval x does not hold 0, on the bounds compared as
  // bounds, which the modes that flush the subnormals to zero do not change
  GAOL_INLINE bool dec_without_zero(const gaol_core::interval& x)
  {
    return bound_greater(x.left(), 0.0) || bound_less(x.right(), 0.0);
  }

  /*
    The test of a domain, inside being what the comparisons of the bounds tell:
    f of an empty set is empty, and its inputs do not leave the domain of f,
    which the empty set, whose bounds no comparison holds of, would tell them
    to (GAOL v5). Told apart for the mark iota, which outside_domain() adds
  */
  GAOL_INLINE domain_test inside_or_no_value(bool inside, const gaol_core::interval& x)
  {
    return inside ? domain_test::inside : x.is_empty() ? domain_test::no_value : domain_test::outside;
  }

  GAOL_INLINE domain_test inside_or_no_value(bool inside, const gaol_core::interval& x, const gaol_core::interval& y)
  {
    return inside ? domain_test::inside : (x.is_empty() || y.is_empty()) ? domain_test::no_value : domain_test::outside;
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

  // Whether the double d is a finite number, which an operation takes as an
  // exact parameter (GAOL v5)
  GAOL_INLINE bool dec_parameter(double d)
  {
    return (bound_bits(d) & 0x7ff0000000000000ULL) != 0x7ff0000000000000ULL;
  }

  /*
    The computations behind the operators, min() and max() of the marked
    intervals, D. The second template parameter, D::mark_rules, leaves the bare
    intervals out: the bare functions, of gaol_core, are found for the interval
    parts by their type
  */
  namespace marked {

    // The sum, the difference and the product, defined and continuous everywhere (Table 9.1)
    template <class D, class = typename D::mark_rules>
    GAOL_MARKED_BODY D add(const D& x, const D& y)
    {
      const typename D::interval_type r = part(x) + part(y);
      return continuous_result<D>(D::mark_rules::join(mark_of(x), mark_of(y)), r);
    }

    template <class D, class = typename D::mark_rules>
    GAOL_MARKED_BODY D sub(const D& x, const D& y)
    {
      const typename D::interval_type r = part(x) - part(y);
      return continuous_result<D>(D::mark_rules::join(mark_of(x), mark_of(y)), r);
    }

    template <class D, class = typename D::mark_rules>
    GAOL_MARKED_BODY D mul(const D& x, const D& y)
    {
      const typename D::interval_type r = part(x) * part(y);
      return continuous_result<D>(D::mark_rules::join(mark_of(x), mark_of(y)), r);
    }

    // The quotient, defined where y does not hold 0 (Table 9.1)
    template <class D, class = typename D::mark_rules>
    GAOL_MARKED_BODY D div(const D& x, const D& y)
    {
      // The domain tested before the quotient, in the modes of the program (see
      // gaol_marked_functions.h)
      const domain_test inside = inside_or_no_value(dec_without_zero(part(y)), part(x), part(y));
      const typename D::interval_type r = part(x) / part(y);
      return partial_result<D>(D::mark_rules::join(mark_of(x), mark_of(y)), inside, r);
    }

    //! -x, defined and continuous everywhere
    template <class D, class = typename D::mark_rules>
    GAOL_MARKED_BODY D neg(const D& x)
    {
      return make_marked<D>(-part(x), mark_of(x));
    }

    // An operation that is no interval extension of a point function (11.7.1),
    // of result r, and NaI for a NaI input
    template <class D, class = typename D::mark_rules>
    GAOL_INLINE D relational_result(typename D::mark_type m, const typename D::interval_type& r)
    {
      return D::mark_rules::invalid(m) ? make_marked<D>(D::interval_type::emptyset(), m)
                                       : make_marked<D>(r, D::mark_rules::not_point_function(m));
    }

    template <class D, class = typename D::mark_rules>
    GAOL_INLINE D intersection(const D& x, const D& y)
    {
      return relational_result<D>(D::mark_rules::meet(mark_of(x), mark_of(y)), part(x) & part(y));
    }

    template <class D, class = typename D::mark_rules>
    GAOL_INLINE D hull(const D& x, const D& y)
    {
      return relational_result<D>(D::mark_rules::join(mark_of(x), mark_of(y)), part(x) | part(y));
    }

    template <class D, class = typename D::mark_rules>
    GAOL_INLINE D relational_division(const D& x, const D& y)
    {
      return relational_result<D>(D::mark_rules::join(mark_of(x), mark_of(y)), part(x) % part(y));
    }

    template <class D, class = typename D::mark_rules>
    GAOL_INLINE D minimum(const D& x, const D& y)
    {
      return continuous_result<D>(D::mark_rules::join(mark_of(x), mark_of(y)), min(part(x), part(y)));
    }

    template <class D, class = typename D::mark_rules>
    GAOL_INLINE D maximum(const D& x, const D& y)
    {
      return continuous_result<D>(D::mark_rules::join(mark_of(x), mark_of(y)), max(part(x), part(y)));
    }

  } // namespace marked

} // namespace gaol_detail

namespace gaol_core {

  /*!
    \brief An interval of type I and a mark of the rules Mark, the base of the
    class Derived (GAOL v5)

    Only Derived and the code of GAOL make one, or read its two members: see
    decorated_interval for what a program uses.
  */
  template <class Derived, class I, class Mark>
  class GAOL_PUBLIC marked_interval {
  public:
    //! The type of the interval
    using interval_type = I;
    //! The rules of the mark
    using mark_rules = Mark;
    //! The type of the mark
    using mark_type = typename Mark::type;

    // The sum, the difference, the product and the quotient, +x and -x
    GAOL_NODISCARD friend GAOL_INLINE Derived operator+(const Derived& x, const Derived& y) { return gaol_detail::marked::add(x, y); }
    GAOL_NODISCARD friend GAOL_INLINE Derived operator-(const Derived& x, const Derived& y) { return gaol_detail::marked::sub(x, y); }
    GAOL_NODISCARD friend GAOL_INLINE Derived operator*(const Derived& x, const Derived& y) { return gaol_detail::marked::mul(x, y); }
    GAOL_NODISCARD friend GAOL_INLINE Derived operator/(const Derived& x, const Derived& y) { return gaol_detail::marked::div(x, y); }
    GAOL_NODISCARD friend GAOL_INLINE Derived operator-(const Derived& x) { return gaol_detail::marked::neg(x); }
    GAOL_NODISCARD friend GAOL_INLINE Derived operator+(const Derived& x) { return x; }

    /*
      The operators with a double d, an exact parameter (GAOL v5): what an
      operand that is no real number gives for an infinite d or a NaN; x / 0.0
      is outside the domain, the quotient having no value at all
    */
    GAOL_NODISCARD friend GAOL_INLINE Derived operator+(const Derived& x, double d)
    {
      return gaol_detail::dec_parameter(d)
        ? gaol_detail::continuous_result<Derived>(gaol_detail::mark_of(x), gaol_detail::part(x) + d)
        : gaol_detail::no_number_result<Derived>();
    }
    GAOL_NODISCARD friend GAOL_INLINE Derived operator+(double d, const Derived& x) { return x + d; }
    GAOL_NODISCARD friend GAOL_INLINE Derived operator-(const Derived& x, double d)
    {
      return gaol_detail::dec_parameter(d)
        ? gaol_detail::continuous_result<Derived>(gaol_detail::mark_of(x), gaol_detail::part(x) - d)
        : gaol_detail::no_number_result<Derived>();
    }
    GAOL_NODISCARD friend GAOL_INLINE Derived operator-(double d, const Derived& x)
    {
      return gaol_detail::dec_parameter(d)
        ? gaol_detail::continuous_result<Derived>(gaol_detail::mark_of(x), d - gaol_detail::part(x))
        : gaol_detail::no_number_result<Derived>();
    }
    GAOL_NODISCARD friend GAOL_INLINE Derived operator*(const Derived& x, double d)
    {
      return gaol_detail::dec_parameter(d)
        ? gaol_detail::continuous_result<Derived>(gaol_detail::mark_of(x), gaol_detail::part(x) * d)
        : gaol_detail::no_number_result<Derived>();
    }
    GAOL_NODISCARD friend GAOL_INLINE Derived operator*(double d, const Derived& x) { return x * d; }
    GAOL_NODISCARD friend GAOL_INLINE Derived operator/(const Derived& x, double d)
    {
      const mark_type m = gaol_detail::mark_of(x);
      if (!gaol_detail::dec_parameter(d) || Mark::invalid(m)) {
        return gaol_detail::no_number_result<Derived>();
      }
      if ((gaol_detail::bound_bits(d) << 1) == 0) {
        // x / 0: no value at all (GAOL v5), the empty set by the bare quotient,
        // which checks its operand; outside the domain but for an empty x
        return gaol_detail::make_marked<Derived>(gaol_detail::part(x) / d,
                                                 gaol_detail::part(x).is_empty() ? Mark::no_value(m) : Mark::outside_domain(m));
      }
      return gaol_detail::continuous_result<Derived>(m, gaol_detail::part(x) / d);
    }
    GAOL_NODISCARD friend GAOL_INLINE Derived operator/(double d, const Derived& x)
    {
      if (!gaol_detail::dec_parameter(d)) {
        return gaol_detail::no_number_result<Derived>();
      }
      // The domain tested before the quotient, in the modes of the program
      const gaol_detail::domain_test inside =
        gaol_detail::inside_or_no_value(gaol_detail::dec_without_zero(gaol_detail::part(x)), gaol_detail::part(x));
      const I r = d / gaol_detail::part(x);
      return gaol_detail::partial_result<Derived>(gaol_detail::mark_of(x), inside, r);
    }

    friend GAOL_INLINE Derived& operator+=(Derived& x, const Derived& y) { return x = x + y; }
    friend GAOL_INLINE Derived& operator-=(Derived& x, const Derived& y) { return x = x - y; }
    friend GAOL_INLINE Derived& operator*=(Derived& x, const Derived& y) { return x = x * y; }
    friend GAOL_INLINE Derived& operator/=(Derived& x, const Derived& y) { return x = x / y; }
    friend GAOL_INLINE Derived& operator+=(Derived& x, double d) { return x = x + d; }
    friend GAOL_INLINE Derived& operator-=(Derived& x, double d) { return x = x - d; }
    friend GAOL_INLINE Derived& operator*=(Derived& x, double d) { return x = x * d; }
    friend GAOL_INLINE Derived& operator/=(Derived& x, double d) { return x = x / d; }
    /*
      x += {} and the other compound assignments of empty braces do not compile
      (GAOL v5): {} would be the number 0.0 there, while x = {} assigns the
      default value of Derived. A list is preferred to a double, so that these
      deleted operators are the ones chosen; braces that hold something make no
      such list
    */
    friend Derived& operator+=(Derived& x, std::initializer_list<gaol_detail::empty_braces>) = delete;
    friend Derived& operator-=(Derived& x, std::initializer_list<gaol_detail::empty_braces>) = delete;
    friend Derived& operator*=(Derived& x, std::initializer_list<gaol_detail::empty_braces>) = delete;
    friend Derived& operator/=(Derived& x, std::initializer_list<gaol_detail::empty_braces>) = delete;

    /*
      The operators with an integer or a long double n, in either order (GAOL
      v5): with the double n where it is one (every int), with Derived(n), made
      from the tightest interval containing n, otherwise, as the bare operators
      do (interval::operator+=(T)). A long double was converted to a double,
      which the operators of a double took
    */
    template <class T, gaol_detail::if_exact_number<T> = 0>
    GAOL_NODISCARD friend GAOL_INLINE Derived operator+(const Derived& x, T n)
    {
      return gaol_detail::integer_is_double(n) ? x + gaol_detail::double_of_integer(n) : x + Derived(n);
    }
    template <class T, gaol_detail::if_exact_number<T> = 0>
    GAOL_NODISCARD friend GAOL_INLINE Derived operator+(T n, const Derived& x) { return x + n; }
    template <class T, gaol_detail::if_exact_number<T> = 0>
    GAOL_NODISCARD friend GAOL_INLINE Derived operator-(const Derived& x, T n)
    {
      return gaol_detail::integer_is_double(n) ? x - gaol_detail::double_of_integer(n) : x - Derived(n);
    }
    template <class T, gaol_detail::if_exact_number<T> = 0>
    GAOL_NODISCARD friend GAOL_INLINE Derived operator-(T n, const Derived& x)
    {
      return gaol_detail::integer_is_double(n) ? gaol_detail::double_of_integer(n) - x : Derived(n) - x;
    }
    template <class T, gaol_detail::if_exact_number<T> = 0>
    GAOL_NODISCARD friend GAOL_INLINE Derived operator*(const Derived& x, T n)
    {
      return gaol_detail::integer_is_double(n) ? x * gaol_detail::double_of_integer(n) : x * Derived(n);
    }
    template <class T, gaol_detail::if_exact_number<T> = 0>
    GAOL_NODISCARD friend GAOL_INLINE Derived operator*(T n, const Derived& x) { return x * n; }
    template <class T, gaol_detail::if_exact_number<T> = 0>
    GAOL_NODISCARD friend GAOL_INLINE Derived operator/(const Derived& x, T n)
    {
      return gaol_detail::integer_is_double(n) ? x / gaol_detail::double_of_integer(n) : x / Derived(n);
    }
    template <class T, gaol_detail::if_exact_number<T> = 0>
    GAOL_NODISCARD friend GAOL_INLINE Derived operator/(T n, const Derived& x)
    {
      return gaol_detail::integer_is_double(n) ? gaol_detail::double_of_integer(n) / x : Derived(n) / x;
    }
    template <class T, gaol_detail::if_exact_number<T> = 0>
    friend GAOL_INLINE Derived& operator+=(Derived& x, T n) { return x = x + n; }
    template <class T, gaol_detail::if_exact_number<T> = 0>
    friend GAOL_INLINE Derived& operator-=(Derived& x, T n) { return x = x - n; }
    template <class T, gaol_detail::if_exact_number<T> = 0>
    friend GAOL_INLINE Derived& operator*=(Derived& x, T n) { return x = x * n; }
    template <class T, gaol_detail::if_exact_number<T> = 0>
    friend GAOL_INLINE Derived& operator/=(Derived& x, T n) { return x = x / n; }

    // The intersection, the union and the relational division, which are no
    // interval extensions of point functions
    GAOL_NODISCARD friend GAOL_INLINE Derived operator&(const Derived& x, const Derived& y) { return gaol_detail::marked::intersection(x, y); }
    GAOL_NODISCARD friend GAOL_INLINE Derived operator|(const Derived& x, const Derived& y) { return gaol_detail::marked::hull(x, y); }
    GAOL_NODISCARD friend GAOL_INLINE Derived operator%(const Derived& x, const Derived& y) { return gaol_detail::marked::relational_division(x, y); }
    friend GAOL_INLINE Derived& operator&=(Derived& x, const Derived& y) { return x = x & y; }
    friend GAOL_INLINE Derived& operator|=(Derived& x, const Derived& y) { return x = x | y; }
    friend GAOL_INLINE Derived& operator%=(Derived& x, const Derived& y) { return x = x % y; }
    // Empty braces refused, as for the arithmetic ones
    friend Derived& operator&=(Derived& x, std::initializer_list<gaol_detail::empty_braces>) = delete;
    friend Derived& operator|=(Derived& x, std::initializer_list<gaol_detail::empty_braces>) = delete;
    friend Derived& operator%=(Derived& x, std::initializer_list<gaol_detail::empty_braces>) = delete;

    /*!
      Set equality (GAOL v5): the same interval parts, and iota in both or in
      neither, the decorations aside; false for NaI. equal() of 10.5.10
      compares the interval parts alone
    */
    GAOL_NODISCARD friend GAOL_INLINE bool operator==(const Derived& x, const Derived& y)
    {
      return !Mark::invalid(gaol_detail::mark_of(x)) && !Mark::invalid(gaol_detail::mark_of(y))
        && !gaol_detail::invalid_operand(gaol_detail::part(x), gaol_detail::part(y))
        && gaol_detail::part(x).set_eq(gaol_detail::part(y)) && Mark::same(gaol_detail::mark_of(x), gaol_detail::mark_of(y));
    }
    //! The negation of ==, false for NaI as the other comparisons are; both are
    //! false, after a signal, for an object that holds no interval where the
    //! mode of the thread asks for InvalidOperand, as for the bare intervals
    GAOL_NODISCARD friend GAOL_INLINE bool operator!=(const Derived& x, const Derived& y)
    {
      return !Mark::invalid(gaol_detail::mark_of(x)) && !Mark::invalid(gaol_detail::mark_of(y))
        && !gaol_detail::invalid_operand(gaol_detail::part(x), gaol_detail::part(y))
        && !(gaol_detail::part(x).set_eq(gaol_detail::part(y)) && Mark::same(gaol_detail::mark_of(x), gaol_detail::mark_of(y)));
    }

    /*
      min() and max(), also templates of gaol_core: these friends, plain
      functions, win over std::min() and std::max() in a program that opens
      std, and the templates take the calls that name gaol::min()
    */
    GAOL_NODISCARD friend GAOL_INLINE Derived min(const Derived& x, const Derived& y) { return gaol_detail::marked::minimum(x, y); }
    GAOL_NODISCARD friend GAOL_INLINE Derived max(const Derived& x, const Derived& y) { return gaol_detail::marked::maximum(x, y); }

    /*
      The members of interval that read a value (GAOL v5, decided on
      2027-01-01). Each computes what the member of the same name of interval
      does on the interval part. Those that tell what set *this is count iota
      among its elements, as == does: {iota} is not empty, and a set that holds
      iota is no interval of a kind (entire, common, canonical, {0}, one double
      or one integer). The others read the interval part alone, iota being no
      number. For NaI the numbers are NaN, mid() and width_enclosure() are
      NaI, and the relations and predicates false but set_neq(), the negation
      of set_eq(). As those of interval, they read no InvalidOperand mode
    */

    // The numbers
    GAOL_NODISCARD GAOL_INLINE double left() const { return x_.left(); }
    GAOL_NODISCARD GAOL_INLINE double right() const { return x_.right(); }
    GAOL_NODISCARD GAOL_INLINE double midpoint() const { return x_.midpoint(); }
    GAOL_NODISCARD GAOL_INLINE double rad() const { return x_.rad(); }
    GAOL_INLINE void mid_rad(double& m, double& r) const { x_.mid_rad(m, r); }
    GAOL_NODISCARD GAOL_INLINE double width() const { return x_.width(); }
    GAOL_NODISCARD GAOL_INLINE double mig() const { return x_.mig(); }
    GAOL_NODISCARD GAOL_INLINE double mag() const { return x_.mag(); }
    GAOL_NODISCARD GAOL_INLINE double smig() const { return x_.smig(); }
    // mid() and width_enclosure() as new values of Derived, so that x - x.mid()
    // is written for both
    GAOL_NODISCARD GAOL_INLINE Derived mid() const { return new_value(x_.mid()); }
    GAOL_NODISCARD GAOL_INLINE Derived width_enclosure() const { return new_value(x_.width_enclosure()); }

    // What set *this is
    GAOL_NODISCARD GAOL_INLINE bool is_empty() const { return without_iota() && x_.is_empty(); }
    GAOL_NODISCARD GAOL_INLINE bool is_entire() const { return without_iota() && x_.is_entire(); }
    GAOL_NODISCARD GAOL_INLINE bool is_common_interval() const { return without_iota() && x_.is_common_interval(); }
    GAOL_NODISCARD GAOL_INLINE bool is_canonical() const { return without_iota() && x_.is_canonical(); }
    GAOL_NODISCARD GAOL_INLINE bool is_zero() const { return without_iota() && x_.is_zero(); }
    GAOL_NODISCARD GAOL_INLINE bool is_a_double() const { return without_iota() && x_.is_a_double(); }
    GAOL_NODISCARD GAOL_INLINE bool is_an_int() const { return without_iota() && x_.is_an_int(); }

    // What the bounds tell
    GAOL_NODISCARD GAOL_INLINE bool is_finite() const { return not_nai() && x_.is_finite(); }
    GAOL_NODISCARD GAOL_INLINE bool is_symmetric() const { return not_nai() && x_.is_symmetric(); }
    GAOL_NODISCARD GAOL_INLINE bool is_bisectable() const { return not_nai() && x_.is_bisectable(); }
    GAOL_NODISCARD GAOL_INLINE bool straddles_zero() const { return not_nai() && x_.straddles_zero(); }
    GAOL_NODISCARD GAOL_INLINE bool strictly_straddles_zero() const { return not_nai() && x_.strictly_straddles_zero(); }
    GAOL_NODISCARD GAOL_INLINE bool certainly_positive() const { return not_nai() && x_.certainly_positive(); }
    GAOL_NODISCARD GAOL_INLINE bool certainly_negative() const { return not_nai() && x_.certainly_negative(); }
    GAOL_NODISCARD GAOL_INLINE bool certainly_strictly_positive() const { return not_nai() && x_.certainly_strictly_positive(); }
    GAOL_NODISCARD GAOL_INLINE bool certainly_strictly_negative() const { return not_nai() && x_.certainly_strictly_negative(); }

    // The relations of sets, iota an element beside the numbers
    GAOL_NODISCARD GAOL_INLINE bool set_contains(const Derived& y) const
    { return not_nai() && y.not_nai() && (!Mark::holds_iota(y.m_) || Mark::holds_iota(m_)) && x_.set_contains(y.x_); }
    GAOL_NODISCARD GAOL_INLINE bool set_strictly_contains(const Derived& y) const
    { return not_nai() && y.not_nai() && (!Mark::holds_iota(y.m_) || Mark::holds_iota(m_)) && x_.set_strictly_contains(y.x_); }
    GAOL_NODISCARD GAOL_INLINE bool set_contains(double d) const { return not_nai() && x_.set_contains(d); }
    GAOL_NODISCARD GAOL_INLINE bool set_strictly_contains(double d) const { return not_nai() && x_.set_strictly_contains(d); }
    template <class T, gaol_detail::if_exact_number<T> = 0>
    GAOL_NODISCARD GAOL_INLINE bool set_contains(T n) const { return not_nai() && x_.set_contains(n); }
    template <class T, gaol_detail::if_exact_number<T> = 0>
    GAOL_NODISCARD GAOL_INLINE bool set_strictly_contains(T n) const { return not_nai() && x_.set_strictly_contains(n); }
    GAOL_NODISCARD GAOL_INLINE bool set_disjoint(const Derived& y) const
    { return not_nai() && y.not_nai() && !(Mark::holds_iota(m_) && Mark::holds_iota(y.m_)) && x_.set_disjoint(y.x_); }
    GAOL_NODISCARD GAOL_INLINE bool set_eq(const Derived& y) const
    { return not_nai() && y.not_nai() && Mark::holds_iota(m_) == Mark::holds_iota(y.m_) && x_.set_eq(y.x_); }
    GAOL_NODISCARD GAOL_INLINE bool set_neq(const Derived& y) const { return !set_eq(y); }
    GAOL_NODISCARD GAOL_INLINE bool set_leq(const Derived& y) const { return y.set_contains(self()); }
    GAOL_NODISCARD GAOL_INLINE bool set_geq(const Derived& y) const { return set_contains(y); }
    GAOL_NODISCARD GAOL_INLINE bool set_le(const Derived& y) const { return y.set_strictly_contains(self()); }
    GAOL_NODISCARD GAOL_INLINE bool set_ge(const Derived& y) const { return set_strictly_contains(y); }

    // The order relations, and overlap(), which order numbers
    GAOL_NODISCARD GAOL_INLINE bool less(const Derived& y) const { return not_nai() && y.not_nai() && x_.less(y.x_); }
    GAOL_NODISCARD GAOL_INLINE bool strictly_less(const Derived& y) const { return not_nai() && y.not_nai() && x_.strictly_less(y.x_); }
    GAOL_NODISCARD GAOL_INLINE bool certainly_leq(const Derived& y) const { return not_nai() && y.not_nai() && x_.certainly_leq(y.x_); }
    GAOL_NODISCARD GAOL_INLINE bool certainly_geq(const Derived& y) const { return not_nai() && y.not_nai() && x_.certainly_geq(y.x_); }
    GAOL_NODISCARD GAOL_INLINE bool certainly_le(const Derived& y) const { return not_nai() && y.not_nai() && x_.certainly_le(y.x_); }
    GAOL_NODISCARD GAOL_INLINE bool certainly_ge(const Derived& y) const { return not_nai() && y.not_nai() && x_.certainly_ge(y.x_); }
    //! As gaol_ieee1788::overlap(): NaI counts as the empty set, after a signal of UndefinedOperation
    GAOL_NODISCARD GAOL_INLINE overlapping_state overlap(const Derived& y) const
    {
      if (GAOL_UNLIKELY(!not_nai() || !y.not_nai())) {
        gaol_detail::signal_exception(interval_exception::UndefinedOperation);
        return !x_.is_empty() ? overlapping_state::secondEmpty
               : !y.x_.is_empty() ? overlapping_state::firstEmpty : overlapping_state::bothEmpty;
      }
      return x_.overlap(y.x_);
    }

  private:
    I x_;
    mark_type m_;

    GAOL_INLINE bool not_nai() const { return !Mark::invalid(m_); }
    // Neither NaI nor a set that holds iota
    GAOL_INLINE bool without_iota() const { return not_nai() && !Mark::holds_iota(m_); }
    GAOL_INLINE const Derived& self() const { return static_cast<const Derived&>(*this); }
    // The value of interval part r that a numeric member gives: NaI for NaI
    GAOL_INLINE Derived new_value(const I& r) const
    {
      return not_nai() ? gaol_detail::make_marked<Derived>(r, Mark::constant(r)) : gaol_detail::no_number_result<Derived>();
    }

    marked_interval(const I& x, mark_type m) : x_(x), m_(m) {}

    friend Derived;
    friend struct gaol_detail::marked_access;
  };

} // namespace gaol_core

#endif /* GAOL_MARKED_INTERVAL_H */
