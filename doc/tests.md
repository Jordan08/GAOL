<!-- Copyright (c) 2026 ENSTA, France

     By: Jordan NININ (created 2026-09-20)

     GAOL is a software distributed WITHOUT ANY WARRANTY. Read the associated
     COPYING.LIB file for information. -->
# Tests

Part of the documentation of [GAOL v5](../README.md#documentation).

The programs of `tests/` compare the bounds GAOL computes with the exact results
of the operations, independently of GAOL and of the floating-point environment.
The exact results are computed with integers, or were computed with 2000 bits of
precision by [mpmath](https://mpmath.org). They follow the rounding tests of
Codac. `test_ibex_codac` is another kind of test: it checks GAOL against the
cases of the unit tests that IBEX and Codac run on their own intervals, which
are GAOL's.

Under the Debug C runtime of Visual C++, a failed assertion of the runtime or of
the checked iterators of its library, and an invalid parameter, are written to
stderr, where the test goes on, and make it fail (`tests/gaol_tests.h`): the
runtime showed them in a dialog box, which nobody closes on a machine of the
CI, and the test hung, without output, until ctest stopped it at 300 s. That
runtime reports such an assertion of its own when it writes a subnormal number
under denormals-are-zero ("unexpected input value; log10 failed"), then writes
0, on x86 as on x64: `operator<<` clears that mode before it writes (GAOL v5),
which `numbers` checks there too.

- **`interval_ieee_basic`:** a short test to read first (GAOL v5), under
  `using namespace gaol_ieee1788;`: one line `CHECK( add(interval(1, 2),
  interval(3, 4)) == interval(4, 6) )` for each result, with the bounds written
  as a person writes them, and `==` the equality of sets. The bounds and the
  midpoint, the width and the radius, the empty set and the universe, `==` and
  `!=` (equal, different, the empty set, the two zeros), `add`, `sub`, `neg`,
  `mul`, `div`, `recip`, `sqr`, `sqrt` and `pown` (an even and an odd power,
  the powers 0 and 1, negative powers), the infinite bounds, the products by 0,
  the divisions by an interval with 0 at an end, inside and alone, the
  operators `+`, `-`, `*` and `/` (25 lines), and the empty set as an operand.
  Where the exact result is no double (1/3, 0.1 + 0.2, 1 + 10^-20, 1.1 x 1.1,
  the square roots of 2 and 3), the interval written is the two doubles around
  it, the narrowest that holds it, so that a bound rounded to nearest instead
  of outward fails. It includes `<gaol/gaol.h>` alone and none of the
  headers of the tests, as a program using GAOL does, prints the lines that fail
  and the number of checks, and ends with the status 1 if one failed.
- **`arithmetic`:** on doubles and intervals of every magnitude (subnormal
  doubles and overflows included), sums, differences, products, quotients,
  relational divisions, squares, inverses, `abs`, `min`, `max`, `&`, `|` have to
  be the tightest enclosures, and so do square roots and integer powers, of
  either sign (GAOL v5): of doubles for n from 2 to 9, 16 and 31 to 33 and
  for -1 to -4, -7, -16 and -33, of intervals for n from 2 to 5, 12 and 31
  and for -1 to -3, -6 and -17, x^n beyond the largest double or subnormal
  included, and for n < 0 the limits where x holds 0: [mag(x)^n, +oo] for an
  even n, [-oo, +oo] for an odd n where x holds 0 inside, and the empty set
  for [0] (GAOL v5: up to 2n doubles beyond the tightest bounds were
  allowed for n > 0, and 8 for n < 0). So do the squares of 31 intervals of
  special bounds, 0 of both signs, infinite, or whose square is below the
  smallest subnormal or beyond the largest double (GAOL v5: `sqr()`
  of the SSE2 intervals computes its one product itself), and the quotients
  of 12 dividends by 10 divisors with no zero, 0 of both signs, infinite,
  subnormal or large ones, which the SSE2, the NEON and the FPU intervals
  compute without a branch on the signs (GAOL v5, and the kernels of
  the FPU intervals). Seven long lines of + - * / alone, between eight
  intervals of either sign, have to enclose the same line of rational numbers
  taken at a bound of each operand, and `+=`, `-=`, `*=` and `/=` have to give
  the bounds of the operators, line by line. Every interval [a, b] with
  a <= b made of 15 special bounds (-oo, the opposite of the largest double, -2.5, -1, the
  opposite of the smallest normal number, of the smallest subnormal number,
  -0, +0, the smallest subnormal number, the smallest normal number, 0.1, 1, 3,
  the largest double, +oo), the empty set and the universe, taken two by two,
  have to give with `+`, `-`, `*`, `/`, `%`, `+=`, `-=`, `*=`, `/=` and `%=`
  (the interval itself as the operand of the compound forms included), with a
  double on either side where an interval is a point, and for `sqr`, `sqrt`
  and `inverse`, the bounds of a reference of plain doubles: the least of the
  corners rounded downward and the greatest rounded upward by the processor, a
  zero bound times an infinite one counting as 0, a quotient by an interval
  holding 0 being the one by the parts of the divisor on either side of 0, and
  the whole line for x % y where both hold 0 (the reference is first checked
  against the tables of divisions by an interval holding 0). An infinite or
  NaN double gives the empty set, no operation gives an unexpected empty set,
  and the bounds do not depend on the rounding direction of the calling code,
  set to each of the four directions before each operation (GAOL v5, the
  NEON intervals). Inexact operations on literals the compiler sees
  (`[0.1] + [0.2]`, `[1] / [3]`, `sqrt([2])`, the forms with a double) have to
  be the tightest enclosures, whatever the rounding direction of the calling
  code: an operation computing in the rounding to nearest fails them, and so
  would a compiler that folded the vectors of the library at compile time, which
  none does with the `-frounding-math` the library is compiled with (only a
  program and a library both compiled with `-flto` and without it, a
  configuration GAOL does not support). Ten lines of 8 to 16
  operations, among them lines with operands used twice and with `r -= r`,
  `r *= r` and `r %= ...`, have to have the bounds of the reference evaluating
  them one operation after the other, on random intervals and on those of the
  grid. The sign of three zero bounds the documentation states, that of
  `[-1, 0]*[-1, 0]` (SSE2 and NEON builds only: with the FPU intervals the
  maximum of two products that are a +0 and a -0 is the compiler's, GCC for
  POWER9 returning the first one, and the sign is not specified), `sqr([-1, 2])`
  and `[0, 1]/[-2, -1]` (neither depends on a tie), has to be the one of the
  build (the other checks compare with `==`, which does not see it): it tells a
  tie of the maxima of the products with SSE2 and NEON, which no other check
  did (GAOL v5).
  N-th roots have to
  be enclosures within 2 doubles of the tightest bounds, for n from 2 to 7 at
  the 10 000 doubles drawn at random, and for n = 3, 4 and 17 at 9 extreme
  doubles, the odd
  roots of negative numbers being the opposites of the roots of their
  magnitudes, and the n-th roots of intervals the roots of their bounds (of
  their part in `[0, +oo]` for an even n). `pow([10], -400)`,
  `pow([2], -1050)`, the negative powers of intervals containing 0, 30 powers
  at a bound 0 or infinite or beyond the doubles, among them 6 powers of corners
  computed one at a time, scaled (`pow([1.0001], 7000000)`, about
  9.8·10^303, and its inverse, against mpmath), and the roots of 0, 1 and -1
  have to be the tightest enclosures; so do x^n over 4 000 intervals near the
  ends of the doubles, with a bound 0, subnormal or infinite, or a power above
  2^1100 or below 2^-1000, where the products were formerly rounded outward, and
  the SSE2 and FPU intervals gave other bounds for half of them; the
  powers that are doubles, 8 679 powers of integers times 2^-4, 1 and 2^4
  and of intervals between them, and powers of two to negative exponents,
  have to be exact, both bounds (GAOL v5: an error bound computed beforehand,
  not left out there, made `pow([2, 3], 3)` [8 - 2^-50, 27 + 2^-48]).
  x^2 has to be `sqr(x)`, the tightest, over 400 intervals near 1, 3, 0.75
  and 2^-500, a square having no error bound, and bit for bit, the sign of a
  zero bound included, in each form of the integer power with the exponent 2
  (`pow(x, 2)`, `2u`, `2.0` and `[2]`,
  `gaol_pown_ll(x, 2)`, `gaol_ieee1788::pown(x, 2)` and `pown(x, 2LL)`, and
  `gaol_ieee1788::pow(x, [2])`, which is `sqr(x & [0, +oo])`, and [0] for the
  part [0]): the 15 special bounds of the grid taken two by two, the empty set
  and the universe, and 90 000 random intervals (exponents from -30 to 30, any
  doubles, and the edges of the overflow and the underflow of the square), each
  one with the calling code in the four rounding directions, and, for the
  special bounds and the first 3 000 of each kind, with each mode that flushes
  the subnormals to zero. The test asks for no sign, which the build chooses
  (SSE2, NEON or FPU intervals): the two sides are the same code (GAOL v5; the
  integer power gave a zero bound of the other sign, and 3 forms of the 8
  compared fail without the call of `sqr()` in `pown_upward()`, the 5 others
  without the one in `gaol_pown_ll()`), and (-c)^n has to be c^n or
  -c^n, and the bound of a corner the same whether the other corner is
  computed with it or alone, at 1 088 points near 1, 1.5 and 3 and 12 736 more
  (c within 16 doubles of 1, n from 2 to 200 in magnitude), where the power is
  within the error bound of a double: the lanes take |c|, the products of c
  and -c rounded upward not being opposite (5 of these checks fail with lanes
  that take c).
  `gaol::pow(x, n)` for an unsigned n has to give what it gives
  for an int n, `[1]` for n = 0 and the empty set for an empty x. Integer
  powers for n from 2^24 + 1 to 2^32 − 1 have to be the tightest enclosures,
  against bounds computed with mpmath: the lower bound left out the square of
  the rest it carries, and was 1962 doubles below the tightest for
  `pow([1.0000001], 2^32 − 1)`. The same for 46 negative n from −2^31 to
  −2^24, 1/x^n corrected to the second order (44 of these checks fail without
  the term r^2 of the correction). The powers −2 and −2^31 + 1 of
  `[1 + 2^-52]`, within the error bound of a double, have to be one double
  beyond the tightest on one side, as that bound says: without its constant
  term or its term in n^3, one of them is not (GAOL v5).
  The n-th roots of x below 2^-1020, the
  subnormal x included, have to be as tight as those of the other x: within 2
  doubles of the tightest bounds (4 for `rootn(x, q)`, q < 0, the inverse of a
  root) for n = 4, 5, 33, 65, 129 and 1025 against exact arithmetic and for n
  up to 2^32 − 1 against mpmath, and the root of an x that is an n-th power
  (n = 4, 5, 6, 11, 16 and 179) has to be that double: the proofs took
  subnormal powers, and `nth_root([2^-1074], 33)` was 1983 doubles below its
  tightest lower bound (GAOL v5).
  The operators of an interval
  with a double have to give, on bounds and doubles of special values (zeros of
  both signs, infinities, NaN), the sets the operators with `interval(d)` give.
  Products of intervals with zero and infinite bounds have to be the hull of
  the products of the bounds, a zero bound times an infinite one counting as 0.
  The constructors have to give the empty set for a lower bound of `+oo`, an
  upper bound of `-oo`, bounds in the wrong order and NaN bounds. `fma(x, y, z)`
  has to be the tightest enclosure over random boxes, against `std::fma` called
  in the downward and the upward rounding directly: GCC had folded the
  negations GAOL rounds its lower bound with, and the bound came one double
  above the exact one. `cancel_minus` and `cancel_plus` have to be the tightest
  and `y + cancel_minus(x, y)` to enclose x, over intervals of the same width
  and one double wider, which rounding cannot tell apart, and at the corners
  where the exact differences of the bounds are within a double of each other
  (`[0.5]` against `[4.9e-324, 1e-300]`) or beyond the largest double
  (`[DBL_MAX]` against `[0.5]` and `[1]`): GCC at `-O3` computed the terms of
  their TwoSum after the direction was set back to upward, where it is no
  longer exact (GAOL v5). Without `GAOL_PRESERVE_ROUNDING`, a loop of the
  program on a double, `for (double t = 0; t < 5; t += 1e-2)`, run in the
  direction upward that GAOL leaves, has to keep its condition in every turn:
  compiled without `-frounding-math`, which `gaol::gaol`, `gaol.pc` and
  `gaol_dep` give there, GCC 15 counted its turns when compiling, to nearest,
  501, and the last one had t = 5.0000000000001155 (GAOL v5; not checked with
  Visual C++ without `/fp:strict`).
- **`elementary`:** `exp`, `log`, `sin`, `cos`, `tan`, `asin`, `acos`, `atan`,
  `sinh`, `cosh`, `tanh`, `asinh`, `acosh`, `atanh`, `sqrt` and
  `pow` at doubles, at intervals, and at intervals whose images
  are known exactly (extrema, poles, domains, `log` of intervals holding no
  positive number and `atanh` of intervals with no point of (-1, 1) being empty,
  `exp(0)`, `log(1)` and `1^y` exact). The functions have to be the tightest
  enclosures where their value is 0, 1, ±π/4, ±π/2 or π (`sin(0)`, `cos(0)`,
  `acos(1)`, `acos(-1)`, `asin(1)`, `atan(1)`, `atan([-oo, +oo])`,
  `acosh(1)`...), and `cosh`, `sinh` and `tanh` beyond the largest double and
  near 1. With the NEON intervals, `[+oo]` and `[-oo]`, which no constructor
  makes but the one of GAOL without a check, are built from a `float64x2_t`
  with `interval(const float64x2_t&, gaol_detail::unchecked_bounds)`, the lanes
  holding `<-left, right>`: `pow([4], J)` and `gaol_ieee1788::pow(x, J)` have
  to be empty for them, as for the ones built from an SSE2 register (GAOL v5).
  The constructor of the interface from a register, `interval(const
  __m128d&)` or `interval(const float64x2_t&)`, gives the empty set for these
  lanes and signals `UndefinedOperation` (`exceptions`) (GAOL v5, decided on
  2026-10-24, the signal on 2026-12-28): the operations took them
  for intervals, and `gaol_ieee1788::pow(J, [2])`, `gaol::pow(J, [2])` and
  `sqr(J)` were `[+oo]`, `exp(J)` `[DBL_MAX, +oo]`, `div_rel([2], J, universe)`
  `[0, 0]` and `sqrt_rel(universe, J)` `[+oo]`. `J` has to be empty, and each
  of these results too; the registers of the intervals that exist (`[+oo, +oo]`
  as the universe, `[5, +oo]`, `[-oo, 5]`, `[-1, 2]`, `[0, 0]`) have to give
  them, and one lane at -oo with a finite other (`<-oo, 3>`, `<1, -oo>`) the
  empty set. `pow(x, y)` has to be within one double of the tightest bounds at
  points, `pow([2], [1023.5])` among them, and over 385 boxes of bases and
  exponents in every position about the base 1 and the exponent 0, and the
  power itself as lower bound where it is a double: `pow([4], 0.5)` is `[2]`.
  `atan2` has to be within one double of the tightest bounds at
  points of the four quadrants and over 324 boxes in every position
  about the axes, and the tightest over the boxes with infinite
  bounds or on an axis, `[-pi, pi]` across the half-line y = 0,
  x < 0, and empty at (0, 0). sin, cos and tan have to be within one
  double of the tightest bounds at every magnitude, `sin([1e-10])` and
  `cos([2^60])` included, and over 649 intervals next to their extrema and
  poles, of width about π and 2π, and of consecutive doubles up to the largest,
  -1, 1 and `[-oo, +oo]` being exact, as are the bounds that are integers at
  the intervals whose image is known (`sin([1, 2])`, `cos([0, 7])`,
  `log([0, 1])`, `sqrt([-4, 4])`...) and the lower bound 1 of `cosh` over the
  intervals that hold 0. `tan([-M_PI_2, M_PI_2])` has to be the
  tightest enclosure, ±1.63e16: its width is the double below π, and it holds
  no pole. tan has to be within one double of the tightest bounds over 158
  intervals whose bounds are next to two consecutive poles, of a width within
  two doubles of the one below π or drawn at random, five of which,
  `[-M_PI_2, M_PI_2]` included, hold no pole and have a width that rounds up to
  the double below π (GAOL v5). `modulo_k_pi()` of `gaol_core` has to give
  the floors of the bounds divided by [π], and whether each is one integer,
  that `floor(interval(x) / interval::pi())` gives, over the intervals whose
  bounds are 0, ±1, ±3, multiples of π and their neighbours, 2<sup>52</sup>,
  10<sup>300</sup>, the largest double, subnormals and ±∞ (GAOL v5: it
  computes them on doubles). The integer functions of
  Table 9.1 — `sign`, `trunc`, `round_ties_to_even` and `round_ties_to_away` —
  are exact, and have to give the same result whatever rounding direction the
  calling code left, which `std::nearbyint` and `std::rint` would not: they are
  compared with a reference computed arithmetically, over the halfway values,
  the whole numbers and the doubles on either side of them, and over the
  magnitudes beyond 2^52, on both signs and on the empty set. `erf` and `erfc`
  have to be the tightest enclosures themselves, against mpmath, at 409 doubles
  (tiny arguments, where erf(x) is about 2x/√π, subnormal ones among them,
  changes of binade, the arguments past which erf(x) is within 2^-53 of ±1 and
  erfc(x) is subnormal or below 2^-1074, and hard cases of the `erfc.c` of
  CORE-MATH) and over the intervals between them, exact at 0 and at the infinite
  bounds, `erf(-X)` being `-erf(X)` and `erfc(-X)` within `2 - erfc(X)`, and
  empty for the empty set (GAOL v5). The values are in `elementary_values.h`,
  which `elementary_values.py` generates.
- **`rounding_direction`:** about 130 operations of GAOL's interface, called
  with the rounding direction upward, to nearest, downward and toward zero (and
  on x86, with the x87 and SSE directions differing), have to give the results
  they give when called rounding upward, and leave the rounding direction
  upward, or as they found it with `GAOL_PRESERVE_ROUNDING`: among them the
  roots of negative order and of an order beyond the unsigned ints, the
  integer powers that `pow(x, [n])`,
  `pow(x, n.0)` and `gaol_ieee1788::pow(x, [n])` take, those of large
  exponents and beyond the ints, and `modulo_k_pi()`
  next to multiples of π, which compute after one check of the direction
  (GAOL v5). Products and sums
  have to be the tightest enclosures, also when computed in a loop that changes
  the rounding direction before each of them. `pow` with a subnormal result,
  which CORE-MATH rounds by itself in the direction `fegetround()` gives, has to
  be the tightest enclosure, computed apart with mpmath, in each of them, the
  x87 unit to nearest and the SSE instructions upward included: `fegetround()`
  of glibc reads the x87 unit, and the upper bound was below the exact value
  (GAOL v5). On a 32-bit x86 processor, what gaol_core::x86_*() write to the
  control word of the x87 unit and to MXCSR is checked on every platform, with
  two variables for the registers: in the 64 states of the two rounding fields
  and the two flush modes, with other bits that must not change and the
  exception flags that an operation raises between its start and its end, which
  must not be lost, the registers written are those that differ only, MXCSR
  once for the direction and the modes, and the registers are read once, and
  once more for a write (GAOL v5). The start and the end of the SSE2 operations
  with `GAOL_PRESERVE_ROUNDING`, which keep MXCSR alone
  (`gaol_core::sse_enter_upward()` and `sse_leave()`), are checked on one
  variable for it, in the 16 states of the field RC and the two flush modes,
  with other bits that must not change and the exception flags raised in
  between, which must not be lost: MXCSR is written when the direction is not
  upward or a mode is set, once, and read only to give back what was found,
  never when that was upward with the modes clear, nor written when it holds it
  already (GAOL v5). On an x86 processor,
  `round_upward()`, `round_nearest()` and `round_downward()` are called from the
  16 states of the field RC and the two flush modes of MXCSR, with other bits
  that must not change: the field RC is the direction asked, and no other bit
  changes, the flush modes and the exception flags among them (and, for 32-bit
  x86, the same of the control word of the x87 unit). Where GAOL computes its
  doubles on the x87 unit, built for a processor without SSE2
  (`GAOL_USING_X87_UNIT`, GAOL v5), they are called from the four directions
  of the control word, with its precision at 64, 53 and 24 bits: the field RC
  is the direction asked, and no other bit changes; MXCSR is not read, which
  such a processor may not have. On an x86-64 processor,
  `get_rounding()`, `set_rounding()` and `set_rounding_and_flush_modes()` are
  called in the six states above, with each flush mode and with other bits in
  the registers (the precision of the control word, the exception flags of
  MXCSR): the state read is the fields of the registers, which the test reads
  apart from the library, and changes neither; set back over each state of the
  registers, the flags raised or not, the direction of both units is the saved
  one, the flush modes stay as they are (`set_rounding()`) or are the saved ones
  (`set_rounding_and_flush_modes()`), and no other bit changes, the exception
  flags among them; Visual C++ for x64 has MXCSR alone, and its x87 unit is left
  as it is (GAOL v5). With GCC, Clang or Visual
  C++ for 32-bit x86,
  the registers themselves, read and written by the test apart from the library
  in the six states above and with each flush mode, after ten operations: both
  units upward and the modes clear, or as they were found with
  `GAOL_PRESERVE_ROUNDING`, no other bit changed, and the sums and products
  the tightest enclosures right after the program wrote the registers (600
  operands for each mode); `gaol_core::x86_registers`, the type through which
  the library reads and writes the two registers, has to read the words the
  test reads and write the words it is given, and nothing else, in each of
  these states and with four sets of the other bits of the registers (the
  precision and the exception masks of the control word, the exception masks
  and flags of MXCSR, an exception unmasked in each), so that a read that
  drops the flags or a write that forces the masks is seen (GAOL v5). `cbrt`,
  `pow` and
  `atan2` have to leave the exception masks of the SSE control register as they
  found them, and an empty interval to be told empty after them: the
  `fesetexceptflag()` of mingw-w64 for 32-bit Windows unmasked the exceptions,
  and the comparison of the NaN bounds of an empty interval then killed the
  program (GAOL v5).
  The square of an empty interval and the forms of `pow` that return as `sqr`
  does for it (`pow(x, 2)` with an `int`, an `unsigned`, a `long long`, a
  `double` and an interval `[2]`, `pow(x, 2.5)`, `pow(x, 3000000001u)`,
  `pow(x, 5000000000LL)`, `pow(x, y)` with an empty operand,
  `gaol_ieee1788::pown(x, 2)` and `gaol_ieee1788::pow(x, y)`) have to leave the rounding direction as the
  program had it, in each direction the test sets (16 forms; four, or six with
  the SSE instructions): those of `pow` that checked the direction before
  returning the empty set left it upward (GAOL v5). The powers whose exponent,
  of an integer type, is within the ints, other than 2 (10 forms), check it
  first, and have to leave it as they found it or upward, as they found it only
  with `GAOL_PRESERVE_ROUNDING`, and the modes that flush the subnormals to zero
  cleared, or as they found them with it (GAOL v5).
  `is_empty()` has to be true for six empty sets (`interval::emptyset()`,
  `[3, 2]`, `sqrt([-2, -1])`, `log([-2, -1])` and the two orders of
  `[1, 2] & [3, 4]`) and false for three nonempty intervals, and to raise no
  exception flag, as `interval::emptyset()` (GAOL v5). With glibc, each is
  also computed and told empty in a child process that enabled the
  invalid-operation exception, which must not die on SIGFPE: the comparison
  of the NaN bounds with `<=` did, and `interval::emptyset()` in a build
  without optimization. The operations of the interface with an empty operand
  on either side (about 220 calls, in 67 checks: one for each of the 48 calls
  that compared the NaN bounds of the empty set, the others in fourteen groups,
  and five choices a program makes with `is_empty()` of an empty interval,
  three after an intersection whose left operand is empty, one after an
  intersection whose right operand is empty and one on the empty interval
  alone, which GCC for 32-bit ARM and for POWER9 made signaling when
  `is_empty()` was one quiet comparison, and which jobs of the continuous
  integration also check built for size, where GCC calls the intersection
  rather than inlining it: armhf, and POWER9 under qemu) have to
  give the result of the empty set and raise no invalid-operation
  flag, and, with glibc, not die in a child process that enabled
  the exception (GAOL v5): 45 of the 48 died with the SSE2 intervals,
  and all 48 with the FPU ones (`x & y` for an empty `y`, `sqrt`, `exp`,
  `min`, `max`, `floor`, `set_contains()`, the output...). So do (GAOL v5) 18
  operations given a NaN double, the empty set
  for `interval(d)` (`interval(NAN)`, `interval(NAN, 1)`, `x += NAN`,
  `x <= NAN`, `pow(x, NAN)`..., which compared it with `<` or `<=`), and, with
  the NEON intervals, `x += d`, `x -= d`, `x *= d`, `x /= d` and `x %= d` of an
  empty `x` and a signaling NaN `d`, which raise nothing: the empty `x` is told
  before `d` is compared; the
  products of the intervals with bounds in {-oo, -2, -0, 0, 3, +oo}, compared
  with the extrema of the products of their bounds, 0 for a zero by an
  infinite one (the SSE2 product multiplied 0 by +oo); `div_rel(K, J, I)` for
  K and J with bounds in {-oo, -2, -0, 0, 4, +oo}, which has to raise no
  division-by-zero flag either, nor die with both exceptions enabled, and
  where J does not contain 0, give the extrema of the quotients of the bounds
  (the SSE2 intervals divided +oo by +oo, or a bound by a zero
  one, in the half of a register they did not keep); and so do, for the same
  K and J, `K/J`, `K%J`, `1.0/J`, `inverse(J)`, `pow(J, -1)` and
  `pown(J, -1)`, the inverses being `[1]/J` and the quotients, where K does not
  contain 0, `div_rel(K, J, [-oo, +oo])` (GAOL v5: the SSE2 intervals divided
  a bound by a zero one in the half they threw away, `[1, 2]/[0, 2]` and
  `inverse([0, 2])` raising the division-by-zero flag, where the FPU ones
  raised none); 13 powers with an
  exponent of extreme magnitude, which have to be the tightest enclosures
  (CORE-MATH's `pow` compared a NaN it makes on purpose there until its commit
  `c01f08c5`); 13 integer
  powers at the ends of the doubles, an infinite bound, an overflow, 0 for a
  negative exponent, exponents beyond the ints, which have to be the tightest
  enclosures, and `pow([5.3, 5.5], 25)`, whose rests of the exact products,
  or-ed together, made the bits of a signaling NaN, which a comparison of
  doubles raised the flag for (GAOL v5); 10 powers next to the largest
  double (`pow([2], [1023.9999])`, with the exponent as a `double` too,
  `pow([0.5], [-1023.9999])`, `pow([b], 3000000001)` and
  `pow([-b], 3000000001)` for b = 0x1.000003f82a1fp+0, the same in a text and
  in `gaol_ieee1788`), which have to be the tightest enclosures, and the
  `pow_rel` and `pow_exponent_rel` that have to contain the base and the
  exponent they were made from: CORE-MATH's `pow` computed ∞ − ∞ there
  (GAOL v5); and 74 loops of 64 relations (`overlap()` among them, GAOL v5),
  constructions, intersections or `floor()`, each run on six sets of operands
  (every third x and every fifth y empty, then every x, every y, both, then
  none, with the bounds in every order and equal, and last x and y among
  `[-∞, d]`, `[d, +∞]` and the universe, GAOL v5), and 4 loops that count the
  pairs for which a relation holds, which a compiler vectorizes or if-converts
  (with the FPU intervals, GCC 9.4 and 13 at `-O3` with `-mfma`, GCC 13 to 15
  for 32-bit x86, GCC 14 for POWER8 and GCC 11 to 15 for 64-bit ARM made some
  of them raise the exception, and with the SSE2 intervals the construction of
  an interval; and GCC 14 for x86-64, 64-bit ARM and RISC-V for `x <= c`,
  `c <= x`, `x >= c` and `c >= x` with a constant c other than zero, when the
  equal bounds were found by `==`, which it folded with the comparison of the
  bounds into a signaling one; and Clang 18 and 20, with the FPU intervals, at
  `-O3 -march=native`, for `certainly_le()`, `certainly_leq()`,
  `certainly_ge()`, `certainly_geq()` and the operators, against an interval
  of a constant, a point, an empty set or a bound the compiler does not know,
  on either side, when `-frounding-math` was off: they made them signaling
  comparisons, as `doc/three-builds.md` says; with fewer instructions
  (`-mavx2` alone, or SSE2) fewer of these loops fail, so that their teeth
  depend on the processor the code is compiled for), compared with each
  relation computed on its own, and so are loops of `!x.is_entire()` and of
  choices made on it (GAOL v5: with GCC 15 and the FPU intervals,
  `!x.is_entire()` and `!x.is_entire() ? 3 : 7` raised the exception at
  `-O3`, where `is_entire()` compared the bounds, and with Clang 14 and the
  SSE2 intervals, `x.is_entire() ? 1.5 : c` and `!x.is_entire() ? 1.5 : c`).
  So are loops of choices of doubles made on `x.strictly_less(y)` and
  `x.set_strictly_contains(y)`, and on their negations: these two functions
  compare bounds with −∞ and +∞ by `==`, as `is_entire()` did, and the loops
  would see a compiler that makes those comparisons signaling ones (GAOL v5:
  none of them raises the exception with GCC 15, or Clang 14, 17 and 21, for
  x86-64, with the SSE2 or the FPU intervals). The sixth set of operands is
  where these `==` decide, x and y having an infinite bound of the same sign
  (`[-∞, 1]` strictly less than `[-∞, 2]`, the universe interior to itself):
  it has no NaN bound, and a signaling comparison raises nothing there, but a
  loop that decided these cases otherwise than the relation computed on its
  own, or computed ∞ − ∞ on the way, would fail. Each loop is checked set by
  set, and a failure names the set, from `family 0` to `family 5` in the
  order above.
  Choices made on `is_empty()`, of intervals and of
  several of them at once (`x.is_empty() ? y : x`, four of them or-ed or
  counted), raise nothing either and are the right ones (GAOL v5): Clang 21 for
  64-bit ARM, without `-frounding-math`, made signaling comparisons of vectors
  (`fcmge`) of them, when an empty asm statement was all that kept the comparisons
  of the headers scalar there. Choices of floats, doubles and long doubles made on
  the relations have to be compiled, and to be the right ones (GAOL v5): GCC 11, 14
  and 15 wrote an instruction that the assembler does not know, `fcmovnc`, to choose between
  two numbers of the x87 unit on a flag that an asm statement gave, for long doubles
  and, on 32-bit x86, for doubles. The midpoints
  of five intervals with a bound of 2^1023 or more in magnitude, `[DBL_MAX]`
  among them, (`midpoint()`, `mid()`, `rad()`, `mid_rad()`, `split()`...)
  have to be right, `mid()` the tightest enclosure of the exact midpoint, and
  raise no overflow flag, nor die with the overflow exception enabled: the sum
  of the bounds overflowed. The test makes these intervals at run time: GCC
  12.1 to 12.3 and 13.1 to 13.2 with `-frounding-math` initialized a member of
  an aggregate given `std::numeric_limits<double>::denorm_min()` with -0, and
  overwrote the next one (`[-0, NaN]`, the empty set, for 32-bit x86). So does
  `floor_rel(z, x)` of a z ending at DBL_MAX, whose set ends at DBL_MAX + 1,
  beyond the doubles, where its result has no infinite bound: it computed
  DBL_MAX + 1, and raised the flag for `floor_rel([DBL_MAX], [0, 1])`, which
  is empty, and for `floor_rel([0, DBL_MAX], [0, 1])`, [0, 1] (GAOL v5);
  Clang for 64-bit ARM still did, computing the sum before the test that
  leaves it out and choosing afterwards. Then 36 calls of functions that
  computed beyond the largest double on the way, `sqrt()`, `nth_root()` with
  orders of every kind, `atan()`, `sin()`, `cos()`, `tan()`, `sqrt_rel()`,
  `nth_root_rel()` for an exponent of either sign, `acos_rel()`, `asin_rel()`, `atan_rel()`, `atanh_rel()`,
  `div_rel()`, `atan2_rel_x()`, `atan2_rel_y()`, `pow()`, `pow_rel()` and
  `pow_exponent_rel()`, are run on 20 000 draws of operands each, from the
  doubles next to the largest and the smallest ones, powers of 2 and their
  neighbours, any exponent and subnormal ones: whatever the draw, a result
  with no infinite bound (the empty set included) has to come with neither the
  overflow nor the division-by-zero flag (GAOL v5). 30
  known cases and their like (`sqrt([1, DBL_MAX])`, `nth_root([DBL_MAX],
  3)`, `sin([-1, DBL_MAX])`, `tan([DBL_MAX])`, `div_rel([1], [2^-1074, 1], [1,
  2])`, `sqrt_rel([DBL_MAX], [-3, 0])`, `pow_rel([DBL_MAX], [2], I)`,
  `pow_rel([2^-1022, 1/2], [-511/512], [1, 10])`, whose step of Newton's
  method toward the root 2^1024 overflowed, and `powRev1()` with them,
  `pow_exponent_rel([DBL_MAX], [2], I)`, `atanh_rel([0, 1], [0])`, and the
  tiny powers of a power of two to an exponent next to 2<sup>1014</sup> or
  more, `pow([2^-1074], [1.5 2^1014])`, where CORE-MATH's `pow` overflows
  multiplying the exponent by that of the base...) have to
  give their tightest bounds, computed apart with exact arithmetic and, for
  the tangent and the root 2^(512/511), mpmath (a double or two more for the
  fifth root, for `nth_root([DBL_MAX], -3)` and for `pow_rel()` with an
  exponent next to 2^-1074, as the test says), with neither flag, and the same
  bounds in a child process that enabled both exceptions.
  Every
  operation has to keep the exception flags the program raised (the five of
  IEEE 754, and on x86 the six of the SSE control register) and the exception
  masks, and the invalid-operation exception the program enabled has to stay
  enabled after each of them: with `GAOL_PRESERVE_ROUNDING`, the SSE2
  operations masked the exceptions again and cleared the flags. Where the
  processor does not trap an invalid operation (an overflow), or keeps no flag
  `feraiseexcept()` raises, the test says so and skips that part. The flags
  are checked from each direction the test runs, six with the SSE instructions
  and four elsewhere (GAOL v5; they were checked from upward only, mingw-w64 on
  x86-64 apart), and after `gaol::cleanup()` and `gaol::restore_rounding()`.
  With mingw-w64 on x86-64 (GAOL v5), the
  control word of the x87 unit is read apart (`fnstcw`) and is part of the
  state that has to be the same before and after each operation, as
  `fegetround()` of mingw-w64 13 and later joins the fields RC of the two units
  by OR; the other bits of the word (the precision and the masks) have to be
  the same after `cleanup()` and `restore_rounding()`; `fesetround()` of
  mingw-w64 13 and later clears the six flags of MXCSR when it changes it,
  which, with `GAOL_PRESERVE_ROUNDING`, `midpoint()`, `rad()`, `split()`,
  `chi()`, the reading and the writing of an interval called, and `cleanup()`
  and `restore_rounding()` called with it or without it.
  With the SSE2 intervals, `x * d`, `d * x` and `x *= d` of `[+0, -0]` for
  eight nonzero doubles, from each direction, have the zero bounds of their
  path, `[-0, +0]` with the AVX-512 path of `GAOL_PREFER_AVX512` and
  `[+0, -0]` without it (the exception to "bit for bit" of the AVX-512 path,
  which `==` does not see; GAOL v5); where the intervals are not SSE2 the test
  says it skips that check. On the AVX-512 path, `+`, `-`, `*` and `/` of two
  intervals and of an interval and a double, `sqr()` and `sqrt()`, with finite,
  infinite, zero, subnormal and huge bounds, and, with FMA, 314 integer powers
  within the range of their kernel, of exponents from −2<sup>31</sup> to
  2<sup>31</sup> − 1, raise none of the five flags of IEEE 754, from each
  direction, the flush modes off (GAOL v5: the powers of a negative exponent
  raised the inexact one), but `sqrt()` of the empty set, which leaves the
  path; where the path is not taken, the test says it skips that check. With
  every kind of intervals, `d * x`, which is computed as `x * d`, has its bits,
  the sign of a zero bound included, for
  the intervals with bounds among ±∞, ±4 and the zeros of either sign, two
  with a subnormal bound and the empty set, and fifteen doubles (nonzero,
  subnormal, the largest, the zeros of either sign, the infinities and a
  NaN), from each direction; and `n * x` of an integer n has the bits of
  `x * n`, and those of `double(n) * x` where n is a double, for eight
  integers of five types, one beyond 2^53 (GAOL v5).
  With a mode that flushes the subnormal numbers to zero set (on x86,
  flush-to-zero, denormals-are-zero or both; on ARM with GCC and Clang and with
  the NEON intervals of Visual C++, FZ, and FIZ where the processor has it), and the rounding direction upward or
  not, products, sums, differences, quotients by an interval and by a double,
  squares and `exp` with a subnormal operand or result have to be the tightest
  enclosures, computed apart with exact rational arithmetic (and mpmath for
  `exp(-740)`), and the modes have to be cleared after the operation, or
  restored with `GAOL_PRESERVE_ROUNDING`: a program linked with `-Ofast` gets
  them from `crtfastmath.o`, and `[1e-300] * [1e-20]` was [0, 0]; with the FPU
  intervals, `[1e-300] / [100·2^-1074]` was the empty set, the bounds being
  compared before the check (GAOL v5). Then each of the 97 operations that
  check the rounding direction (the arithmetic, the elementary functions, the
  powers and roots, the relational functions, `fma`, `cancel_minus`, `mid()`,
  `width()`...), called on intervals with subnormal, mixed and normal bounds
  with each mode set just before it and each rounding direction, has to give
  what it gives with the modes cleared, and leave the modes cleared, or set
  back with `GAOL_PRESERVE_ROUNDING`: the compilers do not model the modes,
  and this checks what each of them emits. With GCC 13 at `-O3`, `asinpi()`
  compared bounds with 0 before its check, and `asinpi([100·2^-1074])` was
  [32·2^-1074], above the exact value; `sqrt([-1e-310, 4])`,
  `pow([-5·2^-1074, 1], 0.5)` and `atan2([100·2^-1074], [100·2^-1074])` were
  the empty set; with `GAOL_PRESERVE_ROUNDING`, `sinpi([100, 1000]·2^-1074)`
  was empty, its minimum taken once the modes were restored (GAOL v5);
  `acos_rel()` and `asin_rel()` of a J outside [-1, 1], or
  containing it, returned before their check, the modes left set. Then each
  of the 51 functions that make no check (the constructor from two bounds,
  the relations, `overlap()` (GAOL v5), `&`, `|`, `max`, `abs`, `sign`,
  `floor`, `trunc`, `mig`, `feven`, `nb_fp_numbers`, `inf` and `sup` of
  `gaol_ieee1788`...), called on
  the same intervals and on [22·2^-1074], each mode set just before it, has
  to give what it gives with the modes cleared, its doubles compared by their
  bits, and leave the modes as it found them: it compares the bounds as
  bounds, by their bits where they compare equal, and rounds a subnormal to
  an integer from its bits; and `midpoint()`, `split()`, `chi()` and the
  writing of an interval (`operator<<`, `intervalToText()`), which make the
  check, in each rounding direction, have to clear them, or set them back
  with `GAOL_PRESERVE_ROUNDING` (GAOL v5). The doubles are written
  once the modes are cleared: gdtoa (FreeBSD, macOS) writes a subnormal 0
  under denormals-are-zero. Under denormals-are-zero,
  `interval(2^-1073, 2^-1074)` kept its bounds in the wrong order, which
  `is_empty()` takes for the empty set once the modes are cleared (the empty
  set is told by its NaN bounds here), `max([3, 100]·2^-1074,
  [200·2^-1074])` was the first one, `[2, 5]·2^-1074` contained 7·2^-1074,
  the midpoint of `[3, 100]·2^-1074` was 0 and `[22·2^-1074]` was written
  `[1e-322]` with 1 digit, below its upper bound: before the change, 10 900 of
  these checks fail. Some take constants of 50 and 100 times 2^-1074 the compiler
  knows, which it read in the place of a bound the processor finds equal to them
  (GAOL v5; 440 of these checks fail with GCC 15, 78 with Clang 18 without
  `-frounding-math`, and 121 with Visual C++ for 64-bit ARM, when that bound and the
  constant are compared by comparisons that the compiler knows), or read the bound of
  an interval after a test of the program (GAOL v5; 36 fail with GCC 14 for 64-bit
  ARM at `-O3` where the constructor of the NEON intervals compares the bounds so,
  and 6 with GCC 15 for x86-64 where `is_empty()` does), or build an interval from a
  double and an integer (GAOL v5; 52 fail with GCC 15). The check of
  `<a, b>` by the parser, which compares the two numbers by their bits, is in
  `numbers`. A mode the processor keeps without honouring it, as an emulator
  may, is named and skipped: one that flushes neither the exact subnormal sum
  2^-1060 + 0 nor the inexact product 1e-300·1e-20.
  `bisect(ratio)` and `is_bisectable()` have to give, with each of these modes
  set before them and in each rounding direction, what the bits of the bounds
  give, told by integers (the order of the doubles, in which the subnormal
  multiples of 2^-1074 are their own numbers): on intervals of subnormal bounds
  of both signs and with 0, a ratio from 2^-1074 to 1 − 10^-9 is accepted, and
  the cut is the one with the modes cleared; the two parts share the cut and
  cover the interval, and are strictly smaller than it when the bounds are two
  multiples or more apart; the modes are the ones set before the call with
  `GAOL_PRESERVE_ROUNDING`, and cleared or unchanged without it. The cut was
  put within the bounds after the direction was restored, the ratio compared
  with 0 and 1 in the modes of the program, and `is_bisectable()` compared the
  next double above the lower bound with the upper one as doubles, both read
  as 0 under the mode (GAOL v5): with the sources before #190, 2280 of these
  checks fail with the SSE2 intervals, and 4008 with `GAOL_PRESERVE_ROUNDING`.
  `gaol::cleanup()` has to set back the direction the first `gaol::init()`
  found, to nearest, or to leave it as it is with `GAOL_PRESERVE_ROUNDING`,
  although an interval computed in the initialization of a static object set
  it upward before `main()`: GAOL has to initialize itself before.
  `cancel_minus([DBL_MAX], [1])` has to give the hull of `DBL_MAX` and raise
  no invalid-operation flag, nor die in a child process that enabled the
  exception: the terms of its TwoSum, computed by GCC after the
  direction was set back to upward, read +oo and made inf - inf.
  The same holds for `cancel_minus` and `cancel_plus` with bounds next to the
  largest double: where a difference of the bounds is beyond it (`[DBL_MAX]`
  against `[-DBL_MAX]`, `[-DBL_MAX]` against `[DBL_MAX]`, `[DBL_MAX]` against
  `[-2^970]`, whose difference is halfway to 2^1024, and two boxes with one
  difference beyond it), they have to give `[DBL_MAX, +oo]` or
  `[-oo, -DBL_MAX]`; where the sum is finite but halfway between two doubles
  and rounded away from the exact one (`[0, DBL_MAX]` against `[0, 3*2^970]`,
  and `[DBL_MAX - 2^971, DBL_MAX]` against `[2^970, 3*2^970]`, whose widths are
  equal), the tightest enclosure, not `[-oo, +oo]`. Neither raises the
  invalid-operation flag, and none makes a child process that enabled that
  exception die: the TwoSum made inf - inf of its terms, or NaN (GAOL v5).
  The suite takes the AVX-512 path of `GAOL_PREFER_AVX512` whole, where the
  machine building has the instructions (`GAOL_AVX512_ARITHMETIC`): the
  bounds of `x + y`, `x - y`, `x*y`, `x/y` and `sqrt(x)` are then those of
  the SSE2 path, bit for bit but for the sign of a zero bound of `x * d`,
  `x *= d` and `d * x` where the zero bounds of x have different signs (the
  checks compare with `==`, which does not see it), and
  these operations leave the rounding direction as the program set it,
  checked where the SSE2 path checks it left upward, and clear the
  flush-to-zero modes when a plug-in has set them (GAOL v5). On 64-bit ARM
  with GCC or Clang, whatever the intervals (NEON or FPU), FPCR is read and
  written directly with `mrs` and `msr` (GAOL v5). After each operation of the
  table, run from the four directions with and without FZ set, the bits of FPCR
  other than the rounding direction and the flush modes must be the ones the
  program had: the default-NaN mode and FZ16, set to a pattern the processor
  retains, and the trap-enable bits, set for operations with exact results
  that raise no exception. The direction and the flush modes must be the
  program's with `GAOL_PRESERVE_ROUNDING`, and the direction it had or upward
  and the modes it had or cleared without it. The operations with exact
  results, which all check the direction, must leave the direction exactly
  upward with the modes cleared. `cancel_minus` and `cancel_plus`, which
  compute to nearest, are in the table. On 64-bit ARM, where FPCR retains
  the AH bit (FEAT_AFP of Armv8.7, which GAOL does not clear), the sums,
  differences, products, quotients, squares and square roots of the intervals
  with the bounds -oo, -4, -0, 0, 4 and +oo, and of the empty set, run with AH
  set must have the bounds they have with AH clear (the square roots the same
  bits, the sign of a zero bound of the products aside) and must leave AH set
  (GAOL v5). The bits a processor does not retain are skipped and
  the test says so. The 30 forms of `+ - * / %`, `sqr`, `sqrt`
  and `inverse` with intervals, with a double and as compound assignments have
  to be the tightest enclosures of the exact result, computed from the four
  corners of random operands, in a loop changing the rounding direction before
  each, and, on 64-bit ARM, right after the program wrote FPCR itself (no
  `isb` between), and on 32-bit ARM with a floating-point unit, FPSCR (`vmsr`),
  in the four directions in turn, 2^16 times per form. The
  sums, differences, squares, square roots and operations with a double, on
  the intervals with bounds in {-oo, -4, -0, 0, 4, +oo}, on the empty set, and
  with an infinite or NaN double, have to give the expected bounds and raise
  neither the invalid-operation nor the division-by-zero flag, nor die with
  both enabled in a child process with glibc (GAOL v5). After
  `cleanup()` and an operation of GAOL, `gaol::restore_rounding()`
  has to set the direction to nearest again, as many times as it is called,
  where `cleanup()` does so at its first call only, and to do nothing with
  `GAOL_PRESERVE_ROUNDING`, the operations restoring the direction
  themselves (GAOL v5). `erf([100·2^-1074])` and `erfc([27])`, whose values are
  subnormal, have to be the tightest enclosures with the modes that flush the
  subnormals set too, against mpmath, and `erf` and `erfc` are among the
  operations called with each mode set (GAOL v5). The operations with an
  empty operand and with a NaN double signal no exception of IEEE 1788-2015
  but `UndefinedOperation` of the constructors that fail, `interval(NAN)`,
  `x = NAN`, `textToInterval("[empty]", "[1, 2]")`..., once each, a handler
  counting them (GAOL v5): the constructions inside GAOL, which give the NaN
  bounds of an empty operand to the constructor, signal nothing.
- **`fast_math_link`:** a program linked with `-ffast-math` (its link only, with
  GCC and Clang), which links `crtfastmath.o` and the modes flushing the
  subnormals to zero it sets. Where they are clear when `main()` starts, the test
  sets them, as a plug-in built with `-Ofast` does. Products, a difference and `exp` with subnormal
  operands or results have then to be the tightest enclosures, and the modes
  cleared after them, or restored with `GAOL_PRESERVE_ROUNDING`, where the
  processor honours them (GAOL v5).
- **`project_options_fast_math`**, **`project_options_finite_math_only`**,
  **`project_options_no_honor_nans`** and
  **`project_options_no_honor_infinities`**: `tests/project_options.cpp`
  compiled as the code of a project that gives `-ffast-math`,
  `-ffinite-math-only`, `-fno-honor-nans` or `-fno-honor-infinities` (the last
  two with Clang), before the flags that `gaol::gaol`, `gaol_dep` and
  `gaol.pc` give, whose `-fno-fast-math` turns it off (GAOL v5). The program
  computes what these options broke: `interval(1.0)` not empty,
  `1.0 / [0, 1]` = [1, +oo], the sum of the empty set and [1, 2] empty,
  `[-oo, 5] + [0]` = [-oo, 5]. Without that flag, the first two are refused by
  `gaol/gaol_config.h`, and the last two fail with Clang 21 (with Clang 21 and
  `-fno-honor-infinities`, `interval(x)` of one double is empty for every x).
  In the CMake build, the option is the target's own, which CMake puts before
  those of `gaol::gaol`; in the meson build, it comes first in the
  `compile_args` of the dependency of the test, as meson puts the arguments of
  the project before those of the dependencies; in the autotools build, it
  comes before the flags of `gaol.pc` in the `CXXFLAGS` of the program.
- **`automatic_cleanup`** (Linux, with a static `libgaol`): after the end of
  `main()`, which leaves the rounding direction downward, GAOL's automatic
  cleanup has to set back the direction to nearest, as the program started, or
  to leave it downward with `GAOL_PRESERVE_ROUNDING`. The direction is read by a
  function a constructor of priority 101 registers with `std::atexit()`, before
  GAOL initializes itself in the initialization of the static objects, so that
  it runs after GAOL's automatic cleanup: the priorities of constructors are
  those of ELF, and GAOL is linked statically. A shared `libgaol` initializes
  itself before that constructor runs, so that the test is not built with one
  (nor is `bad_snprintf`): `BUILD_SHARED_LIBS=ON` of CMake, `configure
  --disable-static` and `default_library=shared` of meson leave both out.
- **`bad_snprintf`** (Linux, with a static `libgaol`): a bound of an interval
  is written from the text `snprintf()` gives of the double, whose last digit
  GAOL moves until the number is on the side of the interval, and the
  `msvcrt.dll` of Windows, which MinGW-w64 calls for `snprintf()`, writes no
  more than 17 significant digits right and zeros after: a bound of 20 digits
  or more stayed on the wrong side, inside the interval, after the four moves.
  The link of the test (`-Wl,--wrap=snprintf -Wl,--wrap=__snprintf_chk`, given
  by `CMakeLists.txt`, `Makefile.am` and `meson.build` to this test alone)
  sends the calls of the static library to functions that call the C library,
  round the number to 17 significant digits and replace the following ones by
  zeros, as `msvcrt.dll` does (`0.1` is `0.10000000000000001000`). The 264
  intervals from x to the double above it, for 11 doubles of both signs, in the
  three formats and with 17, 20, 25 and 30 digits, are written with the C
  library right, then with it wrong, and each bound is read back by
  `gaol::textToInterval`: the lower one has to be at most x, and the upper one
  at least the double above. With the code before the fix, 202 of the 528
  bounds written with the wrong `snprintf()` were on the wrong side (92 lower
  ones and 110 upper ones: the rounding of the 17th digit puts the number above
  the double or below it), and none of those written with the right one. The
  texts written with the wrong one have to be the same under a global locale
  that groups the digits by one or two: 50 of the 528 were not, whose
  exponent, which GAOL then writes itself, had the grouping of that locale. The
  test is skipped (exit status 77) where the functions of the test are not
  called: a shared library is out of the reach of the linker, and Clang with
  `_FORTIFY_SOURCE` has the library call `__vsnprintf_chk()`, which is not
  wrapped (GAOL v5).
- **`static_initialization`:** about 40 operations computed before `main()`, in
  the initialization of a static object of the program, have to give the
  intervals they give in `main()`, bit for bit: the constants of intervals
  (`pi()`, `one()`, `universe()`...), products and quotients, which use the
  masks of the SSE2 intervals, the elementary functions, the trigonometric ones
  using π, and the reader of strings. The static library of the CMake build is
  initialized after the program, except with MinGW-w64, and GAOL's constants
  were computed by its dynamic initialization: when the test was written, 25 of
  its 45 checks failed with the SSE2 intervals and 24 with the others (it has 44
  now), `pi()` giving [-0, 0] (GAOL v5). With
  MinGW-w64, which initializes GAOL's files first, the test passes with or
  without the fix. The bounds of π and π/2 of `gaol/gaol_port.h`, now written
  in decimal, have to be the doubles next to π and π/2.
- **`test_ibex_codac`:** the cases of the unit tests that IBEX and Codac run on
  their intervals, which are GAOL's, checked against the exact results: 3905
  checks (GAOL v5). A case is a row of a table, written with `gaol::interval`
  and the functions of GAOL, not with the classes of the projects, and named by
  its origin (`IBEX TestArith::add05`, `Codac Interval_operations:176`). The
  result to find is the exact one, computed apart from GAOL and from the
  projects by the scripts of
  [tests/tools/ibex_codac](../tests/tools/ibex_codac/README.md) (exact
  rationals, and mpmath with 2000 bits for the elementary functions): the bounds
  of GAOL have to enclose it, with no double between them and the tightest
  bounds, as `doc/accuracy.md` says of these operations (two doubles for
  `atan2_rel_x` and `atan2_rel_y`, as it says). Three sections: the forward
  tests of IBEX (`TestInterval.cpp` and `TestArith.cpp` of ibex-lib, commit
  65ed587: 71 of the 139 tests of `TestInterval` and 182 of the 343 registered
  tests of `TestArith`, and 3 that `TestArith.h` does not register and IBEX
  never runs, `float10`, `sqrt06` and `tan07`; 1393 checks; the constants, the
  constructors, the sets, the accessors and relations, the arithmetic, the
  elementary functions, the powers, the roots, `atan2`), its backward
  contractors, its generalized division and its distances (`bwd_*`, `div2`,
  `distance`, `rel_distance`, written with the operations and the reverse
  functions of GAOL: 197 cases, 1306 checks), and the tests of Codac (Codac 2
  commit 6419940 and the branch `GAOL` of the fork of Jordan Ninin, commit
  f0d06ff0; 1206 checks; of the 945 checks of its three files, 195 are already
  in the tests of GAOL and are not repeated). What is left out is what only IBEX
  or Codac have (`diff()`, `delta()`, `set_empty()`, the vectors and matrices,
  `rand()`, `smag()`, the initializer lists, the Python bindings), `tan06` of
  IBEX, whose expectation is wrong, and the distance to the empty set, whose
  convention is not the same in IBEX (the radius of the other interval) and in
  `gaol::hausdorff()` (NaN); each section says so in its header. What the
  projects expect, with their tolerances (1e-10 absolute for IBEX, `Approx` for
  Codac), is compared with the exact results by the scripts, not by the test:
  1940 comparisons, no disagreement beyond the tolerance, and 23 expectations of
  IBEX with an integer bound that is not a bound of the exact result (`tan02`
  expects [-1, 1] where it is ±(1 + 2^-52)). The test prints nothing but the
  failed names and the total.
- **`numbers`:** the tests write the smallest positive double as the literal
  `0x1p-1074`, not as `std::numeric_limits<double>::denorm_min()` (all but the
  one `rounding_direction.cpp` makes at run time with `rnd_keep()`): with
  `-frounding-math`, GCC 12.2 for aarch64 wrote that value as a 16-byte long
  double in a list of doubles, and `numbers` never ended in the job `Debian 12
  Bookworm arm64` (GAOL v5, [Using GAOL](using.md)).
  `textToInterval("0.1")` has to be the tightest interval
  enclosing the number read, and the number itself when it is a double. The
  constants have to be the tightest enclosures of π, 2π and π/2. No
  `const char*` nor `nullptr` may convert to an interval, and `interval(0)` has
  to be `[0, 0]`: the constructor from one string, which made it
  ambiguous, is gone (GAOL v5). The literals of IEEE 1788-2015
  (`[entire]`, `[ ]`, `[1,]`, `3.56?1`, hexadecimal numbers...) have to be read
  as the tightest intervals enclosing them, whatever the case of their letters,
  and `[inf]` and the like as the empty set. The numbers in base 16, 8
  and 2 (`0x10`, `0xff.8`, `0o17`, `0b101`, `0b1.1p3`), with the exponent after
  the `p` or without, have to be read as the tightest intervals enclosing the number their
  digits write, which the test computes from the digits: beyond 2^64, around 2^53
  and 1, beyond the doubles, with leading zeros and with random digits, alone,
  in intervals, in expressions and by `gaol_ieee1788::textToInterval`; a number
  that begins with 0 stays decimal (`010` is 10); and `0x`, `0o8`, `0b2`,
  `0b12` and the like are refused (GAOL v5). The reader took neither a
  hexadecimal number without exponent nor any number in octal or binary. Expressions read again and again
  have to give the same interval, and those GAOL cannot read or compute
  (`nth_root(8, 1.5)`, `sin(1)+`, `atan2(1)`...) have to throw. Built with
  LeakSanitizer, the tests check that the parser frees the nodes of all of
  them. The intervals written in decimal (`interval_format::bounds`), in the
  general, scientific and fixed formats with 1 to 20 digits, have to enclose
  the intervals, each bound less than one unit of its last digit away, near
  the powers of ten too, where a digit moved outward changes the exponent;
  read back, they have to enclose the intervals written, and so do the two
  numbers the format of the agreeing digits stands for, over positive and
  negative intervals. That format has to write the digits two bounds share
  only for bounds finite, not 0, of the same sign, with as many digits before
  the point and the same exponent, that share their first digit that is not
  0, and the bounds otherwise: `[1, 10]`, `[1, 2]`, `[0]` for a zero,
  `-1.25~[67, 0]` (GAOL v5: `1~[., 0.]`, `~[1., 2.]`, `~[-0., 0.]`,
  and every negative interval with its bounds). The text of a point
  interval, written with 1 to 25 digits in each of these formats, has to be
  read back as an interval enclosing it: the literal `[a]` of IEEE 1788-2015
  is written for a number that is the point itself, and read back as the
  point (`[4]`, and `[0]` for a zero, whatever the signs of its bounds), and
  the two bounds `[l, r]` otherwise, neither of them the point
  (`[0.1, 0.1000000000000001]` for `interval(0.1)`); the largest doubles and
  the subnormals, written with all their digits (309 digits, 1074 after the
  point), are written `[a]` and read back as the point where the C++ library
  writes them exactly. GAOL wrote `<a, b>` for every point interval,
  and the reader refused most of them (GAOL v5). In hexadecimal, the
  bounds have to be written in the hexadecimal-significand form of
  IEEE 1788-2015 (13.4.1) and read back as the same doubles, which is the
  recovery requirement of 13.4: over random intervals, and over the empty
  set, the infinite bounds, the signed zeros, the subnormals, the largest
  doubles and point intervals, written `[a]` as in decimal, `[0x0p+0]`
  for a zero whatever the signs of its bounds, read back as the same set,
  and a zero bound `0x0p+0` whatever its sign, the zero of 13.4.1 (GAOL v5:
  `[0x1.8p+0, 0x1.8p+0]`, `[-0x0p+0, 0x0p+0]` for `interval::zero()` with
  the SSE2 and the NEON intervals, and `[-0x0p+0, 0x1p+0]` for [−0, 1]); the
  bounds read back are compared with `==`, which does not tell −0 from +0.
  `operator<<` has to leave the precision of the stream as it was, and
  `std::setw` to pad the whole interval, adjusted to the right, to the left
  or inside (with `std::internal`, the fill follows the sign of the midpoint
  in the width and center formats, and that of the shared digits in the
  agreeing format), and after `0x` in the hexadecimal floating-point
  format of the stream. The texts written under the flags of the
  stream (`showpoint`, `showpos`, `uppercase`, `fixed`, `scientific`), its
  fill and a locale of its own (a decimal colon, digits grouped by three, or
  a decimal comma) have to be those `operator<<` wrote in a stream of its
  own, before it made the text in a character string, but for these
  changes: the bounds format writes its bounds in the C locale whatever the
  locale of the stream, so that the reader reads them back (it wrote
  `[1234:5, 1234567:25]` and `[0,25, 0,5]`); the width format writes the
  radius with the grouping of the locale, as the midpoint, and without a
  sign under `showpos` (it wrote `+2 (+/- +1)`), and a midpoint 0 as `0` (it
  wrote `-0` for [-2u, u]): 33 cases of four formats, over zeros,
  infinities, the empty set and point intervals (GAOL v5). The
  bounds format, `exact_string()` and `intervalToText()` have to write the
  same texts under a global locale of the program that groups the digits by
  one or two, as `unm_US` of the C library of GNU groups them by two: the
  exponent of a bound that its rounding outward moved below a power of ten was
  written with that grouping, and `interval(1e-299, 1)` was
  `[0.009999999999999999, 1]`, which does not contain it (GAOL v5). The
  width and center formats have to write the `midpoint()` and the `rad()`
  of IEEE 1788-2015: with every precision and flag, over the special values,
  the subnormals, the largest doubles, unbounded intervals and random
  intervals, the radius written has to be `rad()` rounded upward, less than
  one unit of its last digit above it, so that midpoint plus or minus it
  contains the interval, and never 0 for an interval that is not a point,
  which is written as its midpoint alone; the midpoint has to be written
  rounded to nearest, at most half a unit of its last digit away. GAOL wrote
  (l+r)/2 and (r-l)/2 rounded to nearest, which do not contain the interval,
  a radius 0 for [0, 5·10^-324] and `inf` for the midpoint of [10^308,
  1.7·10^308]. The empty set has to be `[empty]` in the five formats, and in
  the conversion to a string: two of them wrote `empty` (GAOL v5).
  `while (in >> x)` has to stop at the end of the input with `failbit` set,
  nothing thrown and the interval unchanged, and a line that is no interval,
  refused at its end (`[1, 2`) or as the reader reads it (`<3, 4>`), has to set
  `failbit` and throw `std::invalid_argument`, on a stream throwing on `failbit`
  too (GAOL v5). Blank lines have to be skipped, as the blanks before a number
  are, and under `std::noskipws` too, which keeps a number from skipping them:
  a file ending with an empty line, an empty line or a line of blanks between
  two intervals, and `in >> d >> x` over the two lines `1.5` and `[1, 2]` have
  to read what is there, and to end at the end of the input as
  `while (in >> d)` does over numbers, on a stream throwing on nothing, on
  `failbit`, or on `badbit` and `failbit`; an interval written on two lines is
  still no interval (GAOL v5). The skipping must not replace the checks that
  open any extraction: a stream that is not good, one without buffer included,
  is not read and keeps all its text, and the stream tied to the input is
  flushed before the first character is read, as for a number, so that a
  prompt shows before the user types (the `std::ws` of libstdc++ before GCC 12
  alone does none of this).
  Numbers with a million zeros after their point and an exponent of 7 digits
  (`0.00…01e1000001`, and in hexadecimal and in the uncertain form)
  have to be read exactly: the exponent was cut at 100000 (GAOL v5).
  Under a locale writing a decimal comma, where one is installed
  (`fr_FR.UTF-8`, `de_DE.UTF-8`, `French_France.1252`...), numbers have to be
  read as in the C locale, and `exact_string()` has to write points and read
  back bit for bit: the reading never ended there, and the test, which ctest
  would otherwise let run with no limit, fails after 5 minutes should it hang
  again (GAOL v5), in `tests/find_package`, `tests/fetch_content` and
  `tests/meson_subproject` too; the cache variable `GAOL_NUMBERS_TIMEOUT`
  gives it more time on a slower build (in the continuous integration, 900 s
  with GCC and the sanitizers on macOS x86_64, 600 s with LLVM Clang and the
  sanitizers on macOS arm64, 600 s for the coverage and 400 s with the
  sanitizers on Linux).
  Meson gives every test, the examples included, 300 s, and so does
  `make check` of the autotools build where `configure` finds `timeout` (GNU
  coreutils, which Homebrew installs as `timeout` and `gtimeout`, as the macOS
  arm64 jobs of the continuous integration do, but not the x86_64 one: Homebrew
  builds no bottle for macOS on Intel any more, and the runners failed to
  download the GNU sources it then compiles; `configure` prints what it found):
  a test that hangs fails with the status 124 of `timeout`.
  `make check GAOL_TEST_TIMEOUT=900` gives a slower build more time (GAOL v5:
  `make check` had no limit, and meson gave the examples its 30 s).
  Numbers of 5000 to 20000 characters, in decimal, in hexadecimal and in the
  uncertain form, have to be read as the tightest
  enclosures, known without reading them (`1.5` followed by zeros is 1.5, and
  followed by zeros and a 1 is between 1.5 and the next double...), under the C
  locale and under a locale writing a decimal comma; and under the comma
  locale, the number of 20000 characters has to take at most 10 times the
  time it takes under the C locale, and 50 ms more: the reader read the text
  again for each of its 125 comparisons or so, in a time quadratic in its
  length, and took 50 times as long (GAOL v5). The Ubuntu runners
  of the continuous integration have no such locale: its Linux
  jobs generate `fr_FR.UTF-8` for the test, and fail if it did
  not check under it (see [Continuous integration](continuous-integration.md)).
  With each mode flushing the subnormals to zero that the processor honours,
  alone and with the others (flush-to-zero and denormals-are-zero of MXCSR on
  x86, and, with GCC and Clang, FZ and FIZ of FPCR on 64-bit ARM and FZ of
  FPSCR on 32-bit ARM; with Visual C++ for 64-bit ARM, FZ and FIZ of FPCR
  through `_ReadStatusReg()` and `_WriteStatusReg()` with its NEON intervals,
  and FZ set through `_controlfp_s()` with its FPU intervals; GAOL v5), the numbers from 0 to the
  least normal double, in decimal and in hexadecimal, alone, in intervals and
  in the uncertain form, have to be read as the tightest intervals enclosing
  them, and the doubles among them, 0 included, as themselves: the reader
  compared each number with the doubles around it as doubles, and
  denormals-are-zero reads a subnormal as 0, so that 1e-310 was read as the
  interval from the greatest subnormal to the least normal double, which does
  not enclose it, and 0 as the greatest subnormal (GAOL v5). Under a mode
  reading the subnormals as 0 (denormals-are-zero, FZ, FIZ), `<a, b>` of two
  different subnormals, or of 0 and a subnormal (`<1e-310, 1e-309>`,
  `<0x1p-1074, 0x1p-1073>`), has to be
  refused, the empty set of `gaol_ieee1788::textToInterval` and the
  `std::invalid_argument` of `gaol::textToInterval`, and `<a, a>` of a subnormal
  and `<-0, 0>` read: the reader compared the two bounds as doubles, equal
  under the mode (GAOL v5). Intervals of
  subnormals (`[0, 5e-324]`, `[5e-324]`, `[-5e-324, 0]`...) written with 16
  digits under such a mode have to be read back, the mode restored, as
  intervals enclosing them: `operator<<` compares their bounds by their bits,
  and does not write them `[0]` (GAOL v5). The text has to be the one written
  without the mode: `operator<<` clears it before it writes (GAOL v5). It wrote
  a subnormal bound rounded to nearest, `[0, 4.94e-324]` with 3
  digits, below the upper bound, by the C library, which compares it with 0
  too where it uses gdtoa (FreeBSD, macOS) and writes 0, and whose Debug
  runtime of Visual C++ reports a failed assertion: the test skipped them,
  and now checks them, where the sum 2^-1060 + 0 by which GAOL checks the
  mode is 0 under it. With the FPU intervals of Visual C++ for 64-bit ARM, where GAOL cannot
  clear the modes, FZ is set by `_controlfp_s()` as a program would, and the
  bounds written have to be on their side of the subnormal bounds, which
  `operator<<` writes as 2^-1022 or 0: written to nearest, the upper bound of
  `[0, 5e-324]` was below it (GAOL v5).
- **`other_functions`:** midpoints (of subnormal bounds),
  widths, radii (`width()`, `rad()`, `mid_rad()`, +0 for the point zero of either sign),
  magnitudes, mignitudes,
  Hausdorff distances (of intervals with infinite bounds too, equal
  bounds being at distance 0), `nb_fp_numbers()` (across the two
  zeros), splitting, integer parts, `max(x, y)` and `min(x, y)` of every pair of
  intervals made of special bounds (the infinities, the largest and smallest
  normal numbers, subnormals, the zeros of both signs, the empty set),
  with the
  bits of the zeros and the subnormals told by their values, with the modes that
  flush the subnormals to zero set or not (the SSE2 and NEON intervals choose
  the bounds themselves, and the SSE2 ones give the other cases to the code of
  the other kinds), and, for those two kinds, of every pair of stored lanes made
  of special doubles (a NaN in one lane, bounds in the wrong order, an infinite
  bound...), whose bits have to be those of the formula of the other kinds, the
  constructor of the maxima of the bounds; `bisect(ratio)` of finite bounds next
  to the largest double (two parts that cover the interval and no overflow
  exception); `x / y`, `x %= y` and `y.inverse()`
  of the NEON intervals when a stored lane of an operand holds a NaN (quiet or
  signaling, of either sign, of the least and the greatest payloads), whatever
  the other lanes hold, which have to give the bits of `interval::emptyset()`
  (the kernels tell an empty operand on the integer bits of the four lanes: a
  threshold off by one lets the signaling NaN of the least payload through);
  the tools of interval algorithms
  (GAOL v5): `width_enclosure()`, `inflate(r)` and
  `interval::centered_form(m, r)` have to be the tightest enclosures of the
  exact width, of [a − r, b + r] and of [m − r, m + r], computed with exact
  rationals, on random intervals and
  radii (the first version of the point rounded both bounds upward, and its
  intervals did not contain them); `bisect(ratio)` has to give two parts that
  cover the interval exactly, cut strictly inside where `is_bisectable()`, for
  ratios from 10^-9 to 1 − 10^-9, `bisect(0.5)` being `split()`, and to throw
  `std::domain_error` for a ratio outside (0, 1) or NaN; `is_bisectable()`
  to be true exactly when a double lies strictly between the bounds; `hull()`
  and `intersect()` to be `|` and `&`; with infinite, NaN and largest bounds,
  and the empty set. The comparisons of IEEE 1788-2015
  (`precedes`, `interior`, `subset`, `equal`, `disjoint`, from Tables 10.3 and
  10.4, on intervals of zero, infinite and small bounds and the empty set), and
  the relational functions (`sqrt_rel`, `div_rel`...): `acos_rel`, `asin_rel`
  and `atan_rel` have to keep their value within 6 doubles for |x| from 1 to
  2^51, of either sign, and decide an interval of a single double beyond 2^53;
  `div_rel(K, J, I)` for a negative K and a J with 0 inside (GAOL v5, the case
  of the SSE2 intervals that was written with scalar operations; every kind of
  intervals is checked) has to be the hull of `I & [-oo, U]` and
  `I & [D, +oo]`, U being `K.right()/J.right()` rounded upward and D being
  `K.right()/J.left()` rounded downward, taken from the exact quotients
  (rational numbers) and not from a division, on 5 000 random cases of
  exponents from the subnormal numbers to the largest, past 2^500 and 2^-500
  and with infinite bounds, each with 16 intervals I whose bounds are next to
  U and D, 0 and the infinities (80 000 checks, the empty I's included). `less`,
  `strictly_less`, `is_entire` and `is_common_interval` have to give the values
  of Tables 10.3 and 10.4, and `==` and `!=` must be the equality of sets and
  its negation between two intervals (`equal` of the standard, over 729
  pairs), and not compile with a double, `certainly_neq()` and the possibly
  relations being gone. `gaol_ieee1788::operator<<` has to write an interval as
  `operator<<` does, in a file that does not include the expressions. Each name
  of `gaol_ieee1788` has to be the operation of the standard it names, which a
  wrong translation would not show at
  compilation: the eight comparisons against the bounds of Table 10.3 and the
  empty cases of Table 10.4, over 20 000 pairs; `inf`, `sup` and the numeric
  functions against Table 10.2; the reverse functions with the arguments in
  the order of the standard, `mulRev(b, c, x)` being `div_rel(c, b, x)`; `pow`
  against the pow of Table 9.1, which GAOL's own `pow` is not for a negative
  base, and at integer exponents beyond the ints, where it has to give the
  tightest bounds on x >= 0 and GAOL's own `pow` the integer power on the
  whole of x, and the empty set
  for a base with no point in [0, +oo], `pow([-4, -1], [DBL_MAX])` (GAOL v5).
  The reverse functions of max, min, sign and floor (`max_rel`, `min_rel`,
  `sign_rel`, `floor_rel`, GAOL v5) have to be the hulls of their sets, read
  from the definitions of the functions apart from the code: on every interval
  whose bounds are among -oo, -2, -1.5, ..., 2, +oo, -0 and +0, and the empty
  set (among -oo, -1, -0.5, -0, +0, 0.5, 1 and +oo, for every z, y and x of
  `max_rel` and `min_rel`), the sets then being unions of intervals whose ends
  are multiples of 1/2, read at the multiples of 1/4 from -4 to 4; on 66 cases
  written out (disjoint, touching and nested intervals, infinite bounds,
  -0 and +0, subnormal bounds, a z holding no sign or no integer, and
  `floor_rel` beyond 2^53, where floor(sup z) + 1 is no double and the bound is
  the double above it); `floor_rel` at every magnitude up to DBL_MAX, against
  floor(sup z) + 1 computed exactly, x having its bounds next to ceil(inf z) and
  floor(sup z) + 1 in a third of the cases; and on 20 000 random intervals of
  every magnitude, where every double of x sampled that the definition puts in
  the set has to be in the result, which has to lie within x with its finite
  bounds in the set, or at its open end (0 for `sign_rel`, floor(sup z) + 1 for
  `floor_rel`). `gaol_fma()`, `width()`, `rad()`, `floor()`, `ceil()`,
  `integer()`, `trunc()` and the two roundings to the nearest integer have to
  give, for constants the compiler knows and in the four directions, what they
  give at run time (GAOL v5): `gaol_fma()` was `__builtin_fma()` where the
  program had `-mfma`, and GCC and Clang computed it to nearest in a program
  compiled without `-frounding-math`. And `gaol_fma()` of a value the compiler
  does not know, rounded downward then upward, has to give the two values:
  GCC 11 and 15 gave the first twice, with `-frounding-math` too, where it was
  `__builtin_fma()` (GCC bug 34678), and GCC and Clang do so where it is an asm
  statement that is not volatile.
- **`ieee1788`:** `gaol_ieee1788` as a program uses it, under
  `using namespace gaol_ieee1788;` alone. Every name of the standard it provides
  is called unqualified, which compiles only if none of them is ambiguous with
  a function of `gaol_core`. `pow` has to be the standard's with an interval, an
  `int` or a `double` exponent: on a negative base, at `[0]`, and at infinite,
  NaN and beyond-the-ints exponents, and at the exponents [+oo] and [-oo]
  that only an SSE2 or a NEON register holds, which give the empty set as for
  `gaol::pow` (`elementary`, GAOL v5); `pown` and `gaol::pow` the integer power,
  for an exponent of any integer type too (GAOL v5): `pown([2], 3000000000u)`
  is the overflowing power, which the conversion of the exponent to a negative
  `int` made a tiny one, `gaol::pow(x, 3L)`, which was ambiguous, the cube,
  `pown(x, -2L)` and `gaol::pow(x, -3LL)` the negative powers, and an exponent
  beyond the unsigned ints the power, from CORE-MATH's pow (GAOL v5:
  [-oo, +oo]): odd and even, the tightest bounds of mpmath beyond 2^53 where
  it is a double, as `gaol::pow(x, [n])`, within three doubles of them where
  it is none, beyond the long longs as for
  ±(2^63 - 1) or ±(2^63 - 2), and beyond 64 bits for an `__int128` where it
  is an integer type (the GNU modes of GCC and Clang with libstdc++, every mode
  with libc++, as on macOS and in the configuration of `linux.yml` with libc++;
  elsewhere the program says these are not checked);
  an enumeration as the order of `pown()`, `rootn()` and `pownRev()`, as an
  `int`, one with a unary `+` of its own among them, and beyond the ints as the
  integer it promotes to, and no floating-point order for them, nor one that converts to a
  `double` (a `static_assert`, GAOL v5), which they cut to an integer;
  `rootn()`, `gaol::nth_root()` and `pownRev()` with a `long`, `long long`,
  `unsigned long` or `unsigned long long` order (an `unsigned long long` within
  the unsigned ints included, up to `UINT_MAX`, which gives the roots of the
  `unsigned int` of that order), and beyond the unsigned ints the tightest
  enclosures of the roots, compared with doubles computed by mpmath, and beyond
  64 bits for an `__int128` where it is an integer type, the roots of [2, 8]
  and [-8, -2] being within 2^-90 of 1 or -1 (the bounds 1 - 2^-53, 1 and
  1 + 2^-52), `rootn(x, 3000000000u)`, which was wrong, and
  `pownRev(c, x, p)` for p = 0 and for a negative p (GAOL v5, where it threw
  `std::domain_error`): x where 1 is in c for p = 0, and for p < 0 the exact
  roots of the reciprocals of c where they are doubles (`pownRev([1, 8], -3)`
  is [0.5, 1]), the tightest ones beyond the ints (`-5000000001LL`, `-5000000000LL`),
  `INT_MIN`, whose opposite no int holds, and no solution for the part of x
  in the gap of c (`pownRev([-1, 2], [-0.5, 0.5], -3)`) nor for the point 0
  (`pownRev([1, +oo], [0], -2)`);
  `numsToInterval()` and `isMember()` take ±(2^53 + 1)
  as the integer it is, and bounds in the wrong order give the empty set;
  `centeredForm(m, r)` (GAOL v5) has the bounds of
  `interval::centered_form(m, r)`, bit for bit, [0.75, 1.25] for (1, 0.25), and
  is empty for r < 0, a NaN or an infinite m;
  `overlap(a, b)` (GAOL v5) has to be the state that the set specification of
  Table 10.7 gives, whose quantifiers are read over a finite model of the real
  line (the finite bounds of the two intervals, and three points in each gap
  between them and beyond them), on 31 449 pairs: the empty set, 104
  intervals with bounds that are infinite, zeros of both signs, subnormal,
  1 + 2^-52 or the largest double, and 20 000 random pairs whose bounds meet
  or nearly meet. Exactly one specification holds for two nonempty
  intervals, but for `meets` and `metBy` with a point interval on a bound of
  the other one, which the standard gives to `starts`, `finishes`,
  `finishedBy` or `startedBy`; `overlap(b, a)` has to be the converse state,
  the states are numbered as in the table, and `disjoint`, `equal` and
  `subset` have to be masks of states: `disjointMask`, 0xF001, of the note of
  10.6.4, and the masks of `equal` and `subset`, 0x8040 and 0xC3C0, which the
  table gives; `operator<<` has to write the name of each state, as Table 10.7
  spells it, padded to the width of the stream as a whole, and
  `overlapping_state(200)` for a value that is no state, and, the type being of
  `int`, `overlapping_state(-1)` and `overlapping_state(256)`;
  the bounds of `gaol_ieee1788::pow` and of `gaol::pow` on 117 boxes, each
  reaching a branch of the pow of Table 9.1, which the two share, or of what
  `gaol::pow` adds to it (the integer power, beyond the ints too), the
  corners where the base is 0 or +∞ or the exponent infinite included: they
  have to be the bounds the table gives, taken from the code and each checked
  against the exact power computed with 500 bits by mpmath
  (`tests/tools/pow/checkrows.py`), the tightest ones but for the integer
  power `pow([0, 1 + 2^-52], [-2])`, one double below, (1 + 2^-52)^-2 being
  within the error bound of the integer power of a double (GAOL v5: the
  integer power `pow([0, 3], [100])` was one double above), compared with
  `==`, which does not tell −0 from +0, and the
  same with the exponent given as a double.
  GAOL's functions on intervals and on an interval
  and a number; the functions of C on numbers, by `static_assert`.
  `intervalToExact()` has to be `exact_string()`, read back bit for bit, and
  to leave the global output format alone; a zero bound of either sign has
  to be written `0x0p+0` and read back as +0, the same set, written the same
  again (`[-0, 1]`, `[-1, -0]`, `sqr([-1, 2])`: GAOL v5), and a subnormal
  bound to keep its sign under each mode that flushes the subnormals to zero
  the processor honours (a test of the zero by `x != 0.0` would write
  `[-2^-1074, 1]` with a positive lower bound under denormals-are-zero); the
  check of it by a second thread writing intervals meanwhile is commented
  out, the tests running no thread. `textToInterval(intervalToText(x))` has to
  contain x for a point interval x, `interval(0.1)` first: it was
  the empty set (GAOL v5); and to be x itself for a text `[a]`. The point
  interval of a double written by `operator<<` in the hexadecimal
  floating-point format of the stream (`fixed | scientific`), with 0 to 20
  digits, has to be written in that format (`0x`) and to read back holding the
  double, for 19 doubles with both signs of the subnormals and of the least
  normal one: a C library that limits the digits and rounds to nearest would
  write `[a]` with another number. libstdc++ ignores the precision there, so
  that the check bites with the other libraries only (GAOL v5, #43 question 8;
  it is here and not in `numbers`, which GCC 12.2 for aarch64 miscompiles after
  any change).
  `intervalToText(x)` has to be an interval literal of the standard, `[l, r]`,
  `[a]` (`[4]`, `[0]`) or `[empty]`, with the digits of the precision of the
  intervals, whatever the global format and the locale: in each of the five
  formats, with 1, 3, 8, 16, 17 and 30 digits, and under a locale writing a
  decimal comma where one is installed, where `operator<<` writes
  `1.5 (+/- 0.5)`; the texts written by hand with 16 digits and with 1, and
  with the other precisions the text `operator<<` writes in the bounds
  format; a grammar of the literals of Tables 9.5 and 12.2 checks the text,
  and `textToInterval` has to read it back as an interval containing x (GAOL
  v5). Under that locale, `operator<<` has to write the bounds format with a
  decimal point, `[0.25, 0.5]`, and the text it writes for a point (`-2.5`,
  `12.5`, `0`, minus the least subnormal..., with 16 digits, and in the fixed
  format with no digit and the showpoint flag, and with 1074 digits) has to
  be read back by `gaol::textToInterval` as an interval containing the
  point, and as the point itself when it is one number (GAOL v5: the literal
  `[a]` wrote `[-2,5]`, read as `[-2, 5]`, `[12,5]`, read as the empty set, and
  `[0,]`, read as `[0, +oo]`, then a point with its two bounds, `[-2,5, -2,5]`,
  which the reader refused). `textToInterval` has to read each name of
  Tables 9.1 and 10.5 as the function of that name, in any case of letters,
  `pow([-4,-1],2)` being the empty set, and `cancelMinus`, `cancelPlus`,
  `intersection` and `convexHull` (10.5.6, 10.5.7) with the exact bounds
  written apart from the functions, and to give the empty set for the names
  of GAOL alone (`nth_root`, `cbrt`, `log1p`, `erf`, `hull`...) and the calls
  that are wrong, where `gaol::textToInterval` reads the names of GAOL
  (GAOL v5).
  `mulRevToPair(b, c)` has to be the pair of 10.5.5, the part below first,
  `(u, empty)` for one part and two empty sets for none (GAOL v5):
  tight on cases whose parts have exact bounds and on thirds, against exact
  quotients, and on every b and c with integer bounds in [−3, 3], each
  x = k/4 of the set in one of the two parts, the convex hull of the two
  being `mulRev(b, c)` (the first version of the point put the part above
  first). `erf` and `erfc`, which the standard does not name and
  `gaol_ieee1788` does not hold, have to be found on an interval by
  argument-dependent lookup, and to remain those of C on a number (GAOL v5).
- **`exceptions`:** the exceptions of IEEE 1788-2015 (12.1.3) and the
  InvalidOperand mode (14.3), GAOL v5. A handler counts the exceptions of its
  thread, and each case, written by hand from 12.12.7 and 13.4, has to give its
  value and signal the exception it names once, or none:
  `UndefinedOperation` for the constructors from numbers that fail
  (`interval(2, 1)`, `interval(NAN)`, `x = +oo`, `centered_form(1, -1)`,
  `numsToInterval(+oo, -oo)`...), in both namespaces, for the constructor from
  a register of the SSE2 and NEON intervals given a lane at −∞ (not the order
  of its bounds, and not its form without the check), for the readings that
  fail (a text that is no expression, an error of the reader, a null pointer,
  with the `std::invalid_argument` or `std::domain_error` of `gaol`) and for a
  literal that holds no interval anywhere in a text (`[2, 1]`, `[+inf]`,
  `sin([2, 1])`), once for several causes; `PossiblyUndefinedOperation` for an
  undecided literal (`[1/3, 1/3]`, `[pi, 3.14159265358979323846]`); nothing
  for a text whose value is empty without such a literal (`sqrt(-1)`,
  `[empty]`) nor for the calls of the library that give their constructors the
  NaN bounds of an empty operand or the double of the program (`integer()`,
  `split()`, `max()` of the empty set, `pow_rel()`, `x &= +oo`...). The
  handler and the mode are the thread's own: two threads that meet before
  they signal, and again before they remove theirs, each see their own, and a
  thread starts with none (the only test that starts threads, linked with
  those of the system in the three builds). The handler runs in the rounding
  direction of the program, and the one that throws leaves the call with its
  exception, the direction unchanged, through `gaol_ieee1788::textToInterval()`
  too, which does not catch it. With the mode on, 45 operations given each of
  six objects that hold no interval, made from the lanes of a register
  (`[2, 1]`, `[-0, NaN]`, `[+oo, +oo]`, two signaling NaN...), signal
  `InvalidOperand` once and return the empty set, `false` or NaN, as each
  reverse function of the three kinds of interval does with one of them in any
  of its arguments;
  `is_empty()`, `left()`, `right()` and `set_contains()` signal nothing, and
  nothing is signalled with the mode off.
  Twenty mutants of the library fail it: a handler or a mode of the whole program,
  a signal for every reading, no `PossiblyUndefinedOperation`, one signal per
  side of `textToInterval(sl, sr)`, a construction of the library that
  signals, no value for an invalid operand, a signal inside the catch of
  `gaol_ieee1788::textToInterval()`, `sqrt()` without the check, two
  signaling NaN taken for the empty set, `PossiblyUndefinedOperation` for a
  literal with a written infinity (`[1e400, inf]`), `nth_root_rel()` with an
  order beyond the ints that signals twice, `operator>>` that sets its
  interval and its stream after the signal, which a handler that throws
  leaves undone, and the twins of the operations of the headers
  (`GAOL_RETURN_IF_WATCHED()`) that check nothing, for `x &= y`, `x |= y`,
  `-x`, the relations, the boolean functions and the numbers of
  `gaol_ieee1788`, or that are never called.
- **`decorated`:** the decorated intervals of IEEE 1788-2015 (Clause 11,
  12.12), GAOL v5. The interval part of every decorated function, `fma`
  included, is that of the bare one. `new_dec()`, `set_dec()`, whose
  forbidden pairs are corrected and whose `ill` gives NaI with `UndefinedOperation`, `nai()` and
  the parts, `interval_part()` of NaI signalling `IntvlPartOfNaI`; the
  decorated constructors, NaI with one `UndefinedOperation` where the bare one
  fails; for each operation, the decoration at the edges of its domain (`sqrt`
  at -0 and below 0, `log`, `log1p`, `asin`, `acosh`, `atanh`, `rsqrt`, `1/x`,
  the roots of every parity and sign, `pow` of both namespaces, `compoundm1`),
  the min rule, `com` becoming `dac` where a result overflows, the tangents
  across a pole, `atan2` across, along and away from the half-line y = 0, x <
  0, and the functions that jump, which give `def`, `dac` where they jump at a
  bound of their input only (`ceil([1.1, 2])`,
  `round_ties_to_even([1.6, 2.5])`, `floor([DBL_MAX])`) and `com` elsewhere; a
  double as the exact parameter, NaI for an infinite one or a NaN, `x / 0.0`;
  an integer that is no double (2^53 + 1, 2^64 - 1) contained in the result of
  the constructors, of the operators in both orders and of `pow()`, and
  compared as itself by `isMember()`: converted to a double, it was lost; the
  exponents of `pownRev()` beyond the ints, which were cut to an int; NaI
  through every kind of operation, the operations decorated `trv`
  (intersection, union, `cancel_minus()`, `integer()`, `%`, the reverse
  functions), which give NaI for NaI whatever they give for the empty set;
  `mulRevToPair()`, the numeric functions, NaN for NaI, and the boolean ones,
  false for NaI, and `overlap()`, which takes NaI as the empty set after one
  `UndefinedOperation`; one signal for each call in the InvalidOperand mode,
  `new_dec()`, `set_dec()`, `x / 0` and `nth_root(x, 0)` included; an object
  that holds no interval, [+∞, +∞] or subnormal bounds in the wrong order under
  denormals-are-zero, decorated `trv` while the mode is off, the operations
  given one once it is on returning the empty set, which had `dac` or `com`;
  braces round numbers, which make a bare interval for each function that takes
  the two types (`sqrt({1.0, 2.0})` was ambiguous) and never a decorated one,
  and the calls under `using namespace std` (`min(x, y)`), for a derived class,
  a `reference_wrapper` and through a pointer; the names of
  `gaol_ieee1788`, and the integers of other types (`pow(x, 2L)`,
  `rootn(x, 2u)`); 11.4 over 53 unary and 17 binary operations and 16 inputs
  each (no empty set with `def`, `dac` or `com`, no `com` unbounded, NaI for
  NaI: `tanpi()` of a point half-integer gave the empty set with `com`); and
  the decorations under denormals-are-zero and flush-to-zero, set again before
  each operation, which a test of a domain by comparisons of doubles would get
  wrong (SSE2 intervals on x86-64). Of forty-four mutants of the decorations,
  forty-three fail it; the one that survives with GCC is a test of the domain
  of `sqrt()` by a comparison of doubles, which GCC moves after the call of the
  bare `sqrt()`, which clears these modes. The decorated literals: their
  reading in both namespaces, `com` becoming `dac` where a literal overflows
  and refused where it writes an infinite bound, 48 texts that give NaI after
  one `UndefinedOperation` (the pairs 11.4 forbids, a decoration after an
  expression, a literal of no interval...), and a null pointer, `[nai]` which
  signals nothing, `PossiblyUndefinedOperation` where the order of the bounds
  is not decided, a handler that throws, and the bare readings, which refuse
  them; `operator>>`, with the end of the input, `failbit` and the exceptions
  of the stream; `operator<<` in the five formats of the intervals, as one
  item; the decimal and exact texts of 36 pairs of an interval and a decoration
  read back; and the writers given an object that holds no interval, in the
  InvalidOperand mode. The allocations that fail in the decorated readings are
  in `expressions`. `doc/compare/itf1788` runs the 1687 decorated cases of
  ITF1788 besides.
- **`iota`:** the total intervals (GAOL v5), `total_interval` and the flag iota
  of the decorated intervals; `with_iota()`, `only_iota()` and the constructor
  from a `total_interval` of the decorated ones, which braces do not reach. Each function on an input inside its domain, one
  that leaves it, the empty set, {iota} and an input that holds iota: the
  interval part is that of the bare function, iota comes from the inputs and
  from leaving the domain, and an empty input adds none; the constructors, `&`
  and `|`, the operators with a double (an infinite one and a NaN, `x / 0.0`),
  `==` and `!=`, and the texts, written and read back in the decimal, the exact
  and the hexadecimal forms, with those that are refused; every function and
  operator of a text read as a total interval, against the same one on total
  intervals. It fails where an
  empty input adds iota, where `&` keeps the iota of either input, where an
  operation outside its domain gives a decorated interval without iota, and
  where `==` does not compare iota. Then every name `gaol_ieee1788` gives to
  total intervals against that of `gaol`, its relations of sets with iota among
  the elements, the orders of `pown` and `rootn` given as enumerations, and its
  reading and writing, where every name of the standard in an expression gives
  iota as the function of that name does.
- **`iota_reverse`:** the reverse functions of the total intervals. Points of
  x and of the other arguments, iota among them, are taken through the forward
  function, and each point that satisfies the constraint for sure must be in
  the result of the reverse, which must stay in x, hold iota by the rule, and
  without iota anywhere be the bare function; then exact results, those of the
  article of total interval arithmetic among them. It fails where a contractor
  forgets the values outside the domain, the case where another argument is
  iota, or a point at an open end of a domain. Then each reverse of
  `gaol_ieee1788` on total intervals against that of `gaol`, and the hull of
  `mulRevToPair` against `mulRev`.
- **`marked_reverse`:** every reverse function for the three kinds of interval.
  On boxes of bounds of each sign, unbounded and empty ones among them, the
  bare one must give the interval part of the total one without iota, the
  decorated one that of the bare one decorated `trv`, and NaI for a NaI
  argument; then each name of `gaol_ieee1788`, which must keep a solution and
  empty a point that is none, the orders that `pown_rel()` and `rootnRev()`
  take and refuse, and the braces, which make bare intervals (those of total
  intervals are in `iota_reverse`). It fails where a
  name of the standard calls the wrong reverse, where the decorated one does
  not contract, or where a floating-point order is truncated.
- **`core_math`:** the bounds of the elementary functions against CORE-MATH
  itself. CORE-MATH is correctly rounded in the rounding direction in effect,
  so the tightest bounds of f at a double x are the values it gives rounding
  downward and upward, which the test computes by setting the direction itself,
  independently of GAOL. Computing in the upward direction it keeps, GAOL takes
  the upper bound from CORE-MATH and the double below it as the lower one: its
  bounds have to enclose the tightest ones, to be equal above and within one
  double below, and to be the tightest ones where the sources of the intervals
  (`gaol/core/`) give the exact value themselves (`log(1)`, `sin(0)`, the
  bounds of π/2 at `asin(1)`...).
  Where the `fma()` of the C library is mingw-w64's own on a 64-bit ARM
  processor (llvm-mingw, before mingw-w64 12), which GAOL does not replace
  because it is the instruction `fmadd`, the test calls that function through a
  pointer read at run time, so that the compiler cannot make it the instruction
  itself, and checks it against the 1 384 exact triples of `tests/fma_values.py`
  in the four rounding directions; `-DGAOL_TESTS_CHECK_LIBRARY_FMA=1` asks for
  it anywhere, which shows that it fails on an `fma()` that adds the products
  of the halves with a rounding each, as that of mingw-w64 for x86 does (GAOL v5).
  Each function is tried at the ends of its domain and next to them, at the
  values GAOL treats apart, at the powers of two and their neighbours, at the
  subnormals, and at random doubles of every magnitude. `pow(x, y)` has to be
  the tightest at the corner of a box, `[x]` by `[y]`, both bounds, the lower
  one being the power itself where it is a double (GAOL v5): 84 070 pairs, the
  powers of two to the powers t/p (2<sup>p</sup> to the power t/p, t around
  the ends of the doubles), the numbers
  c<sup>2<sup>k</sup></sup>·2<sup>f·2<sup>k</sup></sup> to the powers
  a/2<sup>k</sup>, with subnormal bases and powers, powers just below the
  least double and just beyond the largest one, and midpoints between two
  doubles that CORE-MATH computes exactly, the integers from 2 to 100 to the
  powers a/2<sup>k</sup>, k ≤ 3, and random pairs, each with the neighbours of
  its base and of its exponent. Where x<sup>y</sup> is rational, 8 981 pairs,
  3 211 of them a double (at least 8 000 and 3 000 must be), the reference is
  x<sup>y</sup> itself, computed with integers apart from GAOL and from
  CORE-MATH, whose values downward and upward have to be its roundings too.
  Where x<sup>y</sup> is the 2<sup>k</sup>-th root of a rational, y being
  A/2<sup>k</sup> with k ≤ 6, 12 540 pairs (at least 1 000 must be), the
  doubles are compared with it exactly too, d<sup>2<sup>k</sup></sup> with
  x<sup>A</sup>. Elsewhere x<sup>y</sup> is neither a double nor the midpoint
  of two, and the reference is CORE-MATH's values downward and upward, which
  have to be two neighbouring doubles, GAOL's bounds having to differ. A
  fault of CORE-MATH is so told apart from one of GAOL's bounds: CORE-MATH's
  `pow` rounded to nearest in every direction the midpoints of its exact phase
  on 32-bit ARM, compiled by Visual C++ it was -0 downward from
  2<sup>−1075</sup> to about 2<sup>−947</sup>, and on a 32-bit x86 Windows,
  with Visual C++ and with MinGW-w64 at -O0, it rounded its square roots to
  nearest, which put GAOL's upper bound of `pow([x], [0.5])` below the root at
  subnormal x (see `3rd/README.md` and `gaol/math/gaol_core_math_port.h`). Among
  the pairs is 8 to the double nearest 1/3, whose product 3y rounds to 1 without
  being 1. With flush-to-zero set (x86), the lower bound of
  `pow([0.5], [2^-1074])` has to stay below 1, the product 1024y
  being flushed to 0. Twenty powers at the ends of the doubles (those that
  overflow or underflow by far, those next to the limits 2<sup>1024</sup> and
  2<sup>−1075</sup>, and six just above 2<sup>−1075</sup>), among them a power
  of two to a huge exponent (2<sup>265</sup> to the power
  0x1.5b5e5d4dad97fp+1015, which CORE-MATH's `pow` gave as 1 before its import
  of 30 November 2026), have to be the roundings mpmath computes in each of the
  four directions (`tests/tools/pow/beyond_values.py` recomputes them), and the
  enclosures of the power of two are [the largest double, +∞] and [0, the
  smallest subnormal] (GAOL v5). `exp2`, `exp10`, `log2` and `log10` have
  to be the tightest enclosures, and the exact values themselves where they are
  doubles (`exp2` of a whole number, `exp10` of 0 to 22, `log2` of a power of
  two, `log10` of a power of ten up to 10^22). `nth_root(I, q)` has to be an
  enclosure for a negative q too, which is `inverse(nth_root(I, -q))`, and
  `nth_root(I, 3)` the cube root CORE-MATH gives. The functions of Table 10.5
  GAOL provides, but `compoundm1`, which CORE-MATH has not and which the test
  `compoundm1` (below) checks, have to be the tightest enclosures over
  intervals too: the hull of their image, computed from the values at the
  bounds of the part of the interval in the domain (`expm1`, `exp2m1`,
  `exp10m1`, `log1p`, `log2p1`, `log10p1`, `rsqrt`, `atanpi`, `asinpi`,
  `acospi`), at the points of the box nearest to the origin and farthest from
  it (`hypot`), at the corners of the box (`atan2pi`), and, for `sinpi`,
  `cospi` and `tanpi`, at every multiple of 1/2 within, enumerated one by one,
  where their extrema and poles are (GAOL v5). The bounds are drawn among the
  points where the value is a double (2<sup>k</sup> − 1, 10<sup>k</sup> − 1, the
  powers of 4, Pythagorean triples, the diagonals) and their neighbours, so
  that a value taken for exact when it is not, which gives a bound that no
  longer encloses the image, fails as a double missed does. The arguments of
  `asinpi` next to
  ±1 where CORE-MATH shifted a 64-bit integer by 65 bits are among them: the
  jobs of the continuous integration with the sanitizers stop there if that
  undefined behaviour comes back. `sin` is also checked, in the four
  rounding directions, against the values of the upstream sources of
  CORE-MATH compiled unchanged, at 19 arguments that take its accurate path in
  the upward rounding, which computes with the 128-bit integer GAOL ports
  (see [3rd/README.md](../3rd/README.md)): comparing CORE-MATH with itself,
  the rest of the test cannot see a fault of that port, which the jobs
  computing with the two 64-bit halves would then find here. `cos` is checked
  in the four rounding directions at 45 arguments of its accurate path, against
  its roundings computed with mpmath at 4 000 bits (the upstream sources
  compiled unchanged give them too; `tests/tools/cos/` recomputes them and
  tells how the arguments were found), and the bounds of `cos` of each have to
  be the tightest ones. The arguments reach the branches of that path (the
  reduction of the argument rounding up or not, the three ways of combining the
  two products, every range of exponents of the table of 1/(2π) beyond
  2<sup>31</sup>, the four arguments `exceptions()` rounds apart, with both
  signs) (GAOL v5). First of all,
  the test checks the `fma()` and `round()` of the C library, which CORE-MATH
  and GAOL call (`fma()` wherever the compiler has no fused multiply-add
  instruction, as with `GAOL_FMA` off; GCC for Windows takes `-mfma`, and the
  test then calls `__builtin_fma`, as GAOL does, which is the instruction):
  `fma()`
  correctly rounded in the four rounding directions at six triples, three
  error-free products `fma(a, b, -a*b)` among them and `x + x*2^-54` as
  `cr_tan()` computes it, and
  `round()` the same in every direction at ±0x1.fffffffffffffp-2, ±0.5, ±2.5
  and 2<sup>52</sup> − 1/2, against values computed with exact rational
  arithmetic. The `fma()` and `round()` of mingw-w64's own math library on
  x64 fail 21 and 6 of these checks under wine (GAOL v5): where the library is
  that one (`GAOL_MINGW_OWN_MATH` of `gaol/gaol_config.h`), GAOL calls the
  instruction (`-mfma`) or its own `gaol_fma_upward()` of `gaol/math/gaol_fma.h`
  without it (the `fma()` check calls `gaol_fma()`, right in the four
  directions), and its own `gaol_round()` of
  `gaol/math/gaol_round.h`, which the `round()` check then
  calls, and which a second function checks on every platform: the nearest
  integer, halfway values away from zero, with the sign of a zero, in the four
  rounding directions, at 41 values (±0x1.fffffffffffffp-2, ±0.5 and the
  double above it, the doubles next to 1, the halfway values, 2<sup>51</sup> + 1/2,
  2<sup>52</sup> − 1/2, the subnormal numbers, the infinities) and, against a
  reference that calls no `round()`, at the doubles around every power of two
  and every halfway value from −2000 to 2000 and at random ones of every
  magnitude and of the first ones (GAOL v5). A third checks `gaol_fma()` on
  every platform, apart from the C library (GAOL v5): `a*b + c` rounded once, in
  the four rounding directions, by the direction given and by the one in effect
  (MXCSR on x86, `fegetround()` elsewhere), at the triples of
  `fma_values.py` (`tests/fma_values.h`; exact rational arithmetic: errors of
  products, products that cancel, halfway cases of both parities, a product far
  below `c` and above it at every distance, significands of a few bits set or
  cleared at every gap of 140 bits, products whose dropped bits are just under a
  half with `c` the size of what is missing, products below the least
  subnormal number, the subnormal range, the edge of the overflow), at the error
  of 20 000 products that the products of the halves of
  Dekker give with no fma, at the zeros of every sign, the infinities, the NaN
  and the overflows written out, and, where the platform has the instruction or a
  C library whose `fma()` is right, at 200 000 random triples of every kind
  against it (cancellations, the subnormal range, the edge of the overflow,
  operands of a few bits, a product and `c` up to 130 bits apart); the lines of
  the port header that give the sources `gaol_fma_upward()` are repeated, and
  the copy is checked against `GAOL_SOFT_FMA` (not the header itself, which no
  test compares with it: the copy is to be changed with the header). A fourth
  checks `gaol_fma_upward()`, which GAOL calls where `GAOL_SOFT_FMA` is 1 and
  which is right in the upward
  direction alone (it takes for granted the direction GAOL runs in, and a debug
  build checks it): at the triples of `fma_values.py`, upward, then at 900 000
  triples of the kinds its three fast paths (x86-64 with a 128-bit integer) are
  for and of their edges (the error of a product and the values next to it, `c`
  above the product by 2<sup>3</sup> to 2<sup>143</sup> with the halfway cases of
  products of a few bits, anything with the zeros, the infinities and the NaN,
  `c` near the ends of its exponent range, products of a few bits, `c` of the
  size of the product or below it down to 80 binades with the near
  cancellations), against
  `gaol_fma_directed()` and, where there is one, against the instruction; the
  fast paths have to take most of the triples that are theirs. CORE-MATH
  computes with `gaol_fma_upward()` there, so that the checks that call it in
  another direction (the four roundings of the hard cases of `sin`, `cos`, `cbrt`
  and `rsqrt`, the exception flags, `pow` at the limits) are not run, and
  those that compare the lower bounds with the value rounded downward compare
  them with the value rounded upward, which a lower bound is or is the double
  below: the builds with the instruction, or with a library `fma()` that is
  right, run them all. The `ldexp()` CORE-MATH rounds the subnormal values
  of `erfc` with, `gaol_ldexp()` of `gaol/math/gaol_ldexp.h` with every compiler
  (the `ldexp()` of the UCRT of Windows and of macOS do not always round in
  the direction in effect), has to be x·2<sup>n</sup> rounded
  once in the four directions, against the value computed from the bits of
  x with integers: at the halfway points between two subnormals, next to the
  least subnormal and to the least normal double, beyond the largest double,
  and at 20 000 random pairs, three in four of them giving subnormals
  (GAOL v5). Seven exact results of `hypot` and `pow` (`hypot(3, 4)`,
  `pow(9, 0.5)`, `pow(1.125, 5)`...) have to raise no exception flag in the
  four directions, read in MXCSR on x86 and in FPSR on 64-bit ARM: on a
  32-bit x86 Windows the `fesetexceptflag()` of
  `gaol/math/gaol_core_math_port.h` took the `FE_*` values of the UCRT for
  bits of MXCSR, and left inexact raised (GAOL v5);
  `cbrt(27)` with MinGW-w64 for 32-bit x86, and `pow(2, -1074)` on 32-bit ARM,
  leave it raised whatever the port, CORE-MATH not finding them exact there.
  On 64-bit ARM, `asinpi(2)`, `rsqrt(-1)`, `pow(-2, 0.5)` and `pow(0, -1)`
  have to raise their flag (invalid, or divide-by-zero for the last) in FPSR
  and leave FPCR as it was: the functions of `<fenv.h>` of mingw-w64 from
  before March 2025 take FPCR for the flags, where the invalid one is FIZ on a
  processor with FEAT_AFP, and the reference of `asinpi` at a subnormal
  computed next was the subnormal itself, on some runners of the llvm-mingw
  job; the port header writes those functions on FPSR, for the toolchains
  whose `FE_*` values are the bits of FPSR, llvm-mingw 20250305 among them,
  which calls itself mingw-w64 13 and which the job builds too, requiring this
  check (GAOL v5). GAOL's own
  flags are checked too: the inexact flag is clear at the start of `main()`,
  `gaol::init()` setting back the one of its check of the rounding direction
  (not with `GAOL_PRESERVE_ROUNDING`, whose `init()` keeps the flags of its
  probe), and `pow_rel()` of a power next to the largest double raises no
  overflow flag, its candidates beyond the doubles being computed in the
  masked section of `pow`; on 64-bit ARM both read and write FPSR directly,
  the functions of mingw-w64 from before March 2025 leaving the flags raised
  there (GAOL v5).
  `cbrt` is checked in the four rounding directions, and
  `nth_root(x, 3)` and `rootn` have to be the tightest enclosures, at the
  seven arguments `cbrt.c` rounds apart (its `wlist`), scaled by powers of 8
  and on both signs, against mpmath: with mingw-w64 on x86-64, its
  `get_rounding_mode()` gave `FE_UPWARD` where 0 to 3 were expected, and the
  upper bound was below the cube root (GAOL v5). `pow` at the corners
  where the base is 0 or +∞ or the exponent infinite has to raise neither the
  divide-by-zero nor the invalid-operation exception, in the four rounding
  directions: its bounds there are the limits, which no call of CORE-MATH
  computes (GAOL v5). `pow` of a power next to the largest double has to raise
  no invalid-operation exception either, in the four directions: for
  y·log(x) from 709.78263 to 709.78267, CORE-MATH's first phase scaled its
  approximation by 2<sup>1024</sup>, an infinity, and computed ∞ − ∞ before
  its second phase rounded right. The 1 001 exponents of the base 2 from
  1024 − 2<sup>−13</sup> in steps of 2<sup>−24</sup>, 942 of which did, and
  128 consecutive doubles from 0x1.fffffc00002a0p+9, among them the first
  ones to raise it, which a constant `RHO2` of `pow.c` one double too high
  leaves raising it, and six powers (2<sup>1023.9999</sup>,
  0.5<sup>−1023.9999</sup>, 3<sup>646.07201</sup>, 10<sup>308.254688</sup>
  and b<sup>3000000001</sup> for b = 0x1.000003f82a1fp+0 of either sign),
  whose roundings in each direction, to nearest included, have to be the
  doubles around the power, computed with mpmath at 6000 bits (GAOL v5).
  The reading of a number above the largest double (`1e400`, `1.8e308`,
  `0x1p1024`, `9?e308`; `-1e400` is `[-oo, -DBL_MAX]`) has to be `[DBL_MAX,
  +oo]`, and to raise no
  overflow flag, which `1e400*0`, `[0]`, must not carry either, nor stop a
  program that enabled that exception: the reader gave every number to
  `strtod()`, which computes +oo for these and raises it (GAOL v5). The same for
  a number below the least normal double (`1e-400`,
  `-1e-400`, `1e-310`, `0x1p-1075`, `0x1p-1074`, `9?e-324`, and those times 0),
  with the underflow exception and the tightest bounds, 0 and the least
  subnormal for `1e-400`: `strtod()` rounds them to a subnormal or to 0 and
  raises it (GAOL v5, decided on 2026-10-24). These are not read with the
  exception enabled on 32-bit x86 without inlining (`-O0`), where a function
  returning a subnormal underflows, in the x87 unit (GAOL v5).
  `nth_root(I, q)` for
  q = `INT_MIN` and `INT_MIN + 1` has to be the inverse of the root of order
  2<sup>31</sup> and 2<sup>31</sup> − 1, `[1]` at `[1]`, empty at a negative
  I for the even order and below 0 for the odd one: |q| was −q computed on a
  `long`, which overflows where a `long` has 32 bits (GAOL v5). `rsqrt` is
  checked in the four rounding directions, and has to be the tightest
  enclosure, at the successors
  of the powers of 4, 4<sup>k</sup> (1 + 2<sup>−52</sup>), where 1/sqrt(x) is
  just above the double below 2<sup>−k</sup>, as the series of
  (1 + 2<sup>−52</sup>)<sup>−1/2</sup> shows: its accurate phase rounds them
  upward from the direction its `get_rounding_mode()` reads, which clang-cl on
  x86-64 took for toward zero, in `cbrt` and `asinpi` too, the upper bound
  being below 1/sqrt(x) (GAOL v5). CORE-MATH, called without GAOL in each of
  the six directions of `rounding_direction`, the two where the x87 unit and
  the SSE instructions differ among them, has to round in the direction of
  MXCSR, which the doubles it computes follow: `pow` with a subnormal result
  and `cbrt` at one of its hard cases give the double above in the direction
  upward of the SSE instructions and the one below otherwise, whatever the
  direction of the x87 unit. GAOL's operations set both units before they call
  it, which hides the difference, and on a 32-bit x86 processor its
  `fegetround()` was the C library's, reading the x87 unit (glibc) or giving -1
  (Visual C++) when the two differ (GAOL v5).
  `erf` and `erfc` have to be the tightest
  enclosures over 80 000 intervals, whose bounds are drawn among 0, the
  infinities, the subnormals, the arguments past which their values are within
  2^-53 of ±1 or of 2, subnormal or below 2^-1074, and those at which CORE-MATH
  changes its method, with their neighbours, and random doubles; and at 22
  hard-to-round arguments of the `erfc.c` of CORE-MATH, its values in the four
  rounding directions have to be consistent with each other, and the bounds of
  GAOL the tightest (GAOL v5).
- **`compoundm1`:** `compoundm1(x, y)`, (1 + x)<sup>y</sup> − 1 of IEEE 1788-2015
  (Table 10.5), which CORE-MATH has not: its bounds are computed in
  `gaol/math/gaol_compoundm1.h` with 64-bit fixed point in a fast phase, and
  where that does not settle them with a 128-bit significand and a bound of the
  error that every operation adds to (GAOL v5). The test goes from the bottom up.
  The count of leading zeros, by the instruction of the compiler and by
  bisection, against a loop; the 256-bit product against the schoolbook one,
  the shifts of 256 and 128 bits
  by every count against the bits, the integer square root at r<sup>2</sup> − 1,
  r<sup>2</sup> and r<sup>2</sup> + 2r, and the doubles around an integer (down
  and up, the subnormal ones, the carry into the next binade, the overflows, a
  number of 129 bits, a zero); the sums and products of 20 000 triples of
  doubles of every magnitude, whose balls have to hold the exact value
  (`gaol_tests.h`), and to give the tightest doubles where the ball is exact;
  the balls of log(1 + x), for 493 arguments, and of exp(t) − 1, for 322, which
  have to hold the value to 256 bits computed by mpmath
  (`compoundm1_values.py`) and to be no wider than 2<sup>−118</sup> relatively,
  and the ball of exp(t) − 1 for a ball of t, whose radius has to cover the
  value at both ends of an interval of two consecutive doubles (the derivative
  e<sup>t</sup>, which the series does not carry). The series of
  (e<sup>r</sup> − 1)/r, for 458 values of r, has to be within 4 units of
  2<sup>−127</sup> of mpmath's, the fourth of the radius it is given; a ball
  that its precondition does not allow (|r| ≥ 1/2, a radius of 2<sup>−10</sup> or
  more, |t| ≥ 2<sup>11</sup>, a y0 that is not next to log(1 + x)) has to be
  unknown, an infinite radius; and the doubles around a ball have to be those
  at its ends, whose halves are doubles, subnormals, past the largest double,
  across 0, with the whole line for a ball wider than half its center. The
  equalities `power_equals()` and `product_equals()` prove, which give the
  bounds [d, d], are checked against fractions at 2 400 and 1 200 triples
  made of the values that are doubles, their neighbours, the right odd part
  with a wrong power of two, the right power of two with a wrong sign, and
  random doubles: none that does not hold, and every one that holds with 128
  bits to spare. The fast phase is checked by itself: its series
  (e<sup>r</sup> − 1)/r in 64 bits, for the 458 values of r of mpmath and for
  4 000 sizes of r up to 1/2 against the series of the balls, has to be within
  5 units of 2<sup>−63</sup>; the reduction by log(2), for 6 000 values of
  |t| up to 8 and for those next to the odd halves of log(2), has to be the
  nearest multiple and what is left of it, with log(2) 2<sup>120</sup> of mpmath
  and R = |s| 2<sup>−56</sup>; the significands of 64 bits of 10 doubles
  written out and 600 drawn at random (400 normal ones of every exponent and
  200 subnormal ones of every length), the shifts of 2 000 numbers of 128
  bits, and
  the doubles around the enclosure of the result (its 14 cases: the ends that
  are doubles, the enclosure that goes over a power of two, the negative
  values, the smallest normal double and the subnormals, the largest double).
  Over 35 000 pairs from fourteen domains (x from −0.9996 to 2 979, y from −20
  to 30, log1p(x) below and above 1/2 and up to 12 multiples of log(2), results
  above and below 0, and next to the places where the analysis changes its
  case, log1p(x) = ±1/2 and t = ±log(2)/2, and next to the last change of the
  multiple of log(2), t = 11.5 log(2)), the centre of the
  fast phase has to be within 3/10 of the bound of its error of the value of
  the balls (the worst error found is 0.22 of it, in 27 million pairs and a
  search for the worst), and its bounds the ones of the balls where it answers,
  most of the pairs (71 to 96 % according to the domain); the bound of the
  error for ten classes (the multiple of log(2), the size of t, the size of
  log1p(x)) and for eight pairs, which pins the constants of the analysis; and 15 edges of its
  domain (|log1p(x)| = 8, |y log1p(x)| = 8 to 16, a subnormal value, the values
  that are doubles such as 2.375, which it leaves to the balls) have to be
  answered, or not, as they are. The exact division of y = −1, which is
  `reciprocal_m1()`, has to give the tightest bounds of the 633
  points of y = −1 (of 719) where 1 + x takes 127 bits or less, and nothing for the
  others. Then the bounds at 5 854 pairs
  (x, y) have to be the greatest double at most the value and the least double
  at least it, for `compoundm1` and for the function of points, from tiny to
  past the doubles and in the thresholds: the reduction by log(2) (0.3466 and
  1.04), the cuts at −64 and 2048 and the largest double (709.78...), and the
  doubles next to them; the values that are doubles, (c<sup>q</sup>)<sup>p/q</sup> − 1
  for a dyadic c (2.375, 1.25, 7, 0.5...) and 2<sup>m</sup> − 1 for m past 53,
  between two doubles from m = 54 on, the ball holding the double
  2<sup>m</sup> from m = 118 on; and the tiny x, whose value is next to the double y x on the
  side y (y − 1) tells, down to the subnormals. The values are computed by
  mpmath with 1 500 to 7 000 bits, and by fractions where the interval around
  the value holds a double. On 850 boxes (the bounds drawn among 0, ±1, the
  infinities, −1 and its neighbours, and random ones) the result has to be the
  hull of the values at the four corners and of 0 where the box crosses
  x = 0 or y = 0, with the limits −1 and +∞ at x = −1, at +∞ and for an
  infinite y, and the empty set below −1 and at x = −1 for y ≤ 0 (the
  definition, read in the script and not in GAOL). 31 boxes are chosen by hand,
  and the contrived values (y = −1, x = ±(2<sup>e</sup> + 2<sup>2e−1</sup>)
  for e from −51 to −30) have the tightest bounds, where the balls alone are
  one double wider for some; 400 random boxes are compared with the hull of the points at their
  corners, which contains the points inside them. The three names, `gaol`,
  `gaol_core` and `gaol_ieee1788`, have to be one function, the text
  `compoundm1(...)` read in any case, the flags of invalid operation, division
  by zero and overflow not raised (the empty set, x = −1, the infinities, the
  results past the doubles), and the flush-to-zero and denormals-are-zero modes
  set by the program change no bound (GAOL v5).
- **`expressions`:** `textToInterval("...")` lexes the string, parses it into
  the tree of `gaol/parser/gaol_expression.h` and evaluates that tree, so this test
  goes through every node of the tree and every way the string can be wrong
  (the expressions are in `gaol_core` only since GAOL v5, and their headers are
  not installed: the test is built with the sources of GAOL, and is not among
  those that `.github/scripts/tests.sh` builds with an installed GAOL):
  the numbers in every form the lexer takes (decimal, exponent, hexadecimal, the
  bounds given apart), the operators and the functions alone and nested, and
  the strings the parser has to refuse with an exception rather than an
  interval. Every string being an expression, the intervals have to be read
  wherever a number may stand, after a number and in a bound (`1+[1,2]`,
  `[1,2]+1+[1,2]`, `[cos([0,1]), 2]`), which the two grammars of GAOL refused,
  a newline as a space, and an error anywhere to stop the reading
  (`[nth_root(8,1.5)]+[1,2]` gave `[-oo, +oo]`); `pow(2,-1050)` has to be
  `gaol::pow`, whose power the reader computed as an inverse that overflowed
  (GAOL v5). The names GAOL v5 adds — `exp2`, `log2`, `cbrt`, `sign` and
  `trunc` — are read alone and in bounds, in any case of letters, the lexer
  taking the longest name so that `exp2` is not read as `exp` followed by 2.
  `erf`, `erfc`, `cancel_minus`, `cancel_plus`, `hull` and `intersect`, which
  the table of the names did not have, though the reader was said to know every
  function of GAOL, are read as the functions of that name, in any case of
  letters, and refused with a wrong number of arguments (GAOL v5).
  A negative exponent of `nth_root` has to give the root of C++,
  1/x<sup>1/|q|</sup>, alone and in a bound: the reader converted it to an
  unsigned int (GAOL v5). The expressions built in C++ go through every node
  too, the integer power of an expression and `/=` included, which did not
  link, and `expression(n)`
  of 2^53 + 1, the interval of the two doubles around it, and `expression(7)`,
  the node of the double 7, written `7`, and `nth_root(e, n)`
  with a `long` n, an unsigned beyond the ints, a negative int
  and orders beyond the unsigned ints, of positive, negative and
  mixed-sign expressions (GAOL v5), and have to be printed as written,
  `x/(y*z)` with its `/` and `(-2)^2` with its parentheses (GAOL v5).
  Every function of GAOL has to be read under its name, those the reader did
  not know included (`exp10`, `hypot`, `compoundm1`, `sinpi`, `fma`...), the names of IEEE
  1788-2015 alone (`pown`, `rootn`, `recip`, `cancelMinus`...) and the calls with a wrong
  number of arguments have to be refused, and `gaol::textToInterval` has to
  read the names of GAOL, and with two strings to take the left bound of the
  first and the right bound of the second. The names have to be read in any
  case of letters under a locale of the C library where `std::tolower('I')` is
  not `i` too, the Turkish ones of glibc (`tr_TR.UTF-8`, `tr_TR.ISO-8859-9`),
  where the system has one: the reader compared them by `std::tolower()`, and
  refused `SIN([0,1])` there (GAOL v5). The check is skipped where
  the system has no such locale, as on the Ubuntu runners of the continuous
  integration. What GAOL throws has to be the exceptions of the standard
  library, exactly `std::invalid_argument` for what the reader refuses
  (`textToInterval()` with a string that is no interval or a null pointer, and
  `operator>>`) and `std::domain_error` for a function called with an argument
  it does not take (`nb_fp_numbers()` with a NaN, `bisect(0)`,
  `nth_root(8, 1.5)` in a string), told apart
  by `typeid` since both derive from `std::logic_error`, caught as a
  `std::exception`, and with a `what()` that is `file:line: explanation`: the
  file is the name of the source that threw, with no directory whatever the
  path the build gave the compiler (that of the grammar,
  `gaol_interval_parser.ypp`, for what the parser refuses in a call, whose
  `#line` directives give the file), the line is positive and differs between two throws of one
  file, and the explanation is the one expected; the text that `GAOL_ERROR`
  builds is checked with its line, that of the macro, for a null file name
  and a null message too, and with the directories of a path cut after `/`
  and after `\` (GAOL v5, which replaced the classes of GAOL 4,
  `gaol_exception`, `input_format_error`, `invalid_action_error` and
  `unavailable_feature_error`, by them). `what()` was `std::exception`, which
  a handler of `std::exception` printed and an exception that nothing catches
  ended the program with, in GAOL 4. The check that `GAOL_ERROR` makes of its
  first argument, a class derived from `std::exception`, is tested on its
  predicate (`gaol_detail::is_error_class`: true for `std::invalid_argument`,
  `std::domain_error`, `std::bad_alloc` and a class of a program, false for an
  `int`, a `std::string`, a class that is no exception and a private derived
  class), since a `static_assert` that refuses a type cannot be compiled in a
  test; that the macro makes the check is tested by `.github/scripts/headers.sh`,
  which compiles `GAOL_ERROR(int, ...)` and expects it to be refused, as
  `gaol_ERROR(int, ...)`, the name of GAOL 4 (GAOL v5), which
  `tests/expressions.cpp` throws too, at its own line. `gaol_warning()` and
  `gaol_error()`, which write on `std::cerr`, have
  to write a null file name as `(unknown file)` and no text for a null message,
  and leave the stream good for what follows: the null pointer was sent to the
  stream, which the standard leaves undefined and libstdc++ puts in the state
  bad (GAOL v5, decided on 2026-10-24).
  The reading of strings by four threads at once, where the reader,
  whose state was global, crashed before its lexer became reentrant
  and its parser pure, is commented out: the tests run no thread
  (GAOL v5). Each value is compared with the same computation written in C++,
  which the other tests check against the exact results: what is tested here is
  the lexer, the parser and the evaluation, not the operations. An empty
  expression of static storage, destroyed after `main()` has called
  `gaol::cleanup()`, has to stay valid: `gaol::cleanup()` deleted the node it
  refers to, and its destructor wrote into freed memory, which the sanitizers
  of the continuous integration report (GAOL v5). The references of the empty
  expressions to that node, `the_null_expr`, must not be counted
  (`expr_node::references()` does not change as they are built, copied,
  assigned and extended): the count, changed by several threads at once, came
  down to 0 and the node was deleted twice (GAOL v5). Displaying an expression
  must leave the counts of its operands as they are, read at each character
  written, for every node of one or two operands: `-x` wrote its operand as a
  temporary expression, one reference more while it was written, and two
  threads displaying the same `-x` crashed (GAOL v5); the constructor
  `expression(const expr_node&)` has to be `explicit` (a `static_assert`), so
  that no such temporary is made without being written (GAOL v5). No node is
  copied, assigned or moved (a `static_assert` for the classes of the nodes of
  no operand, of one, of two and the null node): the copy the compiler wrote
  gave the interval an `interval_node` deletes to both, which deleted it twice.
  An evaluation has to leave one value: the `accept()` of a node of a program
  that visits nothing, then one that visits two leaves, set `error_occurred()`
  of `expr_eval` through `result()` and `evaluate_expr()`, alone and as an
  operand of a sum, where `pop()` of the empty stack gave the first element of
  the stack, the value of the tree evaluated before, and `pop()` of an empty
  `eval_stack` has to be `T()` (GAOL v5). A number far beyond the doubles, of
  400000 digits, in decimal and in hexadecimal, above and below, has to be read
  as `[DBL_MAX, +oo]` and `[0, DBL_MIN_SUBNORMAL]` in at most 10 times the time
  of a number of the same length that is 0, and 50 ms more, where the reader
  built the integer of its digits first, in a time quadratic in their number
  (4 s for these, GAOL v5). Long
  expressions have to be evaluated and deleted: chains read from a string of
  200000 sums (`pi+pi+...`) or products and quotients (`pi*pi/pi*...`), and
  of 20000 differences and sums, the same chains built in C++ on the left,
  with the operators that change an expression in place, and on the right,
  and chains of 200000 minus signs and of 20000 sines, whose value is that of
  the same operations written in C++, bit for bit. Their evaluation
  and their deletion made one call within another per node, and overflowed the
  stack of 8 MB (GAOL v5). A crash shows it only where the
  stack is small enough, so a leaf at the bottom of a chain of 20000 nodes
  has to be visited and deleted less than 64 KiB of stack away from the
  function that starts the evaluation and the deletion, where the recursion
  took 1.9 MB and 0.96 MB (GCC 15.2, x86-64, Release): the address of the
  frame of the leaf tells it,
  whatever the stack of the program and the size of the frames
  (`__builtin_frame_address`, or `_AddressOfReturnAddress` with Visual C++;
  the check is skipped where the compiler has neither). Random trees of every
  node, with shared nodes, have to give the bounds of the same operations
  written in C++, the empty expression has to be an error alone and as an
  operand, and the stack of the values of the evaluation has to grow. A string
  nested 9000 levels by parentheses, brackets or signs, or thousands of levels
  by calls, has to be read, and one nested 100000 levels, which overflows the
  10000 entries of the stack of the parser, to be refused with
  `std::invalid_argument`. A sum of 10000 terms has to be read with no more than
  64 allocations live at once: the parser built a node for each operation,
  20000 of them live before the evaluation (GAOL v5). A `std::string` holding
  a NUL character (`"1\0junk"`, `"[1,2]\0"`) has to be no expression for
  `gaol::textToInterval`, with one string or two, `operator>>` and
  `gaol_ieee1788::textToInterval`: they read the string up to the NUL, as 1
  and `[1, 2]`, and the message of `gaol::textToInterval` has to write the
  NUL as `\0`, where it stopped at it (GAOL v5). Without exceptions, the
  strings that are wrong have to make `parse_interval()` return false, a
  wrong call and an uncertain number as a bound included, which ended the
  program inside the reader (GAOL v5, #98). A null pointer has to be refused
  the same way, with the names of GAOL and with those of the standard, with
  no exception and the interval unchanged: `parse_interval()` took its length
  with `std::strlen()` and died of a segmentation fault (GAOL v5). A null
  pointer given to `textToInterval()` (one string or two, in either place) and
  to `exactToInterval()` has to throw `std::invalid_argument`, with the names of
  GAOL and with those of the standard, `std::string` being built from it
  otherwise, which the standard leaves undefined (libstdc++ throws
  `std::logic_error`; GAOL v5). `[l, u]` with l above u has to be the empty set, with the names of GAOL and with those
  of the standard, where the numbers written are between the same doubles
  (`[9007199254740993, 9007199254740992]`, `[0x1.999999999999ap-4, 0.1]`,
  `[1.00000000000000001, 1]`, `[pi, 0x1.921fb54442d18p+1]`, `[1e400, dmax]`,
  `[1e-400, 0]`) and where they are apart, and the interval from the lower
  bound of l to the upper bound of u otherwise: they gave `[2^53]`,
  `[0x1.999999999999ap-4]` and `[1]`. Two numbers that are not doubles between
  the same two doubles are compared exactly, as digits, in every base and
  behind any signs (`[1.00000000000000002, 1.00000000000000001]` and
  `[-0.3, -0.30000000000000001]` are empty, `[0.3, 0.30000000000000001]` and
  `[1.00000000000000001, 100000000000000001e-17]` are not), the literal being
  the pair of doubles around them where they cannot be (`pi` and another
  number, a number far beyond the doubles, a computed bound). The bounds of
  `<a, b>` have to be doubles: `<0.1, 0x1.9999999999999p-4>`,
  `<0x1.999999999999ap-4, 0.1>`, `<0.1, 0.1>`, `<pi, pi>` and `<1e-400, 0>`
  are refused, where the first, the second and the last were read as the point
  of a bound of the interval of the number (GAOL v5). So are the bounds that
  are computed and are no double, whose value is not a point:
  `<[0.1], 0x1.9999999999999p-4>`, `<0.1+0, 0x1.9999999999999p-4>`,
  `<1/3, 0x1.5555555555555p-2>` and `<0x1.5555555555556p-2, 1/3>` were read as
  the point of the other bound, the lower or the upper bound of the value of
  the first; `<[0.5], 0.5>` and `<2*0.25, 0.5>`, whose bounds are points, are
  read (GAOL v5, decided on 2026-10-24). The ceiling of the exponent of a
  text of 536870500 characters (`1e` and 9s), 4L + 2000 for a text of L
  characters, was held in a `long`, which wraps beyond 2^31 − 1 where a `long`
  has 32 bits (Windows, 32-bit processors): the number was read `[0, 2^-1074]`
  instead of `[DBL_MAX, +oo]` (GAOL v5). The correction,
  `long long`, has no test: the text is 512 MiB, read through two more copies
  of it, which was dropped on 2026-10-24 (it had run in a Debian i386
  container, and failed without the correction). The second argument
  of `nth_root`, `pown` and `rootn` may be an integer beyond the ints:
  `nth_root(8,3000000000)` and `rootn(8,-3000000000)` equal `nth_root(8,
  3000000000LL)` and `nth_root(8, -3000000000LL)` and enclose the root, within
  one double of the tightest bounds computed with mpmath at 3000 bits,
  `pown(0x1.00000004p+0,3000000000)` and its inverse are the tightest bounds,
  `pown([2,3],3000000000)` is `[DBL_MAX, +oo]`, and an exponent of 2^63 or
  more in magnitude (`1e22`, `0x1p70`, 2^63 and -2^63) is that of 2^63 - 2,
  the roots of such an order holding 1; one
  that is no integer (`2.5`, `3000000000.5`, `inf`, an interval) is still
  refused (GAOL v5). Every allocation of a reading has to be able to fail,
  each in turn: the reading has to throw `std::bad_alloc`, or give the
  interval where it did without the allocation, and to free all it allocated,
  over strings with a call, the
  literals, a number of 20000 digits, longer than the buffer of flex, 300
  nested parentheses, beyond the stack of the parser kept in the stack of the
  program, and 300 minus signs, and so do the evaluation and the deletion of a
  chain of 300 sums, and the total readings of calls and literals with such a
  chain, whose arguments the reader evaluates again for iota (GAOL v5: the leaf
  of the value was lost where that evaluation ran out of memory). `operator>>`
  of a line that is no interval has to set
  `failbit` and give the empty set even where its error message finds no
  memory: `std::bad_alloc` left the stream good and the interval as it was
  (GAOL v5). flex ended the program with `exit(2)` where it could not
  allocate its buffer, the `std::bad_alloc` of
  the lexer or of an action went through the parser and left the nodes on its
  stack, a stack of the parser that could not grow gave `std::invalid_argument`,
  and `gaol_ieee1788::textToInterval` gave the empty set (GAOL v5). The test
  counts the allocations with a replacement of the global `operator new`, which
  makes one fail; it says it skips these checks where that replacement does not
  reach the library (a DLL on Windows), and where the library of C++ allocates
  in the moves of its containers, which may not throw, so that a failure there
  ends the program by `std::terminate()` (Visual C++ Debug, which checks its
  iterators). What `operator>>` of a decorated interval frees is not checked
  where `std::getline()` is in a DLL, as with MinGW-w64: the line is allocated
  by the `operator new` of the DLL and freed by that of the program. Nor is it
  with a stream that throws `std::ios_base::failure`, which leaves an
  allocation in the count with libc++ 18, without GAOL.
- **`u128`:** the accurate phases of CORE-MATH's `log`, `sin`,
  `cos`, `tan`, `atan2` and `pow`, and of `log10` and seven functions
  of Table 10.5, compute with a 128-bit unsigned integer, which Visual C++
  has on no architecture and GCC has on no 32-bit target; there GAOL computes
  with the two 64-bit halves of `gaol/math/gaol_u128.h`. The test compiles those
  halves (`GAOL_U128_FORCE_EMULATION`) and compares every operation with the
  same operation on the native type of the compiler, at the ends of the ranges,
  at the powers of two and their neighbours, at random values, and over every
  shift count from 0 to 127: the two have to give the same 128 bits, so that
  the bounds GAOL computes with Visual C++ and on a 32-bit target are those it
  computes elsewhere. Where the compiler has no 128-bit type of its own, which
  is where the halves run in earnest, there is nothing to compare with, and the
  test checks the identities the operations satisfy instead (a + b − b = a,
  shifting left then right, and the order). With or without a native type, the
  three products (`gaol_u128_mul64()`, `gaol_u128_mul()` and
  `gaol_u128_imul64()`) are compared with a schoolbook product on digits of 16
  bits written in the test, which multiplies digits only and uses no 128-bit
  type: it is the independent value for the `_umul128` and `__umulh` branches of
  Visual C++ and for the four 32-bit products, and where there is a native type
  it is itself checked by the same comparison.
- **`u128_select`:** a program in C, as the sources of CORE-MATH are, which
  includes `gaol/math/gaol_u128.h` and links nothing of GAOL (GAOL v5). The GCC
  14.2, 15.3 and 16.2 for 32-bit x86 (Debian 13 and 14 i386, where the
  continuous integration runs the first two) miscompile, from `-O1`, with
  `-ftree-coalesce-vars`, the choice between two `_BitInt(128)` values (`if
  (swap) { larger = y; smaller = x; } else { larger = x; smaller = y; }` gave
  both wrong when `swap` was 0), which the first version of `gaol_fma()` made:
  GAOL takes the two halves of `gaol_u128.h` for 32-bit x86 with GCC since. The
  program makes that choice in a function that is not inlined, with
  `gaol_u128_shl()` and `gaol_u128_sub()` of the two values, at 20 000 pairs
  with high halves small or zero as often as not (the values of the products
  of `gaol_fma()`), and compares with two `uint64_t` halves: with the earlier
  `gaol_u128.h` it gives 20 000 failures of 40 000 with these compilers at
  `-O1`, `-O2` and `-O3`, none at `-O0`, and none with the exclusion. It runs
  for every compiler, which are all right but GCC for 32-bit x86 (Clang 21 for
  it is right).
- **`extended_precision`:** the results that doubles computed in extended
  precision, on the x87 unit of an x86 processor, round wrongly, which is why
  `gaol/gaol_config.h` refuses that unit. CORE-MATH in the four rounding
  directions, and GAOL's bounds of [x, x], are checked at the arguments where
  CORE-MATH, built past that refusal, gave the wrong double. Rounded to
  nearest, its results are rounded twice there, to 64 bits and then to a
  double: `exp(-0x1.74910d52d3051p+9)` gave 0 rather than 2^-1074, and
  `tanh(0x1.30fc1931f09c9p+4)` 1 rather than 1 − 2^-53. In the directed
  roundings, GCC 9 rounded to nearest at compile time the constants CORE-MATH
  rounds in the direction in effect, and GAOL's bounds of `exp2(-1075)`,
  `expm1(-800)` or `atan2()` of a tiny and a huge number did not enclose the
  exact values. The values are computed by `extended_precision_values.py`,
  with mpmath at 5000 bits. Built on the x87 unit, the test fails on Debian 12
  i386 with GCC 12 (22 checks rounded to nearest, tried without `expm1`,
  `exp2m1`, `exp10m1`, `sinpi`, `cospi` and `tanpi`), and on x86-64 with
  `-mfpmath=387` and GCC 9 (76 of its 300 checks). Built for a processor
  without SSE2 (`GAOL_USING_X87_UNIT`, GAOL v5), GAOL computes there with
  `-ffloat-store -fexcess-precision=fast` and with `gaol_fma_upward()` for
  `fma()`, and the test checks CORE-MATH rounded upward alone, as where
  that function is taken elsewhere: it and GAOL's bounds pass, where 14
  checks upward and 16 bounds failed without `-ffloat-store` (GCC 12 on
  Debian 12 i386). The bounds of `tan`, `sin`, `tanh` and `exp2` at tiny
  arguments (2^-30, 2^-200, 2^-1000, and their opposites), where the sources
  of CORE-MATH return `fma(x, 2^-54, x)` and the like, are checked against
  `tan(x) > x`, `sin(x) < x`, `tanh(x) < x` and `2^x > 1`: on the x87 unit
  with the `fma()` of glibc, the instruction of the SSE registers rounded to
  nearest on a processor that has it, the upper bound of `tan([2^-30])` was
  2^-30 (GAOL v5).
- **`reverse`:** the relational functions against the reverse functions of
  IEEE 1788-2015 (10.5.4, Table 10.1): `sqrt_rel` (`sqrRev`), `invabs_rel`
  (`absRev`), `nth_root_rel` (`pownRev`, for every integer p, GAOL v5),
  `asin_rel`, `acos_rel`, `atan_rel`
  (`sinRev`, `cosRev`, `tanRev`), `acosh_rel` (`coshRev`), and `div_rel`,
  `%` and `%=` (`mulRev`). The cases are those of the minimal tests of
  libieeep1788, random ones and, for the periodic functions, 602 cases with
  a bound of x one or two doubles beside a point where the function reaches
  −1 or 1 or has a pole, kπ or (k + 1/2)π for k of either sign up to
  2^50 + 17, c being the value or the limit there: the solutions next to that
  bound are then a period away (GAOL v5; `acos_rel([1], [20,
  31.415926535897928])` was empty, though 8π is in x, the upper bound being
  two doubles below 10π). In each case, the result has to be, as 12.10.2
  asks:
  empty when an argument is; **valid**, enclosing the hull of the x of I
  whose image is in J, which the tests hold the tightest enclosure of; and
  **accurate**, which the standard recommends for inf-sup types, within
  `nextOut(tightest(nextOut(arguments)))` (12.10.1). The bounds of `asin_rel`,
  `acos_rel` and `atan_rel` are allowed one double further, their reduction
  modulo π rounding twice, and the bound of x beyond 2^52, which they keep;
  those of `nth_root_rel` for a negative p, the root of each part of c and
  then its inverse, two doubles further (of the 18 052 random cases with p < 0
  of `nonpositive_pown_rev_cases(20000)` in `reverse_values.py`, 12 495 have a
  nonempty result with nonempty accurate bounds: 521 were one double beyond
  them, 25 two, none more; see [Accuracy of the operations](accuracy.md)).
  The cases of `pownRev` for p ≤ 0
  are those of libieeep1788 (94), cases written out (the gap of c, the point
  0 and p = 0, whose results have to be empty where the hull is, which the
  accurate bounds, computed from arguments widened by a double, cannot tell
  from [0] or from the part of x in the gap) and random ones. The values are in
  `reverse_values.h`, which `reverse_values.py` generates: the hulls are
  computed from the definition of each function with exact rational
  arithmetic, and with mpmath for the periodic ones, not from GAOL nor from
  the results libieeep1788 expects, which the generator checks are
  enclosures of them. `atan2_rel_y` and `atan2_rel_x` (`atan2Rev1` and
  `atan2Rev2`, GAOL v5), which libieeep1788 does not test, have a table of
  their own, `atan2_rel_values.h`, which `atan2_rel_values.py` generates with
  mpmath at 3000 bits: 2 071 cases, 1 338 of them with points, of angles at,
  next to and around the multiples of π/4, across the half-line y = 0, x < 0
  where atan2 jumps from π to −π, outside [−π, π], subnormal and infinite, on
  boxes in and across the quadrants with zero, subnormal, huge and infinite
  bounds, and random ones. The hulls are computed otherwise than GAOL does:
  from the vertices of the polygon of the points of each convex cone in the
  box, the corners of the box whose angle mpmath gives and the points where
  the sides of the cone cross those of the box. Each result has to be empty
  when an argument is, valid, accurate, and within 2 doubles of the tightest
  bounds where both are nonempty, and the names of `gaol_ieee1788` have to give
  it, with and without their last argument. Over the boxes of the table and
  3 000 random ones (zero, infinite and, for a third of them, subnormal bounds
  now and then), about 600 000 sampled points whose angle is in c (the
  corners, points of the sides and of the axes, random points, and the doubles
  next to where the sides of the cones of c cross those of the box) have to be
  in both results, whether the angle of a point is in c being decided exactly
  from `atan2()` of the point, whose bounds are the two doubles around the
  angle. Boxes with bounds in {-oo, -2, -0, 0, 3, +oo} and angles with zero
  and infinite bounds raise no invalid-operation flag.
  The reverse functions of the pow of the standard (GAOL v5), `powRev1` and
  `powRev2` (`pow_standard_rel` and `pow_standard_exponent_rel`), are checked
  apart, on the cases of
  `pow_rel_values.h`, which `pow_rel_values.py` generates: the 804 cases of
  `pow_rev.itl` of ITF1788, random ones, ones whose solutions are doubles
  (x^y = c exactly) and ones where a bound of x is the double next to an end
  of the solutions. Each result has to be empty when an argument is, to
  enclose the tightest enclosure of the hull, and to lie within the tightest
  enclosure of the solutions in x widened by one double (it is the tightest
  but in the cases next to an end, where a bound of x whose power is within
  one double of c is kept); `pow_standard_rel` and `pow_standard_exponent_rel`
  give the same bounds, and `pow_rel` and `pow_exponent_rel`, which add the
  negative bases, enclose them. The hulls are computed with mpmath at 2000 bits, by
  cells: whether a point is a solution is decided directly, and the answer
  changes only at the points c^(1/y), log(c)/log(x), 0 and the bounds of x,
  between which it is the answer at a middle point. The generator checks
  that the results of ITF1788 enclose them: two are wider,
  `powRev2([0.25, 0.5], [2, +∞])`, given as [−∞, +∞], and
  `powRev2([0.25, 1], [2, +∞])`, given as [−∞, 0], whose tightest
  enclosure is [−∞, −0.5]. Then, by sampling, over 6 000 random boxes: the
  points (x, y) whose power, the `pow` of the standard on [x] and [y], is
  within c, which proves x^y in c, have to be kept by both functions, c
  being made of the powers of some of these points so that the solutions
  reach its bounds (54 305 points). An argument [+∞] or [−∞], which no
  constructor makes but one of a register of the SSE2 or NEON intervals without
  a check (`gaol_detail::unchecked_bounds`) does, holds
  no real number: with it as c, as the exponent or the base, or as the x or
  y to find, in each of the three places and with eight other values for
  each of the other two arguments, `pow_rel`, `pow_exponent_rel` and the names
  of the standard (with and without x) have to be empty (GAOL v5).
  `gaol::pow` and its reverse functions, `pow_rel` and `pow_exponent_rel`,
  which are those of the function h that `gaol::pow` takes the hull of, the
  integer power for an integer exponent and the pow of the standard elsewhere
  (#400), have four checks of their own. The cases of the issue, with their
  bounds: `pow([-2, 2], [0.5, 3])` is [−8, 8], `pow([0], [0, 1])` [0, 1],
  `pow_rel([-1], [0.5, 3], [-2, 2])` [−1], `pow_exponent_rel([-1], [-2, 2],
  [0.5, 3])` [1, 3], `pow_rel([4], [1.5, 4.5], [-3, -1])` [−2, −√2],
  `pow_exponent_rel([-∞, −(8 + 2^-49)], [-2, -1.5], [0.5, 10])` [5, 9], where
  the interval of exponents with a solution starts at 3, within half a double
  of the end, and an exponent beyond 2^53, which has no odd integer where it is
  a double, and has all the odd integers where it is an interval. Then the three
  functions against their enumeration over the integers n of the exponent
  within −60 and 60 (the standard reverse functions, on [n], and `pown`: the
  enumeration uses the standard functions of the library, which the other
  tests check, and not the integers it looks for), on the 7 098 boxes that 13
  bounds for the base and 12 for the exponent make, for `pow` with, for the
  reverse functions, each of the 45 boxes that 9 bounds make for the power
  (319 410 boxes), and on 20 000 random boxes. Where the bounds of the
  exponent are within the enumeration (5 005 boxes for `pow`, 225 225 for each
  reverse function, and 13 174 random ones), the reverse functions give the same
  bounds and `pow` the same up to 2^-51 relatively (`pown` and CORE-MATH's
  `pow` at the corners are not rounded alike); for an exponent box with an
  infinite bound, whose integers are limits that the enumeration does not
  reach, the enumeration has to be within the result. 479 872 of the results
  are not empty. The cases of the issue also hold a K whose bounds are
  around −e^512, with the exponents [2^53 − 4, 2^53 + 4] and the base
  −(1 + 2^-44), whose solution has the odd integer 2^53 + 1, no double (a
  move of the integers that the rounding let in, 2^53 − 1 + 2, had left the
  doubles and dropped it: both reverse functions were empty), and the bases
  [−∞] and [+∞], which a register without a check makes, have no power,
  neither for `pow` with an interval exponent, a degenerate integer included,
  nor for the `pow` of the standard (GAOL v5: `pow([+∞], [−3, −0.5])` was
  [0, 0]). Then the points: for the points (x, y) of 8 000 random
  boxes, y an integer half of the time, the enclosure of h(x, y) is within
  `pow(x, y)` and, where it is within c, x is in `pow_rel(c, y, x)` and y in
  `pow_exponent_rel(c, x, y)` (62 378 solutions, 23 272 with x < 0). And the
  monotony: the `pow` of 119 160 boxes within a box, 46 950 of them with an
  exponent that is an integer, is within the `pow` of the box (none is
  outside it; the check allows 2^-51 relatively, which `pown` and CORE-MATH's
  `pow` at the corners, not rounded alike, could ask for).

- **`debugging`:** GAOL's headers compiled with `GAOL_DEBUGGING`, which the
  Debug builds define (`CMAKE_BUILD_TYPE=Debug`, `configure --enable-debug`,
  `meson setup --buildtype=debug`), whatever the build: an expression is built
  and evaluated, and `GAOL_DEBUG_VERBOSE` (`GAOL_DEBUG` before GAOL v5) has to
  run its command at the level given to `gaol::init()` and not above.
  `gaol/parser/gaol_expression.h` did not compile with `GAOL_DEBUGGING`: its
  `GAOL_DEBUG_VERBOSE` wrote on `std::cout`, which no header included (GAOL
  v5); those of the nodes are in `gaol/parser/gaol_expression.cpp` now.
- **`version_file`** (CMake only: a script of CMake, not a program): the
  reading of `VERSION.txt` by `CMakeLists.txt`, `gaol_read_version()` of
  `cmake/gaol_version.cmake`, has to ignore a UTF-8 byte order mark at the
  start of the file, which some editors of Windows write, the line ends of
  Windows (CR LF), and the blanks and empty lines around the version (the six
  blanks of ASCII, not those of Unicode), to refuse anything but three numbers
  without leading zeros, and to give the first bytes of a refused file in
  hexadecimal in its message. It refused a file starting with a byte order
  mark as `VERSION.txt holds "5.0.0"`, the mark being a character that is not
  seen; configure and meson did the same. A file of UTF-16 characters
  (`tests/version_file/`, which CMake could not write: it holds NUL bytes) has
  to be refused with all of its message, a NUL byte having cut the text
  quoted, and a NUL byte after `5.0.0` has to make the file refused, whether
  `file(READ)` cuts the text at the NUL byte (CMake 3.14.7 and 3.16.3) or keeps
  it and a regular expression stops there (3.28.3, 4.4.3); the message has to
  end with `the file is UTF-16: save it as UTF-8 or ASCII` for a file that
  starts with the byte order mark of UTF-16 (FF FE, FE FF), and with
  `the file holds a NUL byte as UTF-16 does: save it as UTF-8 or ASCII` for
  one that holds a NUL byte without it, and with neither for the others. A
  file holding a mark alone, or nothing, has to be refused with its message
  too: `string(REGEX MATCH)` stops with an error on an empty match in CMake
  before 4.1 (3.14.7, 3.16.3, 3.28.3, 3.30.0 and 4.0.0 checked), which is why
  `gaol_read_version()` runs no regular expression on an empty text; without
  that, the test stops with that error on these checks with every CMake
  before 4.1. The files are written by the script, which expects the
  versions it writes, not the ones the code reads back. configure and meson,
  which read the file their own way, and autoconf, which reads it for
  `configure --version`, have no such test: `.github/scripts/version-file.sh`
  runs them on a copy of the sources, in the continuous integration, with
  the same cases and a few more (configure dropped a CR within the version
  and read a file holding NUL bytes, meson stripped the blanks of Unicode,
  autoconf dropped the blanks within the version and let NUL bytes through,
  took `5.0.0)` for 5.0.0 and stopped on a bracket) (GAOL v5).
- **`refused_finite_math_only`, `refused_fast_math` and `refused_positive`**
  (CMake build), **`refused_options.sh`** (autotools build) and
  **`refused_options`** (meson build): compile tests, where the compiler is GCC
  or Clang (the script skips another one). `tests/refused_options.cpp`, a
  program including `<gaol/gaol>`, is compiled with `-ffinite-math-only` and
  with `-ffast-math`, as a program that gives them, and the
  compilation has to fail with the message of `gaol/gaol_config.h`, which the
  test looks for in the output of the compiler; compiled with neither, it has to
  compile. The CMake build makes each compilation a target of its own, built by
  the test; where the compilation has to fail, the target compiles a copy of the
  source in the build tree, which `tests/compile_error.cmake` copies again and
  touches before the build: an object compiled once stayed up to date, and the
  test failed until it was removed, after a header or the source was restored
  with its former modification time (GAOL v5). `tests/refused_options.sh` runs
  the three compilations in the autotools and meson builds, with the compiler
  and the flags of the code using GAOL. **`refused_no_signed_zeros`**,
  **`refused_no_trapping_math`**, **`refused_unsafe_math`** and
  **`refused_reciprocal_math`**, and the same compilations in
  `tests/refused_options.sh`, check that `-fno-signed-zeros`,
  `-fno-trapping-math`, `-funsafe-math-optimizations` and `-freciprocal-math`
  are refused too, where the compiler shows them by macros, which the
  configuration and the script look for: GCC from 12 on, not GCC 9.4 nor 11.4,
  nor Clang (GAOL v5; see
  [Compilers and options refused](three-builds.md#compilers-and-options-refused)).
  With `-ffinite-math-only` the compiler
  takes NaN and infinities never to occur, in the inline functions of the
  headers too, and the empty interval, whose bounds are NaN, is no longer told
  empty: `([1, 2] & [3, 4]).is_empty()` was false with GCC 9.4 and 13 at `-O0`,
  `-O2` and `-O3`, and with Clang 18 at `-O0`, and at `-O2` and `-O3` when the
  bounds are `volatile`. The header did not refuse `-ffinite-math-only`, nor
  `-Ofast` or `-ffast-math` followed by `-frounding-math` with Clang, which
  leave `__FAST_MATH__` undefined and `__FINITE_MATH_ONLY__` at 1 (GAOL v5).
  `tests/fp_strict` is the check of the floating-point models of Visual C++ and
  clang-cl: the headers compile with `/fp:strict`, `/fp:precise` and without
  `/fp` option, as the code using GAOL does (it gets `/fp:strict` from
  `gaol::gaol` without `GAOL_PRESERVE_ROUNDING`), and are refused with
  `/fp:fast`; a
  header of the sources of GAOL is refused without `/fp:strict` (GAOL v5, where
  the headers were).
  **`refused_arm64ec`** (CMake build) and the same check in
  **`refused_options.sh`** and **`refused_options`** compile
  `tests/refused_options.cpp` with `-D_M_ARM64EC=1`, which stands for ARM64EC,
  the 64-bit ARM code of Windows that keeps the conventions of x64, and the
  compilation has to fail with the message of `gaol/gaol_config.h`, which says
  how to build for ARM64 instead (`-A ARM64 rather than -A ARM64EC`): GAOL would
  take its paths for x64 there, and no build targets it (GAOL v5). The three
  builds refuse it when configuring too, which `.github/scripts/refused-targets.sh`
  checks (below).
  **`refused_x87_unit_with_sse2`** (CMake build, on x86 with GCC or Clang, but
  where GAOL computes on the x87 unit) and the same check in
  **`refused_options.sh`** and **`refused_options`** compile
  `tests/refused_options.cpp` with `-DGAOL_USING_X87_UNIT=1`, which stands for
  a GAOL built for a 32-bit x86 processor without SSE2, by code that computes
  its doubles with SSE2, whose inline functions would round in a direction
  GAOL does not set there: the compilation has to fail with the message of
  `gaol/gaol_config.h`, the one that refuses Clang where Clang compiles
  (GAOL v5).
- **`refused_aligned_new`, `refused_aligned_new_cxx17` and
  `refused_aligned_new_positive`** (CMake build, where the intervals are the SSE2
  ones, on a system that is not Windows, with GCC or Clang, and not where
  `GAOL_SSE2_UNALIGNED_STORAGE` is on), and the end of
  **`refused_options.sh`** and **`refused_options`** (autotools and meson
  builds): the SSE2 intervals on 32-bit Windows, which `gaol/gaol_config.h`
  refuses where the compiler is not told to ask for aligned memory. The C
  runtime of 32-bit Windows aligns the memory of `new` on 8 bytes, an SSE2
  interval needs 16, and GCC takes the memory of `new` to be aligned on 16, so
  that a `std::vector` of SSE2 intervals stopped the program on its first
  `movaps`. `tests/refused_aligned_new.cpp`, which includes that header alone,
  is compiled with `-D_WIN32 -U_WIN64`, which stand for the target on any
  system, and without the `-faligned-new=8` that the flags carry on 32-bit
  Windows, in C++11 and in C++17 (GCC, and Clang for x86-64, still take the
  memory of `new` to be aligned on 16 bytes in C++17), and the compilation has to
  fail with the message of the header; with the option, it has to compile. On
  32-bit Windows itself, where the system headers take no `-U_WIN64`, the whole
  suite is the test: the SSE2 intervals crash without the option, and
  `test_heap_alignment` of `misc` (below) tells which allocation is wrong (GAOL
  v5).
- **`refused_mingw_arm32`, `refused_mingw_arm64_msvcrt`,
  `mingw_arm64_before_12_accepted` and `mingw_arm64_ucrt_accepted`** (CMake
  build, on an x86 system that is not Windows, with GCC or Clang), and the end of
  **`refused_options.sh`** and **`refused_options`** (autotools and meson
  builds): mingw-w64 for ARM, which `gaol/gaol_config.h` accepts for 64-bit ARM
  before version 12 (llvm-mingw, whose `fma()` is the instruction `fmadd`) and
  refuses for 32-bit ARM (its `fma()` is not fused) and for 64-bit ARM of
  version 12 or later linked with `msvcrt.dll`, which no job builds (GAOL v5).
  `tests/refused_mingw_arm.cpp` includes that header alone, after the system
  headers, and says what the headers of such a toolchain say (`__MINGW32__`,
  `__MINGW64_VERSION_MAJOR`, `_UCRT`, `__aarch64__` or `__arm__`, and no
  `__x86_64__`): 32-bit ARM with mingw-w64 11 and 64-bit ARM with mingw-w64 12
  without `_UCRT` have to fail with the message of the header, and what it says
  to build with instead (a build for 64-bit ARM with MSYS2 CLANGARM64; a
  mingw-w64 that links the UCRT); 64-bit ARM with
  mingw-w64 11, and with 12 saying `_UCRT` (the `fma()` and `round()` of
  `ucrtbase.dll`), have to compile. Those macros are defined by hand on an x86
  system: the tests check the logic of the refusal, not a real toolchain for
  ARM, which no job builds for the two refused cases. The job of `windows.yml` that builds
  llvm-mingw 20230320 on the arm64 runners is the test of the second case, with
  the toolchain itself (GAOL v5).
- **`.github/scripts/refused-targets.sh`** (not a test of the builds: the
  configuration "Refused targets of Windows" of `build-systems.yml` runs it, on
  x86, and it runs by hand from the root of the tree): the targets of Windows
  that `gaol/gaol_config.h` refuses, ARM64EC, Windows on 32-bit ARM with a
  compiler other than Visual C++, and mingw-w64 for 64-bit ARM of version 12 or
  later linked with `msvcrt.dll`, are refused by the three builds when
  configuring (GAOL v5). The script configures CMake, `configure` and meson
  with the macros of each target defined by hand (`-D_M_ARM64EC=1`;
  `-D_WIN32=1 -D__MINGW32__=1 -D__arm__=1`, and `-D_WIN32=1 -D__arm__=1` with
  Clang where `clang` is installed; `-D_WIN32=1 -D__MINGW32__=1
  -D__MINGW64_VERSION_MAJOR=12 -D__aarch64__=1`), for the C compiler alone and
  for the C++ compiler alone, and each of these 24 configurations has to fail,
  its messages naming the compiler, the target and what to build instead. The
  neighbours that GAOL takes, mingw-w64 12 for 64-bit ARM linking the UCRT
  (`-D_UCRT=1` too), mingw-w64 11 for 64-bit ARM, and Visual C++ for 32-bit ARM
  (`-D_WIN32=1 -D_M_ARM=7`), have to configure, in the three builds.
- **`cpack_stale_configure`** (CMake build, on a Unix system that builds for
  itself, where the tree has a `configure`): a script, not a program
  (`tests/cpack_stale_configure.cmake`). CPack puts `configure` in the archive
  of the sources as it is committed, and `configure --version` gives the version
  it was generated for: after a change of `VERSION.txt` without a new generation
  of `configure`, the archive of the new version holds a `configure` that says
  the old one. The script configures copies of the tree with the generator and
  the compilers that built GAOL, and CMake has to warn of it, naming the two
  versions, whether `configure` has the line ends of Unix or of Windows, and not
  otherwise: not when `configure` was generated for the version `VERSION.txt`
  holds, not when it has no line `PACKAGE_VERSION=`, and not when there is no
  `configure`, which CMake has to configure all the same. Then a copy configured
  for the version `configure` was generated for has its `VERSION.txt` changed,
  and CPack, run as `package_source` runs it, has to configure it again, warn,
  and name the archive after the new version
  (`cmake/gaol_package_source.cmake`), which the Makefile generators did not do,
  CMake giving no warning of its own meanwhile (CMake 3 warned of the
  backslashes of `CPACK_SOURCE_IGNORE_FILES` in the configuration it writes for
  CPack); the archive has to hold `keep.halo`, a file of the copy that these
  regular expressions do not match, but would without their backslashes, as
  CMake 4 read them without `CPACK_VERBATIM_VARIABLES`. The version `configure`
  was generated for is asked of `configure --version`, not read as
  `CMakeLists.txt` reads it. The copies are made of symbolic links to the files
  of the tree, but for `CMakeLists.txt`, `VERSION.txt` and `configure`, which
  are copied. The compilers are given to CMake as `CC` and `CXX` with their
  arguments (`CC="ccache gcc"` leaves `ccache` in `CMAKE_C_COMPILER` and `gcc`
  in `CMAKE_C_COMPILER_ARG1`), and the generator with its program
  (`CMAKE_MAKE_PROGRAM`, for a Ninja outside `PATH`), which a job of
  `.github/workflows/linux.yml` checks; without `sh`, or where the system makes
  no symbolic link, the test says it is skipped. It takes a few seconds on an
  ordinary machine, a configuration and five that reuse its checks, and an
  archive: of the links themselves with CMake 3.28 and after (170 KB), of the
  files of the directories they point to with CMake 3.14 and 3.16 (5.6 MB). Only
  the CMake build has it: CPack makes the archive, and the autotools jobs of the
  continuous integration compare `configure --version` with `VERSION.txt`
  already (GAOL v5).
- **`automatic_configuration`** (CMake build, on a Unix system that builds for
  itself): a script, not a program (`tests/automatic_configuration.cmake`). The
  configuration of GAOL is decided by checks of the compiler and of the machine
  (GAOL v5): the fused multiply-add instructions, the AVX-512 path, the 128-bit
  integer, the debugging and the vector intervals have no option, and the
  settings of the developers (`GAOL_FMA=OFF`, `GAOL_PREFER_AVX512`,
  `GAOL_U128_EMULATION=ON`, `GAOL_FMA_SOFTWARE=ON`, `GAOL_DEBUG=ON`,
  `GAOL_EXCEPTIONS_ENABLED=OFF`,
  `GAOL_VERBOSE_MODE=ON`, `GAOL_MACHINE_RUNS_FMA` and
  `GAOL_MACHINE_RUNS_AVX512`) are read where they apply, without being in the
  cache unless they were given. The script configures GAOL as the project built,
  with the generator and the compilers that built it, in the same directory for
  most of them, and holds `gaol_configuration.h` and the messages of CMake to
  what each configuration asks for and to what the checks found, which the cache
  of CMake keeps (an entry that a platform may not give, an AVX-512 path on ARM
  or a flag of the fused multiply-add instructions on 64-bit ARM, is not
  asked for): the defaults (no AVX-512 path, no debugging, exceptions, silent,
  SSE2 on x86-64 and NEON on 64-bit ARM, the two halves of the 128-bit integer
  only where the compiler has no type); `GAOL_SIMD=OFF` (the FPU, and no AVX-512
  path) and the old `GAOL_ARM64=OFF`, which is read no more and says so; the
  AVX-512 path, which follows `GAOL_PRESERVE_ROUNDING` at every `cmake` of a
  directory, off and on again (a default that the second `cmake` took for a
  request left the path out), is refused by
  `-DGAOL_PREFER_AVX512=OFF` and stays so for the next `cmake` until
  `-UGAOL_PREFER_AVX512`, and asked for by `=ON`, which is an error where the
  compiler has no path; the Debug build type, which sets `GAOL_DEBUGGING`
  whatever the case of its name (`debug` too, as CMake reads it; GAOL v5: it
  was `Debug` alone) and nothing else does (`-DGAOL_DEBUGGING=ON` is
  overwritten); `-DGAOL_FMA=OFF` and
  `-DGAOL_U128_EMULATION=ON`; `-DGAOL_FMA_SOFTWARE=ON`, which the configuration
  says, with and without the instructions, and no other does;
  `-DGAOL_EXCEPTIONS_ENABLED=OFF` and
  `-DGAOL_VERBOSE_MODE=ON`, which are taken out of the cache by the next
  configuration; and a cross-compilation (`CMAKE_SYSTEM_NAME` given), where no
  program can be run, which leaves the fused multiply-add instructions and the
  AVX-512 path out and takes them on the word of `-DGAOL_MACHINE_RUNS_FMA=1` and
  `-DGAOL_MACHINE_RUNS_AVX512=1`, the flags that the compiler takes, which a
  machine that does not run the instructions (an x86 processor older than
  Haswell and Piledriver, an Atom, an ARMv7 without VFPv4) names in the message
  that leaves them out, its own line of flags being empty; and a machine whose
  check that runs a program fails, which `-DGAOL_MACHINE_RUNS_FMA=0` makes on any
  machine, and which leaves the instructions out and says which flags;
  `-DGAOL_FMA=OFF` with `-mfma` in `CMAKE_CXX_FLAGS`, standing for a compiler
  whose default target has the instructions (x86-64-v3), which warns that the
  library keeps them; and, with GCC, `-Wstrict-prototypes` in
  `CMAKE_CXX_FLAGS` and `-Wnon-virtual-dtor` in `CMAKE_C_FLAGS`, which fail the
  checks of the flags of interval arithmetic and stop the configuration with
  the reason, or, with CMake 3.14, whose checks do not count the warning,
  pass them, the cache showing each check passed (GAOL v5: GAOL was built
  without these flags; the last two parts fail against the CMake build before
  them, on the warning and on the refusal); the position-independent code, read
  in `compile_commands.json`, of GAOL's sources and of those of CORE-MATH,
  which follow `CMAKE_POSITION_INDEPENDENT_CODE` and have it in a shared
  library whatever the setting (GAOL v5: CORE-MATH had it always); and
  `GAOL_COVERAGE=ON` where `find_package()` finds no Python 3
  (`CMAKE_DISABLE_FIND_PACKAGE_Python3`), which stops the configuration (GAOL
  v5: the target `coverage` failed at its end). Run against the CMake build before this
  change, it fails on the 128-bit integer message, on `GAOL_ARM64`, on
  `GAOL_DEBUGGING`, on the settings of the exceptions and of the verbose mode,
  and on both cross-compilations. The script takes
  `-DGAOL_CONFIGURE_ARGS=...` for the arguments of a configuration of another
  architecture: on an ARM Mac,
  `-DCMAKE_OSX_ARCHITECTURES=x86_64;-DGAOL_MACHINE_RUNS_AVX512=1;-DGAOL_MACHINE_RUNS_FMA=1`
  takes the path where the programs of the checks, which cannot run without
  Rosetta, are given their result. It configures directories of its own and
  builds nothing, so it takes about twenty seconds, the first `cmake` running the
  checks of the compiler and the others reusing them. Only the CMake build has
  it: configure and meson are checked by the audit of the three builds
  (`.github/audit`) and by their jobs of the continuous integration.
- **The unit tests of GAOL 4:** `arithmetic_operators` (`check/arithmetic.cpp`),
  `assignment`, `constants`, `constructor`, `float_functions`,
  `generic_functions`, `input_output`, `interval_functions`, `misc`,
  `non_arithmetic`, `relations`, `reverse_mappings` and `trigonometric` check
  the results of the operations on chosen intervals, as Frédéric Goualard wrote
  them with CppUnit in `check/`. They are in `tests/` now and run with the
  checks of `unit_tests.h` rather than CppUnit, which no build needs any more:
  each suite keeps its class and its tests, a `TEST_...` counts a check named
  after its test and describes a failure by its line, its expression and the
  values compared, and a failure no longer ends its test. The `TEST_EQ` of GAOL
  4 compared with a decimal number at a Hausdorff distance of 1e-8, which an
  enclosure that misses the exact value by less passed, and its `TEST_PEQ` only
  asked the two intervals not to be disjoint, which `[0, +oo]` passed for
  `pow([-3, 2], -4)`: no test has them any more. `trigonometric`,
  `reverse_mappings`, `non_arithmetic`, `constants` and `misc` have `TEST_HULL`
  instead, the result enclosing the hull of the
  values of the function and no more than a double from it, the hull of the
  first three being computed exactly (mpmath, 2000 bits) by `hull_values.py`,
  which writes the statements and checks with `--check` (by hand, as the other
  scripts of values) that they are in the three files. A bound of the hull that
  is a double is the result's too: `TEST_HULL_EXACT_LO` and `TEST_HULL_EXACT_HI`
  ask it of the lower and the upper bound, and `TEST_SEQ` of both (`cos` over
  an interval that holds a multiple of pi has 1 or -1 for a bound, not the
  double beyond it; `pow([2, 3], 2)` is [4, 9]). The quotients of
  `arithmetic_operators` and `constructor` are `TEST_SEQ` with the doubles
  around the exact quotient, and a relational function of the image of an
  interval called on that interval (`acos_rel(cos(I), I)`) is `TEST_SEQ` to I:
  the result is within I, and holds it as the image encloses cos(I).
  `reverse_mappings`
  draws its random intervals from a seed of its own rather than from the
  process identifier (`srand48(getpid())`, which Visual C++ does not have), so
  that its checks are the same at each run, and checks the infinite ends of
  `atanh_rel(J, I)` where J ends at 1 or -1 (`atanh_rel([0.5, 1], [0, +oo])`),
  which a bounded I hides (GAOL v5). `input_output` checks that the
  reader refuses `<-inf, -inf>` and `<inf, inf>`, whose bounds are not
  one value (`-inf` reads [-oo, -MAX]), where the check of GAOL 4 expected
  an interval: the exception went to a `try` around the checks, which
  skipped the six after it (GAOL v5). `constructor`, `assignment`,
  `arithmetic_operators` and `relations` also check the integers (GAOL v5):
  `interval(n)` and
  `interval(a, b)` around 2^53, 2^63 and 2^64, for integers of every width
  and in the four rounding directions, and empty for bounds in the wrong
  order that lie between the same two doubles (`interval(2^53 + 1, 2^53)`),
  `=`, `&=` (empty for `[0, 2^53] &= 2^53 + 1`) and `|=`, each arithmetic
  operator in both orders, and the relations, `set_contains()` and
  `set_strictly_contains()` at 2^53 + 1 and 2^64 − 1, which the conversion to a
  double made wrong; and that an integer that is a double gives what the double
  gives. `constructor`, `arithmetic_operators` and `ieee1788` check `long
  double` numbers between two doubles (GAOL v5), and `constructor` does so in
  the four rounding directions and with numbers beyond the doubles. Where a
  `long double` has no more bits than a double, or no wider a range, the checks
  that need them are skipped.
  `relations` also checks `overlap()` (GAOL v5): each of the 16 states of
  Table 10.7 with a pair of intervals and the state of the pair the other way
  round, among them intervals with an infinite bound, point intervals on a
  bound of the other one (never `meets` nor `metBy`), zeros of both signs and
  subnormals; `ieee1788` checks the states against the set specification of
  the table.
  `relations` also checks `gaol::lexicographic_less` (GAOL v5):
  a strict total order that puts the empty set first and the intervals by their
  bounds, which `<` is not, being the `strictPrecedes` of IEEE 1788-2015, true
  as soon as either interval is empty; it sorts a `std::vector` holding an
  empty interval, which `<` reads past the end of, and fills a `std::set` with
  intervals that overlap, which `<` loses. `misc` declares a `namespace detail`
  of its own, which `using namespace gaol` made ambiguous while GAOL's helpers
  were in `gaol_core::detail`, and checks the names of `gaol`, which names those
  of `gaol_core` one by one (GAOL v5). `static_assert` checks that `gaol::f`
  compiles, a class being that of `gaol_core` and a function returning the
  type expected, for the names of GAOL 4 that Codac and IBEX use
  (`gaol::operator+`, `gaol::operator|`, `gaol::round_upward`, `gaol::nth_root`,
  `gaol::div_rel`, `gaol::init`...), the other classes of GAOL 4, the
  functions on intervals GAOL v5 adds,
  `restore_rounding()`, `exact_string()` and `is_finite()`; that the
  expressions are not found through `using namespace gaol`, nor
  `evaluate_expr()` and `evaluate_left_right()`: `expression`, `expr_node`,
  `expr_eval`, `eval_stack`, `prec_t`, `the_null_expr` and the thirty nodes,
  with `gaol_pown_exp()` and `gaol_pow_exp()`,
  are in `gaol_core` only (GAOL v5), where `tests/expressions.cpp` checks that
  `gaol::sin(e)` and `gaol_ieee1788::sin(e)` of an expression do not compile;
  that the `rnd_keep()`, `NaN_val`,
  `parse_interval()` and `parsing_names` are not found through
  `using namespace gaol`, nor what
  GAOL uses for itself: the
  functions (`get_rounding()`, `get_flush_modes()`, `gaol_pown_ll()`...), their
  name between parentheses so that argument-dependent lookup does not find
  them in `gaol_core`, lose to fallbacks that any function of GAOL
  beats, and the types and the variables (`rounding_state`, `uintdouble`,
  the internals GAOL 4 had in `gaol` too,
  `NaN_val`, the version...) to fallbacks of the same name, with which they
  would be ambiguous. `misc` checks as well that `gaol_ieee1788::operator<<`
  names the output of the intervals, and that `gaol`
  and `gaol_ieee1788` both name `version_major`, `version_minor`,
  `version_micro` and `version`, and `pi_dn`, `pi_up`, `half_pi_dn` and
  `half_pi_up`, constant expressions, one object each for both namespaces, so
  that a program opening both is not ambiguous. The test did not compile
  while `gaol` took `gaol_core` whole. A call `sin(x)` on an interval still
  finds the function of `gaol_core` by argument-dependent lookup.
  `test_kernels_are_not_in_gaol_core` checks, with the SSE2 and NEON intervals,
  that the kernels the operators call (`add_bounds()`, `mul_bounds()`,
  `div_bounds()` and `sqr_bounds()`) are in `gaol_detail`, with
  the other helpers of the library, and not in `gaol_core` (GAOL v5):
  with `using namespace gaol_core`, a call finds the function of the same name
  and type that the program declares, where the kernels in `gaol_core` made it
  ambiguous and the program did not compile; and that the kernels in
  `gaol_detail`, called on the bounds in the registers, give the sum, the
  difference (`add_bounds()` on the bounds of `-y`, as `x - y` computes it),
  the product, the quotient and the square of `[-3, 2]` and
  `[0.5, 4]`, which are exact in doubles. The FPU intervals have no such
  kernels, and nothing is checked.
  `test_heap_alignment` checks that the heap holds a type as aligned as an
  interval, which holds no vector (a `char` aligned on `alignof(interval)`,
  16 bytes with the SSE2 and NEON intervals, 8 where the SSE2 intervals keep
  their bounds as two doubles), aligned in `std::allocator`,
  `new`, `new[]`, `std::vector`, `std::list`, `std::deque`, `std::map` and
  `std::make_shared`, then computes with intervals in a `std::vector` and in
  a `new`. On 32-bit Windows, where the C runtime aligns the memory of `new`
  on 8 bytes, it fails if the compiler is not told so (`-faligned-new=8`),
  where a `std::vector` of SSE2 intervals stopped the program; the
  type with no vector tells which allocation is wrong instead (GAOL v5). Run
  on Linux with a `::operator new` that aligns on 8 bytes alone, it fails
  without `-faligned-new=8` (GCC 15, Clang 21, `-O2` and `-O3`) and passes with
  it. `test_intervals_aligned_on_8_bytes` runs where the SSE2 intervals keep
  their bounds as two doubles (Visual C++ and clang-cl on 32-bit Windows;
  `-DGAOL_SSE2_UNALIGNED_STORAGE=ON` of CMake elsewhere; GAOL v5): intervals
  built at addresses of 8 modulo 16 are constructed, copied, added, multiplied,
  divided, squared, negated, intersected, hulled, rooted, multiplied by a
  double and given a midpoint, and the program stops there with an aligned
  load; it only prints a line elsewhere.
  `test_placement_new_and_delete_of_the_sse2_intervals` runs where the SSE2
  intervals keep their bounds in a `__m128d`, the default of the SSE2 build,
  which then has `new`, `new[]`, a placement `new` and a placement `delete` of
  its own (GAOL v5; it prints a line elsewhere): `new (buffer) interval` on
  an address aligned on 16 bytes hands that address back and builds the
  interval there, and on an address of 8 modulo 16, which a `movaps` would stop
  on, throws `std::bad_alloc` and builds nothing; the placement `delete`,
  which the language calls only when the constructor of such an interval
  throws, none doing, is called on a buffer of the stack and leaves it alone.
  Without the test of the address in the placement `new`, the test fails;
  with a placement `delete` that frees its memory, the program aborts
  (`munmap_chunk(): invalid pointer`, GCC 15).
  `test_printing_a_register_of_the_sse2_intervals`, with the SSE2 intervals
  of either layout, checks that `gaol_core::operator<<` of a `__m128d`, a
  tool for debugging, writes the high lane, ` : ` and the low lane, and
  returns the stream (`2.5 : -1` for `_mm_set_pd(2.5, -1.0)`); with the two
  lanes swapped, it fails. The two tests run the three functions of
  `gaol_interval_sse_impl.h` that the report of `coverage/` showed never
  called; the two `throw std::bad_alloc()` of `new` and `new[]`, reached only
  when the memory is refused, are still not run.
  `test_stack_entered_aligned_on_4_bytes` runs on 32-bit Windows with GCC or
  Clang and the SSE2 intervals (MinGW-w64, MSYS2, Clang for Visual C++,
  clang-cl), where the system calls its threads and its callbacks with the
  stack aligned on 4 bytes, not on 16 as GCC takes it (bug 40838 of GCC): a
  function that works on local intervals and calls
  the library (sums, differences, products, a quotient, `sqr`, `exp`, `sin`,
  `cos`), entered through a trampoline in assembly with the stack at each of
  the four alignments of 4 bytes (the trampoline says which it gave, and the
  test checks it), has to return, and give the bounds it gives with the stack
  aligned on 16, far from 0 (GAOL v5). A signal
  handler turns the stop of the program into a failure. The test prints a
  line when it runs and passes, which the jobs of the continuous integration
  for 32-bit Windows show (`ctest -V`). The ABI of Linux and macOS has the
  stack aligned on 16 at every call, and Visual C++ aligns it by itself:
  elsewhere the test only prints a line. Clang aligns it too for the targets
  of Windows (Clang 18 and 21 put an `andl` of the stack in the prologue of a
  function that keeps a vector in a local), and so the test cannot fail with
  it, but it runs there. `-DGAOL_TESTS_STACK_ON_4_BYTES=1` runs it on Linux
  for 32-bit x86, where GCC 14 at `-O2` stops the program for the three
  misaligned entries, and does not with `-mstackrealign` or
  `-mincoming-stack-boundary=2` given to the file of the test (`libgaol.a` is
  compiled without).
  `test_rounding_macros_write_mxcsr_alone` tells the builds with
  `GAOL_PRESERVE_ROUNDING` whose operations write MXCSR alone
  (`GAOL_RND_MXCSR_ONLY` of `gaol/gaol_fpu.h`): x86-64 with the SSE2 intervals
  and the fused multiply-add instructions, `__FMA__` for GCC, Clang and
  clang-cl and `/arch:AVX2` for Visual C++ (GAOL v5); any other build, on x86-64
  (GCC or Clang without `-mfma`, Visual
  C++ without `/arch:AVX2`) or elsewhere, has the macros of its own, which call
  `fegetround()` and `fesetround()` or write the control register of the
  processor. The test checks the macro against a copy of the condition, which
  a build that loses `/arch:AVX2` would satisfy too, so that it prints the
  value (`GAOL_RND_MXCSR_ONLY is 1`) and the jobs of the continuous
  integration for Visual C++ and clang-cl on x64 with the direction preserved
  look for it (`ctest -V`).
  `check/fpu.cpp`, an empty test, and `check/essai.cpp`, which printed an
  interval, are gone, as is `check/performances.cpp`, the benchmark of GAOL 4,
  which `make perf` replaces (see
  [Building GAOL](building.md#tests-examples-performance-and-the-parser)).
- **`nodiscard_discard_cxx11`, `nodiscard_discard_cxx14` and
  `nodiscard_discard_cxx17`, `nodiscard_used_cxx11`, `nodiscard_used_cxx14` and
  `nodiscard_used_cxx17`:** compile tests, made by the CMake build where the
  compiler is GCC, Clang, or Visual C++ 2019 16.4 or later.
  `tests/nodiscard.cpp`, a program including `<gaol/gaol>`, is compiled in
  each of the three standards with `-Werror=unused-result` and
  `-Werror=attributes` (`/we4834`, `/we5030` and `/we5051` with Visual C++):
  throwing away the result of `sqrt(x)` has to fail the compilation with the
  warning of the compiler, which the test looks for in the output of the
  build (of a copy of the source, as `refused_fast_math`), and using it has to
  compile, GAOL's headers throwing no result away, nor carrying an attribute the
  compiler ignores where it is written. `GAOL_NODISCARD` was empty before C++17,
  so that a CMake project with GCC 9, which compiles in C++14 unless it says
  otherwise, got no warning for `sqrt(x);`; it is now `[[nodiscard]]` there with
  GCC 7 and later and Visual C++ 2019 16.4 and later, and the attribute of Clang
  with Clang (see [Using GAOL](using.md#a-result-thrown-away)). The autotools
  and meson builds have no such test, the header being the same.

The three builds compile them with `WITH_TESTS` (CMake), `--with-tests`
(configure) and `with-tests` (meson), all off by default, and run them with
`make test` (`meson test`, or `ninja test`); `make check` (`ninja check`) runs
the examples of `examples/` too, where they are built (see
[Building GAOL](building.md#tests-examples-performance-and-the-parser)). They are
compiled as the code using GAOL, without the flags of interval arithmetic
(GAOL v5; with the `-frounding-math`, or `/fp:strict`, that `gaol::gaol`,
`gaol.pc` and `gaol_dep` give without `GAOL_PRESERVE_ROUNDING`), but
`compoundm1`, `core_math` and `extended_precision`, which compute
with sources of the library in the four rounding directions, and `misc`, which
reads the macros that these flags decide. Built
without exceptions (configure `--disable-exceptions`, meson
`-Denable-exception=false`), where an error of GAOL ends the program, the tests
leave out the checks of an exception and of a text the reader refuses (GAOL v5).
The continuous integration runs `make test` in every job. `tests/find_package`
builds some of the same tests with an installed GAOL, and
`.github/scripts/tests.sh` with a GAOL installed by configure or meson, with the
flags of interval arithmetic and, for four of them, without: `elementary`,
`other_functions`, `rounding_direction` and `test_ibex_codac`, with `-O2` and, on
x86-64 Linux and macOS, with `-O3 -march=native` (GAOL v5). Without them, with Clang 21, 190 to
204 checks of the `rounding_direction` of that time failed on x86-64 and 270 on 64-bit ARM, the
comparisons of the NaN bounds of an empty interval raising the invalid-operation
exception and those of subnormal bounds being wrong under denormals-are-zero,
and 1 044 of `elementary` with SSE4.1, `round_ties_to_away([-1.5])` being [-1].
`tests/fetch_content` builds them with a GAOL brought in by FetchContent, and
`tests/meson_subproject` with a GAOL brought in as a meson subproject (GAOL
v5), which meson refused. Its test `flags` checks that `gaol_dep` and `gaol.pc`
give their compilation and their link none of the flags GAOL is compiled with
but `-fno-fast-math`, with GCC and Clang, `-frounding-math` (`/fp:strict` with
Visual C++ and clang-cl) without `enable-preserve-rounding` and not with it, and
the flags of the `Cflags` of `gaol.pc`, `-fno-fast-math`, `-frounding-math` or
`/fp:strict` and those of 32-bit x86 (GAOL v5; it checked that they had them
all), as `tests/find_package` and `tests/fetch_content` check it of `gaol::gaol`
when they are configured, and `.github/scripts/tests.sh` of `gaol.pc` (it fails
where `gaol.pc` was installed and `pkg-config` is missing, which skipped the
check in the Debian containers of `build-systems.yml`; GAOL v5); and its test
`release` that GAOL is built in release in
the default build type of meson, debug: `tests/release_flags.py` checks that
the sources of GAOL and CORE-MATH are compiled with `-O3` and `NDEBUG`, and
that `GAOL_DEBUGGING` is 0. The continuous integration runs it on
`tests/fetch_content` configured without a build type too, where CORE-MATH
was compiled without optimization. With `--debug`, it checks the other way
round that `GAOL_DEBUG` of CMake and `enable-debug` of meson build GAOL and
CORE-MATH for debugging (no optimization, no `NDEBUG`, `GAOL_DEBUGGING`), GAOL
built alone and brought into another project, which the continuous
integration configures (GAOL v5).

`tests/performance.cpp` (`gaol_performance`) measures the time per operation of
GAOL's arithmetic and elementary functions, of the quotient by a positive
double (`x / d`, the one row that divides by a double: `fast_div_by()` of the
AVX-512 path, GAOL v5), of the constructor
`interval(a, b)`, `floor()`, `x &= y`, `x | y`, `max()`, `min()`, `x % y`, `x.inverse()`, `midpoint()`, `nth_root(x, -2)` (the
inverse of the square root, GAOL v5), `nth_root(x, 3)`, the cube root, and `asinpi()` (the
functions of CORE-MATH that read the rounding direction at each call, GAOL v5),
`pow_rel()` and `pow_exponent_rel()`, the reverses of `gaol::pow`, on a base
with a negative part and on a positive one, for an exponent that holds two
integers (GAOL v5: the negative part goes through the extreme integers of each
parity, which the positive base does not),
and two relations, which
compare bounds with the quiet comparisons of `<cmath>` (one instruction each
with GCC and Clang on x86, perhaps a call with Visual C++) and, where two
compare equal, by their bits (GAOL v5), and of the same operations on
doubles, and, in its last rows, of lines of 15 additions, 15 additions and
subtractions, 7 products, 7 quotients and 13 operations of the four kinds
between 8 and 16 intervals (GAOL v5). Its title names the intervals
GAOL computes with, NEON, SSE2 or FPU (GAOL v5), and four rows give the
product, the quotient, the square and `pow(x, 2)` (GAOL v5) of operands of
random signs, the other rows having positive operands only (but `asinpi()`,
within [-0.9, 0.9], and the negative bases of `pow_rel()` and
`pow_exponent_rel()`), which a processor
predicts: the product, the quotient and the square chose a branch by the signs
of the bounds in GAOL 4 and in the FPU intervals before GAOL v5 gave them
kernels with none (the operands are 1 024 intervals that the predictor of a
processor learns by heart: the former product of random signs took 6.4 ns on
them and 12.4 on 16 384, Apple M2). The table is Markdown, which
the jobs of the continuous integration copy into their summary: the pipe of the
name `x | y` is written `\|`, and `compare-performance.py` reads it back. After
the table, it prints the time of the check each operation makes, 1 + (2^-1060 + 0) not above
1, and of the same check made of 2^-60, a normal
double: a processor that takes a microcode assist for a subnormal operand or
result shows it there (GAOL v5); with the NEON intervals, the check is
the read of the control register FPCR with `mrs`, and it prints its time. It is
not a test: the continuous integration prints its table in the summary of the
jobs, and `performance.yml` runs it three times with the base of a pull request
and three times with its head, in turn, and compares them (see
[Continuous integration](continuous-integration.md#the-speed-of-a-pull-request)).

`tests/tools/pow/` holds the tools that check a change of `pow` in
`gaol/core/gaol_interval_pow.cpp`, `gaol/core/gaol_interval_internal.h` and
`gaol/core/gaol_interval_core.cpp` (see [its README](../tests/tools/pow/README.md)).
They are not tests either: no build compiles them and no job runs them.
`diffpow.py` prints the bounds of `gaol_ieee1788::pow` and `gaol::pow` with
two builds of GAOL, on 70 500 boxes and under the four rounding directions at
the call, and compares them: the SSE2, the NEON and the FPU intervals give the
same bounds, the sign of a zero aside. `gen_table.py` and `evalrows` read the table
of `pow_on_boxes()` in `tests/ieee1788.cpp`, and write it again from the
bounds of a build. `checkrows.py` checks those bounds against the exact
powers, computed with 500 bits by mpmath. `mutate.py` builds GAOL with each
of the deliberate errors in `pow` and in the integer powers of its list,
which `ieee1788`, `elementary`, `arithmetic`, `rounding_direction` and
`expressions` have to catch, but for those that give the same bounds, and
runs `diffpow` on the errors no test catches. `pown_bound.py` checks with
rationals the induction that bounds the error of the integer powers
beforehand (`pown_products()` in `gaol/core/gaol_interval_core.cpp`). `bench.cpp`
measures the time per call of each path of `pow`. `pownhash.cpp` and
`pownedge.cpp` print a hash of the bounds of four million integer powers and of
the integer powers at the edges of the range of the packed kernel (the tests of
the repository have no value there), the sign of a zero included (GAOL v5).

`tests/tools/arith/` holds a tool of the same kind for the arithmetic (see
[its README](../tests/tools/arith/README.md)): `diffarith.py` prints the bounds
and the exception flags of `+ - * / %`, `&=`, `|=`, `sqr`, `sqrt`, `inverse`,
`div_rel`, `mid` and the forms with a double on a grid of boxes, under the four
rounding directions at the call, with two builds of GAOL, and compares them:
the NEON intervals and the FPU intervals give the same bounds and the same
flags, the sign of a zero aside (GAOL v5), and so do the FPU intervals before
and after their kernels of `*`, `/`, `%` and `sqr` (the tool records the
invalid-operation and division-by-zero exceptions only).

`manual/check_examples.py` compiles each example of the manual of GAOL v5
(`manual/v5/chapters/`) that shows what it prints, 121 of them, with an
installed GAOL and the flags of `pkg-config gaol`, runs it, and compares what
it prints with the manual, line by line (GAOL v5): until #55, the examples
printed 1 and 0 where the manual showed `true` and `false`. It is no test of
the builds; the job Ubuntu 24.04 x86_64 GCC of `linux.yml` runs it, in C++11,
on the GAOL it installs (see [Continuous
integration](continuous-integration.md)).

What they show of GAOL, beyond the fixes of
[What differs from GAOL](differences.md):

- `sin`, `cos` and `tan` tell the pieces of their argument where they are
  monotonic by dividing it by an interval enclosing π, and, where the quotients
  cannot tell, next to an extremum or a pole and at the large magnitudes, from
  the signs of their derivative at the bounds, which CORE-MATH gives exactly:
  their bounds are within one double of the tightest at every magnitude. (See
  [Accuracy of the operations](accuracy.md).)
