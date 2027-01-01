/* A Bison parser, made by GNU Bison 3.8.2.  */

/* Bison implementation for Yacc-like parsers in C

   Copyright (C) 1984, 1989-1990, 2000-2015, 2018-2021 Free Software Foundation,
   Inc.

   This program is free software: you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation, either version 3 of the License, or
   (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program.  If not, see <https://www.gnu.org/licenses/>.  */

/* As a special exception, you may create a larger work that contains
   part or all of the Bison parser skeleton and distribute that work
   under terms of your choice, so long as that work isn't itself a
   parser generator using the skeleton or a modified version thereof
   as a parser skeleton.  Alternatively, if you modify or redistribute
   the parser skeleton itself, you may (at your option) remove this
   special exception, which will cause the skeleton and the resulting
   Bison output files to be licensed under the GNU General Public
   License without this special exception.

   This special exception was added by the Free Software Foundation in
   version 2.2 of Bison.  */

/* C LALR(1) parser skeleton written by Richard Stallman, by
   simplifying the original so-called "semantic" parser.  */

/* DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
   especially those whose name start with YY_ or yy_.  They are
   private implementation details that can be changed or removed.  */

/* All symbols defined below should begin with yy or YY, to avoid
   infringing on user name space.  This should be done even for local
   variables, as they might otherwise be expanded by user macros.
   There are some unavoidable exceptions within include files to
   define necessary library symbols; they are noted "INFRINGES ON
   USER NAME SPACE" below.  */

/* Identify Bison output, and Bison version.  */
#define YYBISON 30802

/* Bison version string.  */
#define YYBISON_VERSION "3.8.2"

/* Skeleton name.  */
#define YYSKELETON_NAME "yacc.c"

/* Pure parsers.  */
#define YYPURE 1

/* Push parsers.  */
#define YYPUSH 0

/* Pull parsers.  */
#define YYPULL 1


/* Substitute the variable and function names.  */
#define yyparse         gaol_parse
#define yylex           gaol_lex
#define yyerror         gaol_error
#define yydebug         gaol_debug
#define yynerrs         gaol_nerrs

/* First part of user prologue.  */
#line 1 "gaol_interval_parser.ypp"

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

#include <algorithm>
#include <cstdarg>
#include <cstddef>
#include <cstdlib>
#include <cmath>
#include <cstring>
#include <exception>
#include <limits>
#include <new>
#include <stdexcept>
#include <string>
#include <vector>
#include "gaol/gaol_common.h"
#include "gaol/gaol_interval.h"
#include "gaol/parser/gaol_expression.h"
#include "gaol/parser/gaol_expr_eval.h"
#include "gaol/gaol_ieee1788.h"
#include "gaol/parser/gaol_parser.h"
#include "gaol/gaol_port.h"
#include "gaol/math/gaol_double_op.h"

/*
  The depth of the stack of the parser: the 10000 entries that bison gives it
  when the grammar does not say (GAOL v5). An open parenthesis or bracket, and
  a sign, keep an entry until the expression they open is reduced, the name
  and the parenthesis of a call two, and an operand and the operator or the
  comma after it two, until the operand that follows them is read: a string
  nested deeper is refused, as a syntax error (std::invalid_argument).
  The stack is in the heap beyond its first 200 entries (see
  gaol_parser_alloc()).
  The reading of a string uses no more of the stack of the program, whatever
  its length or its nesting: an operation is computed when it is read
  (gaol_operation()), and the signs, the only tree the parser holds that is
  more than a node deep, are evaluated and deleted without recursion
  (gaol/parser/gaol_expr_eval.h, gaol/parser/gaol_expression.cpp).
*/
#define YYMAXDEPTH 10000

#undef yyerror
#define yyerror gaol_error_bison

void gaol_error_bison(void *scanner, void *context, const char *msg);

using namespace gaol_core;

/*
  The state of a reading of a string (GAOL v5), which the parser, a pure one,
  and the lexer, a reentrant one, are given rather than globals: each reading
  has its own, and several threads read strings at once. GAOL kept the
  interval read and the success of the reading in globals, as flex and bison
  did their state: two threads reading a string each crashed.
*/
union gaol_flex_block;

struct gaol_parsing_context {
  interval result;                // the interval read, if ok is true
  bool ok;                        // the string is an expression, which was read
  std::exception_ptr exception;   // the exception an action or the lexer raised
  ::gaol_core::parsing_names names;    // the names of the functions
  const char *input;              // the characters the lexer has not read yet
  std::size_t input_left;         // their number, NUL characters included
  bool out_of_memory;             // an allocation of the stack of the parser failed
  gaol_flex_block *flex_blocks;   // the blocks flex allocated and has not freed
  std::vector<char> numbers;      // the texts of the numbers that are not doubles, each with its NUL, in the order read
  ::gaol_core::literal_signals signals; // the exceptions of IEEE 1788-2015 the literals read call for (GAOL v5)
  ::gaol_core::decorated_text *decorated; // what a decorated literal says beside its interval, 0 in a bare reading (GAOL v5)
};

static gaol_parsing_context *gaol_context(void *context)
{
  return static_cast<gaol_parsing_context*>(context);
}

/*
  The characters of the string for the lexer, max_size at most at a time,
  which it asks for as it reads (YY_INPUT, gaol/parser/gaol_interval_lexer.lpp): the
  number given, 0 at the end of the string (GAOL v5). GAOL gave the lexer the
  string with yy_scan_string(), which takes its length from strlen() and holds
  it in an int: a std::string holding a NUL character was read up to it, so
  that "1\0junk" was 1, and a string of 2^32 + 3 characters was read as its
  first 3, "1+1" of "1+1+...", the value of another expression. The lexer
  now reads the n characters given, a NUL being no character of any token,
  whatever their number, and holds no copy of the string; a token holds 2^29
  characters at most (gaol_flex_alloc()).
*/
int gaol_read_input(void *context, char *buf, int max_size)
{
  gaol_parsing_context *c = gaol_context(context);
  const std::size_t n = std::min(c->input_left, static_cast<std::size_t>(max_size));
  std::memcpy(buf, c->input, n);
  c->input += n;
  c->input_left -= n;
  return static_cast<int>(n);
}

/*
  The memory of the lexer (GAOL v5)

  flex allocates the state of a scanner, the buffer of the characters read,
  16 KiB doubled for a token longer, and the stack of its buffers. Where an
  allocation failed, it wrote "out of dynamic memory" and ended the program
  with exit(2). It throws std::bad_alloc now (YY_FATAL_ERROR,
  gaol/parser/gaol_interval_lexer.lpp), but leaves a block it holds in no variable:
  the state of a buffer whose characters it could not allocate, or the
  characters that a failed realloc() does not free while flex overwrites
  their address. Each block it allocates for a reading is therefore linked to
  the context of the reading, and those flex has not freed when the reading
  ends are freed with it. The blocks come from the nothrow operator new, as
  the other memory of GAOL, so that tests/expressions.cpp makes their
  allocation fail too.
*/
struct gaol_flex_links {
  gaol_flex_block *previous;
  gaol_flex_block *next;
  std::size_t size;               // the bytes flex asked for
};

// The head of a block, before the bytes flex asked for, aligned as malloc() aligns
union gaol_flex_block {
  gaol_flex_links links;
  std::max_align_t alignment;
};

/*
  size bytes for flex, or 0 if they could not be allocated. flex holds the
  size of its buffer in an int, which it doubles for a token longer than the
  buffer with a multiplication that overflows from 2^30 on: no block is larger
  than INT_MAX / 2 bytes, so that the buffer stops at 2^29 characters and a
  token longer than that throws std::bad_alloc (GAOL v5)
*/
void *gaol_flex_alloc(void *context, std::size_t size)
{
  if (size > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    return 0;
  }
  gaol_flex_block *const b =
    static_cast<gaol_flex_block*>(::operator new(sizeof(gaol_flex_block) + size, std::nothrow));
  if (b == 0) {
    return 0;
  }
  gaol_parsing_context *c = gaol_context(context);
  b->links.previous = 0;
  b->links.next = c->flex_blocks;
  b->links.size = size;
  if (c->flex_blocks != 0) {
    c->flex_blocks->links.previous = b;
  }
  c->flex_blocks = b;
  return b + 1;
}

void gaol_flex_free(void *context, void *p)
{
  if (p == 0) {
    return;
  }
  gaol_flex_block *const b = static_cast<gaol_flex_block*>(p) - 1;
  if (b->links.previous != 0) {
    b->links.previous->links.next = b->links.next;
  } else {
    gaol_context(context)->flex_blocks = b->links.next;
  }
  if (b->links.next != 0) {
    b->links.next->links.previous = b->links.previous;
  }
  ::operator delete(b);
}

// As realloc(): p is left as it is when the new block cannot be allocated
void *gaol_flex_realloc(void *context, void *p, std::size_t size)
{
  void *const q = gaol_flex_alloc(context, size);
  if (q != 0 && p != 0) {
    std::memcpy(q, p, std::min(size, (static_cast<gaol_flex_block*>(p) - 1)->links.size));
    gaol_flex_free(context, p);
  }
  return q;
}

// The error of flex, an allocation that failed (YY_FATAL_ERROR)
void gaol_flex_error()
{
  throw std::bad_alloc();
}

/*
  Keeps the text of a number that is not a double, which the lexer has read,
  and gives its rank, its offset in the context plus 1, so that no rank is 0:
  the leaf of the number holds it (see inside_node), for the literal [l, u]
  to tell two numbers between the same two doubles apart (GAOL v5). The texts
  are in one vector, where a std::string of its own
  would cost an allocation, and 32 bytes, per number. A vector and not a
  std::string: the allocations of a std::string are made by libstdc++, in its
  DLL on Windows, which the operator new of the program does not reach, so that
  the tests of tests/expressions.cpp counting the allocations of a reading
  found one left. Called by the lexer, in which an exception is caught
  (gaol_lex()).
*/
unsigned long long gaol_note_number(void *context, const char *text)
{
  std::vector<char>& texts = gaol_context(context)->numbers;
  const unsigned long long rank = texts.size() + 1;
  texts.insert(texts.end(), text, text + std::strlen(text) + 1);
  return rank;
}

/*
  Notes, in a decorated reading, that the lexer has read an uncertain number
  with the radius ?, which is infinite (GAOL v5): what unbounded_node says of
  the other literals
*/
void gaol_note_unbounded(void *context)
{
  if (gaol_context(context)->decorated != 0) {
    gaol_context(context)->decorated->unbounded = true;
  }
}

/*
  The exception the lexer raised, an allocation that failed, for
  gaol_parse_string() to throw again, as one an action raises: thrown through
  the parser, it left the nodes on its stack (GAOL v5). Called in the handler.
*/
void gaol_lexer_failed(void *context)
{
  gaol_context(context)->exception = std::current_exception();
}

/*
  The stack of the parser, beyond its 200 first entries, in blocks of the
  heap (YYMALLOC, YYFREE), from the nothrow operator new as the blocks of
  flex: a block that cannot be allocated makes the parser stop, as a string
  nested deeper than YYMAXDEPTH does, and gaol_parse_string() throws
  std::bad_alloc rather than std::invalid_argument (GAOL v5)
*/
static void *gaol_parser_alloc(void *context, std::size_t size)
{
  void *const p = ::operator new(size, std::nothrow);
  if (p == 0) {
    gaol_context(context)->out_of_memory = true;
  }
  return p;
}

static void gaol_parser_free(void *p)
{
  ::operator delete(p);
}

#define YYMALLOC(size) gaol_parser_alloc(context, size)
#define YYFREE(p) gaol_parser_free(p)

/*
  One grammar, whose every string is an expression (GAOL v5)

  GAOL read a string with two grammars: the numbers, the constants and the
  functions of them built the tree of gaol/parser/gaol_expression.h, while the
  intervals written between brackets, and the operations on them, were
  computed at once. Bison chose between the two at each token (124
  shift/reduce and 14 reduce/reduce conflicts): once a number had started the
  tree, no interval could come, and 1+[1,2], 2*cos([0,1]) and [1,2]+1+[1,2]
  were refused while [1,2]*2 was read, as was an interval in a bound,
  [cos([0,1]), 2]. Each literal set the flag of success, which the next one
  set again: [nth_root(8,1.5)]+[1,2] gave [-oo,+oo] rather than an error.

  The literals of intervals, the uncertain numbers, empty and <a,b> are now
  leaves of the tree, computed when they are read, and the operators and
  functions are nodes over any expression. The grammar has no conflict, and an
  error found in an action aborts the parsing at once.
*/

/*
  The parser holds one reference to each node it builds (gaol_node()), which
  it gives up when the node goes into another node, which holds its own, or
  when its value has been computed (GAOL v5): GAOL kept it, and the nodes of
  every expression read were never freed.
*/
static expr_node *gaol_node(expr_node *e)
{
  e->inc_refcount();
  return e;
}

static void gaol_release(expr_node *e)
{
  if (e->dec_refcount() == 0) {
    delete e;
  }
}

/*
  The value of the tree e: a literal, a bound, the exponent of nth_root(). The
  parser builds no null node, the only one whose evaluation fails, and every
  tree it holds leaves one value: an evaluation that does not (a tree that
  leaves none or more than one, which expr_eval::error_occurred() tells) is an
  error of GAOL, a std::logic_error, which the action that called it keeps in
  the context as any other (without exceptions, GAOL_ERROR writes it and ends
  the program).
*/
static interval gaol_value(expr_node *e)
{
  expr_eval eval;
  e->accept(eval);
  const interval value = eval.result();
  if (eval.error_occurred()) {
    GAOL_ERROR(std::logic_error, "the tree of the reader leaves no value, or more than one");
  }
  return value;
}

/*
  The exception an action raises (GAOL v5): the action keeps it in the
  context of the reading and aborts, the parser frees the nodes it holds, and
  gaol_parse_string() throws it again. Thrown through the parser, it left them.

  Without exceptions, the action aborts and the reading fails, as for a
  syntax error (GAOL v5): GAOL_ERROR wrote the error and called abort(), so
  that gaol_ieee1788::textToInterval() ended the program on a wrong call, as
  pown([2,5],2.5) or sin(1,2), where IEEE 1788-2015 has it give the empty set
  (12.12.7) as it does for any other string that is no literal. The callers
  that throw on a syntax error, gaol::textToInterval() and operator>>, still
  end the program then.
*/
#if GAOL_EXCEPTIONS_ENABLED
#  define GAOL_PARSING_ERROR(context,excep,msg)                         \
  do {                                                                  \
    try {                                                               \
      GAOL_ERROR(excep,msg);                                            \
    } catch (...) {                                                     \
      gaol_context(context)->exception = std::current_exception();      \
    }                                                                   \
  } while (0)
