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
  \file   gaol_parser.cpp
  \brief

  <long description>

  \author Frederic Goualard, Jordan NININ
  \date   2001-10-19
*/

#include <iostream>
#include <cstring>
#include <exception>
#include <stdexcept>

#include "gaol/parser/gaol_parser.h"
#include "gaol/gaol_interval.h"
#include "gaol/gaol_common.h"
#include "gaol/gaol_fpu.h"
#include "gaol/parser/gaol_expr_eval.h"

namespace gaol_core {

  /*
    Several threads read strings at once (GAOL v5): the lexer is a reentrant
    one and the parser a pure one, and each reading has its own scanner and its
    own context, with the interval read, the exception an action raised and the
    names of the functions. The lexer and the parser of GAOL kept their state
    in globals: two threads reading a string each crashed, "fatal flex scanner
    internal error" or a segmentation fault.
  */
  bool parse_interval(const char* const s, interval& out, parsing_names names)
  {
    // A null pointer is no string, so no expression: std::strlen() would read
    // it (GAOL v5). Its reading fails, which signals UndefinedOperation
    literal_signals signals = { false, false };
    if (s == nullptr) {
      signal_reading(true, signals);
      return false;
    }
    bool read;
#if GAOL_EXCEPTIONS_ENABLED
    // The error of the reader is thrown again after the signal, which the
    // handler may replace with its own exception
    std::exception_ptr refused;
    try {
      read = gaol_parse_string(s, std::strlen(s), out, names, signals);
    } catch (const std::invalid_argument&) {
      refused = std::current_exception();
      read = false;
    } catch (const std::domain_error&) {
      refused = std::current_exception();
      read = false;
    }
    signal_reading(!read, signals);
    if (refused) {
      std::rethrow_exception(refused);
    }
#else
    read = gaol_parse_string(s, std::strlen(s), out, names, signals);
    signal_reading(!read, signals);
#endif
    return read;
  }

  void signal_reading(bool failed, const literal_signals& signals)
  {
    if (failed || signals.undefined) {
      gaol_detail::signal_exception(interval_exception::UndefinedOperation);
    } else if (signals.possibly_undefined) {
      gaol_detail::signal_exception(interval_exception::PossiblyUndefinedOperation);
    }
  }

  bool gaol_parse_decorated(const char* s, std::size_t n, decorated_interval& out, parsing_names names,
                            literal_signals& signals)
  {
    out = nai();
    interval x;
    decorated_text text = {};
    bool read;
#if GAOL_EXCEPTIONS_ENABLED
    // NaI is the answer to a text that the reader refuses with an error too
    try {
      read = gaol_parse_string(s, n, x, names, signals, &text);
    } catch (const std::invalid_argument&) {
      read = false;
    } catch (const std::domain_error&) {
      read = false;
    }
#else
    read = gaol_parse_string(s, n, x, names, signals, &text);
#endif
    if (!read || signals.undefined) {
      return false;
    }
    if (text.nai) {
      return true;
    }
    if (!text.suffixed) {
      out = new_dec(x);
      if (text.iota) {
        // A literal with iota and no decoration: trv
        out = gaol_detail::make_decorated(gaol_detail::part(out), gaol_detail::decoration_trv_iota);
      }
      return true;
    }
    // The combinations that 11.4 forbids are no literal, Empty_def and an
    // unbounded x_com; where the literal writes no infinite bound, the
    // interval of doubles alone is unbounded, and com is dac (12.12.7)
    if (x.is_empty() ? text.suffix != decoration::trv : (text.suffix == decoration::com && text.unbounded)) {
      return false;
    }
    // iota is decorated trv alone
    if (text.iota && text.suffix != decoration::trv) {
      return false;
    }
    out = set_dec(x, text.suffix);
    if (text.iota) {
      out = gaol_detail::make_decorated(gaol_detail::part(out), gaol_detail::decoration_trv_iota);
    }
    return true;
  }

  decorated_interval read_decorated(const char* s, std::size_t n, parsing_names names)
  {
    literal_signals signals = { false, false };
    decorated_interval x = nai();
    const bool read = s != nullptr && gaol_parse_decorated(s, n, x, names, signals);
    signal_reading(!read, signals);
    return x;
  }

} // namespace gaol_core
