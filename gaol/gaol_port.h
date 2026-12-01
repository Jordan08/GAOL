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
  \file   gaol_port.h
  \brief  Functions defined for portability, in case they do not exist on one
  platform.

  <long description>

  \author Frederic Goualard, Jordan NININ
  \date   2001-10-03
*/


#ifndef GAOL_PORT_H
#define GAOL_PORT_H

#include "gaol/gaol_config.h"

#include <cmath>
#include <cstdint>
#include <cstring>
#include <limits>

// GAOL_QUIET_UCOMISD: 1 where the quiet comparisons below are ucomisd, through
// _mm_ucomigt_sd() and the others, with Visual C++ and Clang for x86 with SSE2
// (GAOL v5). Always defined, to 0 or 1
#if (defined(_MSC_VER) && !defined(__clang__) && (defined(_M_X64) || (defined(_M_IX86_FP) && _M_IX86_FP >= 2))) \
    || (defined(__clang__) && (defined(__x86_64__) || defined(_M_X64) || defined(__SSE2__)))
#  define GAOL_QUIET_UCOMISD 1
#  include <emmintrin.h>
#else
#  define GAOL_QUIET_UCOMISD 0
#endif

// GAOL_QUIET_FCMP: 1 where they are an asm statement of fcmp, with Clang for
// 64-bit ARM; GAOL_QUIET_KEYS: 1 where the bits of the two doubles are compared,
// as integers, with Clang for the other processors and Visual C++ for 64-bit ARM
// (GAOL v5). Always defined, to 0 or 1; -DGAOL_QUIET_KEYS=1 asks for the last one.
// Neither with Clang in the sources that define GAOL_FLAGS_OF_THE_LIBRARY to 1,
// before this header (gaol/core/gaol_interval_internal.h): with -frounding-math, of
// which Clang has no macro, a comparison of C++ is what it has to be (below), and
// shorter than the asm statement, whose flag Clang 21 writes into a register that
// it tests (inverse() took 10% more and sqrt() 7% on an Apple M2)
#ifndef GAOL_FLAGS_OF_THE_LIBRARY
#  define GAOL_FLAGS_OF_THE_LIBRARY 0
#endif
#if defined(__clang__) && (defined(__aarch64__) || defined(_M_ARM64)) && !GAOL_QUIET_UCOMISD && !GAOL_FLAGS_OF_THE_LIBRARY
#  define GAOL_QUIET_FCMP 1
#else
#  define GAOL_QUIET_FCMP 0
#endif
#ifndef GAOL_QUIET_KEYS
#  if ((defined(__clang__) && !GAOL_FLAGS_OF_THE_LIBRARY) || (defined(_MSC_VER) && !defined(__clang__))) \
      && !GAOL_QUIET_UCOMISD && !GAOL_QUIET_FCMP
#    define GAOL_QUIET_KEYS 1
#  else
#    define GAOL_QUIET_KEYS 0
#  endif
#endif

/* GAOL_FP_REGISTER_ASM(x): an empty asm statement that leaves the double x in a
   register of the floating-point unit of the processor, or in memory, at no
   cost, and gives it back as a value the compiler knows nothing of; with GCC
   and Clang (GAOL v5). GAOL_FPU_SCALAR() of gaol/core/gaol_interval_detail.h
   has GCC make it, and so do the quiet comparisons below. */
#if defined(__GNUC__) || defined(__clang__)
#  if (defined(__x86_64__) || defined(__i386__)) && defined(__SSE2_MATH__)
#    define GAOL_FP_REGISTER_ASM(x) __asm__ ("" : "+x" (x))
#  elif defined(__aarch64__) || (defined(__arm__) && defined(__ARM_FP) && (__ARM_FP & 8))
#    define GAOL_FP_REGISTER_ASM(x) __asm__ ("" : "+w" (x)) // a register that holds a double
#  elif (defined(__powerpc__) || defined(__PPC__)) && !defined(_SOFT_FLOAT) && !defined(__NO_FPRS__)
#    define GAOL_FP_REGISTER_ASM(x) __asm__ ("" : "+d" (x))
#  elif defined(__s390__) || defined(__loongarch_double_float) \
      || (defined(__riscv) && defined(__riscv_flen) && __riscv_flen >= 64) \
      || (defined(__mips__) && defined(__mips_hard_float))
#    define GAOL_FP_REGISTER_ASM(x) __asm__ ("" : "+f" (x))
#  else
#    define GAOL_FP_REGISTER_ASM(x) __asm__ ("" : "+m" (x))
#  endif
#endif

