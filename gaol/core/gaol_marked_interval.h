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
  beside the interval. decorated_interval (gaol/core/gaol_decorated.h), whose
  mark is a decoration, is the one GAOL has. A class of marked intervals
  derives from marked_interval<itself, type of the interval, rules of the
  mark>, and adds no data: it is the interval and the mark, in this order,
  without any virtual function. Its operations are written once for all the
  marked intervals, on the rules of their mark: here those that are inline
  functions of the installed headers, and in
  gaol/core/gaol_marked_functions.h, which is not installed, those of the
  library.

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
  - invalid(m), whether m says that there is no interval (NaI).
*/

#ifndef GAOL_MARKED_INTERVAL_H
#define GAOL_MARKED_INTERVAL_H

#include "gaol/core/gaol_interval_core.h"

/* GAOL_MARKED_BODY: a generic function of the marked intervals that is the
   body of a function of one of their classes, inlined into it, so that the
   code of that function, and the choice a compiler makes of inlining it, are
   those of a function written for the class (GAOL v5) */
#if defined(__GNUC__)
#  define GAOL_MARKED_BODY inline __attribute__((always_inline))
#else
#  define GAOL_MARKED_BODY __forceinline
#endif

namespace gaol_detail {
  struct marked_access;
}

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

  private:
    I x_;
    mark_type m_;

    marked_interval(const I& x, mark_type m) : x_(x), m_(m) {}

    friend Derived;
    friend struct gaol_detail::marked_access;
  };

} // namespace gaol_core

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

  /*
    The operations of the marked intervals that are inline functions, for the
    classes of marked intervals, D, whose operators call them. The second
    template parameter, D::mark_rules, leaves the bare intervals out: the bare
    functions, of gaol_core, are found for the interval parts by their type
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

    /*
      rootn of Table 10.5, for an integer q of any type: defined everywhere for
      an odd q > 0, on [0, +oo] for an even one, where x does not hold 0 for an
      odd q < 0, on (0, +oo] for an even one; nth_root(x, 0) has no value, as
      GAOL's nth_root(x, 0) is empty
    */
    template <class D, class T, class = typename D::mark_rules>
    GAOL_MARKED_BODY D nth_root(const D& x, T q)
    {
      const typename D::interval_type& a = part(x);
      const typename D::mark_type m = mark_of(x);
      if (q == 0) {
        // The empty set, by the bare function, which checks its operand
        return D::mark_rules::invalid(m) ? make_marked<D>(D::interval_type::emptyset(), m)
                                         : make_marked<D>(nth_root(a, q), a.is_empty() ? D::mark_rules::no_value(m) : D::mark_rules::outside_domain(m));
      }
      const bool odd = (q % 2) != 0;
      const bool inside = !integer_is_negative(q) ? (odd || bound_greater_equal(a.left(), 0.0))
                          : (odd ? dec_without_zero(a) : bound_greater(a.left(), 0.0));
      const typename D::interval_type r = nth_root(a, q);
      return partial_result<D>(m, inside_or_no_value(inside, a), r);
    }

  } // namespace marked

} // namespace gaol_detail

#endif /* GAOL_MARKED_INTERVAL_H */