#else
#  define GAOL_PARSING_ERROR(context,excep,msg) static_cast<void>(context)
#endif

/*
  1 if e is the infinity written inf, -1 if it is -inf, 0 otherwise (GAOL
  v5). An infinity read in an expression is [dmax, +oo] or [-oo, -dmax] (see
  gaol/parser/gaol_expr_eval.h), but a lower bound written inf, or an upper bound written
  -inf, leaves no interval, as numsToInterval of IEEE 1788-2015 (10.5.8): [inf],
  [inf, inf] and [inf,] are the empty set.
*/
static int gaol_literal_infinity(expr_node *e)
{
  // A loop, not a recursion: the signs of a bound, thousands of them, are a chain of nodes (GAOL v5)
  int sign = 1;
  while (unary_minus_node *m = dynamic_cast<unary_minus_node*>(e)) {
    sign = -sign;
    e = m->get_subexpr();
  }
  if (double_node *d = dynamic_cast<double_node*>(e)) {
    return sign * ((d->get_val() == GAOL_INFINITY) ? 1 : ((d->get_val() == -GAOL_INFINITY) ? -1 : 0));
  }
  return 0;
}

// The leaf holding the interval of a literal
static expr_node *gaol_leaf(const interval& I)
{
  return gaol_node(new interval_node(I));
}

/*
  The leaf of a value that holds iota, in the reading of a total interval (GAOL
  v5): an operation or a function of the expression leaves its domain, as the
  same one on total intervals tells (gaol/core/gaol_iota.h), or one of its
  operands held iota already. The interval of the leaf is that of the bare
  operation, as in a bare reading
*/
class iota_node : public interval_node {
public:
  explicit iota_node(const interval& I) : interval_node(I) {}
};

// Whether the value of e holds iota, behind minus signs or not
static bool gaol_has_iota(expr_node *e)
{
  // A loop, as gaol_literal_infinity()
  while (unary_minus_node *m = dynamic_cast<unary_minus_node*>(e)) {
    e = m->get_subexpr();
  }
  return dynamic_cast<iota_node*>(e) != 0;
}

// Whether this reading is that of a total interval, which alone follows iota
static bool gaol_total_reading(void *context)
{
  const ::gaol_core::decorated_text *const text = gaol_context(context)->decorated;
  return text != 0 && text->total;
}

// The total interval of the value x of e
static ::gaol_core::total_interval gaol_total_value(const interval& x, expr_node *e)
{
  return gaol_has_iota(e) ? ::gaol_core::total_interval::with_iota(x) : ::gaol_core::total_interval(x);
}

/*
  The leaf of a number or of a constant, which an action gives: the node
  built, or 0 when it could not be allocated, the parsing aborting then with
  std::bad_alloc (GAOL v5). An action lets no exception through the parser,
  which left the nodes on its stack.
*/
static expr_node *gaol_number(void *context, double d)
{
  try {
    return gaol_node(new double_node(d));
  } catch (...) {
    gaol_context(context)->exception = std::current_exception();
    return 0;
  }
}

static expr_node *gaol_constant(void *context, const interval& I)
{
  try {
    return gaol_leaf(I);
  } catch (...) {
    gaol_context(context)->exception = std::current_exception();
    return 0;
  }
}

/*
  The leaf of a literal that writes an infinite bound (GAOL v5): inf, alone or
  behind signs, a bound left out, [entire], or a literal of these in the place
  of the bound, [1, [2, inf]]. The literal is unbounded, which com does not
  decorate, "[1, inf]_com" being no literal (12.11.4), where a bound beyond the
  doubles overflows only, "[1, 1e400]_com" being [1, +oo]_dac (12.12.7): the
  interval of doubles is the same. An infinity inside an operation is no bound
  that is written: the bound is computed, and its overflow gives dac too,
  "[1, 2*inf]_com" as "[1, 2*1e400]_com". So is a literal behind a minus sign,
  "[1, -[-inf, -2]]_com", but not behind a plus sign, which the grammar drops:
  "[1, +[2, inf]]_com" is no literal, as "[1, [2, inf]]_com". A bare reading
  makes such a leaf for [entire] and [,] only (gaol_literal()).
*/
class unbounded_node : public interval_node {
public:
  unbounded_node(const interval& I, bool left, bool right) : interval_node(I), left_(left), right_(right) {}
  bool left() const { return left_; }
  bool right() const { return right_; }
private:
  bool left_, right_;
};

// Whether the left bound of a literal whose left bound is e writes an infinity, and the right one
static bool gaol_unbounded_left(expr_node *e)
{
  const unbounded_node *const literal = dynamic_cast<const unbounded_node*>(e);
  return literal != 0 ? literal->left() : gaol_literal_infinity(e) != 0;
}

static bool gaol_unbounded_right(expr_node *e)
{
  const unbounded_node *const literal = dynamic_cast<const unbounded_node*>(e);
  return literal != 0 ? literal->right() : gaol_literal_infinity(e) != 0;
}

// The leaf of [entire] and of [,], whose bounds are infinite, as gaol_number()
static expr_node *gaol_entire(void *context)
{
  try {
    return gaol_node(new unbounded_node(interval::universe(), true, true));
  } catch (...) {
    gaol_context(context)->exception = std::current_exception();
    return 0;
  }
}

/*
  The leaf of an uncertain number, 3.56?1 (GAOL v5). IEEE 1788-2015 makes the
  uncertain form an interval literal of its own, not a number that can bound
  one: [5?1] is no interval literal (12.11.4). Its leaf is told apart from
  the other intervals so that the literals between brackets refuse it.
*/
class uncertain_node : public interval_node {
public:
  explicit uncertain_node(const interval& I) : interval_node(I) {}
};

// The leaf of an uncertain number, as gaol_number()
static expr_node *gaol_uncertain_number(void *context, const interval& I)
{
  try {
    return gaol_node(new uncertain_node(I));
  } catch (...) {
    gaol_context(context)->exception = std::current_exception();
    return 0;
  }
}

/*
  The leaf of a number that is not a double, or of pi (GAOL v5): its interval is
  the tightest one of doubles enclosing the number,
  which is strictly inside it. The leaf of a double is told apart from it, and
  so is the result of an operation or of a function, an enclosure of the
  values it can take: the literal [l, u] then knows when l is above u although
  the intervals of l and of u meet, [9007199254740993, 9007199254740992].
  It holds the rank of the text of the number (gaol_note_number()), 0 for pi,
  which has none, to tell two numbers with the same interval apart.
*/
class inside_node : public interval_node {
public:
  inside_node(const interval& I, unsigned long long id) : interval_node(I), id_(id) {}
  unsigned long long id() const { return id_; }
private:
  unsigned long long id_;
};

// The leaf of a number that is not a double, as gaol_number()
static expr_node *gaol_inside_number(void *context, const interval& I, unsigned long long id)
{
  try {
    return gaol_node(new inside_node(I, id));
  } catch (...) {
    gaol_context(context)->exception = std::current_exception();
    return 0;
  }
}

/*
  The leaf of e if e is a number that is not a double, alone or behind minus
  signs, 0 otherwise; sign is then 1 if the signs are an even number, -1
  otherwise (the number is strictly inside its interval, with its sign too)
*/
static inside_node *gaol_inside_leaf(expr_node *e, int& sign)
{
  // A loop, as gaol_literal_infinity() (GAOL v5)
  sign = 1;
  while (unary_minus_node *m = dynamic_cast<unary_minus_node*>(e)) {
    sign = -sign;
    e = m->get_subexpr();
  }
  return dynamic_cast<inside_node*>(e);
}

// e is a number that is not a double, alone or behind a minus sign
static bool gaol_inside(expr_node *e)
{
  int sign;
  return gaol_inside_leaf(e, sign) != 0;
}

/*
  The sign of l - r, l and r being numbers that are not doubles, alone or
  behind minus signs, with the same interval: -1, 0 or 1, the numbers being
  compared exactly (gaol_detail::compare_numbers()); 2 if they cannot be
  told apart, and the literal [l, u] is then the interval from the lower
  bound of l to the upper bound of u: l or u is not such a number, or is pi
  and the other not (pi is compared with pi only), or is far beyond the
  doubles. With a common sign s, l - r = s*(a - b), a and b being the
  numbers without their signs.
*/
static int gaol_compare_inside(void *context, expr_node *l, expr_node *r)
{
  int sign_l, sign_r;
  const inside_node *const a = gaol_inside_leaf(l, sign_l);
  const inside_node *const b = gaol_inside_leaf(r, sign_r);
  if (a == 0 || b == 0 || sign_l != sign_r) {
    return 2;
  }
  int order;
  if (a->id() == 0 || b->id() == 0) {
    order = (a->id() == b->id()) ? 0 : 2;
  } else {
    const char *const texts = &gaol_context(context)->numbers[0];
    order = ::gaol_detail::compare_numbers(texts + (a->id() - 1), texts + (b->id() - 1));
  }
  return (order == 2) ? 2 : sign_l*order;
}

// e is an uncertain number, alone or behind a minus sign
static bool gaol_uncertain(expr_node *e)
{
  // A loop, as gaol_literal_infinity() (GAOL v5)
  while (unary_minus_node *m = dynamic_cast<unary_minus_node*>(e)) {
    e = m->get_subexpr();
  }
  return dynamic_cast<uncertain_node*>(e) != 0;
}

// e, a bound or 0 for none, is an uncertain number: the error the parsing aborts with
static bool gaol_uncertain_bound(expr_node *e, void *context)
{
  if (e == 0 || !gaol_uncertain(e)) {
    return false;
  }
  GAOL_PARSING_ERROR(context, std::invalid_argument,
    "an uncertain number is no bound of an interval literal (IEEE 1788-2015, 12.11)");
  return true;
}

/*
  The functions a string calls, by their names (GAOL v5)

  A string is read with the names of GAOL, by gaol::textToInterval() and
  operator>>, or with the names of IEEE 1788-2015, by
  gaol_ieee1788::textToInterval(), as a program opens the namespace gaol or
  gaol_ieee1788: parse_interval() gives them to the context of the reading.
  The lexer looks each
  name up in the table of those names, whatever the case of its letters, and
  a name that is not in it is an error: nth_root(8,3) is read with the names
  of GAOL, rootn(8,3) with those of the standard, and pow(x,y) is the pow of
  the namespace of the names, gaol_pow_hybrid() or the pow of Table 9.1.

  Each name gives a function of intervals of one, two or three arguments, or
  of an interval and a long long, whose second argument has to be an integer
  (GAOL v5: an int, where nth_root(8,3000000000) was
  refused although nth_root(8, 3000000000LL) is computed). A
  call is computed when it is read, its arguments being computed then too,
  and gives a leaf of the tree, as a literal does: GAOL built a node of
  gaol/parser/gaol_expression.h for each of its functions, and read no other.
*/
struct gaol_function {
  const char *name;
  unsigned int arity;
  interval (*f1)(const interval&);
  interval (*f2)(const interval&, const interval&);
  interval (*f3)(const interval&, const interval&, const interval&);
  interval (*fn)(const interval&, long long);
  // Whether the function gives iota over the total intervals a, and the
  // integer q of fn
  bool (*iota)(const ::gaol_core::total_interval *a, long long q);
};

typedef interval (*gaol_f1)(const interval&);
typedef interval (*gaol_f2)(const interval&, const interval&);

// An entry of a table: the function f, and whether the expression e, f on the
// total intervals a, holds iota. The _AS forms write e where it is not
// f(a[0], ...)
#define GAOL_IOTA(e) \
  [](const ::gaol_core::total_interval *a, long long q) -> bool { static_cast<void>(q); return (e).has_iota(); }
#define GAOL_T1_AS(name, f, e) { name, 1, static_cast<gaol_f1>(f), 0, 0, 0, GAOL_IOTA(e) }
#define GAOL_T2_AS(name, f, e) { name, 2, 0, static_cast<gaol_f2>(f), 0, 0, GAOL_IOTA(e) }
#define GAOL_TN_AS(name, f, e) { name, 2, 0, 0, 0, f, GAOL_IOTA(e) }
#define GAOL_T1(name, f) GAOL_T1_AS(name, f, f(a[0]))
#define GAOL_T2(name, f) GAOL_T2_AS(name, f, f(a[0], a[1]))

/* The functions of an interval and an integer, with the integer a long long
   (GAOL v5): nth_root(I, long long) and the templates of
   gaol_ieee1788 for pown and rootn, which forward an integer within the ints
   to the functions of an int as before; written out, so that no address of a
   function template is taken */
static interval gaol_text_nth_root(const interval& x, long long q)
{
  return ::gaol_core::nth_root(x, q);
}

static interval gaol_text_pown(const interval& x, long long p)
{
  return ::gaol_ieee1788::pown(x, p);
}

static interval gaol_text_rootn(const interval& x, long long q)
{
  return ::gaol_ieee1788::rootn(x, q);
}

// cbrt(x) is nth_root(x,3), as sqrt(x) is nth_root(x,2)
static interval gaol_cbrt(const interval& x)
{
  return ::gaol_core::nth_root(x, 3);
}

/* The names of GAOL: its functions of intervals, the functions of Tables 9.1
   and 10.5 of IEEE 1788-2015 under GAOL's names, cbrt, integer and inverse,
   and erf, erfc, cancel_minus, cancel_plus, hull(x, y) = x | y and
   intersect(x, y) = x & y (GAOL v5). pow is gaol::pow, gaol_pow_hybrid(),
   which takes gaol_pown_ll() for an exponent that is an integer: the parser took
   1/x^|n| for n < 0, whose x^|n| overflowed, and 1 for n = 0, which is no
   value for an empty x. nth_root(x, q) takes a long long q (an int before GAOL
   v5), which may be negative: rootn(x, q) of IEEE 1788-2015 */
