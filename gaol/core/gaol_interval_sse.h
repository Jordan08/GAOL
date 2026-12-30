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
  \file   gaol_interval_sse.h
  \brief  The interval of the SSE2 builds, whose bounds are the two lanes of a __m128d: its inline
          members and operators. Included by gaol_interval_core.h only, never directly.
*/

#ifndef GAOL_INTERVAL_CORE_H
#  error "File gaol_interval_sse.h shall only be included directly by gaol_interval_core.h"
#endif

#ifndef GAOL_INTERVAL_SSE_H
#define GAOL_INTERVAL_SSE_H

GAOL_PUBLIC std::ostream& operator<<(std::ostream& out, const __m128d& x);

GAOL_INLINE interval interval::universe(void)
{
  return interval(interval::m128_infinf, gaol_detail::unchecked_bounds);
}

GAOL_INLINE interval interval::zero(void)
{
  return interval(interval::m128_zero, gaol_detail::unchecked_bounds);
}

// Both bounds NaN, as interval(double) sets them for a NaN, but without the
// comparisons that decide it: they signal the invalid-operation exception on
// a NaN, and a build without optimization runs them (GAOL v5)
GAOL_INLINE interval interval::emptyset(void)
{
  return interval(_mm_set1_pd(std::numeric_limits<double>::quiet_NaN()), gaol_detail::unchecked_bounds);
}

GAOL_INLINE interval::interval(const __m128d& xmm, gaol_detail::unchecked_bounds_t)
{
  xmmbounds = xmm;
}

// The stored bounds <-l, r>: -oo in a lane is l = +oo or r = -oo, which no
// interval has (IEEE 1788-2015, 10.5.8): a constructor that fails, which
// signals UndefinedOperation. cmpeqpd raises nothing on a quiet NaN, the empty
// set holding it in both lanes
GAOL_INLINE interval::interval(const __m128d& xmm)
{
  if (_mm_movemask_pd(_mm_cmpeq_pd(xmm, _mm_set1_pd(-std::numeric_limits<double>::infinity()))) != 0) {
    xmmbounds = _mm_set1_pd(std::numeric_limits<double>::quiet_NaN());
    gaol_detail::signal_exception(interval_exception::UndefinedOperation);
  } else {
    xmmbounds = xmm;
  }
}

GAOL_INLINE interval interval::positive(void)
{
  return interval(0.0,std::numeric_limits<double>::infinity(), gaol_detail::silent);
}

GAOL_INLINE interval interval::negative(void)
{
  return interval(-std::numeric_limits<double>::infinity(),0.0, gaol_detail::silent);
}

// An infinite v gives the empty set, as in IBEX: IEEE 1788-2015 has no
// interval [+oo, +oo] nor [-oo, -oo] (10.5.8). A NaN gives it too, told by
// a quiet first comparison (see interval(double, double))
GAOL_INLINE interval::interval(double v, gaol_detail::silent_t)
{
  // The bounds are set in a register: written to a pair in memory, their
  // 16-byte load stalls on the two 8-byte stores, which costs several ns
  if (gaol_detail::quiet_less(-GAOL_INFINITY, v) && gaol_detail::below_infinity(v)) { // false for a NaN
    xmmbounds = _mm_set_pd(v, -v);
  } else {
    xmmbounds = _mm_set1_pd(std::numeric_limits<double>::quiet_NaN());
  }
}

// The same, which signals UndefinedOperation for the empty set: the call is
// in the branch of the empty set alone, which the test above already takes,
// so that a double giving an interval runs the same instructions (GAOL v5)
GAOL_INLINE interval::interval(double v)
{
  if (gaol_detail::quiet_less(-GAOL_INFINITY, v) && gaol_detail::below_infinity(v)) { // false for a NaN
    xmmbounds = _mm_set_pd(v, -v);
  } else {
    xmmbounds = _mm_set1_pd(std::numeric_limits<double>::quiet_NaN());
    gaol_detail::signal_exception(interval_exception::UndefinedOperation);
  }
}

// The empty set for a lower bound of +oo, an upper bound of -oo, bounds in
// the wrong order and NaN bounds, as in IBEX. The first comparison is a
// quiet one, as in is_empty(), ucomisd for comisd on x86, at the same
// cost: a NaN bound, which <= compared, raised the invalid-operation
// exception, and so did interval(NAN), x += NAN and the functions giving
// the constructor the NaN bounds of an empty operand (floor(), max()...),
// which had to tell the empty set first (GAOL v5). It is right with the modes
// that flush the subnormals to zero too (gaol_detail::valid_bounds(),
// gaol_port.h): under denormals-are-zero, interval(2^-1073, 2^-1074) kept its
// bounds in the wrong order (GAOL v5). The infinities are told for equal bounds
// alone: l < r tells that neither bound is an infinity of the wrong side
GAOL_INLINE interval::interval(double l, double r, gaol_detail::silent_t)
{
  if (gaol_detail::valid_bounds(l, r)) {
    xmmbounds = _mm_set_pd(r, -l);
  } else {
    xmmbounds = _mm_set1_pd(std::numeric_limits<double>::quiet_NaN());
  }
}

