/*-*-C++-*------------------------------------------------------------------
 * GAOL -- not Just Another Interval Library
 *--------------------------------------------------------------------------
 * Copyright (c) 2001 Swiss Federal Institute of Technology, Switzerland
 * Copyright (c) 2002-2006 Laboratoire d'Informatique de
 *                         Nantes-Atlantique, France
 * Copyright (c) 2026 ENSTA, France
 *
 * By: Frederic Goualard, Jordan NININ
 *--------------------------------------------------------------------------
 * GAOL is a software distributed WITHOUT ANY WARRANTY. Read the associated
 * COPYING.LIB file for information.
 *--------------------------------------------------------------------------*/

/*!
  \file   gaol_interval.h
  \brief  The namespace gaol: GAOL under its own names

  \author Goualard Frederic, NININ Jordan
  \date   2001-09-28
*/


#ifndef GAOL_INTERVAL_H
#define GAOL_INTERVAL_H

#include <string>

#include "gaol/core/gaol_interval_core.h"
#include "gaol/core/gaol_decorated.h"
#include "gaol/core/gaol_iota.h"
#include "gaol/gaol_version.h"

/*
  The namespace gaol: GAOL under its own names (GAOL v5).

  The type interval and GAOL's functions are in gaol_core, and gaol names them
  one by one, with using-declarations (GAOL v5): gaol::interval and
  gaol::sin(x) are those of gaol_core. gaol holds the names GAOL 4 declared in
  its namespace gaol that GAOL v5 still names there: the type, its output
  format, the operators and the functions on intervals, the functions of
  doubles and the rounding direction that a program sets before it computes
  (previous_float(), next_float(), round_downward(), round_upward(),
  round_nearest() and is_finite()), the version of the library
  (version_major, version_minor, version_micro and version), the doubles
  around pi and pi/2 (pi_dn, pi_up, half_pi_dn and half_pi_up), and the names
  of gaol/gaol_common.h; the
  functions on intervals GAOL v5 adds (exp2, log2, hypot, trunc, sinpi, erf,
  fma, cancel_minus, round_ties_to_even...); and restore_rounding() and
  exact_string() of GAOL v5. The expressions, which GAOL 4 named in gaol too
  (expression, the nodes, expr_eval, eval_stack...), are in gaol_core only (GAOL v5): a program reads a string with
  textToInterval(), and does not build an expression.
  It does not hold what stays in gaol_core, where a program names it:
  - what GAOL's code uses for itself: the functions saving and setting the
    rounding direction and the modes flushing the subnormals to zero
    (rounding_state, get_rounding(), set_rounding(), round_upward_if_needed()
    and gaol_set_rounding_x86(), which GAOL v5 declared in gaol in its 4.3
    releases and GAOL 4 did not,
    get_flush_modes()...), the functions computing GAOL's powers, which gaol
    names pow (gaol_pown_ll(), gaol_pow_real() and gaol_pow_hybrid()), and the
    other internals, those GAOL 4 declared in gaol too (gaol_signbit(), uintdouble,
    ullidouble, Interval_struct, modulo_k_pi(),
    round_downward_sse(), round_to_nearest_sse() and round_upward_sse(), which
    its manual did not document) and rnd_reread(), gaol_sign_of(),
    rounding_guard and gaol_initializer;
  - rnd_keep() (GAOL v5 adds it, and declared it in gaol in its 4.3
    releases; GAOL 4 has none),
    NaN_val of GAOL 4, which the macro GAOL_NAN names,
    and the reader of strings, parse_interval() and parsing_names.
  gaol took gaol_core whole before (using namespace gaol_core), and a program
  opening gaol met all of these names.

  A using-declaration names the overloads declared before it: this file
  includes gaol/core/gaol_interval_core.h, which includes the headers of what it
  names, and names it after them; gaol/gaol_common.h names its own at its end. A call
  sin(x) on an interval finds by argument-dependent lookup the functions of gaol_core
  only, the namespace where interval is defined, never those of gaol or of
  gaol_ieee1788 (gaol/gaol_ieee1788.h): the same functions, whichever
  namespace the program opens. pow, textToInterval and textToDecoratedInterval,
  which are not the same functions in the two, are therefore in each of them
  rather than in gaol_core, as plain functions of the same parameters: a program
  opens one of the two namespaces and gets its pow; with both open, pow(x, y)
  is ambiguous, and so are textToInterval(s) and textToDecoratedInterval(s).
*/
namespace gaol {