static const gaol_function *gaol_names(std::size_t& size)
{
  // Local to a function, so filled at its first use: a lambda made a pointer is
  // no constant before C++17, and a program reading a text from the initializer
  // of a global might find a table of file scope still empty
  static const gaol_function table[] = {
    GAOL_T1("sqr", ::gaol_core::sqr), GAOL_T1("sqrt", ::gaol_core::sqrt),
    GAOL_T1_AS("cbrt", gaol_cbrt, ::gaol_core::nth_root(a[0], 3)),
    GAOL_T2("pow", ::gaol_core::gaol_pow_hybrid),
    GAOL_TN_AS("nth_root", gaol_text_nth_root, ::gaol_core::nth_root(a[0], q)),
    GAOL_T1("exp", ::gaol_core::exp), GAOL_T1("exp2", ::gaol_core::exp2), GAOL_T1("exp10", ::gaol_core::exp10),
    GAOL_T1("expm1", ::gaol_core::expm1), GAOL_T1("exp2m1", ::gaol_core::exp2m1),
    GAOL_T1("exp10m1", ::gaol_core::exp10m1),
    GAOL_T1("log", ::gaol_core::log), GAOL_T1("log2", ::gaol_core::log2), GAOL_T1("log10", ::gaol_core::log10),
    GAOL_T1("log1p", ::gaol_core::log1p), GAOL_T1("log2p1", ::gaol_core::log2p1),
    GAOL_T1("log10p1", ::gaol_core::log10p1),
    GAOL_T1("sin", ::gaol_core::sin), GAOL_T1("cos", ::gaol_core::cos), GAOL_T1("tan", ::gaol_core::tan),
    GAOL_T1("asin", ::gaol_core::asin), GAOL_T1("acos", ::gaol_core::acos), GAOL_T1("atan", ::gaol_core::atan),
    GAOL_T2("atan2", ::gaol_core::atan2),
    GAOL_T1("sinh", ::gaol_core::sinh), GAOL_T1("cosh", ::gaol_core::cosh), GAOL_T1("tanh", ::gaol_core::tanh),
    GAOL_T1("asinh", ::gaol_core::asinh), GAOL_T1("acosh", ::gaol_core::acosh),
    GAOL_T1("atanh", ::gaol_core::atanh),
    GAOL_T1("sinpi", ::gaol_core::sinpi), GAOL_T1("cospi", ::gaol_core::cospi), GAOL_T1("tanpi", ::gaol_core::tanpi),
    GAOL_T1("asinpi", ::gaol_core::asinpi), GAOL_T1("acospi", ::gaol_core::acospi),
    GAOL_T1("atanpi", ::gaol_core::atanpi), GAOL_T2("atan2pi", ::gaol_core::atan2pi),
    GAOL_T2("hypot", ::gaol_core::hypot), GAOL_T1("rsqrt", ::gaol_core::rsqrt),
    GAOL_T2("compoundm1", ::gaol_core::compoundm1),
    GAOL_T1("sign", ::gaol_core::sign), GAOL_T1("ceil", ::gaol_core::ceil), GAOL_T1("floor", ::gaol_core::floor),
    GAOL_T1("trunc", ::gaol_core::trunc), GAOL_T1("integer", ::gaol_core::integer),
    GAOL_T1("round_ties_to_even", ::gaol_core::round_ties_to_even),
    GAOL_T1("round_ties_to_away", ::gaol_core::round_ties_to_away),
    GAOL_T1("abs", ::gaol_core::abs), GAOL_T2("min", ::gaol_core::min), GAOL_T2("max", ::gaol_core::max),
    GAOL_T1("inverse", ::gaol_core::inverse),
    GAOL_T1("erf", ::gaol_core::erf), GAOL_T1("erfc", ::gaol_core::erfc),
    GAOL_T2("cancel_minus", ::gaol_core::cancel_minus), GAOL_T2("cancel_plus", ::gaol_core::cancel_plus),
    GAOL_T2_AS("hull", ::gaol_core::hull, a[0] | a[1]),
    GAOL_T2_AS("intersect", ::gaol_core::intersect, a[0] & a[1]),
    { "fma", 3, 0, 0, ::gaol_core::fma, 0, GAOL_IOTA(::gaol_core::fma(a[0], a[1], a[2])) },
  };
  size = sizeof(table)/sizeof(gaol_function);
  return table;
}

/* The names of IEEE 1788-2015: the functions of Tables 9.1 and 10.5 that
   GAOL provides, as gaol_ieee1788 names them, and the cancellative and set
   operations of 10.5.6 and 10.5.7: cancelMinus(x, y), cancelPlus(x, y),
   intersection(x, y) and convexHull(x, y) (GAOL v5). pow is the pow of Table
   9.1, pown(x, p) the power with an integer exponent, rootn(x, q) the root */
static const gaol_function *gaol_ieee1788_names(std::size_t& size)
{
  // Local to a function, as that of the names of GAOL
  static const gaol_function table[] = {
    GAOL_T1("neg", ::gaol_ieee1788::neg), GAOL_T2("add", ::gaol_ieee1788::add),
    GAOL_T2("sub", ::gaol_ieee1788::sub), GAOL_T2("mul", ::gaol_ieee1788::mul),
    GAOL_T2("div", ::gaol_ieee1788::div), GAOL_T1("recip", ::gaol_ieee1788::recip),
    GAOL_T1("sqr", ::gaol_core::sqr), GAOL_T1("sqrt", ::gaol_core::sqrt),
    { "fma", 3, 0, 0, ::gaol_core::fma, 0, GAOL_IOTA(::gaol_core::fma(a[0], a[1], a[2])) },
    GAOL_TN_AS("pown", gaol_text_pown, ::gaol_ieee1788::pown(a[0], q)), GAOL_T2("pow", ::gaol_ieee1788::pow),
    GAOL_T1("exp", ::gaol_core::exp), GAOL_T1("exp2", ::gaol_core::exp2), GAOL_T1("exp10", ::gaol_core::exp10),
    GAOL_T1("log", ::gaol_core::log), GAOL_T1("log2", ::gaol_core::log2), GAOL_T1("log10", ::gaol_core::log10),
    GAOL_T1("sin", ::gaol_core::sin), GAOL_T1("cos", ::gaol_core::cos), GAOL_T1("tan", ::gaol_core::tan),
    GAOL_T1("asin", ::gaol_core::asin), GAOL_T1("acos", ::gaol_core::acos), GAOL_T1("atan", ::gaol_core::atan),
    GAOL_T2("atan2", ::gaol_core::atan2),
    GAOL_T1("sinh", ::gaol_core::sinh), GAOL_T1("cosh", ::gaol_core::cosh), GAOL_T1("tanh", ::gaol_core::tanh),
    GAOL_T1("asinh", ::gaol_core::asinh), GAOL_T1("acosh", ::gaol_core::acosh),
    GAOL_T1("atanh", ::gaol_core::atanh),
    GAOL_T1("sign", ::gaol_core::sign), GAOL_T1("ceil", ::gaol_core::ceil), GAOL_T1("floor", ::gaol_core::floor),
    GAOL_T1("trunc", ::gaol_core::trunc),
    GAOL_T1("roundTiesToEven", ::gaol_ieee1788::roundTiesToEven),
    GAOL_T1("roundTiesToAway", ::gaol_ieee1788::roundTiesToAway),
    GAOL_T1("abs", ::gaol_core::abs), GAOL_T2("min", ::gaol_core::min), GAOL_T2("max", ::gaol_core::max),
    GAOL_TN_AS("rootn", gaol_text_rootn, ::gaol_ieee1788::rootn(a[0], q)),
    GAOL_T1("expm1", ::gaol_core::expm1), GAOL_T1("exp2m1", ::gaol_core::exp2m1),
    GAOL_T1("exp10m1", ::gaol_core::exp10m1),
    GAOL_T1("logp1", ::gaol_ieee1788::logp1), GAOL_T1("log2p1", ::gaol_core::log2p1),
    GAOL_T1("log10p1", ::gaol_core::log10p1),
    GAOL_T2("hypot", ::gaol_core::hypot), GAOL_T1("rSqrt", ::gaol_ieee1788::rSqrt),
    GAOL_T2("compoundm1", ::gaol_core::compoundm1),
    GAOL_T1("sinPi", ::gaol_ieee1788::sinPi), GAOL_T1("cosPi", ::gaol_ieee1788::cosPi),
    GAOL_T1("tanPi", ::gaol_ieee1788::tanPi), GAOL_T1("asinPi", ::gaol_ieee1788::asinPi),
    GAOL_T1("acosPi", ::gaol_ieee1788::acosPi), GAOL_T1("atanPi", ::gaol_ieee1788::atanPi),
    GAOL_T2("atan2Pi", ::gaol_ieee1788::atan2Pi),
    GAOL_T2("cancelMinus", ::gaol_ieee1788::cancelMinus), GAOL_T2("cancelPlus", ::gaol_ieee1788::cancelPlus),
    GAOL_T2("intersection", ::gaol_ieee1788::intersection), GAOL_T2("convexHull", ::gaol_ieee1788::convexHull),
  };
  size = sizeof(table)/sizeof(gaol_function);
  return table;
}

// The letter c in lower case, if it is an ASCII capital, whatever the locale
// (GAOL v5): the names are of ASCII letters, which the lexer takes in either
// case (%option caseless). std::tolower() depended on the locale of the C
// library, where 'I' need not be 'i': under the Turkish locales of glibc,
// std::tolower('I') is 'I' (tr_TR.UTF-8) or the dotless i, 0xfd
// (tr_TR.ISO-8859-9), and "SIN(0)" was refused.
static char ascii_lower(char c)
{
  return (c >= 'A' && c <= 'Z') ? static_cast<char>(c - 'A' + 'a') : c;
}

// The function of a name, whatever the case of its letters, in the table of
// the names the string is read with, which its context gives; 0 for a name
// that is not in it
const void *gaol_lookup_function(const char *name, void *context)
{
  const bool ieee1788 = (gaol_context(context)->names == ::gaol_core::parsing_names::ieee1788);
  std::size_t size = 0;
  const gaol_function *const table = ieee1788 ? gaol_ieee1788_names(size) : gaol_names(size);
  for (std::size_t i = 0; i < size; ++i) {
    const char *a = table[i].name, *b = name;
    while (*a != '\0' && *b != '\0' && ascii_lower(*a) == ascii_lower(*b)) {
      ++a;
      ++b;
    }
    if (*a == '\0' && *b == '\0') {
      return &table[i];
    }
  }
  return 0;
}

/*
  The integer n that the interval q is, if it is a point interval holding one
  (GAOL v5): the second argument of nth_root(), pown() and
  rootn(). is_an_int() is true within the ints; beyond them, an integer
  double is as many as a long long holds, and one of 2^63 or more in
  magnitude, an even integer as every double from 2^53 on, is taken as
  +-(2^63 - 2), as gaol_detail::integer_as_long_long() takes an even n: x^n is
  the same for every power of a double other than 0, +-1 and +-oo (see
  gaol_detail::integer_power()), and the roots of the orders beyond lie
  between 1 and the root of order 2^63 - 2, whose enclosure holds 1: for a
  double x of 2^-1074 to the largest, x^(1/(2^63 - 2)) is within 8.1e-17 of
  1, less than the 2^-53 = 1.1e-16 from which a bound rounded outward would
  miss 1 (the test checks it for some x, and the author for all the powers of
  two and their neighbours). An interval that is not a point, an infinity or
  a NaN, and a double that is no integer, are none.
*/
static bool gaol_integer_exponent(const interval& q, long long& n)
{
  if (q.is_an_int()) {
    n = static_cast<int>(q.left());
    return true;
  }
  double l = q.left(), r = q.right();
  GAOL_FPU_SCALAR(l);
  GAOL_FPU_SCALAR(r);
  if (!std::isfinite(l) || !::gaol_detail::bound_equal(l, r)
      || !::gaol_detail::bound_equal(::gaol_detail::bound_floor(l), l)) {
    return false;
  }
  if (l >= 9223372036854775808.0) {          // 2^63
    n = 9223372036854775806LL;
  } else if (l <= -9223372036854775808.0) {  // -2^63
    n = -9223372036854775806LL;
  } else {
    n = static_cast<long long>(l);
  }
  return true;
}

/*
  In the reading of a total interval, iota is added to a value once it is
  computed: what follows is out of the path of the other readings, whose code
  is as it was without iota. gaol_add_iota() replaces the leaf e by that of
  its value with iota; gaol_call_iota() tells whether the call of f on the
  expressions a, b and c gives iota, the integer q of fn being the value of b,
  whose iota the result holds too. Both allocate, to evaluate a long chain of
  minus signs: an action releases in its catch the leaf it had built, e being
  left as it was by a gaol_add_iota() that throws
*/
static void gaol_add_iota(expr_node *&e)
{
  expr_node *const marked = gaol_node(new iota_node(gaol_value(e)));
  gaol_release(e);
  e = marked;
}

static bool gaol_call_iota(const gaol_function *f, expr_node *a, expr_node *b, expr_node *c, long long q)
{
  expr_node *const e[3] = { a, b, c };
  const unsigned int intervals = (f->fn != 0) ? 1 : f->arity;
  ::gaol_core::total_interval x[3];
  for (unsigned int i = 0; i < intervals; ++i) {
    x[i] = gaol_total_value(gaol_value(e[i]), e[i]);
  }
  return f->iota(x, q) || (f->fn != 0 && gaol_has_iota(b));
}

/*
  The call of the function fn on the n expressions given, which it releases:
  the leaf of its value, or 0 for an error, which the parsing aborts with.
  A wrong number of arguments is a std::invalid_argument, and a second
  argument that is no integer, where it has to be one, a std::domain_error.
*/
static expr_node *gaol_call(void *context, const void *fn, unsigned int n,
                            expr_node *a, expr_node *b, expr_node *c)
{
  const gaol_function *f = static_cast<const gaol_function*>(fn);
  expr_node *result = 0;
  try {
    long long q = 0;
    if (f->arity != n) {
      const std::string msg = std::string(f->name) + " called with a wrong number of arguments";
      GAOL_PARSING_ERROR(context, std::invalid_argument, msg.c_str());
    } else if (f->fn != 0) {
      if (!gaol_integer_exponent(gaol_value(b), q)) {
        const std::string msg = std::string(f->name) + " used with non integral 2nd arg.";
        GAOL_PARSING_ERROR(context, std::domain_error, msg.c_str());
      } else {
        result = gaol_leaf(f->fn(gaol_value(a), q));
      }
    } else if (n == 1) {
      result = gaol_leaf(f->f1(gaol_value(a)));
    } else if (n == 2) {
      result = gaol_leaf(f->f2(gaol_value(a), gaol_value(b)));
    } else {
      result = gaol_leaf(f->f3(gaol_value(a), gaol_value(b), gaol_value(c)));
    }
    if (result != 0 && gaol_total_reading(context) && gaol_call_iota(f, a, b, c, q)) {
      gaol_add_iota(result);
    }
  } catch (...) {
    gaol_context(context)->exception = std::current_exception();
    if (result != 0) {
      gaol_release(result);
      result = 0;
    }
  }
  gaol_release(a);
  if (b != 0) {
    gaol_release(b);
  }
  if (c != 0) {
    gaol_release(c);
  }
  return result;
}