// The same, which signals UndefinedOperation for the empty set, in its branch
// alone (GAOL v5)
GAOL_INLINE interval::interval(double l, double r)
{
  if (gaol_detail::valid_bounds(l, r)) {
    xmmbounds = _mm_set_pd(r, -l);
  } else {
    xmmbounds = _mm_set1_pd(std::numeric_limits<double>::quiet_NaN());
    gaol_detail::signal_exception(interval_exception::UndefinedOperation);
  }
}

GAOL_INLINE interval::interval()
{
  xmmbounds = _mm_set1_pd(std::numeric_limits<double>::infinity());
}

/*
One quiet comparison, std::isunordered() of the two stored lower bounds,
tells whether either operand is empty, both bounds of the empty set being
NaN, and the intersection is then [NaN, NaN], interval::emptyset() (GAOL
v5): is_empty() of *this, and the NaN
bounds of an empty I carried through the comparisons below, took two
comparisons more. The bounds are compared after it with quiet comparisons
too: GCC 9.4 at -O3 computed them before that test, for an empty I, in a
loop of intersections where it turned the function into straight-line
code, and compiled plain comparisons with comisd, which raised the
invalid-operation exception (tests/rounding_direction.cpp). An empty
*this was returned as it was, with the NaN it held; telling it apart
again, after the test, made GCC 9.4 turn the whole function into
straight-line code, and x &= y 2.3 times slower. See gaol_interval_fpu.h
for 32-bit ARM and POWER9. They are the comparisons of bounds that the
modes flushing the subnormals to zero do not change (gaol_port.h): under
denormals-are-zero, [3, 100]*2^-1074 & [50, 200]*2^-1074 was
[3, 100]*2^-1074, and two disjoint intervals of subnormals were not
empty (GAOL v5).
*/
GAOL_INLINE interval& interval::operator&=(const interval& I)
{
  if (!gaol_detail::invalid_operand_watched()) {
    return intersect_unwatched(I);
  }
  xmmbounds = intersect_watched(xmmbounds, I.xmmbounds);
  return *this;
}

GAOL_OUT_OF_LINE __m128d GAOL_VECTORCALL interval::intersect_watched(__m128d x, __m128d y)
{
  if (gaol_detail::invalid_operand_lanes(x, y)) {
    return _mm_set1_pd(std::numeric_limits<double>::quiet_NaN());
  }
  interval r(x, gaol_detail::unchecked_bounds);
  r.intersect_unwatched(interval(y, gaol_detail::unchecked_bounds));
  return r.get_xmminterval();
}

GAOL_INLINE_BODY interval& interval::intersect_unwatched(const interval& I)
{
  xmm2d bd, Ibd;
  _mm_store_pd(bd,xmmbounds);
  _mm_store_pd(Ibd,I.xmmbounds);
  if (gaol_detail::quiet_unordered(bd[0], Ibd[0])) {
    xmmbounds = _mm_set1_pd(std::numeric_limits<double>::quiet_NaN());
    return *this;
  }
  // The bound of I that replaces one of *this is taken in the register (a move
  // of the low double, a shuffle for the high one), and the bounds kept for the
  // test below are doubles of their own: GCC 15.2 moved the bounds written to
  // bd[] back through general registers (vpextrq, vpinsrq). In gaol_performance
  // x | y took 2.67 ns rather than 1.70 and x &= y 2.2 rather than 2.0, and
  // twice as long on the paths that the branches do not predict (Intel
  // i7-1185G7, GCC of Ubuntu). Clang 21 stays within 0.2 ns, a little slower
  // for x &= y (1.79 to 1.97) and where both bounds of x | y are replaced (1.27
  // to 1.54) (GAOL v5)
  __m128d res = xmmbounds;
  double lo = bd[0], hi = bd[1];
  if (!gaol_detail::bound_greater_equal(Ibd[0], bd[0])) { // Left bounds negated
    res = _mm_move_sd(res, I.xmmbounds);
    lo = Ibd[0];
  }
  if (!gaol_detail::bound_greater_equal(Ibd[1], bd[1])) {
    res = _mm_shuffle_pd(res, I.xmmbounds, 2);
    hi = Ibd[1];
  }
  
  // Disjoint intervals give the empty set, [NaN, NaN] as
  // interval::emptyset() (GAOL v5): their bounds in the wrong
  // order, [3, 2] for [1, 2] & [3, 4], were empty for is_empty(), but
  // the operations computing on the bounds gave [3, 2] + [0, 1] = [3, 3]
  if (!gaol_detail::bound_less_equal(-lo, hi)) {
    xmmbounds = _mm_set1_pd(std::numeric_limits<double>::quiet_NaN());
  } else {
    xmmbounds = res;
  }
  return *this;
}