  // The version of the library (gaol/gaol_version.h)
  using gaol_core::version_major;
  using gaol_core::version_minor;
  using gaol_core::version_micro;
  using gaol_core::version;

  /*
    The doubles around pi and pi/2 (gaol/gaol_port.h), under the names GAOL 4
    gave them, which code written for GAOL takes (GAOL v5): the double below
    pi, above pi, below pi/2 and above pi/2. constexpr, so that the static
    objects of the program find them set. A program opening gaol with a pi_dn
    of its own has to name the one it means
  */
  using gaol_core::pi_dn;
  using gaol_core::pi_up;
  using gaol_core::half_pi_dn;
  using gaol_core::half_pi_up;

  // The functions of doubles and the rounding direction of GAOL 4
  // (gaol/gaol_fpu_fenv.h and gaol/gaol_port.h)
  using gaol_core::previous_float;
  using gaol_core::next_float;
  using gaol_core::round_downward;
  using gaol_core::round_upward;
  using gaol_core::round_nearest;
  using gaol_core::is_finite;

  // The exceptions of IEEE 1788-2015, their handler and the InvalidOperand
  // mode (GAOL v5)
  using gaol_core::interval_exception;
  using gaol_core::exception_handler;
  using gaol_core::set_exception_handler;
  using gaol_core::get_exception_handler;
  using gaol_core::set_invalid_operand_mode;
  using gaol_core::get_invalid_operand_mode;

  // The decorated intervals of IEEE 1788-2015 and their decorations, which
  // the operators and functions below take too (GAOL v5)
  using gaol_core::decoration;
  using gaol_core::decorated_interval;
  using gaol_core::new_dec;
  using gaol_core::set_dec;
  using gaol_core::nai;

  // The total intervals (gaol/core/gaol_iota.h), which the operators and
  // functions below take too (GAOL v5)
  using gaol_core::total_interval;

