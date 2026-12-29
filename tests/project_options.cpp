/*-*-C++-*------------------------------------------------------------------
 * GAOL -- not Just Another Interval Library
 *--------------------------------------------------------------------------
 * Tests of GAOL v5: a program whose project gives -ffast-math,
 * -ffinite-math-only, -fno-honor-nans or -fno-honor-infinities.
 *
 * The three builds compile this program as the code of a project that gives
 * one of these options with its own flags, before those of gaol::gaol, of
 * gaol.pc and of gaol_dep: project_options_fast_math,
 * project_options_finite_math_only, and, where the compiler takes them (Clang),
 * project_options_no_honor_nans and project_options_no_honor_infinities. The
 * -fno-fast-math that GAOL gives the code using it comes after them and turns
 * them off (GAOL v5; #449 had taken it out, and the options reached the inline
 * functions of the headers). Without it, the first two are refused by
 * gaol/gaol_config.h, and the program does not compile; the last two, which no
 * macro shows, give wrong results: with Clang 21 and -fno-honor-nans, the sum
 * of the empty set and [1, 2] is not empty, and emptyset().is_empty() is
 * false, and with Clang 17, 18 and 21 their intersection is not empty; with
 * -fno-honor-infinities, interval(x) of one double is empty for
 * every x, its test of an infinite x being folded, and so are 1.0 / [0, 1] and
 * [-oo, 5] + [0]. The decorations of the decorated intervals are computed in
 * the headers too, hence in this program. The doubles are read from volatile
 * variables, so that the compiler computes nothing at compile time.
 *--------------------------------------------------------------------------
 * Copyright (c) 2026 ENSTA, France
 *
 * By: Jordan NININ (created 2026-12-03)
 *--------------------------------------------------------------------------
 * GAOL is a software distributed WITHOUT ANY WARRANTY. Read the associated
 * COPYING.LIB file for information.
 *--------------------------------------------------------------------------*/

#include "gaol_tests.h"

#include <limits>

using namespace gaol;
using namespace gaol_tests;

namespace {
  volatile double zero = 0.0, one = 1.0, two = 2.0, five = 5.0;
  volatile double plus_infinity = std::numeric_limits<double>::infinity();
}

int main()
{
  const double oo = std::numeric_limits<double>::infinity();
  check("interval(1.0) is not empty", !interval(one).is_empty(), [] { return hex(interval(one)); });
  check("interval(0.0) is [0]", interval(zero).left() == 0.0 && interval(zero).right() == 0.0,
        [] { return hex(interval(zero)); });
  const interval q = one / interval(zero, one);
  check("1.0 / [0, 1] is [1, +oo]", !q.is_empty() && q.left() == 1.0 && q.right() == oo,
        [&] { return hex(q); });
  const interval e = interval::emptyset() + interval(one, two);
  check("the sum of the empty set and [1, 2] is empty", e.is_empty(), [&] { return hex(e); });
  const interval n = interval::emptyset() & interval(one, two);
  check("the intersection of the empty set and [1, 2] is empty", n.is_empty(), [&] { return hex(n); });
  check("emptyset() is empty", interval::emptyset().is_empty());
  check("universe() is entire and not empty",
        interval::universe().is_entire() && !interval::universe().is_empty());
  const interval s = interval(-oo, five) + interval(zero);
  check("[-oo, 5] + [0] is [-oo, 5]", !s.is_empty() && s.left() == -oo && s.right() == 5.0,
        [&] { return hex(s); });
  const interval i = interval(one, two) & interval(five, five + one);
  check("[1, 2] & [5, 6] is empty", i.is_empty(), [&] { return hex(i); });
  const decorated_interval d(one, two), unbounded = new_dec(interval(-plus_infinity, five));
  check("exp([1, 2]) is com", exp(d).decoration_part() == decoration::com);
  check("exp([-oo, 5]) is dac", exp(unbounded).decoration_part() == decoration::dac);
  check("log([0, 1]) is trv", log(decorated_interval(zero, one)).decoration_part() == decoration::trv);
  check("x + oo is NaI", (d + plus_infinity).is_nai());
  check("x + NaI is NaI", (d + nai()).is_nai());
  check("x / 0.0 is Empty_trv",
        (d / zero).decoration_part() == decoration::trv && (d / zero).interval_part().is_empty());
  const total_interval t(one, two);
  check("sqrt([-1, 4]) holds iota", sqrt(total_interval(-one, five)).has_iota());
  check("exp([1, 2]) holds no iota", !exp(t).has_iota());
  check("t + oo is {iota}", (t + plus_infinity).has_iota() && (t + plus_infinity).interval_part().is_empty());
  check("t / 0.0 is {iota}", (t / zero).has_iota() && (t / zero).interval_part().is_empty());
  const int status = summary();
  cleanup();
  return status;
}