/*
  The operation op, one of + - * /, on the two expressions given, which it
  releases: the leaf of its value, or 0 for an error, which the parsing aborts
  with (GAOL v5). An operation is computed when it is read, as the call of a
  function is, and is no node of the tree: GAOL built a node for it, so that
  a sum of 100000 terms was a tree 100000 nodes deep, which the evaluation and
  the deletion of the tree walked with one call within another per node and
  overflowed the stack. The value is that of the nodes it replaces, the
  operands being computed in the same order.
*/
static expr_node *gaol_operation(void *context, char op, expr_node *a, expr_node *b)
{
  expr_node *result = 0;
  try {
    const interval x = gaol_value(a);
    const interval y = gaol_value(b);
    switch (op) {
    case '+':
      result = gaol_leaf(x + y);
      break;
    case '-':
      result = gaol_leaf(x - y);
      break;
    case '*':
      result = gaol_leaf(x * y);
      break;
    default:
      result = gaol_leaf(x / y);
      break;
    }
    if (gaol_total_reading(context)) {
      const ::gaol_core::total_interval s = gaol_total_value(x, a), t = gaol_total_value(y, b);
      if (((op == '+') ? s + t : ((op == '-') ? s - t : ((op == '*') ? s * t : s / t))).has_iota()) {
        gaol_add_iota(result);
      }
    }
  } catch (...) {
    gaol_context(context)->exception = std::current_exception();
    if (result != 0) {
      gaol_release(result);
      result = 0;
    }
  }
  gaol_release(a);
  gaol_release(b);
  return result;
}

/*
  The minus sign before the expression e, which it releases: its node, or 0
  when it could not be allocated (GAOL v5). A sign is the one operation that
  stays a node, so that a bound written -inf, or an uncertain number behind
  signs, is still told apart: the parser holds no other tree than a chain of
  signs over a leaf, which is evaluated and deleted without recursion.
*/
static expr_node *gaol_negation(void *context, expr_node *e)
{
  expr_node *result = 0;
  try {
    result = gaol_node(new unary_minus_node(expression(*e)));
  } catch (...) {
    gaol_context(context)->exception = std::current_exception();
  }
  gaol_release(e);
  return result;
}

// The forms of the literals with bounds
enum gaol_literal_form {
  gaol_point,                     // [a]
  gaol_bounded,                   // [a, b]
  gaol_left_only,                 // [a, ]
  gaol_right_only,                // [, b]
  gaol_degenerate                 // <a, b>
};

/*
  The literal of the form given with the bounds l and r, 0 for one left out,
  which it releases: the leaf of its interval, or 0 for an error, which the
  parsing aborts with (GAOL v5). No bound is an uncertain number. A left bound
  written inf, or a right bound written -inf, gives the empty set (see
  gaol_literal_infinity()). The two bounds of <a, b> are the same double: they
  are compared by their bits, -0 and +0 being the same bound, as
  gaol_detail::bound_equal() does, so that two subnormals that are equal as
  doubles under denormals-are-zero are told apart (GAOL v5): compared as
  doubles, <1e-310, 1e-309> was read [1e-310, 1e-309]
  under that mode, and refused without it.

  [l, u] is the empty set where l is above u (IEEE 1788-2015, 12.12.7), as
  [2, 1] is (GAOL v5). The interval of l and the one of u
  hold the numbers written, and the literal is the one from the lower bound of
  the first to the upper bound of the second, so that it was not empty where
  l is above u and the two intervals meet: [9007199254740993,
  9007199254740992] was [2^53], which does not hold 2^53 + 1, and
  [1.00000000000000001, 1] was [1]. A number that is not a double is strictly
  inside its interval (see inside_node), so that the literal is empty when
  the lower bound of l's interval is the upper bound of u's, and l or u is
  such a number: l is then above u, or u below l. Two numbers that are not
  doubles and have the same interval are compared exactly, as digits (see
  gaol_compare_inside()): [1.00000000000000002, 1.00000000000000001] is
  empty, and [1.00000000000000001, 1.00000000000000002] is the interval of
  doubles around them. Where they cannot be (a bound is pi and the other
  not, or a number far beyond the doubles, or the result of an operation:
  1/3, sqrt(2)...), the literal is the interval from the lower bound of l to
  the upper bound of u, and the reading signals PossiblyUndefinedOperation
  (12.12.7, case (b); GAOL v5). A literal that holds no interval, l above u
  for certain or an infinity on the wrong side, is the empty set, and the
  reading signals UndefinedOperation (GAOL v5): see the end of the function.

  The bounds of <a, b> are doubles (GAOL v5): a number
  that is not a double is refused. <0.1, 0x1.9999999999999p-4>, the double
  just below 0.1, was read as the interval [0x1.9999999999999p-4], the lower
  bound of the interval of 0.1 being that double, and <0.1, 0.1> was refused
  although the bounds are the same number. A bound that is computed and is
  not a double is refused too (GAOL v5, decided on 2026-10-24): its value is an
  interval of more than one point, [0.1] being the two doubles around 0.1,
  and <[0.1], 0x1.9999999999999p-4> was read as the point of the second, the
  lower bound of the value of the first. A bound is a double when its value is
  a point, as 0.5, (0.25+0.25) and [0.5] are: the two bounds of the value have
  the same bits, -0 and +0 being one.
*/
static expr_node *gaol_literal(void *context, gaol_literal_form form, expr_node *l, expr_node *r)
{
  expr_node *result = 0;
  try {
    if (!gaol_uncertain_bound(l, context) && !gaol_uncertain_bound(r, context)) {
      const interval lv = (l != 0) ? gaol_value(l) : interval::universe();
      const interval rv = (r != 0) ? gaol_value(r) : interval::universe();
      const bool infinite = (l != 0 && (form == gaol_point ? gaol_literal_infinity(l) != 0
                                                           : gaol_literal_infinity(l) > 0))
                            || (r != 0 && gaol_literal_infinity(r) < 0);
      // In a decorated reading only, which alone asks for it: the casts took
      // 5 to 15% of the time of a bare one
      const bool decorated = gaol_context(context)->decorated != 0;
      const bool unbounded_left = decorated && ((l == 0) || gaol_unbounded_left(l));
      const bool unbounded_right = decorated && ((form == gaol_point) ? gaol_unbounded_right(l)
                                                                      : (r == 0) || gaol_unbounded_right(r));
      const auto literal = [&](const interval& I) {
        return (unbounded_left || unbounded_right) ? gaol_node(new unbounded_node(I, unbounded_left, unbounded_right))
                                                   : gaol_leaf(I);
      };
      if (form == gaol_point) {
        // [+inf] and [-inf] hold no interval (10.5.8): UndefinedOperation
        // (GAOL v5). The value of an expression that is the empty set is no
        // failure: [empty] is the point literal of the expression empty
        if (infinite) {
          gaol_context(context)->signals.undefined = true;
        }
        result = literal(infinite ? interval::emptyset() : lv);
      } else if (form != gaol_degenerate) {
        // l is above u: the numbers lie on both sides of a double, or strictly inside the same interval
        const bool same = (form == gaol_bounded)
                          && ::gaol_detail::bound_equal(lv.left(), rv.left())
                          && ::gaol_detail::bound_equal(lv.right(), rv.right());
        const int order = same ? gaol_compare_inside(context, l, r) : 2;
        const bool crossed = (form == gaol_bounded)
                             && ((::gaol_detail::bound_equal(lv.left(), rv.right()) && (gaol_inside(l) || gaol_inside(r)))
                                 || (same && order == 1));
        const interval value = (infinite || crossed) ? interval::emptyset()
                                                     : interval(lv.left(), rv.right(), ::gaol_detail::silent);
        /*
          The exceptions of 12.12.7 (GAOL v5): UndefinedOperation for a
          literal that holds no interval, l above u for certain, +inf on the
          left or -inf on the right, or a bound whose value is empty;
          PossiblyUndefinedOperation for [l, u] whose order is not decided,
          the interval of l reaching above that of u where they are not the
          same interval of two numbers compared as digits (case (b)); an
          infinity written as a bound, l = -inf or u = +inf, decides it,
          whatever the other bound: [1e400, inf] signals nothing
        */
        if (value.is_empty()) {
          gaol_context(context)->signals.undefined = true;
        } else if (form == gaol_bounded && !::gaol_detail::bound_less_equal(lv.right(), rv.left())
                   && !(same && (order == -1 || order == 0))
                   && gaol_literal_infinity(l) >= 0 && gaol_literal_infinity(r) <= 0) {
          gaol_context(context)->signals.possibly_undefined = true;
        }
        result = literal(value);
      } else if (gaol_inside(l) || gaol_inside(r)) {
        GAOL_PARSING_ERROR(context, std::invalid_argument,
          "a bound of a degenerate interval is a number that is not a double");
      } else if (!::gaol_detail::bound_equal(lv.left(), lv.right())
                 || !::gaol_detail::bound_equal(rv.left(), rv.right())) {
        GAOL_PARSING_ERROR(context, std::invalid_argument,
          "a bound of a degenerate interval is not a double: its value is not a point");
      } else if (::gaol_detail::bound_equal(lv.left(), rv.right())) {
        result = gaol_leaf(interval(lv.left(), rv.right(), ::gaol_detail::silent));
      } else {
        GAOL_PARSING_ERROR(context, std::invalid_argument,
          "bounds of degenerate interval do not evaluate to the same value");
      }
    }
    // The iota of a bound is that of the literal, [sqrt([-1, 4])] being
    // sqrt([-1, 4])
    if (result != 0 && gaol_total_reading(context)
        && ((l != 0 && gaol_has_iota(l)) || (r != 0 && gaol_has_iota(r)))) {
      gaol_add_iota(result);
    }
  } catch (...) {
    gaol_context(context)->exception = std::current_exception();
    if (result != 0) {
      gaol_release(result);
      result = 0;
    }
  }
  if (l != 0) {
    gaol_release(l);
  }
  if (r != 0) {
    gaol_release(r);
  }
  return result;
}

/*
  The interval of the whole string, the value of e, which it releases: false
  for an allocation that failed, which the parsing aborts with (GAOL v5)
*/
static bool gaol_result(void *context, expr_node *e)
{
  bool computed = false;
  try {
    gaol_context(context)->result = gaol_value(e);
    // iota of the expression, added to that of " U {iota}". The reading is told
    // first: the casts of gaol_has_iota() took up to 16% of the time of a short
    // bare or decorated reading
    if (gaol_total_reading(context) && gaol_has_iota(e)) {
      gaol_context(context)->decorated->iota = true;
    }
    gaol_context(context)->ok = true;
    computed = true;
  } catch (...) {
    gaol_context(context)->exception = std::current_exception();
  }
  gaol_release(e);
  return computed;
}

/*
  The literal sx that the whole string is, with a decoration d after it,
  sx_sd (12.11.4, GAOL v5), and " U {iota}" or not (gaol/core/gaol_iota.h), e
  being the leaf of sx, which it releases, and [nai];
  the lexer has noted whether an uncertain number is unbounded:
  false, which the parsing aborts with as for a syntax error, in a bare
  reading, which reads neither. The combinations that 11.4 forbids are left to
  the caller of the parser (gaol_core::gaol_parse_decorated()).
*/
static bool gaol_suffixed_result(void *context, expr_node *e, bool suffixed, ::gaol_core::decoration d, bool iota)
{
  ::gaol_core::decorated_text *const text = gaol_context(context)->decorated;
  if (text == 0) {
    gaol_release(e);
    return false;
  }
  if (dynamic_cast<uncertain_node*>(e) == 0) {
    text->unbounded = dynamic_cast<unbounded_node*>(e) != 0;
  }
  text->suffixed = suffixed;
  text->suffix = d;
  text->iota = iota;
  return gaol_result(context, e);
}

// The same for an uncertain number, 3.56?1_def, whose leaf is made here
static bool gaol_suffixed_uncertain(void *context, const interval& I, bool suffixed, ::gaol_core::decoration d, bool iota)
{
  expr_node *const e = gaol_uncertain_number(context, I);
  return e != 0 && gaol_suffixed_result(context, e, suffixed, d, iota);
}

static bool gaol_nai_result(void *context)
{
  if (gaol_context(context)->decorated == 0) {
    return false;
  }
  gaol_context(context)->decorated->nai = true;
  gaol_context(context)->ok = true;
  return true;
}

#line 1284 "y.tab.c"

# ifndef YY_CAST
#  ifdef __cplusplus
#   define YY_CAST(Type, Val) static_cast<Type> (Val)
#   define YY_REINTERPRET_CAST(Type, Val) reinterpret_cast<Type> (Val)
#  else
#   define YY_CAST(Type, Val) ((Type) (Val))
#   define YY_REINTERPRET_CAST(Type, Val) ((Type) (Val))
#  endif
# endif
# ifndef YY_NULLPTR
#  if defined __cplusplus
#   if 201103L <= __cplusplus
#    define YY_NULLPTR nullptr
#   else
#    define YY_NULLPTR 0
#   endif
#  else
#   define YY_NULLPTR ((void*)0)
#  endif
# endif

/* Use api.header.include to #include this header
   instead of duplicating it here.  */
#ifndef YY_GAOL_Y_TAB_H_INCLUDED
# define YY_GAOL_Y_TAB_H_INCLUDED
/* Debug traces.  */
#ifndef YYDEBUG
# define YYDEBUG 0
#endif
#if YYDEBUG
extern int gaol_debug;
#endif

/* Token kinds.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
  enum yytokentype
  {
    YYEMPTY = -2,
    YYEOF = 0,                     /* "end of file"  */
    YYerror = 256,                 /* error  */
    YYUNDEF = 257,                 /* "invalid token"  */
    EMPTY_STR = 258,               /* EMPTY_STR  */
    ENTIRE_STR = 259,              /* ENTIRE_STR  */
    INFINITY_STR = 260,            /* INFINITY_STR  */
    DMIN_STR = 261,                /* DMIN_STR  */
    DMAX_STR = 262,                /* DMAX_STR  */
    PI_STR = 263,                  /* PI_STR  */
    NAI_STR = 264,                 /* NAI_STR  */
    IOTA_MARK = 265,               /* IOTA_MARK  */
    FUNCTION_NAME = 266,           /* FUNCTION_NAME  */
    UNEXPECTED_CHAR = 267,         /* UNEXPECTED_CHAR  */
    NUMBER = 268,                  /* NUMBER  */
    INTERVAL_CST = 269,            /* INTERVAL_CST  */
    UNCERTAIN_CST = 270,           /* UNCERTAIN_CST  */
    DECORATION = 271,              /* DECORATION  */
    UMINUS = 272,                  /* UMINUS  */
    UPLUS = 273                    /* UPLUS  */
  };
  typedef enum yytokentype yytoken_kind_t;