  // The type, its output format, and the functions and operators on intervals
  // of GAOL 4
  using gaol_core::interval;
  using gaol_core::interval_format;
  using gaol_core::operator+;
  using gaol_core::operator-;
  using gaol_core::operator*;
  using gaol_core::operator/;
  using gaol_core::operator%;
  using gaol_core::operator&;
  using gaol_core::operator|;
  using gaol_core::operator==;
  using gaol_core::operator!=;
  using gaol_core::operator<;
  using gaol_core::operator<=;
  using gaol_core::operator>;
  using gaol_core::operator>=;
  using gaol_core::operator<<;
  using gaol_core::operator>>;
  using gaol_core::abs;
  using gaol_core::acos;
  using gaol_core::acos_rel;
  using gaol_core::acosh;
  using gaol_core::acosh_rel;
  using gaol_core::asin;
  using gaol_core::asin_rel;
  using gaol_core::asinh;
  using gaol_core::asinh_rel;
  using gaol_core::atan;
  using gaol_core::atan2;
  using gaol_core::atan_rel;
  using gaol_core::atanh;
  using gaol_core::atanh_rel;
  using gaol_core::ceil;
  using gaol_core::chi;
  using gaol_core::cos;
  using gaol_core::cosh;
  using gaol_core::div_rel;
  using gaol_core::exp;
  using gaol_core::feven;
  using gaol_core::floor;
  using gaol_core::hausdorff;
  using gaol_core::integer;
  using gaol_core::invabs_rel;
  using gaol_core::inverse;
  using gaol_core::lexicographic_less;
  using gaol_core::log;
  using gaol_core::max;
  using gaol_core::min;
  using gaol_core::nb_fp_numbers;
  using gaol_core::nth_root;
  using gaol_core::nth_root_rel;
  using gaol_core::sin;
  using gaol_core::sinh;
  using gaol_core::sqr;
  using gaol_core::sqrt;
  using gaol_core::sqrt_rel;
  using gaol_core::tan;
  using gaol_core::tanh;
  // The functions on intervals of GAOL v5, and the exact text of an interval
  using gaol_core::acospi;
  using gaol_core::asinpi;
  using gaol_core::atan2_rel_x;
  using gaol_core::atan2_rel_y;
  using gaol_core::atan2pi;
  using gaol_core::atanpi;
  using gaol_core::cancel_minus;
  using gaol_core::cancel_plus;
  using gaol_core::compoundm1;
  using gaol_core::cospi;
  using gaol_core::erf;
  using gaol_core::erfc;
  using gaol_core::exp10;
  using gaol_core::exp10m1;
  using gaol_core::exp2;
  using gaol_core::exp2m1;
  using gaol_core::expm1;
  using gaol_core::floor_rel;
  using gaol_core::fma;
  using gaol_core::gaol_fma;
  using gaol_core::hull;
  using gaol_core::hypot;
  using gaol_core::intersect;
  using gaol_core::log10;
  using gaol_core::log10p1;
  using gaol_core::log1p;
  using gaol_core::log2;
  using gaol_core::log2p1;
  using gaol_core::max_rel;
  using gaol_core::min_rel;
  using gaol_core::overlapping_state;
  using gaol_core::pow_exponent_rel;
  using gaol_core::pow_rel;
  using gaol_core::pow_standard_exponent_rel;
  using gaol_core::pow_standard_rel;
  using gaol_core::round_ties_to_away;
  using gaol_core::round_ties_to_even;
  using gaol_core::rsqrt;
  using gaol_core::sign;
  using gaol_core::sign_rel;
  using gaol_core::sinpi;
  using gaol_core::tanpi;
  using gaol_core::trunc;
  using gaol_core::exact_string;
  // The other reverse functions, bare, decorated and total as those above (GAOL v5)
  using gaol_core::acospi_rel;
  using gaol_core::add_rel;
  using gaol_core::asinpi_rel;
  using gaol_core::atan2pi_rel_x;
  using gaol_core::atan2pi_rel_y;
  using gaol_core::atanpi_rel;
  using gaol_core::ceil_rel;
  using gaol_core::compoundm1_exponent_rel;
  using gaol_core::compoundm1_rel;
  using gaol_core::cos_rel;
  using gaol_core::cosh_rel;
  using gaol_core::cospi_rel;
  using gaol_core::div_rel_x;
  using gaol_core::div_rel_y;
  using gaol_core::erf_rel;
  using gaol_core::erfc_rel;
  using gaol_core::exp10_rel;
  using gaol_core::exp10m1_rel;
  using gaol_core::exp2_rel;
  using gaol_core::exp2m1_rel;
  using gaol_core::exp_rel;
  using gaol_core::expm1_rel;
  using gaol_core::fma_addend_rel;
  using gaol_core::fma_rel;
  using gaol_core::hypot_rel;
  using gaol_core::inverse_rel;
  using gaol_core::log10_rel;
  using gaol_core::log10p1_rel;
  using gaol_core::log1p_rel;
  using gaol_core::log2_rel;
  using gaol_core::log2p1_rel;
  using gaol_core::log_rel;
  using gaol_core::pown_rel;
  using gaol_core::round_ties_to_away_rel;
  using gaol_core::round_ties_to_even_rel;
  using gaol_core::rsqrt_rel;
  using gaol_core::sin_rel;
  using gaol_core::sinh_rel;
  using gaol_core::sinpi_rel;
  using gaol_core::sqr_rel;
  using gaol_core::sub_rel_x;
  using gaol_core::sub_rel_y;
  using gaol_core::tan_rel;
  using gaol_core::tanh_rel;
  using gaol_core::tanpi_rel;
  using gaol_core::trunc_rel;