// Alignment on an 'nbytes' bytes boundary
#if defined(_MSC_VER)
#	define GAOL_ALIGN(what,nbytes)	__declspec(align(nbytes)) what
#else
#	define GAOL_ALIGN(what,nbytes) what __attribute__((aligned(nbytes)))
#endif // defined(MSC_VER)
#define GAOL_ALIGN16(what) GAOL_ALIGN(what,16)

// Allocation of 'size' bytes on 'boundary' bytes.
// NOTE: GAOL_MEMALIGN() must return null value if no allocation error
// GAOL_MEMFREE() releases the memory GAOL_MEMALIGN() allocated (operator new
// and operator delete of the SSE2 intervals, gaol_interval_sse_impl.h, and of
// the intervals of floats, gaol/float/gaol_interval2f_impl.h): the two have to
// match.
// gaol_allocator.h, the allocator of the containers that used them too, is
// gone (GAOL v5).
#if defined (__MINGW32__) || defined (_MSC_VER)
/* _aligned_malloc() and _aligned_free(), of the C runtime of Windows: malloc()
   aligns on 8 bytes only on 32-bit Windows, and GAOL's SSE2 intervals need
   memory aligned on 16 bytes. */
#  include <malloc.h>
#  define GAOL_MEMALIGN(buf,boundary,size) (!(buf=_aligned_malloc(size,boundary)))
#  define GAOL_MEMFREE(buf) _aligned_free(buf)
#elif defined (__CYGWIN__) && (defined (__x86_64__) || defined (__i386__))
/* _mm_malloc() and _mm_free() of GCC (<mm_malloc.h>): the <stdlib.h> of Cygwin
   does not declare posix_memalign() under -std=c++11, and GCC's header declares
   it itself (GAOL v5). x86 only: <mm_malloc.h> is the header of GCC for x86. */
#  include <mm_malloc.h>
#  define GAOL_MEMALIGN(buf,boundary,size) (!(buf=_mm_malloc(size,boundary)))
#  define GAOL_MEMFREE(buf) _mm_free(buf)
#elif GAOL_IX86_MACOSX || GAOL_ARM_MACOSX
// According to man page, Intel/MacOSX's malloc aligns correctly for SSE-related types
#  include <stdlib.h>
#  define GAOL_MEMALIGN(buf,boundary,size) (!(buf=malloc(size)))
#  define GAOL_MEMFREE(buf) free(buf)
#else
/* Any other POSIX system, as Linux. _XOPEN_SOURCE is no longer defined again
   here for x86 and ARM (GAOL v5): the code including GAOL had it changed, and
   g++ and clang++ define _GNU_SOURCE there, under which <stdlib.h> declares
   posix_memalign(). */
#  include <stdlib.h>
#  define GAOL_MEMALIGN(buf,boundary,size) posix_memalign(&buf,boundary,size)
#  define GAOL_MEMFREE(buf) free(buf)
#endif


// nextafter and isnan are no longer redefined for Visual C++, which has both
// since Visual Studio 2013, unless the build defined HAVE_NEXTAFTER and
// HAVE_ISNAN (GAOL v5)


namespace gaol_core {

  /*!
    \brief Sign of double

    \return 0 if the argument is positive and 1 otherwise
    \note Returns 1 for -0.0
  */
  extern GAOL_PUBLIC int gaol_signbit(double);


// GAOL_SIZEOF_INT and GAOL_SIZEOF_LONG_LONG_INT come from gaol/gaol_config.h; no build
// defined SIZEOF_LONG_INT, whose branches are gone (GAOL v5)
#if GAOL_SIZEOF_INT==4
#  define GAOL_INT_FOR_DOUBLE int
#else
#  error "Cannot find a 32 bits integer type!"
#endif

#if GAOL_SIZEOF_LONG_LONG_INT==8
#  define GAOL_ULONGLONGINT unsigned long long int
#else
#  error "Cannot find a 64 bits integer type!"
#endif

  typedef union {
    GAOL_ULONGLONGINT i;
    double d;
  } ullidouble;

