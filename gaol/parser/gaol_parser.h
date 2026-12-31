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
  \file   gaol_parser.h
  \brief

  <long description>

  \author Frederic Goualard, Jordan NININ
  \date   2001-10-19
*/


#ifndef GAOL_PARSER_H
#define GAOL_PARSER_H

#include "gaol/gaol_config.h"
#include <cstddef>
#include <iosfwd>
#include <string>

/*
  The parser is in gaol_core, where interval is, and the namespace gaol does
  not name it (see gaol/gaol_interval.h): a program calls gaol_core::parse_interval().
  The code of the parser (gaol/parser/gaol_interval_parser.ypp) opens gaol_core
  only, and names the functions of the standard in gaol_ieee1788; the pow of
  GAOL, which no namespace but gaol holds, is gaol_pow_hybrid() there (GAOL v5).
*/
namespace gaol_core {

  class interval;
  class decorated_interval;
  enum class decoration : unsigned char;

  /*!
    \brief The names of the functions a string calls (GAOL v5)

    parsing_names::gaol, the names of GAOL, which gaol::textToInterval() and
    operator>> read, and parsing_names::ieee1788, those of IEEE 1788-2015,
    which gaol_ieee1788::textToInterval() reads: nth_root(8,3) is read with
    the names of GAOL, rootn(8,3) with those of the standard, and pow is the
    pow of each namespace.
  */
  enum class parsing_names { gaol, ieee1788 };

  /*!
    \brief Parse a string to create an interval.

    \param s   the string used for the input, up to its first NUL character
    \param out	the interval created.
    \param names the names of the functions s calls
    \return false if the input could not be parsed into a valid interval
    and true otherwise

    The string is an expression, computed with interval arithmetic (GAOL v5):
    numbers, constants and literals of intervals, combined in any order with
    the operators +, -, * and /, the signs, the parentheses and the calls of
    functions, a literal standing wherever a number may, in a bound too:
    "1+[1,2]", "2*cos([0,1])" and "[cos([0,1]), 2]" are read. GAOL 4 read the
    formats n, [n], [l, r], [l, +inf], [-inf, r] and [empty], and expressions
    of numbers only.

    - A number is decimal ("12", "0.1", ".12e3"), hexadecimal ("0x1f",
      "0x1.3p-1"), octal ("0o17") or binary ("0b101", "0b1.1p3"), the last
      three with an optional point and an optional binary exponent after a p
      (GAOL v5). A number that begins with 0 is decimal, "010" being 10, as
      IEEE 1788-2015 has it (9.7.2): octal is written 0o10, as in Python. A
      number that is a double is read as that double, any other
      one as the tightest interval of doubles containing it, whatever its
      digits and the locale of the program: "0.1" is
      [0.09999999...,0.100...01].
    - The constants are pi, inf (or infinity), dmin and dmax, the least
      positive normal double and the largest double. inf alone is
      [dmax, +inf], and -inf [-inf, -dmax].
    - The literals of IEEE 1788-2015 (12.11): [a], which is a, [a, b], [a, ]
      and [, b], a bound left out being infinite, [ ] and [empty], the empty
      set, [entire] and [,], the whole real line, and the uncertain form
      3.56?1, [3.55, 3.57], which is no bound. A literal whose left bound is
      +inf or whose right bound is -inf is the empty set, and so is [l, u]
      with l above u (GAOL v5): [2, 1], and also [9007199254740993,
      9007199254740992] and [1.00000000000000001, 1], whose bounds are
      between the same doubles, a number that is not a double lying strictly
      between the two doubles around it. Two numbers that are not doubles and
      lie between the same two doubles are compared exactly too:
      [1.00000000000000002, 1.00000000000000001] is empty, and
      [1.00000000000000001, 1.00000000000000002] is the interval of the two
      doubles around them. Pi and another number, a number far beyond the
      doubles (10^311 or more, or below 10^-331, in decimal; about 2^1026 or
      more, or below about 2^-1081, in the other bases, for certain from 2^1029
      and below 2^-1084 in base 16) and
      bounds that are computed (1/3, sqrt(2)...) are not told apart: the
      literal is then the interval from the lower bound of l to the upper
      bound of u. \<a, b\> is [a, b], whose bounds have to be the same double:
      a number that is not a double is refused, <0.1, 0.1> as well, and so
      is a bound that is computed and whose value is not a point, as
      <[0.1], 0x1.9999999999999p-4> (GAOL v5).
    - The functions are those of GAOL, or those of IEEE 1788-2015 with
      parsing_names::ieee1788, with their arguments.

    Spaces are not significant except in numbers, and the case of letters is
    ignored: "[Empty]", "SIN(1)" and "1E3" are read, whatever the locale of
    the C library (GAOL v5).

    \note The out interval is not modified whenever an error occur.

    \note A null pointer is no string: it is refused as a syntax error is,
    parse_interval() returning false, in every build, throwing nothing and
    leaving out as it was (GAOL v5).

    \note It signals one exception of IEEE 1788-2015 at most to the handler of
    the thread (GAOL v5, see interval_exception): UndefinedOperation where it
    returns false or throws one of the errors below, and for a literal that
    holds no interval ("[2, 1]", "[+inf]") anywhere in s, which gives the
    empty set; otherwise PossiblyUndefinedOperation for a literal [l, u] whose
    order it cannot decide. The value of an expression that is the empty set
    is no failure. The handler is called after the reading, and an exception
    it throws leaves the function in place of its result or of its error.

    \note A call with a wrong number of arguments, an uncertain number as a
    bound and two different bounds, or a bound that is no double (or whose
    value is not a point), in \<a, b\> throw std::invalid_argument, and a
    second argument of nth_root, pown or rootn that is no integer
    std::domain_error. That argument is an integer of any size that a
    double holds, beyond the ints too (GAOL v5): nth_root(8,3000000000) is
    nth_root(8, 3000000000LL). One of 2^63 or more in magnitude is taken as
    +-(2^63 - 2). Without exceptions, parse_interval() returns false
    for them (GAOL v5), as for any other string that is no expression.
    std::bad_alloc is thrown when memory runs out.

    \note A string may be as long as memory allows (GAOL v5): a sum of 100000
    terms is read in a time proportional to its length, and takes no more of
    the stack of the program than a sum of two terms. A token, a number, a
    name or a run of blanks, holds 2^29 characters at most, the buffer of the
    lexer: a longer one throws std::bad_alloc. The nesting of a string is
    limited by the stack of the parser, which holds 10000 entries: an open
    parenthesis, an open bracket or a sign takes one until the expression it
    opens is complete, the name and the parenthesis of a call two, and an
    operand and the operator or the comma after it two, until the operand
    that follows them is read, so that about 10000 nested parentheses,
    brackets or signs, 5000 nested calls of one argument and 3300 levels of
    "1+(1+(...))" are read. A string nested deeper is refused, as any string
    that is no expression.

    The readers of a std::string, gaol::textToInterval(),
    gaol_ieee1788::textToInterval() and operator>>, read the whole of it: a
    NUL character is no character of any token, and a string holding one is
    no expression (GAOL v5).
  */
  extern GAOL_PUBLIC bool parse_interval(const char* const s, interval& out,
                                         parsing_names names = parsing_names::gaol);