  //! pow(I, e), pow(I, J), pow(I, p): GAOL's power, gaol_pown_ll(I, e), gaol_pow_hybrid(I, J), gaol_pow_real(I, p)
  GAOL_NODISCARD inline interval pow(const interval& I, int e) { return gaol_core::gaol_pown_ll(I, e); }
  GAOL_NODISCARD inline interval pow(const interval& I, const interval& J) { return gaol_core::gaol_pow_hybrid(I, J); }
  GAOL_NODISCARD inline interval pow(const interval& I, double p) { return gaol_core::gaol_pow_real(I, p); }
  //! pow(I, e): I^e for an unsigned e
  GAOL_NODISCARD inline interval pow(const interval& I, unsigned int e) { return gaol_core::gaol_pown_ll(I, e); }
  //! pow(I, n) for an integer n of another type, long, long long, short... (GAOL v5): see gaol_detail::integer_power()
  template <class T, gaol_detail::if_integer<T> = 0>
  GAOL_NODISCARD inline interval pow(const interval& I, T n) { return gaol_detail::integer_power(I, n); }
  //! pow(x, e), pow(x, y), pow(x, p) of decorated intervals: decorated as the function each computes (GAOL v5; templates
  //! that leave pow({1.0, 2.0}, 2) to the bare functions, see gaol/core/gaol_decorated.h)
  template <int = 0>
  GAOL_NODISCARD inline decorated_interval pow(const decorated_interval& x, int e) { return gaol_core::gaol_pown_ll(x, e); }
  template <int = 0>
  GAOL_NODISCARD inline decorated_interval pow(const decorated_interval& x, const decorated_interval& y) { return gaol_core::gaol_pow_hybrid(x, y); }
  template <int = 0>
  GAOL_NODISCARD inline decorated_interval pow(const decorated_interval& x, double p) { return gaol_core::gaol_pow_real(x, p); }
  //! pow(x, n) of a decorated interval for an integer n of another type, as for a bare one (GAOL v5)
  template <class D, class T, gaol_detail::if_decorated<D> = 0, gaol_detail::if_integer<T> = 0>
  GAOL_NODISCARD inline decorated_interval pow(const D& operand, T n)
  {
    // Converted here: the functions of the marked intervals take no type that only converts to one
    const decorated_interval& x = operand;
    return gaol_core::gaol_pown_ll(x, gaol_detail::integer_as_long_long(n));
  }
  //! pow(x, e), pow(x, y), pow(x, p), pow(x, n) of total intervals, as of decorated ones (GAOL v5)
  template <int = 0>
  GAOL_NODISCARD inline total_interval pow(const total_interval& x, int e) { return gaol_core::gaol_pown_ll(x, e); }
  template <int = 0>
  GAOL_NODISCARD inline total_interval pow(const total_interval& x, const total_interval& y) { return gaol_core::gaol_pow_hybrid(x, y); }
  template <int = 0>
  GAOL_NODISCARD inline total_interval pow(const total_interval& x, double p) { return gaol_core::gaol_pow_real(x, p); }
  template <class D, class T, gaol_detail::if_iota<D> = 0, gaol_detail::if_integer<T> = 0>
  GAOL_NODISCARD inline total_interval pow(const D& operand, T n)
  {
    // Converted here, as for a decorated interval
    const total_interval& x = operand;
    return gaol_core::gaol_pown_ll(x, gaol_detail::integer_as_long_long(n));
  }

