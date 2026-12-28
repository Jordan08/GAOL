/*-*-C++-*------------------------------------------------------------------
 * GAOL -- not Just Another Interval Library
 *--------------------------------------------------------------------------
 * Copyright (c) 2026 ENSTA, France
 *
 * By: Jordan NININ (created 2026-10-19)
 *--------------------------------------------------------------------------
 * GAOL is a software distributed WITHOUT ANY WARRANTY. Read the associated
 * COPYING.LIB file for information.
 *--------------------------------------------------------------------------*/

/*!
  \file   gaol_interval_neon.h
  \brief  The interval of the NEON builds (64-bit ARM), whose bounds are the two lanes of a
          float64x2_t: its inline members and operators. Included by gaol_interval_core.h only.
*/

#ifndef GAOL_INTERVAL_CORE_H
#  error "File gaol_interval_neon.h shall only be included directly by gaol_interval_core.h"
#endif

#ifndef GAOL_INTERVAL_NEON_H
#define GAOL_INTERVAL_NEON_H

/*
  It is the counterpart of gaol_interval_sse.h: the same stored form, <-left,
  right> in the two lanes, so that one addition rounded upward gives both bounds.
*/

/*
  The helpers of the intersection and the hull, and of the kernels of
  gaol/core/gaol_interval_neon_impl.h (GAOL v5). They work on the bits of the bounds, with
  integer instructions: these depend neither on the rounding direction nor on the
  modes that flush the subnormals to zero, which the operations that only compare
  or copy bounds do not check, and raise nothing on a NaN,
  which the empty set holds in both bounds, where the comparisons of 64-bit ARM on
  doubles signal the invalid-operation exception on a quiet NaN. valid_bounds() is
  the exception: it starts with a quiet comparison of doubles, which raises nothing
  on a quiet NaN either.
*/
namespace neon_detail {

  const std::uint64_t abs_mask = 0x7fffffffffffffffull;
  const std::uint64_t infinity_bits = 0x7ff0000000000000ull;

  GAOL_INLINE uint64x2_t bits_of(float64x2_t x) { return vreinterpretq_u64_f64(x); }
  GAOL_INLINE float64x2_t from_bits(uint64x2_t x) { return vreinterpretq_f64_u64(x); }
  GAOL_INLINE uint64x2_t abs_bits(float64x2_t x) { return vandq_u64(bits_of(x), vdupq_n_u64(abs_mask)); }
  // All ones in the lanes that hold a NaN
  GAOL_INLINE uint64x2_t nan_lanes(float64x2_t x) { return vcgtq_u64(abs_bits(x), vdupq_n_u64(infinity_bits)); }
  GAOL_INLINE bool any_lane(uint64x2_t m) { return vmaxvq_u32(vreinterpretq_u32_u64(m)) != 0; }

  /*
    The order of the doubles that are no NaN, as signed integers, in both lanes
    (bound_key() of gaol/gaol_port.h): -0 and +0 are 0. The stored left bound
    -l has the key of -l, and the key of its opposite l is the opposite of it
  */
  GAOL_INLINE int64x2_t bound_keys(float64x2_t x)
  {
    const int64x2_t magnitude = vreinterpretq_s64_u64(abs_bits(x));
    const uint64x2_t negative = vcltzq_s64(vreinterpretq_s64_f64(x));
    return vbslq_s64(negative, vnegq_s64(magnitude), magnitude);
  }

  /*
    The keys of the stored bounds with the smallest integer for a NaN, so that the
    empty set, which holds NaN in both lanes, loses any choice of the greater of
    two bounds: the hull of the empty set and of x is x, without a test
  */
  GAOL_INLINE int64x2_t bound_keys_nan_lowest(float64x2_t x)
  {
    return vbslq_s64(nan_lanes(x), vdupq_n_s64(std::numeric_limits<std::int64_t>::min()), bound_keys(x));
  }