  /*
    The exceptions of IEEE 1788-2015 that the literals of a reading call for
    (GAOL v5), which gaol_parse_string(), one of the reader's own functions
    below, which are no part of its interface, sets in its last argument:
    undefined for a literal that holds no interval, [2, 1], [+inf] or
    [1, -inf] (UndefinedOperation, 12.12.7), possibly_undefined for a
    literal [l, u] whose order the reader cannot decide, l and u lying in the
    same interval of doubles (PossiblyUndefinedOperation, case (b)). A literal
    inside a longer text counts as one alone, "[2, 1] + 1" as "[2, 1]"; the
    value of an expression that is the empty set is no failure, "sqrt(-1)"
    and "[empty]" calling for nothing.
  */
  struct literal_signals {
    bool undefined;
    bool possibly_undefined;
  };

  /*
    What a decorated literal (12.11.4) says beside its interval (GAOL v5), for
    gaol_parse_decorated() below: nai for "[nai]"; suffixed and suffix for its
    decoration, "[1, 2]_dac"; unbounded where this literal writes an infinite
    bound (inf, a bound left out, [entire], the radius ? of "3.5??"), which
    tells "[1, inf]_com", no literal, from "[1, 1e400]_com", which overflows:
    the interval of doubles is the same. iota for " U {iota}" after the
    literal (gaol/core/gaol_iota.h). total is set by the caller, the others by
    the reader: true in the reading of a total interval, where iota is also
    what the operations and the functions of the expression give.
  */
  struct decorated_text {
    bool total;
    bool nai;
    bool suffixed;
    bool unbounded;
    bool iota;
    decoration suffix;
  };

  /*
    The functions below are the reader's own, which the files of the library
    call across one another; they are no part of its interface, and the
    library does not export them (GAOL_PUBLIC).

    The reading of the n characters at s, NUL characters included, with the
    names of the functions given: true, with out set to the interval read, if
    they are an expression, and false, with out unchanged, otherwise. It
    throws again the exception an action or the lexer raised, and
    std::bad_alloc when the stack of the parser could not grow. Defined in
    gaol/parser/gaol_interval_parser.ypp, and called by the readers of a
    std::string (gaol::textToInterval(), gaol_ieee1788::textToInterval(),
    operator>>) with its length, where parse_interval() reads up to the first
    NUL character of its argument: a NUL character is no character of any
    token, and a string holding one is no expression (GAOL v5). It sets
    signals to the exceptions its literals call for, which the reader
    signals after it (signal_reading(), GAOL v5): it signals nothing itself.
    A decorated literal is an expression with decorated only, which is then
    set to what the literal says beside out (GAOL v5); out is left as it was
    for "[nai]".
  */
  bool gaol_parse_string(const char* const s, std::size_t n, interval& out, parsing_names names,
                         literal_signals& signals, decorated_text* decorated = nullptr);