// The bounds compared as in operator&=() (GAOL v5): under
// denormals-are-zero, [3, 100]*2^-1074 | [200*2^-1074] was
// [3, 100]*2^-1074
GAOL_INLINE interval& interval::operator|=(const interval& I)
{
  if (!gaol_detail::invalid_operand_watched()) {
    return hull_unwatched(I);
  }
  xmmbounds = hull_watched(xmmbounds, I.xmmbounds);
  return *this;
}

GAOL_OUT_OF_LINE __m128d GAOL_VECTORCALL interval::hull_watched(__m128d x, __m128d y)
{
  if (gaol_detail::invalid_operand_lanes(x, y)) {
    return _mm_set1_pd(std::numeric_limits<double>::quiet_NaN());
  }
  interval r(x, gaol_detail::unchecked_bounds);
  r.hull_unwatched(interval(y, gaol_detail::unchecked_bounds));
  return r.get_xmminterval();
}

GAOL_INLINE_BODY interval& interval::hull_unwatched(const interval& I)
{
  if (is_empty()) {
    *this = I;
    return *this;
  }
  if (I.is_empty()) {
    return *this;
  }
  xmm2d bd, Ibd;
  _mm_store_pd(bd,xmmbounds);
  _mm_store_pd(Ibd,I.xmmbounds);
  
  // The bounds of I that replace those of *this are taken in the register, as
  // in operator&=()
  __m128d res = xmmbounds;
  if (gaol_detail::bound_greater(Ibd[0], bd[0])) { // Left bounds negated
    res = _mm_move_sd(res, I.xmmbounds);
  }
  if (gaol_detail::bound_greater(Ibd[1], bd[1])) {
    res = _mm_shuffle_pd(res, I.xmmbounds, 2);
  }
  xmmbounds = res;
  return *this;
}

/*
  The stored bounds, read from the register. Visual C++ 19.44 (Visual Studio
  2022 17.14) with /O2 and /arch:AVX2 read 0 from the local r after
  _mm_storeh_pd(&r, ...): base.right() was 0 in pow_standard_upward(), and
  pow([3, 4], [2, 3]) was empty (Compiler Explorer, and the Visual Studio 2022
  jobs of the continuous integration; GAOL v5). It reads them with the
  instructions of the register there; the other compilers keep the stores
*/
GAOL_INLINE double interval::left_internal() const
{
#if defined(_MSC_VER) && !defined(__clang__)
  return _mm_cvtsd_f64(xmmbounds);
#else
  GAOL_ALIGN16(double l);
  _mm_storel_pd(&l,xmmbounds);
  return l;
#endif
}
GAOL_INLINE double interval::right_internal() const
{
#if defined(_MSC_VER) && !defined(__clang__)
  return _mm_cvtsd_f64(_mm_unpackhi_pd(xmmbounds, xmmbounds));
#else
  GAOL_ALIGN16(double r);
  _mm_storeh_pd(&r,xmmbounds);
  return r;
#endif
}

GAOL_INLINE void interval::get_bounds(interval::xmm2d& b) const
{
  _mm_store_pd(b,xmmbounds);
}

GAOL_INLINE const interval::xmm_bounds& interval::get_xmminterval(void) const
{
  return xmmbounds;
}

GAOL_INLINE interval::xmm_bounds& interval::get_xmminterval(void)
{
  return xmmbounds;
}

// [-right(), -left()]: the two stored bounds exchanged, with no comparison, as
// with the NEON and the FPU intervals (GAOL v5: a function of the library,
// which the sources of the intervals other than gaol_interval_core.cpp called
// once the definitions were apart, where they had inlined it)
GAOL_INLINE interval interval::operator-(void) const
{
  GAOL_RETURN_IF_WATCHED(interval(opposite_watched(xmmbounds), gaol_detail::unchecked_bounds))
  return interval(_mm_shuffle_pd(xmmbounds,xmmbounds,_MM_SHUFFLE2(0,1)), gaol_detail::unchecked_bounds);
}

GAOL_OUT_OF_LINE __m128d GAOL_VECTORCALL interval::opposite_watched(__m128d x)
{
  if (gaol_detail::invalid_operand_lanes(x)) {
    return _mm_set1_pd(std::numeric_limits<double>::quiet_NaN());
  }
  return _mm_shuffle_pd(x, x, _MM_SHUFFLE2(0,1));
}