#endif
/* Token kinds.  */
#define YYEMPTY -2
#define YYEOF 0
#define YYerror 256
#define YYUNDEF 257
#define EMPTY_STR 258
#define ENTIRE_STR 259
#define INFINITY_STR 260
#define DMIN_STR 261
#define DMAX_STR 262
#define PI_STR 263
#define NAI_STR 264
#define IOTA_MARK 265
#define FUNCTION_NAME 266
#define UNEXPECTED_CHAR 267
#define NUMBER 268
#define INTERVAL_CST 269
#define UNCERTAIN_CST 270
#define DECORATION 271
#define UMINUS 272
#define UPLUS 273

/* Value type.  */
#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
union YYSTYPE
{
#line 1209 "gaol_interval_parser.ypp"

  double d;
  Interval_struct itv;
  ::gaol_core::gaol_number_token num;
  expr_node* expr;
  const void* fn;
  ::gaol_core::decoration dec;

#line 1382 "y.tab.c"

};
typedef union YYSTYPE YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define YYSTYPE_IS_DECLARED 1
#endif




int gaol_parse (void *scanner, void *context);


#endif /* !YY_GAOL_Y_TAB_H_INCLUDED  */
/* Symbol kind.  */
enum yysymbol_kind_t
{
  YYSYMBOL_YYEMPTY = -2,
  YYSYMBOL_YYEOF = 0,                      /* "end of file"  */
  YYSYMBOL_YYerror = 1,                    /* error  */
  YYSYMBOL_YYUNDEF = 2,                    /* "invalid token"  */
  YYSYMBOL_EMPTY_STR = 3,                  /* EMPTY_STR  */
  YYSYMBOL_ENTIRE_STR = 4,                 /* ENTIRE_STR  */
  YYSYMBOL_INFINITY_STR = 5,               /* INFINITY_STR  */
  YYSYMBOL_DMIN_STR = 6,                   /* DMIN_STR  */
  YYSYMBOL_DMAX_STR = 7,                   /* DMAX_STR  */
  YYSYMBOL_PI_STR = 8,                     /* PI_STR  */
  YYSYMBOL_NAI_STR = 9,                    /* NAI_STR  */
  YYSYMBOL_IOTA_MARK = 10,                 /* IOTA_MARK  */
  YYSYMBOL_FUNCTION_NAME = 11,             /* FUNCTION_NAME  */
  YYSYMBOL_UNEXPECTED_CHAR = 12,           /* UNEXPECTED_CHAR  */
  YYSYMBOL_NUMBER = 13,                    /* NUMBER  */
  YYSYMBOL_INTERVAL_CST = 14,              /* INTERVAL_CST  */
  YYSYMBOL_UNCERTAIN_CST = 15,             /* UNCERTAIN_CST  */
  YYSYMBOL_DECORATION = 16,                /* DECORATION  */
  YYSYMBOL_17_ = 17,                       /* '+'  */
  YYSYMBOL_18_ = 18,                       /* '-'  */
  YYSYMBOL_19_ = 19,                       /* '*'  */
  YYSYMBOL_20_ = 20,                       /* '/'  */
  YYSYMBOL_UMINUS = 21,                    /* UMINUS  */
  YYSYMBOL_UPLUS = 22,                     /* UPLUS  */
  YYSYMBOL_23_ = 23,                       /* '['  */
  YYSYMBOL_24_ = 24,                       /* ']'  */
  YYSYMBOL_25_ = 25,                       /* '('  */
  YYSYMBOL_26_ = 26,                       /* ')'  */
  YYSYMBOL_27_ = 27,                       /* ','  */
  YYSYMBOL_28_ = 28,                       /* '<'  */
  YYSYMBOL_29_ = 29,                       /* '>'  */
  YYSYMBOL_YYACCEPT = 30,                  /* $accept  */
  YYSYMBOL_itv_expr = 31,                  /* itv_expr  */
  YYSYMBOL_expression = 32,                /* expression  */
  YYSYMBOL_literal = 33,                   /* literal  */
  YYSYMBOL_function_call = 34              /* function_call  */
};
typedef enum yysymbol_kind_t yysymbol_kind_t;


/* Second part of user prologue.  */
#line 1227 "gaol_interval_parser.ypp"

// The lexer of flex, a reentrant one given the value of the token to set
// (%option bison-bridge in gaol/parser/gaol_interval_lexer.lpp)
int gaol_lex(YYSTYPE *lval, void *scanner);

/* gaol_parse() counts the syntax errors in yynerrs, which nothing reads:
   Clang warned that the variable is set but not used (GAOL v5), and so did GCC
   with -Wall (the continuous integration, MSYS2 and macOS) */
#if defined(__clang__) && defined(__has_warning)
#  if __has_warning("-Wunused-but-set-variable")
#    pragma clang diagnostic ignored "-Wunused-but-set-variable"
#  endif
#elif defined(__GNUC__) && !defined(__clang__)
#  pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#endif

#line 1458 "y.tab.c"


#ifdef short
# undef short
#endif

/* On compilers that do not define __PTRDIFF_MAX__ etc., make sure
   <limits.h> and (if available) <stdint.h> are included
   so that the code can choose integer types of a good width.  */

#ifndef __PTRDIFF_MAX__
# include <limits.h> /* INFRINGES ON USER NAME SPACE */
# if defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stdint.h> /* INFRINGES ON USER NAME SPACE */
#  define YY_STDINT_H
# endif
#endif

/* Narrow types that promote to a signed type and that can represent a
   signed or unsigned integer of at least N bits.  In tables they can
   save space and decrease cache pressure.  Promoting to a signed type
   helps avoid bugs in integer arithmetic.  */

#ifdef __INT_LEAST8_MAX__
typedef __INT_LEAST8_TYPE__ yytype_int8;
#elif defined YY_STDINT_H
typedef int_least8_t yytype_int8;
#else
typedef signed char yytype_int8;
#endif

#ifdef __INT_LEAST16_MAX__
typedef __INT_LEAST16_TYPE__ yytype_int16;
#elif defined YY_STDINT_H
typedef int_least16_t yytype_int16;
#else
typedef short yytype_int16;
#endif

/* Work around bug in HP-UX 11.23, which defines these macros
   incorrectly for preprocessor constants.  This workaround can likely
   be removed in 2023, as HPE has promised support for HP-UX 11.23
   (aka HP-UX 11i v2) only through the end of 2022; see Table 2 of
   <https://h20195.www2.hpe.com/V2/getpdf.aspx/4AA4-7673ENW.pdf>.  */
#ifdef __hpux
# undef UINT_LEAST8_MAX
# undef UINT_LEAST16_MAX
# define UINT_LEAST8_MAX 255
# define UINT_LEAST16_MAX 65535
#endif

#if defined __UINT_LEAST8_MAX__ && __UINT_LEAST8_MAX__ <= __INT_MAX__
typedef __UINT_LEAST8_TYPE__ yytype_uint8;
#elif (!defined __UINT_LEAST8_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST8_MAX <= INT_MAX)
typedef uint_least8_t yytype_uint8;
#elif !defined __UINT_LEAST8_MAX__ && UCHAR_MAX <= INT_MAX
typedef unsigned char yytype_uint8;
#else
typedef short yytype_uint8;
#endif

#if defined __UINT_LEAST16_MAX__ && __UINT_LEAST16_MAX__ <= __INT_MAX__
typedef __UINT_LEAST16_TYPE__ yytype_uint16;
#elif (!defined __UINT_LEAST16_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST16_MAX <= INT_MAX)
typedef uint_least16_t yytype_uint16;
#elif !defined __UINT_LEAST16_MAX__ && USHRT_MAX <= INT_MAX
typedef unsigned short yytype_uint16;
#else
typedef int yytype_uint16;
#endif

#ifndef YYPTRDIFF_T
# if defined __PTRDIFF_TYPE__ && defined __PTRDIFF_MAX__
#  define YYPTRDIFF_T __PTRDIFF_TYPE__
#  define YYPTRDIFF_MAXIMUM __PTRDIFF_MAX__
# elif defined PTRDIFF_MAX
#  ifndef ptrdiff_t
#   include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  endif
#  define YYPTRDIFF_T ptrdiff_t
#  define YYPTRDIFF_MAXIMUM PTRDIFF_MAX
# else
#  define YYPTRDIFF_T long
#  define YYPTRDIFF_MAXIMUM LONG_MAX
# endif
#endif

#ifndef YYSIZE_T
# ifdef __SIZE_TYPE__
#  define YYSIZE_T __SIZE_TYPE__
# elif defined size_t
#  define YYSIZE_T size_t
# elif defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  define YYSIZE_T size_t
# else
#  define YYSIZE_T unsigned
# endif
#endif

#define YYSIZE_MAXIMUM                                  \
  YY_CAST (YYPTRDIFF_T,                                 \
           (YYPTRDIFF_MAXIMUM < YY_CAST (YYSIZE_T, -1)  \
            ? YYPTRDIFF_MAXIMUM                         \
            : YY_CAST (YYSIZE_T, -1)))

#define YYSIZEOF(X) YY_CAST (YYPTRDIFF_T, sizeof (X))


/* Stored state numbers (used for stacks). */
typedef yytype_int8 yy_state_t;

/* State numbers in computations.  */
typedef int yy_state_fast_t;

#ifndef YY_
# if defined YYENABLE_NLS && YYENABLE_NLS
#  if ENABLE_NLS
#   include <libintl.h> /* INFRINGES ON USER NAME SPACE */
#   define YY_(Msgid) dgettext ("bison-runtime", Msgid)
#  endif
# endif
# ifndef YY_
#  define YY_(Msgid) Msgid
# endif
#endif


#ifndef YY_ATTRIBUTE_PURE
# if defined __GNUC__ && 2 < __GNUC__ + (96 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_PURE __attribute__ ((__pure__))
# else
#  define YY_ATTRIBUTE_PURE
# endif
#endif

#ifndef YY_ATTRIBUTE_UNUSED
# if defined __GNUC__ && 2 < __GNUC__ + (7 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_UNUSED __attribute__ ((__unused__))
# else
#  define YY_ATTRIBUTE_UNUSED
# endif
#endif

/* Suppress unused-variable warnings by "using" E.  */
#if ! defined lint || defined __GNUC__
# define YY_USE(E) ((void) (E))
#else
# define YY_USE(E) /* empty */
#endif

/* Suppress an incorrect diagnostic about yylval being uninitialized.  */
#if defined __GNUC__ && ! defined __ICC && 406 <= __GNUC__ * 100 + __GNUC_MINOR__
# if __GNUC__ * 100 + __GNUC_MINOR__ < 407
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")
# else
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")              \
    _Pragma ("GCC diagnostic ignored \"-Wmaybe-uninitialized\"")
# endif
# define YY_IGNORE_MAYBE_UNINITIALIZED_END      \
    _Pragma ("GCC diagnostic pop")
#else
# define YY_INITIAL_VALUE(Value) Value
#endif
#ifndef YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_END
#endif
#ifndef YY_INITIAL_VALUE
# define YY_INITIAL_VALUE(Value) /* Nothing. */
#endif

#if defined __cplusplus && defined __GNUC__ && ! defined __ICC && 6 <= __GNUC__
# define YY_IGNORE_USELESS_CAST_BEGIN                          \
    _Pragma ("GCC diagnostic push")                            \
    _Pragma ("GCC diagnostic ignored \"-Wuseless-cast\"")
# define YY_IGNORE_USELESS_CAST_END            \
    _Pragma ("GCC diagnostic pop")
#endif
#ifndef YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_END
#endif


#define YY_ASSERT(E) ((void) (0 && (E)))

#if !defined yyoverflow

/* The parser invokes alloca or malloc; define the necessary symbols.  */

# ifdef YYSTACK_USE_ALLOCA
#  if YYSTACK_USE_ALLOCA
#   ifdef __GNUC__
#    define YYSTACK_ALLOC __builtin_alloca
#   elif defined __BUILTIN_VA_ARG_INCR
#    include <alloca.h> /* INFRINGES ON USER NAME SPACE */
#   elif defined _AIX
#    define YYSTACK_ALLOC __alloca
#   elif defined _MSC_VER
#    include <malloc.h> /* INFRINGES ON USER NAME SPACE */
#    define alloca _alloca
#   else
#    define YYSTACK_ALLOC alloca
#    if ! defined _ALLOCA_H && ! defined EXIT_SUCCESS
#     include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
      /* Use EXIT_SUCCESS as a witness for stdlib.h.  */
#     ifndef EXIT_SUCCESS
#      define EXIT_SUCCESS 0
#     endif
#    endif
#   endif
#  endif
# endif

# ifdef YYSTACK_ALLOC
   /* Pacify GCC's 'empty if-body' warning.  */
#  define YYSTACK_FREE(Ptr) do { /* empty */; } while (0)
#  ifndef YYSTACK_ALLOC_MAXIMUM
    /* The OS might guarantee only one guard page at the bottom of the stack,
       and a page size can be as small as 4096 bytes.  So we cannot safely
       invoke alloca (N) if N exceeds 4096.  Use a slightly smaller number
       to allow for a few compiler-allocated temporary stack slots.  */
#   define YYSTACK_ALLOC_MAXIMUM 4032 /* reasonable circa 2006 */
#  endif
# else
#  define YYSTACK_ALLOC YYMALLOC
#  define YYSTACK_FREE YYFREE
#  ifndef YYSTACK_ALLOC_MAXIMUM
#   define YYSTACK_ALLOC_MAXIMUM YYSIZE_MAXIMUM
#  endif
#  if (defined __cplusplus && ! defined EXIT_SUCCESS \
       && ! ((defined YYMALLOC || defined malloc) \
             && (defined YYFREE || defined free)))
#   include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#   ifndef EXIT_SUCCESS
#    define EXIT_SUCCESS 0
#   endif
#  endif
#  ifndef YYMALLOC
#   define YYMALLOC malloc
#   if ! defined malloc && ! defined EXIT_SUCCESS
void *malloc (YYSIZE_T); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
#  ifndef YYFREE
#   define YYFREE free
#   if ! defined free && ! defined EXIT_SUCCESS
void free (void *); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
# endif
#endif /* !defined yyoverflow */

