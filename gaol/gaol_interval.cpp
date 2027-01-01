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
  \file   gaol_interval.cpp
  \brief  The definitions of the namespace gaol: textToInterval

  \author Goualard Frederic, NININ Jordan
  \date   2001-09-28
*/

#include <cstring>
#include <exception>
#include <stdexcept>
#include <string>

#include "gaol/gaol_config.h"
#include "gaol/gaol_common.h"
#include "gaol/parser/gaol_parser.h"
#include "gaol/gaol_interval.h"

namespace gaol {

  namespace {
    /*
      The reading of the text s, std::invalid_argument for a text that is no
      expression, with where the message names it (GAOL v5). One exception of
      IEEE 1788-2015 is signalled first (gaol_core::signal_reading()):
      UndefinedOperation where the reading fails or a literal holds no
      interval, PossiblyUndefinedOperation where a literal is undecided. The
      error the reader raises as it reads, as for "<0.1, 0.1>", is thrown again
      after the signal, which the handler may replace with its own exception:
      the signal is outside every catch. With signal false, nothing is
      signalled and signals is set, for textToInterval(sl, sr), which signals
      once for its two readings.
    */
    interval read_text(const std::string& s, const char* what, bool signal,
                       gaol_core::literal_signals& signals, gaol_core::decorated_text* text = nullptr)
    {
      interval tmp;
      bool read;
#if GAOL_EXCEPTIONS_ENABLED
      std::exception_ptr refused;
      try {
        read = gaol_core::gaol_parse_string(s.data(), s.size(), tmp, gaol_core::parsing_names::gaol, signals, text);
      } catch (const std::invalid_argument&) {
        refused = std::current_exception();
        read = false;
      } catch (const std::domain_error&) {
        refused = std::current_exception();
        read = false;
      }
      read = read && !(text != nullptr && (text->suffixed || text->nai));
      if (signal || !read) {
        gaol_core::signal_reading(!read, signals);
      }
      if (refused) {
        std::rethrow_exception(refused);
      }
#else
      read = gaol_core::gaol_parse_string(s.data(), s.size(), tmp, gaol_core::parsing_names::gaol, signals, text);
      read = read && !(text != nullptr && (text->suffixed || text->nai));
      if (signal || !read) {
        gaol_core::signal_reading(!read, signals);
      }
#endif
      if (!read) {
        std::string err_msg("Syntax error in ");
        err_msg += what;
        err_msg += " initialization: ";
        err_msg += gaol_detail::text_in_message(s);
        GAOL_ERRNO = -1;
        GAOL_ERROR(std::invalid_argument,err_msg.c_str());
      }
      return tmp;
    }

    /*
      A null pointer is no string (GAOL v5): the
      overloads of std::string would build a std::string from it, which the
      standard leaves undefined (libstdc++ throws std::logic_error, and libc++
      and Visual C++ probably read it with strlen()). what names the argument
      in the message, as a syntax error does. The throw is the error of GAOL for
      a reading that fails, std::invalid_argument, after the signal of
      UndefinedOperation of such a reading (GAOL v5); without exceptions, a
      message and abort() then.
    */
    void refuse_null_pointer(const char* s, const char* what)
    {
      if (s == nullptr) {
        gaol_detail::signal_exception(gaol_core::interval_exception::UndefinedOperation);
        std::string err_msg("Null pointer in ");
        err_msg += what;
        err_msg += " initialization: a null pointer is no string";
        GAOL_ERRNO = -1;
        GAOL_ERROR(std::invalid_argument,err_msg.c_str());
      }
    }
  }

  /*
    textToInterval(s) of gaol/gaol_interval.h: what the constructor
    interval(const char*) of GAOL 4 did, which GAOL v5 no longer has
  */
  interval textToInterval(const std::string& s)
  {
    gaol_core::literal_signals signals = { false, false };
    return read_text(s, "interval", true, signals);
  }

  // textToInterval(s) of a C string, which takes the null pointer
  interval textToInterval(const char* s)
  {
    refuse_null_pointer(s, "interval");
    return textToInterval(std::string(s));
  }

  /*
    The constructor interval(const char*, const char*) of GAOL 4, as a
    function (GAOL v5): the left bound of the interval sl writes and the
    right bound of the one sr writes. It signals one exception at most for
    both readings (GAOL v5): UndefinedOperation where either fails, where a
    literal of either holds no interval, or where the two bounds make no
    interval, an empty side included; PossiblyUndefinedOperation where a
    literal of either is undecided.
  */
  interval textToInterval(const std::string& sl, const std::string& sr)
  {
    gaol_core::literal_signals left_signals = { false, false };
    gaol_core::literal_signals right_signals = { false, false };
    const interval tmpl = read_text(sl, "left bound", false, left_signals);
    const interval tmpr = read_text(sr, "right bound", false, right_signals);
    // An empty one gives the empty set, from its NaN bounds, which the
    // constructor tells with a quiet comparison (GAOL v5: it was told first,
    // when the constructor compared them with <=, which raises the
    // invalid-operation exception on a NaN)
    const interval result(tmpl.left(), tmpr.right(), gaol_detail::silent);
    gaol_core::literal_signals signals;
    signals.undefined = left_signals.undefined || right_signals.undefined;
    signals.possibly_undefined = left_signals.possibly_undefined || right_signals.possibly_undefined;
    gaol_core::signal_reading(result.is_empty(), signals);
    return result;
  }

  // textToInterval(sl, sr) with C strings, in either place or both, which take
  // the null pointer (GAOL v5)
  interval textToInterval(const char* sl, const char* sr)
  {
    refuse_null_pointer(sl, "left bound");
    refuse_null_pointer(sr, "right bound");
    return textToInterval(std::string(sl), std::string(sr));
  }

  interval textToInterval(const char* sl, const std::string& sr)
  {
    refuse_null_pointer(sl, "left bound");
    return textToInterval(std::string(sl), sr);
  }

  interval textToInterval(const std::string& sl, const char* sr)
  {
    refuse_null_pointer(sr, "right bound");
    return textToInterval(sl, std::string(sr));
  }

  // The reading of a total interval (gaol/gaol_interval.h, GAOL v5)
  total_interval textToTotalInterval(const std::string& s)
  {
    gaol_core::literal_signals signals = { false, false };
    gaol_core::decorated_text text = {};
    text.total = true;
    const interval x = read_text(s, "total interval", true, signals, &text);
    return gaol_detail::make_marked<total_interval>(x, text.iota);
  }

  total_interval textToTotalInterval(const char* s)
  {
    refuse_null_pointer(s, "total interval");
    return textToTotalInterval(std::string(s));
  }

  // The decorated reading (gaol/gaol_interval.h, GAOL v5)
  decorated_interval textToDecoratedInterval(const std::string& s)
  {
    return gaol_core::read_decorated(s.data(), s.size(), gaol_core::parsing_names::gaol);
  }

  decorated_interval textToDecoratedInterval(const char* s)
  {
    return gaol_core::read_decorated(s, s == nullptr ? 0 : std::strlen(s), gaol_core::parsing_names::gaol);
  }

} // namespace gaol