/*
  The sum, the difference, the product, the quotient and the square of
  intervals, on their stored bounds (the left one negated), computed by the
  library: the operators call these functions with the two doubles in a
  register, which they give back in one, where operator+=() was a function of
  the library that read and wrote them through memory, the result going back
  to memory for the operation that followed (GAOL v5).
  They are not part of the interface: they are in gaol_detail, with the other
  helpers of the library, and not in gaol_core, which holds the interface. The
  check of the rounding direction, and the code that depends on it, are in the
  library, compiled with its flags, not in the code of the program that calls
  them. With Visual C++ and clang-cl they are __vectorcall (GAOL_VECTORCALL of
  gaol/gaol_config.h), for the arguments to go in registers: the convention of
  Windows for x86-64 passes a __m128d by a reference to a copy.
*/
} // namespace gaol_core

namespace gaol_detail {
GAOL_NODISCARD extern GAOL_PUBLIC __m128d GAOL_VECTORCALL add_bounds(__m128d x, __m128d y);
GAOL_NODISCARD extern GAOL_PUBLIC __m128d GAOL_VECTORCALL mul_bounds(__m128d x, __m128d y);
GAOL_NODISCARD extern GAOL_PUBLIC __m128d GAOL_VECTORCALL div_bounds(__m128d x, __m128d y);
GAOL_NODISCARD extern GAOL_PUBLIC __m128d GAOL_VECTORCALL sqr_bounds(__m128d x);
} // namespace gaol_detail

namespace gaol_core {

GAOL_INLINE interval& interval::operator+=(const interval& I)
{
  xmmbounds = gaol_detail::add_bounds(xmmbounds, I.xmmbounds);
  return *this;
}

/*
  The difference is the sum with the bounds of I exchanged, <r, -l> being the
  stored bounds of -I = [-r, -l] (GAOL v5). sub_bounds() of the library, which
  exchanged them itself, was the same kernel but for that shuffle: with the
  test of the InvalidOperand mode, its usual path took 66 bytes with GCC for
  x86-64 (endbr64, and the counter read through the global offset table), it
  crossed a line of 64 bytes, and x - y took 23 % more than without the test,
  where x + y took 7 % more, and the line of 16 differences of doc/compare 22 %
  more (GCC 15, an Intel i7-1185G7). sub_bounds() is gone: a program compiled
  with earlier headers is to be compiled again (doc/building.md).
*/
GAOL_INLINE interval& interval::operator-=(const interval& I)
{
  xmmbounds = gaol_detail::add_bounds(xmmbounds, _mm_shuffle_pd(I.xmmbounds, I.xmmbounds, _MM_SHUFFLE2(0,1)));
  return *this;
}

GAOL_INLINE interval& interval::operator*=(const interval& I)
{
  xmmbounds = gaol_detail::mul_bounds(xmmbounds, I.xmmbounds);
  return *this;
}

GAOL_INLINE interval& interval::operator/=(const interval& I)
{
  xmmbounds = gaol_detail::div_bounds(xmmbounds, I.xmmbounds);
  return *this;
}

// The sum, the difference, the product and the quotient of two intervals, the
// bounds in registers from the operands to the result (GAOL v5)
GAOL_NODISCARD GAOL_INLINE interval operator+(const interval& I1, const interval& I2)
{
  return interval(gaol_detail::add_bounds(I1.get_xmminterval(), I2.get_xmminterval()), gaol_detail::unchecked_bounds);
}

GAOL_NODISCARD GAOL_INLINE interval operator-(const interval& I1, const interval& I2)
{
  const __m128d y = I2.get_xmminterval();
  return interval(gaol_detail::add_bounds(I1.get_xmminterval(), _mm_shuffle_pd(y, y, _MM_SHUFFLE2(0,1))), gaol_detail::unchecked_bounds);
}

GAOL_NODISCARD GAOL_INLINE interval operator*(const interval& I1, const interval& I2)
{
  return interval(gaol_detail::mul_bounds(I1.get_xmminterval(), I2.get_xmminterval()), gaol_detail::unchecked_bounds);
}

GAOL_NODISCARD GAOL_INLINE interval operator/(const interval& I1, const interval& I2)
{
  return interval(gaol_detail::div_bounds(I1.get_xmminterval(), I2.get_xmminterval()), gaol_detail::unchecked_bounds);
}

//! I^2
GAOL_NODISCARD GAOL_INLINE interval sqr(const interval& I)
{
  return interval(gaol_detail::sqr_bounds(I.get_xmminterval()), gaol_detail::unchecked_bounds);
}



#endif // GAOL_INTERVAL_SSE_H