  typedef union {
    unsigned GAOL_INT_FOR_DOUBLE i[2];
    double d;
  } uintdouble;


// The casts of C of GAOL_HI() and GAOL_LO() are written with those of C++
// (GAOL v5): reinterpret_cast, to a const pointer so that a const double is
// taken too, then const_cast, so that the word stays assignable as before
#define GAOL_WORD_OF_DOUBLE(x)  const_cast<GAOL_INT_FOR_DOUBLE*>(reinterpret_cast<const GAOL_INT_FOR_DOUBLE*>(&(x)))
#if GAOL_WORDS_BIGENDIAN
#  define GAOL_IFBIGENDIAN(a,b)   (a), (b)
#  define GAOL_HI(x) (*GAOL_WORD_OF_DOUBLE(x))
#  define GAOL_LO(x) (*(1+GAOL_WORD_OF_DOUBLE(x)))
#  define GAOL_LO_UINTDOUBLE(a) ((a).i[1])
#  define GAOL_HI_UINTDOUBLE(a) ((a).i[0])
#else
#  define GAOL_IFBIGENDIAN(a,b)   (b), (a)
#  define GAOL_HI(x) *(1+GAOL_WORD_OF_DOUBLE(x))
#  define GAOL_LO(x) *GAOL_WORD_OF_DOUBLE(x)
#  define GAOL_LO_UINTDOUBLE(a) ((a).i[0])
#  define GAOL_HI_UINTDOUBLE(a) ((a).i[1])
#endif

#ifndef GAOL_NAN
  static const uintdouble NaN_val = {{GAOL_IFBIGENDIAN(0x7ff80000, 0x0)}};
#define GAOL_NAN (gaol_core::NaN_val.d)
#endif

  /*
    +oo, a constant of the compiler (GAOL v5). GAOL took the HUGE_VAL of the C
    library, which the UCRT of Windows writes ((double)(float)1e+300): Visual
    C++ folds the conversion, but clang-cl under /fp:strict makes it when the
    program runs, in the rounding direction of the moment, which gives FLT_MAX
    downward or toward zero, and an overflow flag. interval() was then
    [-FLT_MAX, FLT_MAX], interval(1e300) empty, and [1] / [-1, 1] did not
    contain 1e300. GAOL_INFINITY is in the inline code of the public headers,
    hence in the program too. numeric_limits had been put aside for versions
    of libc++ that GAOL no longer builds with; it already gives the infinite
    bounds of the SSE2 intervals.
  */
#define GAOL_INFINITY (std::numeric_limits<double>::infinity())

  /*
    The bounds of pi and pi/2, which interval::pi(), interval::two_pi() and
    interval::half_pi() give (gaol/core/gaol_interval_core.h), written exactly in
    decimal: a literal is converted when compiling, where the unions of GAOL 4
    were read when the program started, by the dynamic initialization of each
    file including this header, and a static object of the program calling
    GAOL before found them 0 (tests/static_initialization.cpp). In gaol_core,
    which the namespace gaol does not take whole, under names with the prefix
    gaol_ (GAOL v5): GAOL 4 declared these doubles in the namespace of GAOL,
    as pi_dn, pi_up, half_pi_dn and half_pi_up, with two_pi, pi, half_pi,
    ln2_dn, ln2_up, two_power_51 and two_power_52, which met the names of the
    program that opened it, a pi of its own being ambiguous. The manual of
    GAOL v5 no longer documents them.
  */
  const double gaol_pi_dn = 3.141592653589793115997963468544185161590576171875;
  const double gaol_pi_up = 3.141592653589793560087173318606801331043243408203125;
  const double gaol_half_pi_dn = 1.5707963267948965579989817342720925807952880859375;
  const double gaol_half_pi_up = 1.5707963267948967800435866593034006655216217041015625;

  /*
    The quiet comparisons of <cmath>, false for a NaN operand, which they
    compare without raising the invalid-operation exception, and which GAOL
    makes wherever a bound may be NaN (GAOL v5): std::isless(),
    std::islessequal(), std::isgreater(), std::isgreaterequal() and
    std::isunordered() are one instruction with GCC and Clang (ucomisd on
    x86), but calls to _dpcomp() of the C library with Visual C++, which made
    x * y and sqrt() 34 to 61% slower once the first comparison of the
    constructors and is_empty() were quiet ones (Visual Studio 2022 and 2026,
    x64, continuous integration). With Visual C++ for x64, and for x86 with
    SSE2, they are therefore ucomisd in line, through _mm_ucomigt_sd() and
    _mm_ucomige_sd(), the operands exchanged for "less", and cmpunordsd for
    std::isunordered(): "greater" and "greater or equal" are false for
    unordered operands with every compiler, where _mm_ucomilt_sd(),
    _mm_ucomile_sd() and _mm_ucomieq_sd() are true for them with GCC 9.4,
    which reads the flags ucomisd sets without its parity flag. Clang for x86
    takes the same intrinsics, for another reason (below; GAOL v5). They are
    those of <cmath> with GCC alone.
    They are in gaol_detail, which holds what GAOL's headers define for their
    own use; it is a namespace of its own, not gaol_core::detail, which the
    namespace gaol took whole: a program with a namespace detail of its own
    writing using namespace gaol; found two, and detail::f() did not compile
    ("reference to 'detail' is ambiguous", GAOL v5 before its release).
  */
} // namespace gaol_core