  /*
    The bounds l and r make an interval, the condition of the constructor of two
    bounds: gaol_detail::bound_less_equal(l, r) && l < +oo && r > -oo (GAOL v5).
    l < r (false for a NaN) is the case that runs, and it
    needs no test of the infinities, since l < r <= +oo and -oo <= l < r. Else
    l == r, the very next test, is false for the bounds in the wrong order (l =
    +oo and r = -oo with a bound that is not the same infinity too) and for a
    NaN: the empty set takes the two comparisons of the old code and no
    instruction between them (the second one may reuse the flags of the first).
    What is left is the same double in both bounds: the same bits make an
    interval but for an infinity (told by the exponent field of the bits being
    all ones, with two integer instructions); different bits, two doubles equal
    as doubles, can only be zeros, or subnormal numbers under the modes that
    flush them to zero, which are in the right order when their bound_key() are
    (gaol_port.h). The two comparisons with -oo and +oo of the old condition
    cost a constant in a vector register and a comparison each. Counted under
    qemu (GCC 12 and 14), interval(l, r) takes 6 instructions where l < r (14
    with GCC 12 before), 14 to 20 where the bounds are the same double or
    zeros of different signs (19 to 28 before), and 7 for the wrong order and
    a NaN, as before. The flags are those of bound_less_equal(): a quiet
    comparison first, and opaque_equal() after it (gaol_port.h)
  */
  GAOL_INLINE bool valid_bounds(double l, double r)
  {
    if (gaol_detail::opaque_less(l, r)) {
      return true;
    }
    if (!gaol_detail::opaque_equal(l, r)) {
      return false;
    }
    const std::uint64_t left_bits = gaol_detail::bound_bits(l);
    if (left_bits == gaol_detail::bound_bits(r)) {
      return (left_bits << 1) < 0xffe0000000000000ull; // not an infinity
    }
    return gaol_detail::bound_key(l) <= gaol_detail::bound_key(r);
  }

} // namespace neon_detail

// Built from the lanes, not held in static intervals (GAOL v5): the
// constants of the SSE2 intervals are masks that the library initializes
// when it is compiled, the lanes here are written in the code that uses them
GAOL_INLINE interval interval::universe(void)
{
  return interval(vdupq_n_f64(GAOL_INFINITY), gaol_detail::unchecked_bounds);
}

// <+0, +0>, as the SSE2 intervals: [0, 0] with -0 as its left bound
GAOL_INLINE interval interval::zero(void)
{
  return interval(vdupq_n_f64(0.0), gaol_detail::unchecked_bounds);
}

// Both bounds NaN, as interval(double) sets them for a NaN, but without the
// comparisons that decide it: they signal the invalid-operation exception on
// a NaN, and a build without optimization runs them (GAOL v5)
GAOL_INLINE interval interval::emptyset(void)
{
  return interval(vdupq_n_f64(std::numeric_limits<double>::quiet_NaN()), gaol_detail::unchecked_bounds);
}

GAOL_INLINE interval::interval(const float64x2_t& v, gaol_detail::unchecked_bounds_t)
{
  neonbounds = v;
}