  /*
    The decorated reading of the n characters at s, d-textToInterval(s) of
    12.12.7 (GAOL v5): true, with out set to y_d for a decorated literal
    sx_sd, to NaI for "[nai]", and to newDec(y) for any other text that the
    bare reader reads, y being the interval it gives; false, with out set to
    NaI, where the reading fails: a text that is no expression, an error of
    the reader such as "<0.1, 0.1>", a literal that holds no interval,
    "[2, 1]", and the decorations that 11.4 forbids, "[empty]_def" or
    "[1, inf]_com". com becomes dac where a bounded literal overflows,
    "[1, 1e400]_com". It throws std::bad_alloc only, and signals nothing:
    signals is set for signal_reading(), which its callers call after it.
  */
  bool gaol_parse_decorated(const char* s, std::size_t n, decorated_interval& out, parsing_names names,
                            literal_signals& signals);

  /*
    textToDecoratedInterval(s) of gaol and of gaol_ieee1788, s being the n
    characters at s: gaol_parse_decorated(), then the signal of the reading,
    UndefinedOperation where it gives NaI but for "[nai]", and for a null
    pointer, which is no string (GAOL v5)
  */
  decorated_interval read_decorated(const char* s, std::size_t n, parsing_names names);

  /*
    Signals the exception of a reading (GAOL v5): UndefinedOperation where the
    reading failed (a text that is no expression, a null pointer, an error of
    the reader such as "<0.1, 0.1>") or where a literal holds no interval,
    otherwise PossiblyUndefinedOperation where a literal is undecided, and
    nothing else: one exception at most for one call of a reader. The readers
    call it after the reading, outside their catch, so that what the handler
    throws reaches the program.
  */
  void signal_reading(bool failed, const literal_signals& signals);

  /*
    The scanner of flex for a reading, whose extra data is its context (a
    gaol_parsing_context of gaol/parser/gaol_interval_parser.ypp), and its
    destruction: gaol_parse_string() calls them. Defined in
    gaol/parser/gaol_interval_lexer.lpp. gaol_initialize_parsing() gives 0 if
    the scanner could not be allocated.
  */
  void* gaol_initialize_parsing(void* context);
  void gaol_cleanup_parsing(void* scanner);

  /*
    The text of x that gaol_ieee1788::intervalToText() returns, an interval
    literal of IEEE 1788-2015 (12.11), the literal that textToInterval() reads
    back (GAOL v5). A function of the library for its own files, which it does
    not export (GAOL_PUBLIC). Defined in gaol/core/gaol_interval_io.cpp, with the
    other writers of intervals.
  */
  std::string literal_text(const interval& x);

  /*
    The value of the token of a number that is not a double (GAOL v5): the
    tightest interval of doubles [l, r] enclosing it, and the
    rank of its text in the context of the reading, which keeps it (never 0),
    with which the parser asks the context for that text, to tell two such
    numbers apart. Given by the lexer to the parser, in
    gaol/parser/gaol_interval_lexer.lpp and
    gaol/parser/gaol_interval_parser.ypp.
  */
  struct gaol_number_token {
    double l, r;
    unsigned long long id;
  };

} // namespace gaol_core

namespace gaol_detail {

  /*
    The sign of v - x, v being the number s writes, with no sign, and x a
    double, compared exactly: for the output of intervals
    (gaol/core/gaol_interval_io.cpp), whose decimal bounds are rounded outward
    whatever the C library. Defined in gaol/parser/gaol_interval_lexer.lpp,
    which reads the numbers (GAOL v5).
  */
  int compare_number_with_double(const char* s, double x);

  /*
    The sign of a - b, a and b being the numbers the texts a and b write, with
    no sign, compared exactly (GAOL v5); 2 when one of
    them is far beyond the doubles, 10^311 or more or below 10^-331 or the
    like in the other bases (see gaol_take_apart() in
    gaol/parser/gaol_interval_lexer.lpp),
    whose exact value is not kept. For the reader of the literal [l, u], to
    tell two numbers that are between the same two doubles apart. Defined in
    gaol/parser/gaol_interval_lexer.lpp.
  */
  int compare_numbers(const char* a, const char* b);

  /*
    The name of d, "com", which operator<< writes, and the text of d after an
    interval, "_com", a decorated literal (12.11.4) after an interval literal
    (GAOL v5). Defined in gaol/core/gaol_decorated.cpp; not in gaol_core, where
    argument-dependent lookup would find them for any gaol::decoration
  */
  const char* decoration_name(gaol_core::decoration d);
  std::string decoration_suffix(gaol_core::decoration d);

  // " U {iota}", which follows the text of a marked interval that holds iota
  inline const char* iota_suffix(bool iota) { return iota ? " U {iota}" : ""; }

} // namespace gaol_detail

#endif /* GAOL_PARSER_H */