namespace gaol_detail {
  /*
    What these comparisons need in a program compiled without -frounding-math
    (GAOL v5), which GAOL is compiled with.

    To stay quiet, with Clang: without -frounding-math, a comparison of doubles
    is an operation of LLVM that raises nothing, which it compiles into a
    signaling instruction where that is shorter, cmplesd in
    x.is_empty() ? a : b, cmplepd where it compares the two bounds at once or
    vectorizes a loop, fcmge on 64-bit ARM, fle.d on RISC-V. An empty operand,
    whose bounds are NaN, then raised the invalid-operation exception: with that
    and with bound_bits() below, 190 to 204 checks of the
    tests/rounding_direction.cpp of that time failed on x86-64 with Clang 21 (at -O1 to -O3,
    with and without AVX), 14 and 39 with Clang 18, and 270 on 64-bit ARM with
    Clang 21. With GCC, -frounding-math changes none of these comparisons: it is
    -ftrapping-math, the default, that keeps them quiet.

    To stay right under denormals-are-zero, where the processor finds equal two
    subnormal bounds that are not, with GCC, Clang and Visual C++. Where a
    comparison tells the compiler that the bound x equals a constant C (x == C,
    or x <= C and not x < C), it reads C in the place of x from there on, the bits
    that bound_tied_less() compares included, or x in the place of C:
    x | interval(0x32p-1074, 0x64p-1074) was [200, 200] * 2^-1074 for
    x = [200] * 2^-1074 with GCC 11 to 16, with the flags of GAOL or without them,
    with Clang 17 and 18 without them, and with Visual C++ for 64-bit ARM. A
    constant that is one of several (b ? C : D), and the zero for an operand whose
    sign is known, are such constants too.

    So the compilers know none of the comparisons that have to be so:
    - on x86 with SSE2, Visual C++ and Clang, it is ucomisd, by the intrinsics
      above, which are no comparison to them, nor any other instruction;
    - on 64-bit ARM with Clang, it is fcmp, which is quiet, in an asm statement
      whose result is a flag of the processor, or a register before Clang 17 (but in
      the sources of gaol/core/, which have -frounding-math: above). An
      empty asm statement on one operand, before a comparison of C++, was not
      enough: LLVM made fcmge of the two lanes of it in x.is_empty() ? y : x,
      whose two results are the two lanes of a register, and in four tests or-ed
      together (tests/rounding_direction.cpp);
    - with GCC, whose quiet comparisons of C++ are quiet, the comparisons of bounds
      (opaque_less()...) are the same asm statements, of ucomisd on x86 with SSE2 and
      of fcmp on 64-bit ARM, and elsewhere their operands go through an empty asm
      statement, so that what they tell is told of copies of them;
    - elsewhere the bits of the two doubles are compared as integers (with Clang,
      but in the sources of gaol/core/ again).
    Two constants are compared as the compiler folds them, by the quiet comparisons
    of <cmath>: with -frounding-math, Clang 14 does not fold NaN <= NaN, and computes
    it when the program runs, where it raised the invalid-operation exception in
    interval::emptyset().is_empty() (tests/rounding_direction.cpp). What the program
    compares itself is not GAOL's, and denormals-are-zero may make it false: a
    comparison of GAOL that told the compiler the other half of one, the a <= C of
    is_empty() after a test of the program a < C, had the bound, or the a of the
    program, read as C with GCC 15 (GAOL v5).
  */

  /*!
    The bits of x

    With Clang they go through an empty asm statement, unless they are known
    (GAOL v5): in a program compiled without -frounding-math, LLVM takes x == 0.0
    to tell the bits of x, those of a zero, and a test of these bits to be a
    comparison of x with a zero or with the least normal double, as if no mode
    flushed the subnormals to zero. Under denormals-are-zero, is_zero() of
    [100*2^-1074] was true with Clang 21, and the floor() of a subnormal, inline
    then, wrong with Clang 20.
  */
  GAOL_INLINE std::uint64_t bound_bits(double x)
  {
    std::uint64_t bits;
    std::memcpy(&bits, &x, sizeof bits);
#if defined(__clang__)
    if (!__builtin_constant_p(bits)) {
#  if defined(__LP64__) || defined(_WIN64)
      __asm__ ("" : "+r" (bits));
#  else
      __asm__ ("" : "+m" (bits)); // no register holds it on a 32-bit processor
#  endif
    }
#endif
    return bits;
  }