#if (! defined yyoverflow \
     && (! defined __cplusplus \
         || (defined YYSTYPE_IS_TRIVIAL && YYSTYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  yy_state_t yyss_alloc;
  YYSTYPE yyvs_alloc;
};

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAXIMUM (YYSIZEOF (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (YYSIZEOF (yy_state_t) + YYSIZEOF (YYSTYPE)) \
      + YYSTACK_GAP_MAXIMUM)

# define YYCOPY_NEEDED 1

/* Relocate STACK from its old location to the new one.  The
   local variables YYSIZE and YYSTACKSIZE give the old and new number of
   elements in the stack, and YYPTR gives the new location of the
   stack.  Advance YYPTR to a properly aligned location for the next
   stack.  */
# define YYSTACK_RELOCATE(Stack_alloc, Stack)                           \
    do                                                                  \
      {                                                                 \
        YYPTRDIFF_T yynewbytes;                                         \
        YYCOPY (&yyptr->Stack_alloc, Stack, yysize);                    \
        Stack = &yyptr->Stack_alloc;                                    \
        yynewbytes = yystacksize * YYSIZEOF (*Stack) + YYSTACK_GAP_MAXIMUM; \
        yyptr += yynewbytes / YYSIZEOF (*yyptr);                        \
      }                                                                 \
    while (0)

#endif

#if defined YYCOPY_NEEDED && YYCOPY_NEEDED
/* Copy COUNT objects from SRC to DST.  The source and destination do
   not overlap.  */
# ifndef YYCOPY
#  if defined __GNUC__ && 1 < __GNUC__
#   define YYCOPY(Dst, Src, Count) \
      __builtin_memcpy (Dst, Src, YY_CAST (YYSIZE_T, (Count)) * sizeof (*(Src)))
#  else
#   define YYCOPY(Dst, Src, Count)              \
      do                                        \
        {                                       \
          YYPTRDIFF_T yyi;                      \
          for (yyi = 0; yyi < (Count); yyi++)   \
            (Dst)[yyi] = (Src)[yyi];            \
        }                                       \
      while (0)
#  endif
# endif
#endif /* !YYCOPY_NEEDED */

/* YYFINAL -- State number of the termination state.  */
#define YYFINAL  34
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   237

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  30
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  5
/* YYNRULES -- Number of rules.  */
#define YYNRULES  37
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  69

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   273


/* YYTRANSLATE(TOKEN-NUM) -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex, with out-of-bounds checking.  */
#define YYTRANSLATE(YYX)                                \
  (0 <= (YYX) && (YYX) <= YYMAXUTOK                     \
   ? YY_CAST (yysymbol_kind_t, yytranslate[YYX])        \
   : YYSYMBOL_YYUNDEF)

/* YYTRANSLATE[TOKEN-NUM] -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex.  */
static const yytype_int8 yytranslate[] =
{
       0,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
      25,    26,    19,    17,    27,    18,     2,    20,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
      28,     2,    29,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,    23,     2,    24,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     1,     2,     3,     4,
       5,     6,     7,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    21,    22
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,  1274,  1274,  1275,  1276,  1277,  1278,  1279,  1280,  1281,
    1289,  1290,  1291,  1292,  1293,  1294,  1295,  1296,  1297,  1298,
    1299,  1300,  1301,  1302,  1303,  1304,  1305,  1314,  1315,  1316,
    1317,  1318,  1319,  1320,  1321,  1325,  1326,  1328
};
#endif

/** Accessing symbol of state STATE.  */
#define YY_ACCESSING_SYMBOL(State) YY_CAST (yysymbol_kind_t, yystos[State])

#if YYDEBUG || 0
/* The user-facing name of the symbol whose (internal) number is
   YYSYMBOL.  No bounds checking.  */
static const char *yysymbol_name (yysymbol_kind_t yysymbol) YY_ATTRIBUTE_UNUSED;

/* YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
   First, the terminals, then, starting at YYNTOKENS, nonterminals.  */
static const char *const yytname[] =
{
  "\"end of file\"", "error", "\"invalid token\"", "EMPTY_STR",
  "ENTIRE_STR", "INFINITY_STR", "DMIN_STR", "DMAX_STR", "PI_STR",
  "NAI_STR", "IOTA_MARK", "FUNCTION_NAME", "UNEXPECTED_CHAR", "NUMBER",
  "INTERVAL_CST", "UNCERTAIN_CST", "DECORATION", "'+'", "'-'", "'*'",
  "'/'", "UMINUS", "UPLUS", "'['", "']'", "'('", "')'", "','", "'<'",
  "'>'", "$accept", "itv_expr", "expression", "literal", "function_call", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-17)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-1)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
     156,   -17,   -17,   -17,   -17,   -17,   -16,   -17,   -17,    -9,
     180,   180,    56,   180,   180,    12,    36,    -8,   -17,   180,
     -17,     8,   -17,    82,   -17,   -17,   -17,    -4,     1,   -17,
     108,     4,   207,   196,   -17,   180,   180,   180,   180,   -17,
      16,    25,   -17,   -17,   -17,   -17,    58,   -17,   132,   -17,
     180,    -3,    -3,   -17,   -17,   -17,   -17,   180,   -17,   -17,
      84,   -14,   192,   -17,   -17,   -17,   180,   211,   -17
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int8 yydefact[] =
{
       0,    17,    13,    11,    12,    14,     0,    10,    15,    16,
       0,     0,     0,     0,     0,     0,     2,    18,    25,     0,
       8,     6,    16,     0,    24,    18,    23,     0,     0,    29,
       0,     0,     0,     0,     1,     0,     0,     0,     0,     5,
       3,     0,     7,    30,     9,    31,     0,    27,     0,    26,
       0,    19,    20,    21,    22,     4,    35,     0,    33,    32,
       0,     0,     0,    28,    34,    36,     0,     0,    37
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int8 yypgoto[] =
{
     -17,   -17,     0,    27,   -17
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int8 yydefgoto[] =
{
       0,    15,    31,    25,    18
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int8 yytable[] =
{
      16,    20,    39,    35,    36,    37,    38,    21,    40,    19,
      24,    26,    34,    32,    33,    64,    37,    38,    42,    41,
      43,    35,    36,    37,    38,    44,    55,    17,    47,     0,
      46,    48,     0,     0,     0,    51,    52,    53,    54,     0,
       0,     0,    35,    36,    37,    38,     0,     0,    60,     0,
      61,    56,    57,    35,    36,    37,    38,    62,     0,     1,
      27,     2,     3,     4,     5,    28,    67,     6,     0,     7,
       8,    22,     0,    10,    11,    35,    36,    37,    38,    23,
      29,    13,    58,    30,    14,     1,    27,     2,     3,     4,
       5,     0,     0,     6,     0,     7,     8,    22,     0,    10,
      11,    35,    36,    37,    38,    23,    29,    13,    63,    30,
      14,     1,     0,     2,     3,     4,     5,     0,     0,     6,
       0,     7,     8,    22,     0,    10,    11,     0,     0,     0,
       0,    23,    45,    13,     0,     1,    14,     2,     3,     4,
       5,     0,     0,     6,     0,     7,     8,    22,     0,    10,
      11,     0,     0,     0,     0,    23,    59,    13,     0,     1,
      14,     2,     3,     4,     5,     0,     0,     6,     0,     7,
       8,     9,     0,    10,    11,     0,     0,     0,     0,    12,
       0,    13,     0,     1,    14,     2,     3,     4,     5,     0,
       0,     6,     0,     7,     8,    22,     0,    10,    11,     0,
       0,     0,     0,    23,     0,    13,     0,     0,    14,    35,
      36,    37,    38,    35,    36,    37,    38,     0,    65,    66,
       0,     0,     0,    50,    35,    36,    37,    38,    35,    36,
      37,    38,     0,    49,     0,     0,     0,    68
};

static const yytype_int8 yycheck[] =
{
       0,    10,    10,    17,    18,    19,    20,    16,    16,    25,
      10,    11,     0,    13,    14,    29,    19,    20,    10,    19,
      24,    17,    18,    19,    20,    24,    10,     0,    24,    -1,
      30,    27,    -1,    -1,    -1,    35,    36,    37,    38,    -1,
      -1,    -1,    17,    18,    19,    20,    -1,    -1,    48,    -1,
      50,    26,    27,    17,    18,    19,    20,    57,    -1,     3,
       4,     5,     6,     7,     8,     9,    66,    11,    -1,    13,
      14,    15,    -1,    17,    18,    17,    18,    19,    20,    23,
      24,    25,    24,    27,    28,     3,     4,     5,     6,     7,
       8,    -1,    -1,    11,    -1,    13,    14,    15,    -1,    17,
      18,    17,    18,    19,    20,    23,    24,    25,    24,    27,
      28,     3,    -1,     5,     6,     7,     8,    -1,    -1,    11,
      -1,    13,    14,    15,    -1,    17,    18,    -1,    -1,    -1,
      -1,    23,    24,    25,    -1,     3,    28,     5,     6,     7,
       8,    -1,    -1,    11,    -1,    13,    14,    15,    -1,    17,
      18,    -1,    -1,    -1,    -1,    23,    24,    25,    -1,     3,
      28,     5,     6,     7,     8,    -1,    -1,    11,    -1,    13,
      14,    15,    -1,    17,    18,    -1,    -1,    -1,    -1,    23,
      -1,    25,    -1,     3,    28,     5,     6,     7,     8,    -1,
      -1,    11,    -1,    13,    14,    15,    -1,    17,    18,    -1,
      -1,    -1,    -1,    23,    -1,    25,    -1,    -1,    28,    17,
      18,    19,    20,    17,    18,    19,    20,    -1,    26,    27,
      -1,    -1,    -1,    27,    17,    18,    19,    20,    17,    18,
      19,    20,    -1,    26,    -1,    -1,    -1,    26
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int8 yystos[] =
{
       0,     3,     5,     6,     7,     8,    11,    13,    14,    15,
      17,    18,    23,    25,    28,    31,    32,    33,    34,    25,
      10,    16,    15,    23,    32,    33,    32,     4,     9,    24,
      27,    32,    32,    32,     0,    17,    18,    19,    20,    10,
      16,    32,    10,    24,    24,    24,    32,    24,    27,    26,
      27,    32,    32,    32,    32,    10,    26,    27,    24,    24,
      32,    32,    32,    24,    29,    26,    27,    32,    26
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr1[] =
{
       0,    30,    31,    31,    31,    31,    31,    31,    31,    31,
      32,    32,    32,    32,    32,    32,    32,    32,    32,    32,
      32,    32,    32,    32,    32,    32,    32,    33,    33,    33,
      33,    33,    33,    33,    33,    34,    34,    34
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     1,     2,     3,     2,     2,     3,     2,     3,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     3,
       3,     3,     3,     2,     2,     1,     3,     3,     5,     2,
       3,     3,     4,     4,     5,     4,     6,     8
};


enum { YYENOMEM = -2 };

#define yyerrok         (yyerrstatus = 0)
#define yyclearin       (yychar = YYEMPTY)

#define YYACCEPT        goto yyacceptlab
#define YYABORT         goto yyabortlab
#define YYERROR         goto yyerrorlab
#define YYNOMEM         goto yyexhaustedlab


#define YYRECOVERING()  (!!yyerrstatus)

#define YYBACKUP(Token, Value)                                    \
  do                                                              \
    if (yychar == YYEMPTY)                                        \
      {                                                           \
        yychar = (Token);                                         \
        yylval = (Value);                                         \
        YYPOPSTACK (yylen);                                       \
        yystate = *yyssp;                                         \
        goto yybackup;                                            \
      }                                                           \
    else                                                          \
      {                                                           \
        yyerror (scanner, context, YY_("syntax error: cannot back up")); \
        YYERROR;                                                  \
      }                                                           \
  while (0)

/* Backward compatibility with an undocumented macro.
   Use YYerror or YYUNDEF. */
#define YYERRCODE YYUNDEF


/* Enable debugging if requested.  */
#if YYDEBUG

# ifndef YYFPRINTF
#  include <stdio.h> /* INFRINGES ON USER NAME SPACE */
#  define YYFPRINTF fprintf
# endif

# define YYDPRINTF(Args)                        \
do {                                            \
  if (yydebug)                                  \
    YYFPRINTF Args;                             \
} while (0)




# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)                    \
do {                                                                      \
  if (yydebug)                                                            \
    {                                                                     \
      YYFPRINTF (stderr, "%s ", Title);                                   \
      yy_symbol_print (stderr,                                            \
                  Kind, Value, scanner, context); \
      YYFPRINTF (stderr, "\n");                                           \
    }                                                                     \
} while (0)


/*-----------------------------------.
| Print this symbol's value on YYO.  |
`-----------------------------------*/

static void
yy_symbol_value_print (FILE *yyo,
                       yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep, void *scanner, void *context)
{
  FILE *yyoutput = yyo;
  YY_USE (yyoutput);
  YY_USE (scanner);
  YY_USE (context);
  if (!yyvaluep)
    return;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/*---------------------------.
| Print this symbol on YYO.  |
`---------------------------*/

static void
yy_symbol_print (FILE *yyo,
                 yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep, void *scanner, void *context)
{
  YYFPRINTF (yyo, "%s %s (",
             yykind < YYNTOKENS ? "token" : "nterm", yysymbol_name (yykind));

  yy_symbol_value_print (yyo, yykind, yyvaluep, scanner, context);
  YYFPRINTF (yyo, ")");
}

/*------------------------------------------------------------------.
| yy_stack_print -- Print the state stack from its BOTTOM up to its |
| TOP (included).                                                   |
`------------------------------------------------------------------*/

static void
yy_stack_print (yy_state_t *yybottom, yy_state_t *yytop)
{
  YYFPRINTF (stderr, "Stack now");
  for (; yybottom <= yytop; yybottom++)
    {
      int yybot = *yybottom;
      YYFPRINTF (stderr, " %d", yybot);
    }
  YYFPRINTF (stderr, "\n");
}

# define YY_STACK_PRINT(Bottom, Top)                            \
do {                                                            \
  if (yydebug)                                                  \
    yy_stack_print ((Bottom), (Top));                           \
} while (0)


/*------------------------------------------------.
| Report that the YYRULE is going to be reduced.  |
`------------------------------------------------*/

static void
yy_reduce_print (yy_state_t *yyssp, YYSTYPE *yyvsp,
                 int yyrule, void *scanner, void *context)
{
  int yylno = yyrline[yyrule];
  int yynrhs = yyr2[yyrule];
  int yyi;
  YYFPRINTF (stderr, "Reducing stack by rule %d (line %d):\n",
             yyrule - 1, yylno);
  /* The symbols being reduced.  */
  for (yyi = 0; yyi < yynrhs; yyi++)
    {
      YYFPRINTF (stderr, "   $%d = ", yyi + 1);
      yy_symbol_print (stderr,
                       YY_ACCESSING_SYMBOL (+yyssp[yyi + 1 - yynrhs]),
                       &yyvsp[(yyi + 1) - (yynrhs)], scanner, context);
      YYFPRINTF (stderr, "\n");
    }
}

# define YY_REDUCE_PRINT(Rule)          \
do {                                    \
  if (yydebug)                          \
    yy_reduce_print (yyssp, yyvsp, Rule, scanner, context); \
} while (0)

/* Nonzero means print parse trace.  It is left uninitialized so that
   multiple parsers can coexist.  */
int yydebug;
#else /* !YYDEBUG */
# define YYDPRINTF(Args) ((void) 0)
# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)
# define YY_STACK_PRINT(Bottom, Top)
# define YY_REDUCE_PRINT(Rule)
#endif /* !YYDEBUG */


/* YYINITDEPTH -- initial size of the parser's stacks.  */
#ifndef YYINITDEPTH
# define YYINITDEPTH 200
#endif

/* YYMAXDEPTH -- maximum size the stacks can grow to (effective only
   if the built-in stack extension method is used).

   Do not make this value too large; the results are undefined if
   YYSTACK_ALLOC_MAXIMUM < YYSTACK_BYTES (YYMAXDEPTH)
   evaluated with infinite-precision integer arithmetic.  */

#ifndef YYMAXDEPTH
# define YYMAXDEPTH 10000
#endif






/*-----------------------------------------------.
| Release the memory associated to this symbol.  |
`-----------------------------------------------*/

static void
yydestruct (const char *yymsg,
            yysymbol_kind_t yykind, YYSTYPE *yyvaluep, void *scanner, void *context)
{
  YY_USE (yyvaluep);
  YY_USE (scanner);
  YY_USE (context);
  if (!yymsg)
    yymsg = "Deleting";
  YY_SYMBOL_PRINT (yymsg, yykind, yyvaluep, yylocationp);

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  switch (yykind)
    {
    case YYSYMBOL_expression: /* expression  */
#line 1259 "gaol_interval_parser.ypp"
            { gaol_release(((*yyvaluep).expr)); }
#line 2222 "y.tab.c"
        break;

    case YYSYMBOL_literal: /* literal  */
#line 1259 "gaol_interval_parser.ypp"
            { gaol_release(((*yyvaluep).expr)); }
#line 2228 "y.tab.c"
        break;

    case YYSYMBOL_function_call: /* function_call  */
#line 1259 "gaol_interval_parser.ypp"
            { gaol_release(((*yyvaluep).expr)); }
#line 2234 "y.tab.c"
        break;

      default:
        break;
    }
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}






/*----------.
| yyparse.  |
`----------*/

int
yyparse (void *scanner, void *context)
{
/* Lookahead token kind.  */
int yychar;


/* The semantic value of the lookahead symbol.  */
/* Default value used for initialization, for pacifying older GCCs
   or non-GCC compilers.  */
YY_INITIAL_VALUE (static YYSTYPE yyval_default;)
YYSTYPE yylval YY_INITIAL_VALUE (= yyval_default);

    /* Number of syntax errors so far.  */
    int yynerrs = 0;

    yy_state_fast_t yystate = 0;
    /* Number of tokens to shift before error messages enabled.  */
    int yyerrstatus = 0;

    /* Refer to the stacks through separate pointers, to allow yyoverflow
       to reallocate them elsewhere.  */

    /* Their size.  */
    YYPTRDIFF_T yystacksize = YYINITDEPTH;

    /* The state stack: array, bottom, top.  */
    yy_state_t yyssa[YYINITDEPTH];
    yy_state_t *yyss = yyssa;
    yy_state_t *yyssp = yyss;

    /* The semantic value stack: array, bottom, top.  */
    YYSTYPE yyvsa[YYINITDEPTH];
    YYSTYPE *yyvs = yyvsa;
    YYSTYPE *yyvsp = yyvs;

  int yyn;
  /* The return value of yyparse.  */
  int yyresult;
  /* Lookahead symbol kind.  */
  yysymbol_kind_t yytoken = YYSYMBOL_YYEMPTY;
  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;



#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N))

  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yychar = YYEMPTY; /* Cause a token to be read.  */

  goto yysetstate;


/*------------------------------------------------------------.
| yynewstate -- push a new state, which is found in yystate.  |
`------------------------------------------------------------*/
yynewstate:
  /* In all cases, when you get here, the value and location stacks
     have just been pushed.  So pushing a state here evens the stacks.  */
  yyssp++;


/*--------------------------------------------------------------------.
| yysetstate -- set current state (the top of the stack) to yystate.  |
`--------------------------------------------------------------------*/
yysetstate:
  YYDPRINTF ((stderr, "Entering state %d\n", yystate));
  YY_ASSERT (0 <= yystate && yystate < YYNSTATES);
  YY_IGNORE_USELESS_CAST_BEGIN
  *yyssp = YY_CAST (yy_state_t, yystate);
  YY_IGNORE_USELESS_CAST_END
  YY_STACK_PRINT (yyss, yyssp);

  if (yyss + yystacksize - 1 <= yyssp)
#if !defined yyoverflow && !defined YYSTACK_RELOCATE
    YYNOMEM;
#else
    {
      /* Get the current used size of the three stacks, in elements.  */
      YYPTRDIFF_T yysize = yyssp - yyss + 1;

# if defined yyoverflow
      {
        /* Give user a chance to reallocate the stack.  Use copies of
           these so that the &'s don't force the real ones into
           memory.  */
        yy_state_t *yyss1 = yyss;
        YYSTYPE *yyvs1 = yyvs;

        /* Each stack pointer address is followed by the size of the
           data in use in that stack, in bytes.  This used to be a
           conditional around just the two extra args, but that might
           be undefined if yyoverflow is a macro.  */
        yyoverflow (YY_("memory exhausted"),
                    &yyss1, yysize * YYSIZEOF (*yyssp),
                    &yyvs1, yysize * YYSIZEOF (*yyvsp),
                    &yystacksize);
        yyss = yyss1;
        yyvs = yyvs1;
      }
# else /* defined YYSTACK_RELOCATE */
      /* Extend the stack our own way.  */
      if (YYMAXDEPTH <= yystacksize)
        YYNOMEM;
      yystacksize *= 2;
      if (YYMAXDEPTH < yystacksize)
        yystacksize = YYMAXDEPTH;

      {
        yy_state_t *yyss1 = yyss;
        union yyalloc *yyptr =
          YY_CAST (union yyalloc *,
                   YYSTACK_ALLOC (YY_CAST (YYSIZE_T, YYSTACK_BYTES (yystacksize))));
        if (! yyptr)
          YYNOMEM;
        YYSTACK_RELOCATE (yyss_alloc, yyss);
        YYSTACK_RELOCATE (yyvs_alloc, yyvs);
#  undef YYSTACK_RELOCATE
        if (yyss1 != yyssa)
          YYSTACK_FREE (yyss1);
      }
# endif

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;

      YY_IGNORE_USELESS_CAST_BEGIN
      YYDPRINTF ((stderr, "Stack size increased to %ld\n",
                  YY_CAST (long, yystacksize)));
      YY_IGNORE_USELESS_CAST_END

      if (yyss + yystacksize - 1 <= yyssp)
        YYABORT;
    }
#endif /* !defined yyoverflow && !defined YYSTACK_RELOCATE */


  if (yystate == YYFINAL)
    YYACCEPT;

  goto yybackup;


/*-----------.
| yybackup.  |
`-----------*/
yybackup:
  /* Do appropriate processing given the current state.  Read a
     lookahead token if we need one and don't already have one.  */

  /* First try to decide what to do without reference to lookahead token.  */
  yyn = yypact[yystate];
  if (yypact_value_is_default (yyn))
    goto yydefault;

  /* Not known => get a lookahead token if don't already have one.  */

  /* YYCHAR is either empty, or end-of-input, or a valid lookahead.  */
  if (yychar == YYEMPTY)
    {
      YYDPRINTF ((stderr, "Reading a token\n"));
      yychar = yylex (&yylval, scanner);
    }

  if (yychar <= YYEOF)
    {
      yychar = YYEOF;
      yytoken = YYSYMBOL_YYEOF;
      YYDPRINTF ((stderr, "Now at end of input.\n"));
    }
  else if (yychar == YYerror)
    {
      /* The scanner already issued an error message, process directly
         to error recovery.  But do not keep the error token as
         lookahead, it is too special and may lead us to an endless
         loop in error recovery. */
      yychar = YYUNDEF;
      yytoken = YYSYMBOL_YYerror;
      goto yyerrlab1;
    }
  else
    {
      yytoken = YYTRANSLATE (yychar);
      YY_SYMBOL_PRINT ("Next token is", yytoken, &yylval, &yylloc);
    }

  /* If the proper action on seeing token YYTOKEN is to reduce or to
     detect an error, take that action.  */
  yyn += yytoken;
  if (yyn < 0 || YYLAST < yyn || yycheck[yyn] != yytoken)
    goto yydefault;
  yyn = yytable[yyn];
  if (yyn <= 0)
    {
      if (yytable_value_is_error (yyn))
        goto yyerrlab;
      yyn = -yyn;
      goto yyreduce;
    }

  /* Count tokens shifted since error; after three, turn off error
     status.  */
  if (yyerrstatus)
    yyerrstatus--;

  /* Shift the lookahead token.  */
  YY_SYMBOL_PRINT ("Shifting", yytoken, &yylval, &yylloc);
  yystate = yyn;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END

  /* Discard the shifted token.  */
  yychar = YYEMPTY;
  goto yynewstate;


/*-----------------------------------------------------------.
| yydefault -- do the default action for the current state.  |
`-----------------------------------------------------------*/
yydefault:
  yyn = yydefact[yystate];
  if (yyn == 0)
    goto yyerrlab;
  goto yyreduce;


/*-----------------------------.
| yyreduce -- do a reduction.  |
`-----------------------------*/
yyreduce:
  /* yyn is the number of a rule to reduce with.  */
  yylen = yyr2[yyn];

  /* If YYLEN is nonzero, implement the default value of the action:
     '$$ = $1'.

     Otherwise, the following line sets YYVAL to garbage.
     This behavior is undocumented and Bison
     users should not rely upon it.  Assigning to YYVAL
     unconditionally makes the parser a bit smaller, and it avoids a
     GCC warning that YYVAL may be used uninitialized.  */
  yyval = yyvsp[1-yylen];


  YY_REDUCE_PRINT (yyn);
  switch (yyn)
    {
  case 2: /* itv_expr: expression  */
#line 1274 "gaol_interval_parser.ypp"
                                                        { if (!gaol_result(context,(yyvsp[0].expr))) YYABORT; }
#line 2510 "y.tab.c"
    break;

  case 3: /* itv_expr: literal DECORATION  */
#line 1275 "gaol_interval_parser.ypp"
                                                        { if (!gaol_suffixed_result(context,(yyvsp[-1].expr),true,(yyvsp[0].dec),false)) YYABORT; }
#line 2516 "y.tab.c"
    break;

  case 4: /* itv_expr: literal DECORATION IOTA_MARK  */
#line 1276 "gaol_interval_parser.ypp"
                                                        { if (!gaol_suffixed_result(context,(yyvsp[-2].expr),true,(yyvsp[-1].dec),true)) YYABORT; }
#line 2522 "y.tab.c"
    break;

  case 5: /* itv_expr: literal IOTA_MARK  */
#line 1277 "gaol_interval_parser.ypp"
                                                        { if (!gaol_suffixed_result(context,(yyvsp[-1].expr),false,::gaol_core::decoration::ill,true)) YYABORT; }
#line 2528 "y.tab.c"
    break;

  case 6: /* itv_expr: UNCERTAIN_CST DECORATION  */
#line 1278 "gaol_interval_parser.ypp"
                                                        { if (!gaol_suffixed_uncertain(context,interval((yyvsp[-1].itv).l,(yyvsp[-1].itv).r,::gaol_detail::silent),true,(yyvsp[0].dec),false)) YYABORT; }
#line 2534 "y.tab.c"
    break;

  case 7: /* itv_expr: UNCERTAIN_CST DECORATION IOTA_MARK  */
#line 1279 "gaol_interval_parser.ypp"
                                                        { if (!gaol_suffixed_uncertain(context,interval((yyvsp[-2].itv).l,(yyvsp[-2].itv).r,::gaol_detail::silent),true,(yyvsp[-1].dec),true)) YYABORT; }
#line 2540 "y.tab.c"
    break;

  case 8: /* itv_expr: UNCERTAIN_CST IOTA_MARK  */
#line 1280 "gaol_interval_parser.ypp"
                                                        { if (!gaol_suffixed_uncertain(context,interval((yyvsp[-1].itv).l,(yyvsp[-1].itv).r,::gaol_detail::silent),false,::gaol_core::decoration::ill,true)) YYABORT; }
#line 2546 "y.tab.c"
    break;

  case 9: /* itv_expr: '[' NAI_STR ']'  */
#line 1281 "gaol_interval_parser.ypp"
                                                        { if (!gaol_nai_result(context)) YYABORT; }
#line 2552 "y.tab.c"
    break;

  case 10: /* expression: NUMBER  */
#line 1289 "gaol_interval_parser.ypp"
                                                        { if (((yyval.expr) = gaol_number(context,(yyvsp[0].d))) == 0) YYABORT; }
#line 2558 "y.tab.c"
    break;

  case 11: /* expression: DMIN_STR  */
#line 1290 "gaol_interval_parser.ypp"
                                                        { if (((yyval.expr) = gaol_number(context,std::numeric_limits<double>::min())) == 0) YYABORT; }
#line 2564 "y.tab.c"
    break;

  case 12: /* expression: DMAX_STR  */
#line 1291 "gaol_interval_parser.ypp"
                                                        { if (((yyval.expr) = gaol_number(context,std::numeric_limits<double>::max())) == 0) YYABORT; }
#line 2570 "y.tab.c"
    break;

  case 13: /* expression: INFINITY_STR  */
#line 1292 "gaol_interval_parser.ypp"
                                                        { if (((yyval.expr) = gaol_number(context,GAOL_INFINITY)) == 0) YYABORT; }
#line 2576 "y.tab.c"
    break;

  case 14: /* expression: PI_STR  */
#line 1293 "gaol_interval_parser.ypp"
                                                        { if (((yyval.expr) = gaol_inside_number(context,interval::pi(),0)) == 0) YYABORT; }
#line 2582 "y.tab.c"
    break;

  case 15: /* expression: INTERVAL_CST  */
#line 1294 "gaol_interval_parser.ypp"
                                                        { if (((yyval.expr) = gaol_inside_number(context,interval((yyvsp[0].num).l,(yyvsp[0].num).r,::gaol_detail::silent),(yyvsp[0].num).id)) == 0) YYABORT; }
#line 2588 "y.tab.c"
    break;

  case 16: /* expression: UNCERTAIN_CST  */
#line 1295 "gaol_interval_parser.ypp"
                                                        { if (((yyval.expr) = gaol_uncertain_number(context,interval((yyvsp[0].itv).l,(yyvsp[0].itv).r,::gaol_detail::silent))) == 0) YYABORT; }
#line 2594 "y.tab.c"
    break;

  case 17: /* expression: EMPTY_STR  */
#line 1296 "gaol_interval_parser.ypp"
                                                        { if (((yyval.expr) = gaol_constant(context,interval::emptyset())) == 0) YYABORT; }
#line 2600 "y.tab.c"
    break;

  case 18: /* expression: literal  */
#line 1297 "gaol_interval_parser.ypp"
                                                        { (yyval.expr) = (yyvsp[0].expr); }
#line 2606 "y.tab.c"
    break;

  case 19: /* expression: expression '+' expression  */
#line 1298 "gaol_interval_parser.ypp"
                                                        { if (((yyval.expr) = gaol_operation(context,'+',(yyvsp[-2].expr),(yyvsp[0].expr))) == 0) YYABORT; }
#line 2612 "y.tab.c"
    break;

  case 20: /* expression: expression '-' expression  */
#line 1299 "gaol_interval_parser.ypp"
                                                        { if (((yyval.expr) = gaol_operation(context,'-',(yyvsp[-2].expr),(yyvsp[0].expr))) == 0) YYABORT; }
#line 2618 "y.tab.c"
    break;

  case 21: /* expression: expression '*' expression  */
#line 1300 "gaol_interval_parser.ypp"
                                                        { if (((yyval.expr) = gaol_operation(context,'*',(yyvsp[-2].expr),(yyvsp[0].expr))) == 0) YYABORT; }
#line 2624 "y.tab.c"
    break;

  case 22: /* expression: expression '/' expression  */
#line 1301 "gaol_interval_parser.ypp"
                                                        { if (((yyval.expr) = gaol_operation(context,'/',(yyvsp[-2].expr),(yyvsp[0].expr))) == 0) YYABORT; }
#line 2630 "y.tab.c"
    break;

  case 23: /* expression: '-' expression  */
#line 1302 "gaol_interval_parser.ypp"
                                                        { if (((yyval.expr) = gaol_negation(context,(yyvsp[0].expr))) == 0) YYABORT; }
#line 2636 "y.tab.c"
    break;

  case 24: /* expression: '+' expression  */
#line 1303 "gaol_interval_parser.ypp"
                                                        { (yyval.expr) = (yyvsp[0].expr); }
#line 2642 "y.tab.c"
    break;

  case 25: /* expression: function_call  */
#line 1304 "gaol_interval_parser.ypp"
                                                        { (yyval.expr) = (yyvsp[0].expr); }
#line 2648 "y.tab.c"
    break;

  case 26: /* expression: '(' expression ')'  */
#line 1305 "gaol_interval_parser.ypp"
                                                        { (yyval.expr) = (yyvsp[-1].expr); }
#line 2654 "y.tab.c"
    break;

  case 27: /* literal: '[' expression ']'  */
#line 1314 "gaol_interval_parser.ypp"
                                                        { if (((yyval.expr) = gaol_literal(context,gaol_point,(yyvsp[-1].expr),0)) == 0) YYABORT; }
#line 2660 "y.tab.c"
    break;

  case 28: /* literal: '[' expression ',' expression ']'  */
#line 1315 "gaol_interval_parser.ypp"
                                                        { if (((yyval.expr) = gaol_literal(context,gaol_bounded,(yyvsp[-3].expr),(yyvsp[-1].expr))) == 0) YYABORT; }
#line 2666 "y.tab.c"
    break;

  case 29: /* literal: '[' ']'  */
#line 1316 "gaol_interval_parser.ypp"
                                                        { if (((yyval.expr) = gaol_constant(context,interval::emptyset())) == 0) YYABORT; }
#line 2672 "y.tab.c"
    break;

  case 30: /* literal: '[' ENTIRE_STR ']'  */
#line 1317 "gaol_interval_parser.ypp"
                                                        { if (((yyval.expr) = gaol_entire(context)) == 0) YYABORT; }
#line 2678 "y.tab.c"
    break;

  case 31: /* literal: '[' ',' ']'  */
#line 1318 "gaol_interval_parser.ypp"
                                                        { if (((yyval.expr) = gaol_entire(context)) == 0) YYABORT; }
#line 2684 "y.tab.c"
    break;

  case 32: /* literal: '[' expression ',' ']'  */
#line 1319 "gaol_interval_parser.ypp"
                                                        { if (((yyval.expr) = gaol_literal(context,gaol_left_only,(yyvsp[-2].expr),0)) == 0) YYABORT; }
#line 2690 "y.tab.c"
    break;

  case 33: /* literal: '[' ',' expression ']'  */
#line 1320 "gaol_interval_parser.ypp"
                                                        { if (((yyval.expr) = gaol_literal(context,gaol_right_only,0,(yyvsp[-1].expr))) == 0) YYABORT; }
#line 2696 "y.tab.c"
    break;

  case 34: /* literal: '<' expression ',' expression '>'  */
#line 1321 "gaol_interval_parser.ypp"
                                                        { if (((yyval.expr) = gaol_literal(context,gaol_degenerate,(yyvsp[-3].expr),(yyvsp[-1].expr))) == 0) YYABORT; }
#line 2702 "y.tab.c"
    break;

  case 35: /* function_call: FUNCTION_NAME '(' expression ')'  */
#line 1325 "gaol_interval_parser.ypp"
                                                        { if (((yyval.expr) = gaol_call(context,(yyvsp[-3].fn),1,(yyvsp[-1].expr),0,0)) == 0) YYABORT; }
#line 2708 "y.tab.c"
    break;

  case 36: /* function_call: FUNCTION_NAME '(' expression ',' expression ')'  */
#line 1327 "gaol_interval_parser.ypp"
                                                        { if (((yyval.expr) = gaol_call(context,(yyvsp[-5].fn),2,(yyvsp[-3].expr),(yyvsp[-1].expr),0)) == 0) YYABORT; }
#line 2714 "y.tab.c"
    break;

  case 37: /* function_call: FUNCTION_NAME '(' expression ',' expression ',' expression ')'  */
#line 1329 "gaol_interval_parser.ypp"
                                                        { if (((yyval.expr) = gaol_call(context,(yyvsp[-7].fn),3,(yyvsp[-5].expr),(yyvsp[-3].expr),(yyvsp[-1].expr))) == 0) YYABORT; }
#line 2720 "y.tab.c"
    break;


#line 2724 "y.tab.c"

      default: break;
    }
  /* User semantic actions sometimes alter yychar, and that requires
     that yytoken be updated with the new translation.  We take the
     approach of translating immediately before every use of yytoken.
     One alternative is translating here after every semantic action,
     but that translation would be missed if the semantic action invokes
     YYABORT, YYACCEPT, or YYERROR immediately after altering yychar or
     if it invokes YYBACKUP.  In the case of YYABORT or YYACCEPT, an
     incorrect destructor might then be invoked immediately.  In the
     case of YYERROR or YYBACKUP, subsequent parser actions might lead
     to an incorrect destructor call or verbose syntax error message
     before the lookahead is translated.  */
  YY_SYMBOL_PRINT ("-> $$ =", YY_CAST (yysymbol_kind_t, yyr1[yyn]), &yyval, &yyloc);

  YYPOPSTACK (yylen);
  yylen = 0;

  *++yyvsp = yyval;

  /* Now 'shift' the result of the reduction.  Determine what state
     that goes to, based on the state we popped back to and the rule
     number reduced by.  */
  {
    const int yylhs = yyr1[yyn] - YYNTOKENS;
    const int yyi = yypgoto[yylhs] + *yyssp;
    yystate = (0 <= yyi && yyi <= YYLAST && yycheck[yyi] == *yyssp
               ? yytable[yyi]
               : yydefgoto[yylhs]);
  }

  goto yynewstate;


/*--------------------------------------.
| yyerrlab -- here on detecting error.  |
`--------------------------------------*/
yyerrlab:
  /* Make sure we have latest lookahead translation.  See comments at
     user semantic actions for why this is necessary.  */
  yytoken = yychar == YYEMPTY ? YYSYMBOL_YYEMPTY : YYTRANSLATE (yychar);
  /* If not already recovering from an error, report this error.  */
  if (!yyerrstatus)
    {
      ++yynerrs;
      yyerror (scanner, context, YY_("syntax error"));
    }

  if (yyerrstatus == 3)
    {
      /* If just tried and failed to reuse lookahead token after an
         error, discard it.  */

      if (yychar <= YYEOF)
        {
          /* Return failure if at end of input.  */
          if (yychar == YYEOF)
            YYABORT;
        }
      else
        {
          yydestruct ("Error: discarding",
                      yytoken, &yylval, scanner, context);
          yychar = YYEMPTY;
        }
    }

  /* Else will try to reuse lookahead token after shifting the error
     token.  */
  goto yyerrlab1;


/*---------------------------------------------------.
| yyerrorlab -- error raised explicitly by YYERROR.  |
`---------------------------------------------------*/
yyerrorlab:
  /* Pacify compilers when the user code never invokes YYERROR and the
     label yyerrorlab therefore never appears in user code.  */
  if (0)
    YYERROR;
  ++yynerrs;

  /* Do not reclaim the symbols of the rule whose action triggered
     this YYERROR.  */
  YYPOPSTACK (yylen);
  yylen = 0;
  YY_STACK_PRINT (yyss, yyssp);
  yystate = *yyssp;
  goto yyerrlab1;


/*-------------------------------------------------------------.
| yyerrlab1 -- common code for both syntax error and YYERROR.  |
`-------------------------------------------------------------*/
yyerrlab1:
  yyerrstatus = 3;      /* Each real token shifted decrements this.  */

  /* Pop stack until we find a state that shifts the error token.  */
  for (;;)
    {
      yyn = yypact[yystate];
      if (!yypact_value_is_default (yyn))
        {
          yyn += YYSYMBOL_YYerror;
          if (0 <= yyn && yyn <= YYLAST && yycheck[yyn] == YYSYMBOL_YYerror)
            {
              yyn = yytable[yyn];
              if (0 < yyn)
                break;
            }
        }

      /* Pop the current state because it cannot handle the error token.  */
      if (yyssp == yyss)
        YYABORT;


      yydestruct ("Error: popping",
                  YY_ACCESSING_SYMBOL (yystate), yyvsp, scanner, context);
      YYPOPSTACK (1);
      yystate = *yyssp;
      YY_STACK_PRINT (yyss, yyssp);
    }

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END


  /* Shift the error token.  */
  YY_SYMBOL_PRINT ("Shifting", YY_ACCESSING_SYMBOL (yyn), yyvsp, yylsp);

  yystate = yyn;
  goto yynewstate;


/*-------------------------------------.
| yyacceptlab -- YYACCEPT comes here.  |
`-------------------------------------*/
yyacceptlab:
  yyresult = 0;
  goto yyreturnlab;


/*-----------------------------------.
| yyabortlab -- YYABORT comes here.  |
`-----------------------------------*/
yyabortlab:
  yyresult = 1;
  goto yyreturnlab;


/*-----------------------------------------------------------.
| yyexhaustedlab -- YYNOMEM (memory exhaustion) comes here.  |
`-----------------------------------------------------------*/
yyexhaustedlab:
  yyerror (scanner, context, YY_("memory exhausted"));
  yyresult = 2;
  goto yyreturnlab;


/*----------------------------------------------------------.
| yyreturnlab -- parsing is finished, clean up and return.  |
`----------------------------------------------------------*/
yyreturnlab:
  if (yychar != YYEMPTY)
    {
      /* Make sure we have latest lookahead translation.  See comments at
         user semantic actions for why this is necessary.  */
      yytoken = YYTRANSLATE (yychar);
      yydestruct ("Cleanup: discarding lookahead",
                  yytoken, &yylval, scanner, context);
    }
  /* Do not reclaim the symbols of the rule whose action triggered
     this YYABORT or YYACCEPT.  */
  YYPOPSTACK (yylen);
  YY_STACK_PRINT (yyss, yyssp);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
                  YY_ACCESSING_SYMBOL (+*yyssp), yyvsp, scanner, context);
      YYPOPSTACK (1);
    }
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif

  return yyresult;
}

#line 1332 "gaol_interval_parser.ypp"


void gaol_error_bison(void *, void *context, const char *)
{
  gaol_context(context)->ok = false; // An error occurred
}

/*
  Reads the n characters at s, NUL characters included, with the names of
  functions given: returns true, with out set to the interval read, if they
  are an expression, and false, with out unchanged, otherwise. Throws again
  the exception an action or the lexer raised, and std::bad_alloc when the
  stack of the parser could not grow (GAOL v5). Its scanner and its context
  are its own, and several threads call it at once. signals is set to the
  exceptions of IEEE 1788-2015 its literals call for, which it signals not
  itself: the reader calling it does, after it (gaol_core::signal_reading(),
  GAOL v5). With decorated, the string may be a decorated literal too, and
  *decorated is set to what it says beside its interval.
*/
bool gaol_core::gaol_parse_string(const char *const s, std::size_t n, interval& out, ::gaol_core::parsing_names names,
                                  ::gaol_core::literal_signals& signals, ::gaol_core::decorated_text *decorated)
{
  gaol_parsing_context context;
  context.ok = false;
  context.decorated = decorated;
  if (decorated != 0) {
    decorated->iota = false;
    decorated->nai = false;
    decorated->suffixed = false;
    decorated->unbounded = false;
    decorated->suffix = ::gaol_core::decoration::ill;
  }
  context.signals.undefined = false;
  context.signals.possibly_undefined = false;
  signals = context.signals;
  context.names = names;
  context.input = s;
  context.input_left = n;
  context.out_of_memory = false;
  context.flex_blocks = 0;
  // Frees the blocks flex has not freed, after the scanner, whatever is thrown
  struct flex_blocks_guard {
    gaol_parsing_context& c;
    ~flex_blocks_guard()
    {
      while (c.flex_blocks != 0) {
        gaol_flex_free(&c, c.flex_blocks + 1);
      }
    }
  } guard = { context };
  void *scanner = gaol_initialize_parsing(&context);
  if (scanner == 0) {
    throw std::bad_alloc();
  }
  int status;
  try {
    status = gaol_parse(scanner, &context);
  } catch (...) {
    // The scanner is freed whatever the parser throws
    gaol_cleanup_parsing(scanner);
    throw;
  }
  gaol_cleanup_parsing(scanner);
  signals = context.signals;
  if (context.exception) {
    // Thrown in the parser, which aborted to free its nodes
    std::rethrow_exception(context.exception);
  }
  if (status == 2 && context.out_of_memory) {
    throw std::bad_alloc();
  }
  if (context.ok) {
    // The infinities read give [dmax, +oo] and [-oo, -dmax] already
    // (gaol/parser/gaol_expr_eval.h): interval(+oo) and interval(-oo) are the empty set
    out = context.result;
  }
  return context.ok;
}
