/*-*-C++-*------------------------------------------------------------------
 * GAOL -- not Just Another Interval Library
 *--------------------------------------------------------------------------
 * Copyright (c) 2001 Swiss Federal Institute of Technology, Switzerland
 * Copyright (c) 2002-2009 Laboratoire d'Informatique de
 *                         Nantes-Atlantique, France
 * Copyright (c) 2026 ENSTA, France
 *
 * By: Frederic Goualard, Jordan NININ
 *--------------------------------------------------------------------------
 * GAOL is a software distributed WITHOUT ANY WARRANTY. Read the associated
 * COPYING.LIB file for information.
 *--------------------------------------------------------------------------*/

/*!
  \file   gaol_interval_fpu.h
  \brief  The interval of the FPU builds, whose bounds are two doubles: its inline members and
          operators. Included by gaol_interval_core.h only, never directly.
*/
#ifndef GAOL_INTERVAL_CORE_H
#  error "File gaol_interval_fpu.h shall only be included directly by gaol_interval_core.h"
#endif


#ifndef GAOL_INTERVAL_FPU_H
#define GAOL_INTERVAL_FPU_H

    // Built from constants rather than copied from static intervals, which
    // the dynamic initialization of gaol/gaol_interval.cpp (now
    // gaol/core/gaol_interval_core.cpp) computed after the
    // static objects of a program linked with the static library GAOL, except
    // with MinGW-w64 (GAOL v5)
    GAOL_INLINE interval interval::zero(void)
    {
        return interval(0.0, gaol_detail::silent);
    }

    GAOL_INLINE interval interval::universe(void)
    {
        return interval(-GAOL_INFINITY, GAOL_INFINITY, gaol_detail::silent);
    }

    // Both bounds NaN, as interval(double) sets them for a NaN, but without the
    // comparisons that decide it: they signal the invalid-operation exception
    // on a NaN, and a build without optimization runs them (GAOL v5)
    GAOL_INLINE interval interval::emptyset(void)
    {
        interval I;
        I.lb_ = I.rb_ = std::numeric_limits<double>::quiet_NaN();
        return I;
    }

    GAOL_INLINE interval interval::positive(void) // [0, +oo]
    {
        return interval(0.0, GAOL_INFINITY, gaol_detail::silent);
    }

    GAOL_INLINE interval interval::negative(void) // [-oo, 0]
    {
        return interval(-GAOL_INFINITY, 0.0, gaol_detail::silent);
    }



  GAOL_INLINE
  interval::interval(void)
  {
    lb_ = GAOL_INFINITY;
    rb_ = GAOL_INFINITY;
  }

  // An infinite a gives the empty set, as in IBEX: IEEE 1788-2015 has no
  // interval [+oo, +oo] nor [-oo, -oo] (10.5.8). A NaN gives it too, told by
  // a quiet first comparison (see interval(double, double))
  GAOL_INLINE
  interval::interval(double a, gaol_detail::silent_t)
  {
#if (defined(__arm__) && !defined(__aarch64__)) || defined(_ARCH_PWR9)
    // std::isunordered() first, as in is_empty() and interval(double, double)
    double b = a;
    if (!gaol_detail::quiet_unordered(a, b)) {
      gaol_detail::keep_ordered(a, b);
      if (-GAOL_INFINITY < a && b < GAOL_INFINITY) {
        lb_ = -a;
        rb_ = b;
        return;
      }
    }
    lb_ = rb_ = std::numeric_limits<double>::quiet_NaN();
#else
    GAOL_FPU_SCALAR(a);
    // A branch rather than two conditional moves, which would make the bounds
    // depend on the comparison and lengthen the loops accumulating intervals
    if (gaol_detail::quiet_less(-GAOL_INFINITY, a) && gaol_detail::below_infinity(a)) { // false for a NaN
      lb_ = -a;
      rb_ = a;
    } else {
      lb_ = rb_ = std::numeric_limits<double>::quiet_NaN();
    }
#endif
  }

  // The same, which signals UndefinedOperation for the empty set, in its
  // branch alone (GAOL v5)
  GAOL_INLINE
  interval::interval(double a)
  {
#if (defined(__arm__) && !defined(__aarch64__)) || defined(_ARCH_PWR9)
    double b = a;
    if (!gaol_detail::quiet_unordered(a, b)) {
      gaol_detail::keep_ordered(a, b);
      if (-GAOL_INFINITY < a && b < GAOL_INFINITY) {
        lb_ = -a;
        rb_ = b;
        return;
      }
    }
    lb_ = rb_ = std::numeric_limits<double>::quiet_NaN();
    gaol_detail::signal_exception(interval_exception::UndefinedOperation);
#else
    GAOL_FPU_SCALAR(a);
    if (gaol_detail::quiet_less(-GAOL_INFINITY, a) && gaol_detail::below_infinity(a)) { // false for a NaN
      lb_ = -a;
      rb_ = a;
    } else {
      lb_ = rb_ = std::numeric_limits<double>::quiet_NaN();
      gaol_detail::signal_exception(interval_exception::UndefinedOperation);
    }
#endif
  }

  // The empty set for a lower bound of +oo, an upper bound of -oo, bounds in
  // the wrong order and NaN bounds, as in IBEX. The first comparison is a
  // quiet one, as in is_empty(), ucomisd for comisd on x86, at the same
  // cost: a NaN bound, which <= compared, raised the invalid-operation
  // exception, and so did interval(NAN), x += NAN and the functions giving
  // the constructor the NaN bounds of an empty operand (floor(), max()...),
  // which had to tell the empty set first (GAOL v5). The infinities are told for
  // equal bounds alone (gaol_detail::valid_bounds(), gaol_port.h): l < r tells that
  // neither bound is an infinity of the wrong side. Compared with each bound, after
  // that first comparison, they were computed by GCC for 64-bit ARM
  // for every element of a loop of constructions it vectorized, an empty one
  // included: the bounds go through GAOL_FPU_SCALAR() (gaol_interval_detail.h),
  // which keeps GCC from vectorizing that loop. On 32-bit ARM and on POWER9,
  // the quiet first comparison has the form GCC reversed into a signaling one
  // in is_empty(), and the constructor tells NaN bounds as is_empty() does,
  // with std::isunordered() first, then compares the bounds, which are no NaN
  // after it, through the empty asm statement of gaol_detail::keep_ordered() (GAOL
  // v5): floor(), max(), min()... give it the NaN bounds of an empty operand
  // without testing it first. The bounds are compared with
  // gaol_detail::valid_bounds() and bound_less_equal() (gaol_port.h), which the modes
  // that flush the subnormals to zero do not change: under denormals-are-zero,
  // interval(2^-1073, 2^-1074) kept its bounds in the wrong order (GAOL v5); the
  // comparisons with an infinity are the same under these modes
  GAOL_INLINE
  interval::interval(double a, double b, gaol_detail::silent_t)
  {
#if (defined(__arm__) && !defined(__aarch64__)) || defined(_ARCH_PWR9)
    if (!gaol_detail::quiet_unordered(a, b)) {
      gaol_detail::keep_ordered(a, b);
      if (gaol_detail::bound_less_equal(a, b) && a < GAOL_INFINITY && b > -GAOL_INFINITY) {
        lb_ = -a;
        rb_ = b;
        return;
      }
    }
    lb_ = rb_ = std::numeric_limits<double>::quiet_NaN();
#else
    GAOL_FPU_SCALAR(a);
    GAOL_FPU_SCALAR(b);
    if (gaol_detail::valid_bounds(a, b)) {
      lb_ = -a;
      rb_ = b;
    } else {
      lb_ = rb_ = std::numeric_limits<double>::quiet_NaN();
    }
#endif
  }

  // The same, which signals UndefinedOperation for the empty set, in its
  // branch alone (GAOL v5)
  GAOL_INLINE
  interval::interval(double a, double b)
  {
#if (defined(__arm__) && !defined(__aarch64__)) || defined(_ARCH_PWR9)
    if (!gaol_detail::quiet_unordered(a, b)) {
      gaol_detail::keep_ordered(a, b);
      if (gaol_detail::bound_less_equal(a, b) && a < GAOL_INFINITY && b > -GAOL_INFINITY) {
        lb_ = -a;
        rb_ = b;
        return;
      }
    }
    lb_ = rb_ = std::numeric_limits<double>::quiet_NaN();
    gaol_detail::signal_exception(interval_exception::UndefinedOperation);
#else
    GAOL_FPU_SCALAR(a);
    GAOL_FPU_SCALAR(b);
    if (gaol_detail::valid_bounds(a, b)) {
      lb_ = -a;
      rb_ = b;
    } else {
      lb_ = rb_ = std::numeric_limits<double>::quiet_NaN();
      gaol_detail::signal_exception(interval_exception::UndefinedOperation);
    }
#endif
  }

    GAOL_INLINE
    interval::interval(const interval& I)
    {
        lb_ = I.lb_;
        rb_ = I.rb_;
    }


  // [-right(), -left()]: the stored bounds exchanged, as with the SSE2
  // intervals, rather than given to the constructor, which compares them and
  // raises the invalid-operation exception on the NaN bounds of the empty set
  // (GAOL v5)
  GAOL_INLINE
  interval interval::operator-(void) const
  {
    if (gaol_detail::invalid_operand(*this)) {
      return interval::emptyset();
    }
    interval I;
    I.lb_ = rb_;
    I.rb_ = lb_;
    return I;
  }

  /*
    One quiet comparison, std::isunordered() of the two stored lower bounds,
    tells whether either operand is empty, both bounds of the empty set being
    NaN, and the intersection is then [NaN, NaN], interval::emptyset() (GAOL
    v5). Before it, *this was told empty
    with is_empty() and returned as it was, with the NaN it held, and I with
    the quiet comparisons of its bounds below, or on 32-bit ARM with
    std::isunordered() of its bounds (#60): GCC for 32-bit ARM (12 to 14),
    where it turns the choice of a bound into a conditional move, reverses
    the comparison, "I.right() < right() or unordered" becoming "I.right() >=
    right()", and compiles the reversed one with vcmpe, which raises the
    invalid-operation exception on a NaN, rather than vcmp (GCC bug 52258 is
    of this kind), and GCC 13 for POWER9 with xscmpgedp: x & y,
    intersection() and the reverse functions intersecting with an empty y
    raised it on armhf, and x &= y for an empty y on POWER9.
    std::isunordered() stays quiet when GCC reverses it ("ordered" stays
    vcmp), and no NaN reaches the comparisons after it. (An empty *this told
    so made GCC compare its NaN bounds again with vcmpe in the program's
    (empty & x).is_empty() ? a : b, where is_empty() was one quiet
    comparison: is_empty() tells them with std::isunordered() first on 32-bit
    ARM now, see gaol_interval_core.h.) The comparisons after it are quiet ones
    all the same: GCC 9.4 at -O3 computed them before that test, for an empty
    I, in a loop of intersections where it turned the function into
    straight-line code, and compiled plain comparisons with comisd, which
    raised the invalid-operation exception (tests/rounding_direction.cpp).
  */
  GAOL_INLINE
  interval& interval::operator&=(const interval& I)
  {
    if (gaol_detail::invalid_operand(*this, I)) {
      *this = interval::emptyset();
      return *this;
    }
    if (gaol_detail::quiet_unordered(lb_, I.lb_)) {
      lb_ = rb_ = std::numeric_limits<double>::quiet_NaN();
      return *this;
    }
    if (!gaol_detail::bound_less_equal(I.left(), left())) {
      lb_ = I.lb_;
    }
    if (!gaol_detail::bound_greater_equal(I.right(), right())) {
      rb_ = I.rb_;
    }
    // Disjoint intervals give the empty set, [NaN, NaN] as interval::emptyset()
    // (GAOL v5): their bounds in the wrong order, [3, 2] for
    // [1, 2] & [3, 4], were empty for is_empty(), but the operations computing
    // on the bounds gave [3, 2] + [0, 1] = [3, 3]. The bounds are no NaN
    // here, and compared as bounds (gaol_port.h) rather than by is_empty(),
    // which took two disjoint intervals of subnormals, [5, 4]*2^-1074, for
    // an interval under denormals-are-zero (GAOL v5).
    // They go through gaol_detail::keep_ordered() on 32-bit ARM and on POWER9,
    // GAOL_FPU_SCALAR() elsewhere, as in is_empty()
    double l = left(), r = right();
#if (defined(__arm__) && !defined(__aarch64__)) || defined(_ARCH_PWR9)
    gaol_detail::keep_ordered(l, r);
#else
    GAOL_FPU_SCALAR(l);
    GAOL_FPU_SCALAR(r);
#endif
    if (!gaol_detail::bound_less_equal(l, r)) {
      lb_ = rb_ = std::numeric_limits<double>::quiet_NaN();
    }
    return *this;
  }

  GAOL_INLINE
  interval& interval::operator|=(const interval& I)
  {
    if (gaol_detail::invalid_operand(*this, I)) {
      *this = interval::emptyset();
      return *this;
    }
    if (is_empty()) {
      *this = I;
      return *this;
    }
    if (I.is_empty()) {
      return *this;
    }

    // Compared as bounds, as in operator&=() (GAOL v5)
    if (gaol_detail::bound_less(I.left(), left())) {
      lb_ = I.lb_;
    }
    if (gaol_detail::bound_greater(I.right(), right())) {
      rb_ = I.rb_;
    }
    return *this;
  }


GAOL_INLINE double
interval::left_internal() const
{
    return lb_;
}

GAOL_INLINE double
interval::right_internal() const
{
    return rb_;
}

// The sum, the difference, the product and the quotient of two intervals, on
// the operators of assignment of gaol_interval_fpu_impl.h (GAOL v5)
GAOL_NODISCARD GAOL_INLINE interval operator+(const interval& I1, const interval& I2)
{
  return interval(I1) += I2;
}

GAOL_NODISCARD GAOL_INLINE interval operator-(const interval& I1, const interval& I2)
{
  return interval(I1) -= I2;
}

GAOL_NODISCARD GAOL_INLINE interval operator*(const interval& I1, const interval& I2)
{
  return interval(I1) *= I2;
}

GAOL_NODISCARD GAOL_INLINE interval operator/(const interval& I1, const interval& I2)
{
  return interval(I1) /= I2;
}

#endif // GAOL_INTERVAL_FPU_H