  //! The order of the doubles that are no NaN, as integers: -0 and +0 are 0
  GAOL_INLINE std::int64_t bound_key(double x)
  {
    const std::uint64_t bits = bound_bits(x);
    const std::int64_t magnitude = static_cast<std::int64_t>(bits & 0x7fffffffffffffffULL);
    return (bits >> 63) != 0 ? -magnitude : magnitude;
  }

#if defined(__GNUC__) || defined(__clang__)
#  define GAOL_BOTH_CONSTANT(x, y) (__builtin_constant_p(x) && __builtin_constant_p(y))
#endif
#if defined(__clang__)
#  define GAOL_FOLDED_OR(x, y, folded, compared) (GAOL_BOTH_CONSTANT(x, y) ? (folded) : (compared))
#else
#  define GAOL_FOLDED_OR(x, y, folded, compared) (compared)
#endif
#if GAOL_QUIET_KEYS
  // The bits of x are those of a NaN
  GAOL_INLINE bool bound_is_nan(double x) { return (bound_bits(x) << 1) > 0xffe0000000000000ULL; }

  GAOL_INLINE bool quiet_unordered(double x, double y) { return bound_is_nan(x) || bound_is_nan(y); }
  GAOL_INLINE bool quiet_less(double x, double y) { return !quiet_unordered(x, y) && bound_key(x) < bound_key(y); }
  GAOL_INLINE bool quiet_less_equal(double x, double y) { return !quiet_unordered(x, y) && bound_key(x) <= bound_key(y); }
  GAOL_INLINE bool opaque_equal(double x, double y) { return !quiet_unordered(x, y) && bound_key(x) == bound_key(y); }
#elif GAOL_QUIET_UCOMISD
  GAOL_INLINE bool quiet_less(double x, double y)
  {
    return GAOL_FOLDED_OR(x, y, std::isless(x, y), _mm_ucomigt_sd(_mm_set_sd(y), _mm_set_sd(x)) != 0);
  }

  GAOL_INLINE bool quiet_less_equal(double x, double y)
  {
    return GAOL_FOLDED_OR(x, y, std::islessequal(x, y), _mm_ucomige_sd(_mm_set_sd(y), _mm_set_sd(x)) != 0);
  }

  GAOL_INLINE bool opaque_equal(double x, double y)
  {
#  if defined(__clang__)
    return GAOL_FOLDED_OR(x, y, x == y, _mm_ucomieq_sd(_mm_set_sd(x), _mm_set_sd(y)) != 0);
#  else
    return quiet_less_equal(x, y) && quiet_less_equal(y, x);
#  endif
  }

  GAOL_INLINE bool quiet_unordered(double x, double y)
  {
#  if defined(__clang__)
    return std::isunordered(x, y); // cmpunordsd and cmpunordpd, quiet, vectorized or not
#  else
    return (_mm_movemask_pd(_mm_cmpunord_sd(_mm_set_sd(x), _mm_set_sd(y))) & 1) != 0;
#  endif
  }
#elif GAOL_QUIET_FCMP
  // The conditions of fcmp that are false for unordered operands, mi (less), ls
  // (less or equal) and eq, and vs, which is true for these alone
#  if defined(__GCC_ASM_FLAG_OUTPUTS__)
#    define GAOL_FCMP_ASM(compared, x, y, condition) \
       __asm__ ("fcmp %d1, %d2" : "=@cc" condition (compared) : "w" (x), "w" (y))
#  else
#    define GAOL_FCMP_ASM(compared, x, y, condition) \
       __asm__ ("fcmp %d1, %d2\n\tcset %w0, " condition : "=r" (compared) : "w" (x), "w" (y) : "cc")
#  endif
#  define GAOL_FCMP(x, y, condition, folded) \
    if (GAOL_BOTH_CONSTANT(x, y)) { \
      return folded; \
    } \
    int compared; \
    GAOL_FCMP_ASM(compared, x, y, condition); \
    return compared != 0