  /*!
    textToInterval(s): the interval s writes, read with the names of the
    functions of GAOL (GAOL v5), where GAOL 4 had the constructor
    interval(const char*). The syntax of s is given in the section "Input
    format" of the manual of GAOL v5 (manual/v5). A string that is
    no interval throws std::invalid_argument. gaol_ieee1788 has its own, which
    reads the names of IEEE 1788-2015 and gives the empty set for such a
    string: as for pow, a program opens one of the two namespaces. Both
    signal one exception of IEEE 1788-2015 at most to the handler of the
    thread (GAOL v5, see interval_exception): UndefinedOperation for a string
    that is no interval, before the throw, and for a literal that holds none,
    as "[2, 1]" or "[+inf]" anywhere in the string, which gives the empty
    set without a throw; otherwise PossiblyUndefinedOperation for a literal
    [l, u] whose order the reader cannot decide.
  */
  GAOL_NODISCARD extern GAOL_PUBLIC interval textToInterval(const std::string& s);
  /*!
    textToInterval(s) for a C string (GAOL v5): the same, and a null pointer,
    which is no string, throws std::invalid_argument, after the signal of
    UndefinedOperation. A null pointer given to the
    overload of std::string builds a std::string from it, which the standard
    leaves undefined (libstdc++ throws std::logic_error): this overload takes
    it before. textToInterval(std::getenv("UNSET")) and textToInterval(nullptr)
    reach it.
  */
  GAOL_NODISCARD extern GAOL_PUBLIC interval textToInterval(const char* s);
  /*!
    textToInterval(sl, sr): the left bound of the interval sl writes and the
    right bound of the one sr writes, which the constructor from two strings
    of GAOL 4 gave; a string that is no interval throws std::invalid_argument, and
    so does a null pointer (GAOL v5), given as C string in either place. One
    exception of IEEE 1788-2015 at most for both readings (GAOL v5):
    UndefinedOperation where either fails, holds a literal that is no
    interval, or where the two bounds make no interval (an empty side
    included); otherwise PossiblyUndefinedOperation for an undecided literal
  */
  GAOL_NODISCARD extern GAOL_PUBLIC interval textToInterval(const std::string& sl, const std::string& sr);
  //! \overload textToInterval(sl, sr) with C strings: a null pointer throws std::invalid_argument (GAOL v5)
  GAOL_NODISCARD extern GAOL_PUBLIC interval textToInterval(const char* sl, const char* sr);
  //! \overload textToInterval(sl, sr) with a C string and a std::string: a null pointer throws std::invalid_argument (GAOL v5)
  GAOL_NODISCARD extern GAOL_PUBLIC interval textToInterval(const char* sl, const std::string& sr);
  //! \overload textToInterval(sl, sr) with a std::string and a C string: a null pointer throws std::invalid_argument (GAOL v5)
  GAOL_NODISCARD extern GAOL_PUBLIC interval textToInterval(const std::string& sl, const char* sr);
  /*!
    textToDecoratedInterval(s): the decorated interval s writes (GAOL v5), the
    decorated textToInterval of IEEE 1788-2015 (12.12.7) with the names of the
    functions of GAOL. s is
    - a decorated literal (12.11.4), an interval literal followed by a
      decoration, "[1, 2]_com", "[1, inf]_dac", "3.56?1_def" or
      "[empty]_trv", whatever the case of the letters. The decorations that
      11.4 forbids make no literal: "[empty]_com", and "[1, inf]_com", com
      asking for a bounded interval. com is read as dac where the literal
      writes no infinite bound and its interval of doubles is unbounded all the
      same: "[1, 1e400]_com" is [1, +oo]_dac, and so is "[1, 2*inf]_com",
      whose bound is computed. Blanks may stand before the decoration;
    - a literal with _trv or without decoration, followed by " U {iota}",
      which operator<< writes for an interval with iota: "[1, 2] U {iota}" is
      [1, 2]_trv with iota. With another decoration, or after "[nai]", such a
      text is no literal, and gives NaI;
    - "[nai]", NaI;
    - or any other text that textToInterval(s) reads without a signal of
      UndefinedOperation, y: new_dec(y), com for "[1, 2]" and dac for
      "[1, inf]". An expression is decorated as its value, not as its
      evaluation: "sqrt([-1, 4])" is [0, 2]_com, as
      new_dec(sqrt(interval(-1, 4))).
    Any other text gives NaI, after a signal of UndefinedOperation to the
    handler of the thread (see interval_exception), and throws nothing: a text
    that is no expression, for which textToInterval() throws
    std::invalid_argument, one that holds a literal of no interval, as
    "[2, 1]" or "hull([2, 1], 3)", which it reads with the empty set in the
    place of that literal, and a decoration after an expression,
    "1+[1, 2]_com". A literal [l, u] whose order the reader cannot decide
    signals PossiblyUndefinedOperation, as for textToInterval(). Throws
    std::bad_alloc when memory runs out.
  */
  GAOL_NODISCARD extern GAOL_PUBLIC decorated_interval textToDecoratedInterval(const std::string& s);
  //! \overload textToDecoratedInterval(s) for a C string: a null pointer, which is no string, gives NaI and signals UndefinedOperation (GAOL v5)
  GAOL_NODISCARD extern GAOL_PUBLIC decorated_interval textToDecoratedInterval(const char* s);
  /*!
    textToTotalInterval(s): the total interval s writes (GAOL v5): an interval
    as textToInterval() reads one, or an interval literal followed by
    "U {iota}", "[0, 2] U {iota}", "[empty] U {iota}". An expression has the
    bounds textToInterval() gives it, and iota where the same operations on
    total intervals give it: "sqrt([-1, 4])" is [0, 2] U {iota}, and so is
    "[sqrt([-1, 4])]". The errors and the signals are those of
    textToInterval()
  */
  GAOL_NODISCARD extern GAOL_PUBLIC total_interval textToTotalInterval(const std::string& s);
  //! \overload textToTotalInterval(s) for a C string: a null pointer throws std::invalid_argument
  GAOL_NODISCARD extern GAOL_PUBLIC total_interval textToTotalInterval(const char* s);

} // namespace gaol

#endif /* GAOL_INTERVAL_H */
