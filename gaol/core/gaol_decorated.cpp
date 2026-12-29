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
  \file   gaol_decorated.cpp
  \brief  The decorated operations of IEEE 1788-2015 that are not in the
  header (GAOL v5)

  The operators and the functions of the decorated intervals are those of
  the marked intervals, inline in gaol/core/gaol_marked_interval.h and
  gaol/core/gaol_marked_functions.h, with the rules of the decorations
  (gaol_detail::decoration_mark). Here are what is of the decorations alone:
  the constructors from doubles, setDec, the text of a decoration and jump_at_half().
*/

#include <ostream>

#include "gaol/gaol_interval.h"
#include "gaol/core/gaol_decorated.h"
#include "gaol/parser/gaol_parser.h"

namespace gaol_detail {

  void signal_interval_part_of_nai()
  {
    signal_exception(gaol_core::interval_exception::IntvlPartOfNaI);
  }

  const char* decoration_name(gaol_core::decoration d)
  {
    switch (d) {
    case gaol_core::decoration::com: return "com";
    case gaol_core::decoration::dac: return "dac";
    case gaol_core::decoration::def: return "def";
    case gaol_core::decoration::trv: return "trv";
    case gaol_core::decoration::ill: break;
    }
    return "ill";
  }

  std::string decoration_suffix(gaol_core::decoration d)
  {
    return std::string("_") + decoration_name(d);
  }

  // Its sums are exact, n being an integer of magnitude 2^52 at most
  bool jump_at_half(const gaol_core::interval& x, double n)
  {
    const std::uint64_t magnitude = bound_bits(n) & 0x7fffffffffffffffULL;
    if (magnitude < 0x4330000000000000ULL) {
      return bound_equal(x.left(), n - 0.5) || bound_equal(x.right(), n + 0.5);
    }
    // n = +-2^52, reached from +-(2^52 - 1/2), a double, where n +- 1/2 beyond
    // is none
    if (magnitude == 0x4330000000000000ULL) {
      return (bound_bits(n) >> 63) == 0 ? bound_equal(x.left(), n - 0.5) : bound_equal(x.right(), n + 0.5);
    }
    return false;
  }

} // namespace gaol_detail

namespace gaol_core {

  std::ostream& operator<<(std::ostream& os, decoration d)
  {
    return os << gaol_detail::decoration_name(d);
  }

  decorated_interval::decorated_interval(double l, double u)
    : marked_interval(interval::emptyset(), decoration::ill)
  {
    if (gaol_detail::valid_bounds(l, u)) {
      *this = new_dec(interval(l, u, gaol_detail::silent));
    } else {
      gaol_detail::signal_exception(interval_exception::UndefinedOperation);
    }
  }

  decorated_interval::decorated_interval(double d)
    : marked_interval(interval::emptyset(), decoration::ill)
  {
    if (gaol_detail::dec_parameter(d)) {
      *this = gaol_detail::make_decorated(interval(d, gaol_detail::silent), decoration::com);
    } else {
      gaol_detail::signal_exception(interval_exception::UndefinedOperation);
    }
  }

} // namespace gaol_core

// gaol_core::set_dec(), d as an int (gaol/core/gaol_decorated.h)
namespace gaol_detail {
namespace dec {

  gaol_core::decorated_interval set_dec(const gaol_core::interval& x, int e)
  {
    const gaol_core::decoration d = static_cast<gaol_core::decoration>(e);
    if (d == gaol_core::decoration::ill) {
      signal_exception(gaol_core::interval_exception::UndefinedOperation);
      return gaol_core::nai();
    }
    // trv for an object that holds no interval, dac at most for an unbounded one
    const gaol_core::decoration most = invalid_operand(x) ? gaol_core::decoration::trv : new_decoration(x);
    if (most == gaol_core::decoration::trv) {
      return make_decorated(gaol_core::interval::emptyset(), gaol_core::decoration::trv);
    }
    return make_decorated(x, dec_min(d, most));
  }

} // namespace dec
} // namespace gaol_detail