  GAOL_INLINE bool quiet_less(double x, double y) { GAOL_FCMP(x, y, "mi", std::isless(x, y)); }
  GAOL_INLINE bool quiet_less_equal(double x, double y) { GAOL_FCMP(x, y, "ls", std::islessequal(x, y)); }
  GAOL_INLINE bool opaque_equal(double x, double y) { GAOL_FCMP(x, y, "eq", x == y); }
  GAOL_INLINE bool quiet_unordered(double x, double y) { GAOL_FCMP(x, y, "vs", std::isunordered(x, y)); }
#else
  GAOL_INLINE bool quiet_less(double x, double y) { return std::isless(x, y); }
  GAOL_INLINE bool quiet_less_equal(double x, double y) { return std::islessequal(x, y); }
  GAOL_INLINE bool quiet_unordered(double x, double y) { return std::isunordered(x, y); }
#endif

  /*
    opaque_less(), opaque_less_equal() and opaque_equal(): x < y, x <= y and x == y,
    quiet and false for a NaN, which tell the compiler nothing of x and y (above).
    They are the quiet comparisons but with GCC, where those are the comparisons of
    C++: asm statements of ucomisd and fcmp there, whose result is a flag of the
    processor, at the cost of the comparison, for opaque_less() (x &= y of gaol_performance takes 26%
    more and x | y 37% more with GCC 15 for x86-64 where each operand goes through
    an empty asm statement instead, which needs a copy of it: GAOL v5). Both
    operands, and whatever the compiler knows of them: a constant known later, or on
    one path only, is seen by no __builtin_constant_p(), and GCC replaced the
    constant by the bound too.
    On x86, the flags "above or equal" and "no parity" are written to a register by
    the asm statement: where the output of such a statement chooses between two
    numbers of the x87 unit, two long doubles, or two doubles of 32-bit x86, GCC (11,
    14 and 15 tried) makes of these two, or of their negations, an instruction that
    does not exist, fcmovc, fcmovnc, fcmovp or fcmovnp, and the assembler stops
    (tests/rounding_direction.cpp); of "above", it makes fcmova, which is one
    (fcmovnbe). opaque_in_order() is opaque_less_equal() for is_empty(), where that
    byte and its test cost x <= y and x.less(y) 0.2 ns: there, the asm statement
    jumps itself (asm goto), at the cost of the comparison of C++ where the program
    tests the result by a jump. Where it adds or stores the result, the jump is
    mispredicted if the empty sets come at random (a loop that counts them takes 3.4
    ns for each interval rather than 0.4, GCC 11 and 15), and an asm goto, which is
    volatile, is not taken out of a loop
  */
#if GAOL_QUIET_KEYS || GAOL_QUIET_UCOMISD || GAOL_QUIET_FCMP || defined(__clang__)
  GAOL_INLINE bool opaque_less(double x, double y) { return quiet_less(x, y); }
  GAOL_INLINE bool opaque_less_equal(double x, double y) { return quiet_less_equal(x, y); }
#  if !GAOL_QUIET_KEYS && !GAOL_QUIET_UCOMISD && !GAOL_QUIET_FCMP
  GAOL_INLINE bool opaque_equal(double x, double y) { return x == y; } // Clang, -frounding-math
#  endif
#elif defined(__GCC_ASM_FLAG_OUTPUTS__) && (defined(__x86_64__) || defined(__i386__)) && defined(__SSE2_MATH__)
#  if defined(__AVX__)
#    define GAOL_UCOMISD "vucomisd"
#  else
#    define GAOL_UCOMISD "ucomisd"
#  endif
  // ucomisd compares its second operand, in the syntax of AT&T, with the first:
  // y with x, "above" and "above or equal" being false for unordered operands
  GAOL_INLINE bool opaque_less(double x, double y)
  {
    if (GAOL_BOTH_CONSTANT(x, y)) {
      return quiet_less(x, y);
    }
    int less;
    __asm__ (GAOL_UCOMISD " {%1, %2|%2, %1}" : "=@cca" (less) : "xm" (x), "x" (y));
    return less != 0;
  }

  GAOL_INLINE bool opaque_less_equal(double x, double y)
  {
    if (GAOL_BOTH_CONSTANT(x, y)) {
      return quiet_less_equal(x, y);
    }
    unsigned char less_equal;
    __asm__ (GAOL_UCOMISD " {%1, %2|%2, %1}\n\tsetae %0" : "=q" (less_equal) : "xm" (x), "x" (y) : "cc");
    return less_equal != 0;
  }

#  define GAOL_OPAQUE_IN_ORDER 1
  GAOL_INLINE bool opaque_in_order(double x, double y)
  {
    if (GAOL_BOTH_CONSTANT(x, y)) {
      return quiet_less_equal(x, y);
    }
    __asm__ goto (GAOL_UCOMISD " {%0, %1|%1, %0}\n\tjb %l2" : : "xm" (x), "x" (y) : "cc" : not_in_order);
    return true;
  not_in_order:
    return false;
  }