// The stored bounds <-l, r>: -oo in a lane is l = +oo or r = -oo, which no
// interval has (IEEE 1788-2015, 10.5.8): a constructor that fails, which
// signals UndefinedOperation. Told by the bits, with integer instructions:
// nothing is compared as a double
GAOL_INLINE interval::interval(const float64x2_t& v)
{
  using namespace neon_detail;
  if (any_lane(vceqq_u64(bits_of(v), vdupq_n_u64(infinity_bits | 0x8000000000000000ull)))) {
    neonbounds = vdupq_n_f64(std::numeric_limits<double>::quiet_NaN());
    gaol_detail::signal_exception(interval_exception::UndefinedOperation);
  } else {
    neonbounds = v;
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

namespace neon_detail {

  /*
    Whether d is neither a NaN nor an infinity, for which interval(d) is the empty set (GAOL v5):
    |d| < +oo, one quiet comparison in place of the two with -oo and +oo of the old test
    (-oo < d && d < +oo), which were 4 vector instructions (two constants and two comparisons) in place
    of the 3 of the new one (fabs, the move of the result and the comparison). Counted under qemu, the
    path of x + d is 20 instructions with GCC 12 in place of 23, and 21 with Clang 18 and 21 in place
    of 26. The same flags as before: the quiet comparison raises the invalid-operation exception for a
    signaling NaN, and the flag of a subnormal d read as zero under the modes that flush them
    (FPSR.IDC), as the first of the old comparisons did, and fabs() changes neither (it raises nothing
    and does not quiet a signaling NaN; with FPCR.AH clear it clears the sign of a NaN, which the
    comparison does not read)
  */
  GAOL_INLINE bool finite_double(double d) { return gaol_detail::quiet_less(std::fabs(d), GAOL_INFINITY); }

  // An empty asm statement in the branch of the empty set. Without it Clang 18 to 21 make a select of the
  // two results in interval(d), a mask and a bit select that are 3 vector instructions and 2 scalar ones
  // more than the branch, and in x op= d they move the constant NaN above the test, onto the path that
  // runs. GCC 12 to 15 keep the branch either way
  GAOL_INLINE void keep_branch()
  {
#  if !GAOL_NEON_MSVC
    __asm__ __volatile__ ("");
#  endif
  }

  /*
    <minus_left, right>: the first lane set to both, then the second to right, rather than
    vcombine_f64() of two halves (GAOL v5). For vcombine_f64() of a constant other than +0 and a
    variable, as in interval(0.0, r), whose first lane is -0, GCC 9.3 and 10.2 for 64-bit ARM
    (Debian 11) load the constant with move_lo_quad, whose zero high half is the integer 0
    rather than a double (GCC bugs 99037 and 100441, fixed in GCC 9.4 and 10.3): the pair
    <constant, integer 0> goes into the constant pool, and they stop with an internal compiler
    error in output_constant_pool_2, at -O1 and above, on gaol_interval_core.cpp,
    gaol_interval_pow.cpp and gaol_interval_relational.cpp. Clang 18 and 21 give the same
    instructions for both forms, and GCC 12.2 too for two variables; for a constant first lane,
    GCC 12.2 gives one instruction less (1.0), or a load of <-0, -0> from the constant pool, the
    second lane then inserted, in place of three moves (-0)
  */
  GAOL_INLINE float64x2_t stored(double minus_left, double right)
  {
    return vsetq_lane_f64(right, vdupq_n_f64(minus_left), 1);
  }

} // namespace neon_detail

// An infinite v gives the empty set, as in IBEX: IEEE 1788-2015 has no
// interval [+oo, +oo] nor [-oo, -oo] (10.5.8). A NaN gives it too, told by
// a quiet comparison of |v| with +oo (neon_detail::finite_double()). The bounds go
// through GAOL_FPU_SCALAR() as with the FPU intervals (gaol_interval_detail.h):
// GCC for 64-bit ARM vectorizes loops of constructions and compares the
// bounds of every element, an empty one included, with signaling comparisons
GAOL_INLINE interval::interval(double v, gaol_detail::silent_t)
{
  GAOL_FPU_SCALAR(v);
  if (GAOL_UNLIKELY(!neon_detail::finite_double(v))) { // a NaN and an infinity
    neon_detail::keep_branch();
    neonbounds = vdupq_n_f64(std::numeric_limits<double>::quiet_NaN());
  } else {
    neonbounds = neon_detail::stored(-v, v);
  }
}

// The same, which signals UndefinedOperation for the empty set, in its
// branch alone (GAOL v5)
GAOL_INLINE interval::interval(double v)
{
  GAOL_FPU_SCALAR(v);
  if (GAOL_UNLIKELY(!neon_detail::finite_double(v))) { // a NaN and an infinity
    neon_detail::keep_branch();
    neonbounds = vdupq_n_f64(std::numeric_limits<double>::quiet_NaN());
    gaol_detail::signal_exception(interval_exception::UndefinedOperation);
  } else {
    neonbounds = neon_detail::stored(-v, v);
  }
}

// The empty set for a lower bound of +oo, an upper bound of -oo, bounds in
// the wrong order and NaN bounds, as in IBEX; the first comparison is a quiet
// one, as in is_empty() and the FPU and SSE2 constructors (GAOL v5),
// and the bounds are compared as bounds
// (neon_detail::valid_bounds(), which is gaol_detail::bound_less_equal() of
// gaol_port.h and the tests of the infinities), which the modes that flush
// the subnormals to zero do not change
GAOL_INLINE interval::interval(double l, double r, gaol_detail::silent_t)
{
  GAOL_FPU_SCALAR(l);
  GAOL_FPU_SCALAR(r);
  if (neon_detail::valid_bounds(l, r)) {
    neonbounds = neon_detail::stored(-l, r);
  } else {
    neonbounds = vdupq_n_f64(std::numeric_limits<double>::quiet_NaN());
  }
}

// The same, which signals UndefinedOperation for the empty set, in its
// branch alone (GAOL v5)
GAOL_INLINE interval::interval(double l, double r)
{
  GAOL_FPU_SCALAR(l);
  GAOL_FPU_SCALAR(r);
  if (neon_detail::valid_bounds(l, r)) {
    neonbounds = neon_detail::stored(-l, r);
  } else {
    neonbounds = vdupq_n_f64(std::numeric_limits<double>::quiet_NaN());
    gaol_detail::signal_exception(interval_exception::UndefinedOperation);
  }
}

GAOL_INLINE interval::interval()
{
  neonbounds = vdupq_n_f64(std::numeric_limits<double>::infinity());
}

GAOL_INLINE double interval::left_internal() const
{
  return vgetq_lane_f64(neonbounds, 0);
}

GAOL_INLINE double interval::right_internal() const
{
  return vgetq_lane_f64(neonbounds, 1);
}

GAOL_INLINE const float64x2_t& interval::get_neoninterval(void) const
{
  return neonbounds;
}

GAOL_INLINE float64x2_t& interval::get_neoninterval(void)
{
  return neonbounds;
}

// [-right(), -left()]: the two lanes exchanged, with no comparison (the
// constructor would raise the invalid-operation exception on the NaN bounds
// of the empty set)
GAOL_INLINE interval interval::operator-(void) const
{
  GAOL_RETURN_IF_WATCHED(interval(opposite_watched(neonbounds), gaol_detail::unchecked_bounds))
  return interval(vextq_f64(neonbounds, neonbounds, 1), gaol_detail::unchecked_bounds);
}

GAOL_OUT_OF_LINE float64x2_t interval::opposite_watched(float64x2_t x)
{
  if (gaol_detail::invalid_operand_lanes(x)) {
    return vdupq_n_f64(std::numeric_limits<double>::quiet_NaN());
  }
  return vextq_f64(x, x, 1);
}

/*
  The intersection and the hull, on the stored bounds <-l, r> (GAOL v5): each
  stored bound is the lesser of the two operands' (the greater left bound, the
  lesser right bound) for the intersection, the greater for the hull, chosen by
  one comparison of the keys of the bounds, the integers of
  neon_detail::bound_keys(), which order the doubles whatever the modes that
  flush the subnormals to zero, and which tell -0 and +0
  equal, the bound of *this being kept: no comparison of doubles, those of
  64-bit ARM signaling the invalid-operation exception on the NaN bounds of
  the empty set. The empty set is told by its NaN, which is never an interval
  of the interface with bounds that cross.
*/
GAOL_INLINE interval& interval::operator&=(const interval& I)
{
  if (!gaol_detail::invalid_operand_watched()) {
    return intersect_unwatched(I);
  }
  neonbounds = intersect_watched(neonbounds, I.neonbounds);
  return *this;
}

GAOL_OUT_OF_LINE float64x2_t interval::intersect_watched(float64x2_t x, float64x2_t y)
{
  if (gaol_detail::invalid_operand_lanes(x, y)) {
    return vdupq_n_f64(std::numeric_limits<double>::quiet_NaN());
  }
  interval r(x, gaol_detail::unchecked_bounds);
  r.intersect_unwatched(interval(y, gaol_detail::unchecked_bounds));
  return r.get_neoninterval();
}

GAOL_INLINE_BODY interval& interval::intersect_unwatched(const interval& I)
{
  using namespace neon_detail;
  if (any_lane(vorrq_u64(nan_lanes(neonbounds), nan_lanes(I.neonbounds)))) {
    neonbounds = vdupq_n_f64(std::numeric_limits<double>::quiet_NaN());
    return *this;
  }
  const int64x2_t kx = bound_keys(neonbounds), kI = bound_keys(I.neonbounds);
  const uint64x2_t take = vcltq_s64(kI, kx); // I has the lesser stored bound
  const int64x2_t k = vbslq_s64(take, kI, kx);
  // Disjoint intervals give the empty set, [NaN, NaN] as interval::emptyset(),
  // not the bounds in the wrong order: -l > r
  if (-vgetq_lane_s64(k, 0) > vgetq_lane_s64(k, 1)) {
    neonbounds = vdupq_n_f64(std::numeric_limits<double>::quiet_NaN());
  } else {
    neonbounds = vbslq_f64(take, I.neonbounds, neonbounds);
  }
  return *this;
}

// The hull; the empty operand has the lowest keys, and is left out
GAOL_INLINE interval& interval::operator|=(const interval& I)
{
  if (!gaol_detail::invalid_operand_watched()) {
    return hull_unwatched(I);
  }
  neonbounds = hull_watched(neonbounds, I.neonbounds);
  return *this;
}

GAOL_OUT_OF_LINE float64x2_t interval::hull_watched(float64x2_t x, float64x2_t y)
{
  if (gaol_detail::invalid_operand_lanes(x, y)) {
    return vdupq_n_f64(std::numeric_limits<double>::quiet_NaN());
  }
  interval r(x, gaol_detail::unchecked_bounds);
  r.hull_unwatched(interval(y, gaol_detail::unchecked_bounds));
  return r.get_neoninterval();
}

GAOL_INLINE_BODY interval& interval::hull_unwatched(const interval& I)
{
  using namespace neon_detail;
  neonbounds = vbslq_f64(vcltq_s64(bound_keys_nan_lowest(neonbounds), bound_keys_nan_lowest(I.neonbounds)),
                         I.neonbounds, neonbounds);
  return *this;
}

/*
  The sum, the difference, the product, the quotient and the square of
  intervals, on their stored bounds (the left one negated), computed by the
  library, as for the SSE2 intervals (see gaol_interval_sse.h): the operators
  call these functions with the two lanes in a register, which they give back
  in one. They are not part of the interface. The check of the rounding
  direction, and the code that depends on it, are in the library, compiled
  with its flags, not in the code of the program that calls them (GAOL v5).
  They are in gaol_detail, with the other helpers of the library, and not in
  gaol_core, which holds the interface.
*/
} // namespace gaol_core

namespace gaol_detail {
GAOL_NODISCARD extern GAOL_PUBLIC float64x2_t add_bounds(float64x2_t x, float64x2_t y);
GAOL_NODISCARD extern GAOL_PUBLIC float64x2_t mul_bounds(float64x2_t x, float64x2_t y);
GAOL_NODISCARD extern GAOL_PUBLIC float64x2_t div_bounds(float64x2_t x, float64x2_t y);
GAOL_NODISCARD extern GAOL_PUBLIC float64x2_t sqr_bounds(float64x2_t x);
} // namespace gaol_detail

namespace gaol_core {

GAOL_INLINE interval& interval::operator+=(const interval& I)
{
  neonbounds = gaol_detail::add_bounds(neonbounds, I.neonbounds);
  return *this;
}

// The difference is the sum with the bounds of I exchanged, as with the SSE2
// intervals (gaol_interval_sse.h, GAOL v5), where sub_bounds() of the library,
// now gone, exchanged them itself
GAOL_INLINE interval& interval::operator-=(const interval& I)
{
  neonbounds = gaol_detail::add_bounds(neonbounds, vextq_f64(I.neonbounds, I.neonbounds, 1));
  return *this;
}

GAOL_INLINE interval& interval::operator*=(const interval& I)
{
  neonbounds = gaol_detail::mul_bounds(neonbounds, I.neonbounds);
  return *this;
}

GAOL_INLINE interval& interval::operator/=(const interval& I)
{
  neonbounds = gaol_detail::div_bounds(neonbounds, I.neonbounds);
  return *this;
}

// The sum, the difference, the product and the quotient of two intervals, the
// bounds in registers from the operands to the result, as with the SSE2
// intervals (GAOL v5)
GAOL_NODISCARD GAOL_INLINE interval operator+(const interval& I1, const interval& I2)
{
  return interval(gaol_detail::add_bounds(I1.get_neoninterval(), I2.get_neoninterval()), gaol_detail::unchecked_bounds);
}

GAOL_NODISCARD GAOL_INLINE interval operator-(const interval& I1, const interval& I2)
{
  const float64x2_t y = I2.get_neoninterval();
  return interval(gaol_detail::add_bounds(I1.get_neoninterval(), vextq_f64(y, y, 1)), gaol_detail::unchecked_bounds);
}

GAOL_NODISCARD GAOL_INLINE interval operator*(const interval& I1, const interval& I2)
{
  return interval(gaol_detail::mul_bounds(I1.get_neoninterval(), I2.get_neoninterval()), gaol_detail::unchecked_bounds);
}

GAOL_NODISCARD GAOL_INLINE interval operator/(const interval& I1, const interval& I2)
{
  return interval(gaol_detail::div_bounds(I1.get_neoninterval(), I2.get_neoninterval()), gaol_detail::unchecked_bounds);
}

//! I^2
GAOL_NODISCARD GAOL_INLINE interval sqr(const interval& I)
{
  return interval(gaol_detail::sqr_bounds(I.get_neoninterval()), gaol_detail::unchecked_bounds);
}

#endif // GAOL_INTERVAL_NEON_H
