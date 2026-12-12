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
#include <cctype>
#include <exception>
#include <stdexcept>

using std::istream;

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

} // namespace gaol_core