  GAOL_INLINE bool opaque_equal(double x, double y)
  {
    if (GAOL_BOTH_CONSTANT(x, y)) {
      return x == y;
    }
    unsigned char equal, ordered;
    __asm__ (GAOL_UCOMISD " {%2, %3|%3, %2}\n\tsete %0\n\tsetnp %1" : "=q" (equal), "=q" (ordered) : "xm" (x), "x" (y) : "cc");
    return (equal & ordered) != 0;
  }
#elif defined(__GCC_ASM_FLAG_OUTPUTS__) && defined(__aarch64__)
#  define GAOL_OPAQUE_FCMP(x, y, condition, folded) \
    if (GAOL_BOTH_CONSTANT(x, y)) { \
      return folded; \
    } \
    int compared; \
    __asm__ ("fcmp %d1, %d2" : "=@cc" condition (compared) : "w" (x), "w" (y)); \
    return compared != 0

  GAOL_INLINE bool opaque_less(double x, double y) { GAOL_OPAQUE_FCMP(x, y, "mi", quiet_less(x, y)); }
  GAOL_INLINE bool opaque_less_equal(double x, double y) { GAOL_OPAQUE_FCMP(x, y, "ls", quiet_less_equal(x, y)); }
  GAOL_INLINE bool opaque_equal(double x, double y) { GAOL_OPAQUE_FCMP(x, y, "eq", x == y); }
#else
#  define GAOL_OPAQUE_OPERANDS(x, y) \
     do { \
       if (!GAOL_BOTH_CONSTANT(x, y)) { \
         GAOL_FP_REGISTER_ASM(x); \
         GAOL_FP_REGISTER_ASM(y); \
       } \
     } while (0)

  GAOL_INLINE bool opaque_less(double x, double y)
  {
    GAOL_OPAQUE_OPERANDS(x, y);
    return quiet_less(x, y);
  }

  GAOL_INLINE bool opaque_less_equal(double x, double y)
  {
    GAOL_OPAQUE_OPERANDS(x, y);
    return quiet_less_equal(x, y);
  }

  GAOL_INLINE bool opaque_equal(double x, double y)
  {
    GAOL_OPAQUE_OPERANDS(x, y);
    return x == y;
  }
#endif

#if !defined(GAOL_OPAQUE_IN_ORDER)
  GAOL_INLINE bool opaque_in_order(double x, double y) { return opaque_less_equal(x, y); }
#endif

  GAOL_INLINE bool quiet_greater(double x, double y) { return quiet_less(y, x); }
  GAOL_INLINE bool quiet_greater_equal(double x, double y) { return quiet_less_equal(y, x); }

  /*
    Whether the bound x, which a quiet comparison told is no NaN, is below +oo: a
    quiet comparison with Clang, and with Visual C++ for x86, at no cost, and a
    plain one, made after that one, with the others. Made quiet too, it cost GCC a
    conditional move through the integer registers where it if-converts it, and 30%
    more in a loop of constructions (GCC 9.4, FPU intervals; GAOL v5)
  */
  GAOL_INLINE bool below_infinity(double x)
  {
#if defined(__clang__) || GAOL_QUIET_UCOMISD
    return quiet_less(x, GAOL_INFINITY);
#else
    return x < GAOL_INFINITY;
#endif
  }

  /*
    The comparisons of bounds that the modes flushing the subnormal numbers to
    zero do not change (GAOL v5, issue #68). With
    denormals-are-zero (DAZ of MXCSR on x86, FZ and FIZ on ARM), which a
    program linked with -Ofast has (see gaol/gaol_fpu.h), a comparison reads
    a subnormal operand as a zero of its sign: 3*2^-1074 < 5*2^-1074 is false,
    and so is -2^-1074 < 0. The operations that compute clear these modes in
    their check of the rounding direction before they compare a bound; the
    functions that only compare or copy bounds make no check, which made them
    3 to 4.5 ns slower in a micro-benchmark of the constructor,
    certainly_le(), set_contains() and |= (Intel i7-1185G7, Clang 18 and GCC
    9.4), two to three times their time, and compare the bounds with these
    instead.
    Reading a subnormal as a zero keeps the order of the doubles, x <= y
    giving x' <= y': a comparison under these modes can find two different
    doubles equal, both zero or subnormal, but never in the wrong order. So
    the quiet comparison is made first, false for a NaN, and only where it
    finds the two doubles equal are they compared as the integers of
    bound_key(), which no mode changes. With the modes cleared, these
    integers are only compared for two equal doubles: on the same processor,
    with Clang 18, the constructor was as fast as before, x <= y,
    x.set_contains(y), x &= y and x | y 0.5 to 0.8 ns slower, and floor()
    1.7 ns (gaol_performance). The comparisons are quiet ones, as those
    above, and write nothing to the control register: they are the same with
    GAOL_PRESERVE_ROUNDING, and right too where GAOL cannot clear the modes
    (ARM with the FPU intervals of Visual C++).
  */

  /*
    1 where the relations between intervals (gaol/core/gaol_interval_core.h)
    compare the bounds before they test for the empty set, 0 where they test
    first; -DGAOL_RELATION_BOUNDS_FIRST=0 or 1 asks for either. 0 for RISC-V,
    where GCC 14 made that comparison on the NaN bounds of an empty operand a
    signaling one (FE_INVALID)
  */
#ifndef GAOL_RELATION_BOUNDS_FIRST
#  if defined(__riscv)
#    define GAOL_RELATION_BOUNDS_FIRST 0
#  else
#    define GAOL_RELATION_BOUNDS_FIRST 1
#  endif
#endif

  /*
    What bound_less() and bound_less_equal() add to the quiet comparison (GAOL
    v5), for two bounds that the quiet comparison x < y found false and
    opaque_less_equal(x, y) true: the processor finds them equal, which the
    relations between intervals (gaol/core/gaol_interval_core.h) know before
    they call bound_tied_less() or bound_tied_less_equal(), and which these
    two do not test again. Both bounds are then no NaN, so that their integers
    order them.
    Two equal doubles of the same bits, the bounds of a point interval as
    floor() makes them, are the same bound: tested first, they spare the
    integers of bound_key(), which cost floor() 0.6 to 1 ns on an Intel i7-1185G7
    (Clang 18)
  */
  GAOL_INLINE bool bound_tied_less(double x, double y)
  {
    return bound_bits(x) != bound_bits(y) && bound_key(x) < bound_key(y);
  }

  GAOL_INLINE bool bound_tied_less_equal(double x, double y)
  {
    return bound_bits(x) == bound_bits(y) || bound_key(x) <= bound_key(y);
  }

  GAOL_INLINE bool bound_less(double x, double y)
  {
    return opaque_less(x, y) || (opaque_less_equal(x, y) && bound_tied_less(x, y));
  }

  GAOL_INLINE bool bound_less_equal(double x, double y)
  {
    return opaque_less(x, y) || (opaque_less_equal(x, y) && bound_tied_less_equal(x, y));
  }

  GAOL_INLINE bool bound_greater(double x, double y)
  {
    return bound_less(y, x);
  }

  GAOL_INLINE bool bound_greater_equal(double x, double y)
  {
    return bound_less_equal(y, x);
  }

  GAOL_INLINE bool bound_equal(double x, double y)
  {
    return opaque_equal(x, y) && (bound_bits(x) == bound_bits(y) || bound_key(x) == bound_key(y));
  }

  /*
    The bounds l and r make an interval, the condition of the constructor of two
    bounds: bound_less_equal(l, r) && l < +oo && r > -oo (GAOL v5). Where l < r,
    it needs no test of the infinities, since l < r <= +oo and -oo <= l < r; else
    the two bounds are the same, as doubles, and one infinity is the other too
  */
  GAOL_INLINE bool valid_bounds(double l, double r)
  {
    return opaque_less(l, r)
      || (opaque_less_equal(l, r) && bound_tied_less_equal(l, r) && (bound_bits(l) << 1) < 0xffe0000000000000ULL);
  }
} // namespace gaol_detail

namespace gaol_core {

  /*!
    \brief Returns 1 if d is neither a NaN nor an infinity

    std::isfinite() of C++11, the same in every build: finite() of the C
    library was used where the build system found it, and is not declared by
    every C library (Visual C++, recent C++ libraries with -std=c++11).
   */
  GAOL_INLINE int is_finite(double d)
  {
    return std::isfinite(d);
  }


} // namespace gaol_core

#endif /* GAOL_PORT_H */
