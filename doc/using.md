<!-- Copyright (c) 2026 ENSTA, France

     By: Jordan NININ (created 2026-09-20)

     GAOL is a software distributed WITHOUT ANY WARRANTY. Read the associated
     COPYING.LIB file for information. -->
# Using GAOL

Part of the documentation of [GAOL v5](../README.md#documentation).

The code that includes GAOL's headers is compiled with the flags of its own
project: `gaol::gaol`, `gaol.pc` and `gaol_dep` give it the include directory
and the library, `-fno-fast-math` with GCC and Clang, `-frounding-math`
(`/fp:strict` with Visual C++ and clang-cl) where GAOL is built without
`GAOL_PRESERVE_ROUNDING` (below), and no other flag
but on 32-bit x86 (GAOL v5; they gave it the flags of interval arithmetic,
`-frounding-math`, `-ffp-contract=off`, `/fp:strict`, `-mfma`..., and the link
option `-mno-daz-ftz`). What rounds is in the library,
which the three builds compile with these flags (see
[The three builds](three-builds.md)). The inline functions of the headers
compare, negate and choose bounds, which gives the same result in every rounding
direction, evaluated when compiling or not; they raise no exception on the empty
set, and compare the subnormal bounds right under denormals-are-zero, with the
flags a project usually has (the options that they do not stand are below).
`gaol_fma()`, which rounds in the direction in effect, is the instruction in a
volatile asm statement where the library has it, which no compiler evaluates
nor takes for another, and a call of the library otherwise. The
tests and the examples are compiled so in the three builds, but a few (see
[Tests](tests.md)), and the continuous integration reads the code of the inline
functions (`tests/tools/asm-order/check_inline.py`). Compiled without the flags, the
headers of GAOL 5.0 gave `round_ties_to_away([-1.5])` = [-1] with Clang and
SSE4.1, `gaol_fma()` of constants to nearest, and relations that raised the
invalid-operation exception on the empty set with Clang: the functions are in
the library, `gaol_fma()` an asm statement, and the comparisons are written so
that Clang keeps them quiet too (GAOL v5).

What is left to the project:

- **`-fno-fast-math`**, with GCC and Clang, which `gaol::gaol`, `gaol.pc` and
  `gaol_dep` give after the flags of the project (GAOL v5; GAOL 5.0 gave it
  with the other flags of interval arithmetic, which they no longer give but
  `-frounding-math`, below): it
  turns off the fast-math options that the project may have and that the
  inline functions of the headers do not stand, `-ffast-math`, `-Ofast` and
  `-ffinite-math-only`, which `gaol/gaol_config.h` refuses where the compiler
  shows them, and those that no macro shows (below).
  - **Where it comes.** CMake puts it after `CMAKE_CXX_FLAGS` and the options
    of the target (`add_compile_options()`, `target_compile_options()`), but
    before the options of a source (`COMPILE_OPTIONS` of
    `set_source_files_properties()`) and those of the libraries linked after
    `gaol::gaol`; and it keeps one copy of an option given twice, so that a
    target that gives `-fno-fast-math` itself, before such an option, ends
    with that option. meson puts it after `add_project_arguments()`, the option
    `cpp_args` and `CXXFLAGS`, but before the `cpp_args` of a target, which are
    therefore to hold none of these options. With pkg-config, the project puts
    `pkg-config --cflags gaol` after its own flags. A project that does not use
    them, or that gives such an option after them, puts `-fno-fast-math` after
    it itself for its sources that include GAOL. `tests/project_options.cpp`
    checks it in the three builds (see [Tests](tests.md)). `gaol::gaol` gives
    it to every source of a target that links it, as GAOL 5.0 gave its flags:
    the CUDA, Fortran or assembler sources too, whose compiler may refuse it
    (nvcc does).
  - **What else it turns off**: the options of the project that it covers,
    `-fno-math-errno` with GCC (`std::sqrt()` is then a call again, which sets
    `errno`), and, with Clang 21, `-fcx-limited-range` and
    `-fcomplex-arithmetic=`, of which Clang warns (`-Woverriding-option`, an
    error under `-Werror`).
- **`-frounding-math`**, with GCC and Clang, after `-fno-fast-math`, and
  **`/fp:strict`** with Visual C++ and clang-cl, which `gaol::gaol`, `gaol.pc`
  and `gaol_dep` give where GAOL is built without `GAOL_PRESERVE_ROUNDING`
  (`--enable-preserve-rounding`, `-Denable-preserve-rounding=true`), as it is
  by default (GAOL v5; GAOL 5.0 gave them with the other flags of interval
  arithmetic, and GAOL 5.1.0 neither). GAOL then leaves the rounding direction
  upward for the whole program, from its initialization on (see
  [What the upward rounding does to the program](#what-the-upward-rounding-does-to-the-program)),
  and with them the compiler computes the doubles of the program in the
  direction in effect when it runs. Without them, it computes some of them when
  compiling, to nearest: GCC 15, from `-O1`, counted when compiling the turns
  of `for (double t = 0; t < 5; t += 1e-2)`, 501, which the program ran upward,
  the last one with t = 5.0000000000001155, outside the condition of the loop
  (`tests/arithmetic.cpp` checks it). Built with
  `GAOL_PRESERVE_ROUNDING`, GAOL gives the program its direction back after
  each operation, and gives neither flag. They come where `-fno-fast-math`
  comes (above). `-ffp-contract=off` is not given (see the program that
  rounds its own doubles, below), nor `-fno-section-anchors`, which GAOL's own
  sources get from GCC 12 for 64-bit ARM (see the defect of GCC below).
- **On 32-bit x86**, flags that `gaol::gaol`, `gaol.pc` and `gaol_dep` still
  give:
  - `-msse2 -mfpmath=sse` with GCC and Clang, and `-msse2` with clang-cl, so that
    doubles are computed in double precision rather than on the x87 unit, which
    `gaol/gaol_config.h` refuses; for a GAOL built for a processor without SSE2
    (`GAOL_USING_X87_UNIT`, GAOL v5), `-mfpmath=387 -ffloat-store
    -fexcess-precision=fast` with GCC and `/arch:IA32` with Visual C++, so that
    the code using it computes its doubles as GAOL does, on the x87 unit,
    rounded to a double where they are stored, which `gaol/gaol_config.h`
    checks of the unit (nothing can check the other two);
  - `-faligned-new=8` with GCC and Clang on 32-bit Windows (MinGW-w64, MSYS2)
    with the SSE2 intervals, so that the compiler asks for aligned memory for the
    intervals, which the C runtime would align on 8 bytes instead of 16 (GAOL
    v5): the code using GAOL allocates them, and `gaol/gaol_config.h` checks it.
    It is an option of C++: GCC warns of a C file compiled with it ("valid for
    C++/ObjC++ but not for C"), and with `-Werror` the warning is an error. It
    happens where the flags of `gaol.pc`, or `gaol_dep` of meson, are given to
    every file of a target (`gaol::gaol` of CMake gives it to the C++ files
    only): give it to the C++ files only, pkg-config having no flag for one
    language. Visual C++ and clang-cl have no such flag, and need none: their
    SSE2 intervals on 32-bit Windows keep their two bounds as two doubles, whose
    alignment is 8 (`GAOL_SSE2_UNALIGNED_STORAGE`, `gaol/gaol_config.h`);
  - not given: `-mstackrealign` (or `-mincoming-stack-boundary=2`) with GCC,
    only for code that something calls with the stack aligned on 4 bytes, not on
    16 as GCC takes it (bug 40838 of GCC): a caller that does not follow the ABI
    of Linux, a hand-written trampoline or a foreign runtime for instance. A
    function of the program that keeps intervals in locals then stops on a
    `movaps` at an address that is not aligned (GAOL v5,
    `test_stack_entered_aligned_on_4_bytes` of `tests/misc.cpp`, see
    [Tests](tests.md)). The programs for 32-bit Windows need neither: the system
    enters its threads and its callbacks with the stack aligned on 4 bytes, and
    that test passes without them with GCC for MinGW-w64, with Clang and with
    clang-cl, in the continuous integration.
- **The options GAOL refuses**: `-ffast-math`, `-Ofast`, `-ffinite-math-only`,
  `/fp:fast` and the others of
  [Compilers and options refused](three-builds.md#compilers-and-options-refused),
  which `gaol/gaol_config.h` stops the compilation for where the compiler shows
  them, unless `-fno-fast-math` comes after them: a project that has
  `-ffast-math` among its flags compiles its sources that include GAOL with the
  `-fno-fast-math` of `gaol::gaol`, `gaol.pc` or `gaol_dep` after it. That is
  enough with Clang too, where `-ffast-math` also turns `-frounding-math` off:
  the tests `rounding_direction` and `elementary` pass so with GCC 15 and Clang
  18 and 21, where 54 to 126 checks failed. `-Ofast` is to be replaced by
  `-O3`: with Clang 18, `-fno-fast-math` leaves the compiler free to flush the
  subnormal constants of the program. With GCC 12 and later,
  `-fno-signed-zeros`, `-fno-trapping-math`, `-freciprocal-math` and
  `-funsafe-math-optimizations` are refused, and turned off, in the same way.
- **The options GAOL cannot see**, which no macro of the compiler shows and
  nothing refuses. `-fno-honor-nans` and `-fno-honor-infinities` alone with
  Clang break the inline functions of GAOL: with Clang 21 at `-O2`,
  `-fno-honor-nans` makes the sum of the empty set and [1, 2] not empty, and
  `-fno-honor-infinities` makes `interval(x)`, the interval of one double,
  empty for every x: `interval(0.0)`, `[1, 2] + interval(0.0)` and
  `1.0 / [0, 1]` are empty, which loses all their solutions; with Clang 20 and
  `-fno-honor-infinities`, programs crashed. The `-fno-fast-math` of
  `gaol::gaol`, `gaol.pc` and `gaol_dep` turns them off when it comes after
  them, and every result is then right (GAOL v5). The functions of the
  decorated intervals are inline too, and these options break them as they do
  the bare ones. Where it does not
  come after them, Clang 18 and later warn about the NaNs and the infinities of
  GAOL's headers (`-Wnan-infinity-disabled`); Clang 17 does not. The other
  options that no macro shows (`-fno-signed-zeros`, `-fno-trapping-math`,
  `-funsafe-math-optimizations` and those it turns on, with Clang and with GCC
  before 12) changed none of the results of the inline functions measured in
  [Compilers and options refused](three-builds.md#compilers-and-options-refused),
  which gives their effects on the sources of GAOL, and are turned off in the
  same way.
- **The processor**: where GAOL is compiled with the fused multiply-add
  instructions (`-mfma` on x86, `/arch:AVX2` with Visual C++ for x64,
  `-mfpu=neon-vfpv4` on 32-bit ARM; see [Building GAOL](building.md)), a program
  that links it runs only on a processor with them, but it need not be compiled
  for that processor (GAOL v5; `gaol::gaol` and `gaol.pc` gave these flags). A
  program of yours that computes with `std::fma`, and wants the instruction, gives
  the flag itself.
- **A program that rounds its own doubles**: one that computes with the
  direction upward that GAOL leaves, or that changes the direction itself, for
  bounds of its own, gives its sources the flags that keep the compiler from
  rewriting such computations, as it would without GAOL: `-frounding-math
  -ffp-contract=off` with GCC and Clang, `/fp:strict` with Visual C++ and
  clang-cl. `gaol::gaol`, `gaol.pc` and `gaol_dep` give the first and the last
  without `GAOL_PRESERVE_ROUNDING` (above), and never `-ffp-contract=off`,
  without which the compiler may fuse a multiplication and an addition of the
  program into one operation, rounded once (GAOL v5; GAOL 5.0 gave them all).
  See
  [What the upward rounding does to the program](#what-the-upward-rounding-does-to-the-program).

A program compiled with `-frounding-math`, as the code using a GAOL built
without `GAOL_PRESERVE_ROUNDING` is (above), meets a defect of GCC, which GAOL's
own sources work around. On x86, GCC 12.1 to 12.3 and 13.1 to 13.2 (Debian 12
has GCC 12.2) initialize wrongly a double member of a static array of
structures given `std::numeric_limits<double>::denorm_min()`: they store the
long double 2^-1074 there, whose first eight bytes read -0 and whose last two
overwrite the next member (`{ denorm_min(), DBL_MAX }` read `[-0, NaN]`, the
empty set, on 32-bit x86). On x86, a double or an array of doubles initialized
so is right, and so are GCC 12.4, 13.3 and later. A program built with these
releases computes such a value at run time, as `tests/rounding_direction.cpp`
does, or writes it as a literal (`0x1p-1074`, or `4.9406564584124654e-324`),
as `gaol/core/gaol_interval_internal.h` and `tests/numbers.cpp` do (GAOL v5).

On 64-bit ARM, where the long double has 16 bytes, GCC 12.2 also writes the
long double in a list or an array of doubles: `{ 0.1, denorm_min(), -DBL_MAX }`
was read `{ 0.1, 0, 0x1.dp-67 }`. With `-fsection-anchors`, which GCC turns on
from `-O1`, the constants that follow it in the section are then addressed 8
bytes too early (the `int` array `{ 1, 2, 4, 6, 15, 16, 17, 20 }` of another
function of `tests/numbers.cpp` was read `{ 0, 1074790400, 1, 2, 4, 6, 15, 16
}`, and the test never ended, writing 10^9 digits in `snprintf`: the job
`Debian 12 Bookworm arm64` of `containers.yml`). The three builds give GCC 12 for
64-bit ARM `-fno-section-anchors` with `-frounding-math`, to the sources of GAOL
and the tests compiled as they are, not to the code using GAOL (GAOL v5); it
mends the offsets of the other constants, not the list itself, which the
literal mends. GCC 11.4, 13.3 and 14.2
for 64-bit ARM are right; GCC 13.1 and 13.2 have not been tried there, and the
three builds do not give them the option (GAOL v5).

## The headers

A program includes `gaol/gaol` (or `gaol/gaol.h`). The three builds install it
and the headers it includes, each of which compiles alone but the three that
other headers include in the middle of their code
(`gaol/core/gaol_interval_fpu.h`, `gaol/core/gaol_interval_neon.h`,
`gaol/core/gaol_interval_sse.h`), and not the headers of GAOL's sources (GAOL
v5): `gaol/parser/gaol_interval_parser.h`, which did not compile when included,
`gaol/parser/gaol_expression.h`, `gaol/parser/gaol_expr_eval.h` and
`gaol/parser/gaol_eval_stack.h`, the expressions that `textToInterval()`
builds, which a program does not use (see [The namespaces](#the-namespaces)),
`gaol_init_cleanup.h`,
`gaol/math/gaol_core_math.h`, `gaol/math/gaol_u128.h`,
`gaol/math/gaol_compoundm1.h`, `gaol/math/gaol_roundeven.h`,
`gaol/math/gaol_round.h`, `gaol/math/gaol_fma.h`, `gaol/math/gaol_ldexp.h`,
`gaol/math/gaol_core_math_port.h`
and `gaol/math/gaol_double_op.h`. Headers of GAOL 4 are gone: `gaol_parameters.h`,
which declared nothing, `gaol_double_op_apmathlib.h` and
`gaol_double_op_crlibm.h`, of the mathematical libraries GAOL 4 was built with,
`gaol_limits.h`, `gaol_flags.h`, `gaol_profile.h`, `gaol_allocator.h`,
`gaol_exceptions.h`, `gaol_exact.h` with `sysdeps/`, which `dtoa.c` needed,
`gaol_intervalf.h` and `gaol_interval2f.h`, the unfinished intervals of floats,
and `gaol_assert.h`, whose `GAOL_ASSERT` is `assert()` now. GAOL's headers compile without a warning under
`-Wall -Wextra -Wold-style-cast -Wundef`, and put nothing into the global
namespace:
`gaol/gaol_exceptions.h` declared `string` and `exception` there, which a
program now names `std::string` and `std::exception` (GAOL v5; the header is
gone, GAOL throws the exceptions of the standard library: see
[Errors](#errors)). The macros they
define start with `GAOL_` (or `gaol_`), so as not to meet those of the program
or of another library (GAOL v5): `USING_SSE2_INSTRUCTIONS`, `HAVE_FENV_H`,
`WORDS_BIGENDIAN`, `INLINE`, `MEMALIGN`, `__HI`... are now
`GAOL_USING_SSE2_INSTRUCTIONS`, `GAOL_HAVE_FENV_H`, `GAOL_WORDS_BIGENDIAN`,
`GAOL_INLINE`, `GAOL_MEMALIGN`, `GAOL_HI`..., `<stdlib.h>` is no longer included
with `_XOPEN_SOURCE` defined again, and `nb_fp_numbers()` returns an
`unsigned long long`, which GAOL 4 named with the macro `ULONGLONGINT`. The
doubles `pi`, `half_pi`, `two_pi`, `ln2_dn`, `ln2_up`, `two_power_51` and
`two_power_52` of GAOL 4 are no longer declared for the program, which found
them with `using namespace gaol`, its own `pi` being ambiguous (GAOL v5): the
bounds of π are those of `interval::pi()`. The doubles around π and π/2 are
declared under the names of GAOL 4, `pi_dn`, `pi_up`, `half_pi_dn` and
`half_pi_up`, in `gaol` and `gaol_ieee1788` (GAOL v5). They are constant
expressions, and the two namespaces name the same ones. A program opening
`gaol` with a `pi_dn` of its own has to name the one it means.

## From CMake

```cmake
find_package(gaol REQUIRED)
target_link_libraries(my_target PRIVATE gaol::gaol)
```

`gaol::gaol` carries the include directory and the library, `-fno-fast-math`
with GCC and Clang, `-frounding-math` (`/fp:strict` with Visual C++ and
clang-cl) without `GAOL_PRESERVE_ROUNDING`, the flags of 32-bit x86 above there,
and nothing else: neither the other flags of interval arithmetic nor
the link option `-mno-daz-ftz`, which it carried, nor `__GAOL_PUBLIC__=` for
Visual C++ (GAOL v5): GAOL is a static library
there, and its declarations no longer carry the `__declspec(dllimport)` that
GAOL 4 gave them unless the code using it defined `__GAOL_PUBLIC__` empty; a
definition left in a project changes nothing. There is no other library to
link: CORE-MATH is compiled into `libgaol` itself. A library whose headers
include GAOL's, as Codac's, links `gaol::gaol` `PUBLIC`, so that its own users
get the include directory, and its CMake package finds GAOL again
(`find_dependency(gaol)`).
`tests/find_package` is a project using an installed GAOL this way.

A project can also build GAOL for itself, with the options it wants:

```cmake
include(FetchContent)
FetchContent_Declare(gaol GIT_REPOSITORY https://github.com/Jordan08/GAOL.git GIT_TAG master)
FetchContent_MakeAvailable(gaol)
target_link_libraries(my_target PUBLIC gaol::gaol)
```

GAOL is then a target of the project (`gaol::gaol`), built with it, and
`cmake --install` of the project installs it with it, CMake package and
`gaol.pc` included; nothing is downloaded beyond GAOL's sources. `tests/fetch_content` is a project
building GAOL this way. GAOL is built in Release where the project gives no
build type, and `-DGAOL_DEBUG=ON` builds it for debugging whatever the build
type or the configuration of the project, whose own code keeps them (see
[Building GAOL](building.md#with-cmake)) (GAOL v5).

GAOL, a static library, is compiled as position-independent code
(`-fPIC`), so that `gaol::gaol` can be linked into a shared library, such as
Python bindings. A project that sets `CMAKE_POSITION_INDEPENDENT_CODE`, `ON` or
`OFF`, before `FetchContent_MakeAvailable(gaol)`, or on the command line, is
followed instead.

## From pkg-config

Each build installs `gaol.pc` in the `pkgconfig` directory of its library
directory (`<prefix>/lib/pkgconfig`, or `lib64` or `lib/<multiarch>` rather than
`lib` on the systems whose libraries go there), except the CMake build with
Visual C++. Its `Cflags` carries the include directory, `-fno-fast-math` with
GCC and Clang, `-frounding-math` without `GAOL_PRESERVE_ROUNDING`, and the
flags of 32-bit x86 above there, and `Libs` GAOL itself,
CORE-MATH being compiled into `libgaol`
(GAOL v5; they carried the flags of interval arithmetic, and `-mno-daz-ftz`,
which another compiler could refuse). It names no math library
(GAOL v5): GAOL still calls functions of the math library of the system (those
of `<fenv.h>`, `sqrt()`, `floor()`, `fma()` where the processor has no such
instruction...), which the C++ compiler links itself:

```bash
export PKG_CONFIG_PATH="$HOME/.local/lib/pkgconfig:$HOME/.local/lib64/pkgconfig"
c++ -std=c++17 -O2 $(pkg-config --cflags gaol) program.cpp $(pkg-config --libs gaol)
```

The path is that of a GAOL installed in `$HOME/.local`, as
[Building GAOL](building.md) does. With meson on Debian and Ubuntu, whatever
the prefix, `gaol.pc` goes in `lib/<multiarch>/pkgconfig`
(`lib/x86_64-linux-gnu/pkgconfig` on x86_64), a directory to add to
`PKG_CONFIG_PATH`.

On Linux, a shared GAOL (`BUILD_SHARED_LIBS`, `--enable-shared`,
`-Ddefault_library=shared` or `both`) installed outside the directories of
the system, in `$HOME/.local` for instance, is not found when the program
starts: `error while loading shared libraries: libgaol.so.5: cannot open
shared object file`. `-Wl,-rpath,"$(pkg-config --variable=libdir gaol)"` at
the end of the `c++` command writes the directory of the library into the
program, `libdir` being defined by the `gaol.pc` of the three builds; CMake
does it itself in the build directory of a project that links `gaol::gaol`.

In a meson project, `dependency('gaol')`.

A meson project can also build GAOL for itself, as a subproject, the sources
of GAOL being in its `subprojects/gaol` (GAOL v5):

```meson
gaol_dep = dependency('gaol', fallback: ['gaol', 'gaol_dep'])
executable('program', 'program.cpp', dependencies: gaol_dep)
```

`dependency()` takes an installed GAOL where it finds one, and builds the
subproject otherwise; `subproject('gaol').get_variable('gaol_dep')` always
builds it. `gaol_dep` carries what `gaol.pc` does: the flags GAOL's
`meson.build` gives its
own targets do not reach those of the project. GAOL is built in `release`,
as CMake and configure build it brought into another project, where the
project leaves the build type to its default, `debug`. meson 1.8.4 and later
give a subproject its own default build type, and a `--buildtype=debug` asked
for builds GAOL for debugging. Earlier ones give it the build type of the
project, which would have built GAOL without optimization, and before 1.8 with
`GAOL_DEBUGGING`: there, where the options are those of `debug`, GAOL compiles
its libraries as in `release` all the same, as it cannot tell the default
from a `--buildtype=debug` asked for: `-Dgaol:enable-debug=true` (or
`default_options: ['enable-debug=true']` in `subproject()` or `dependency()`)
builds GAOL for debugging, with any meson. Two cases keep the build type of the
project: Visual C++ with meson before 0.57, whose `debug` gives `/RTC1`, which
`cl` refuses with `/O2`, and the Visual Studio backend of meson
(`--backend=vs`), which takes the build type of the project for every target;
the default backend, ninja, is not one. `tests/meson_subproject` is a project
building GAOL this way. GAOL could not be a subproject before GAOL v5: meson
refuses the `add_global_arguments()` its `meson.build` called in a subproject.

## Initialization and cleanup

GAOL initializes itself before `main()`, with every compiler: `gaol::init()`
need not be called. Each file including GAOL's headers holds a static object
whose constructor initializes GAOL the first time, as `<iostream>` initializes
the standard streams: GAOL is initialized before the static objects that such
a file defines after its `#include`.

**Every program calls `gaol::cleanup()` right after its last use of GAOL**, at
the latest at the end of `main()`, whatever the compiler:

```cpp
#include <cstdio>
#include <iostream>
#include <gaol/gaol.h>
using namespace gaol;

int main()
{
  // No gaol::init(): GAOL initialized itself before main()
  interval x(1, 2);
  std::cout << pow(x, 3) + sin(x) << std::endl;

  gaol::cleanup();   // always, right after the last use of GAOL
  std::printf("%g\n", 1.0 / 3.0);   // the program's own doubles, to nearest
  return 0;
}
```

Unless GAOL is built with `GAOL_PRESERVE_ROUNDING`, its initialization leaves
the rounding direction upward for the whole program, not only for GAOL's
operations, and `gaol::cleanup()` sets back the one the program started with
(see [The rounding direction](#the-rounding-direction)). GAOL also calls
`gaol::cleanup()` itself, but only when the program ends, once `main()` has
returned and the static objects are destroyed, or when the library is
unloaded: until then, the code after the last use of GAOL (the rest of
`main()`, the destructors of static objects, the functions registered with
`std::atexit()`) computes its doubles rounded upward. Only the first call sets
the direction back: an operation of GAOL after it sets the direction upward
again, and **`gaol::restore_rounding()` sets it back as many times as the
program needs** (GAOL v5). What the initialization allocated is freed by the
automatic cleanup only, after the static objects are destroyed, so that the
objects of GAOL still alive when the program calls `gaol::cleanup()` remain
valid.

The direction set back is the one GAOL found when it initialized itself. It is
not the one the program started with when an operation of GAOL came first: in
the initialization of a static object of a file that uses GAOL without
including its headers, through a library of the program for instance, or, with
Clang, of an `inline` variable or a static member of a class template, whose
initialization C++ does not order with the rest of the file.

In a build that takes the AVX-512 path (see
[The AVX-512 path](#the-avx-512-path)), the initialization stops the program,
with a message on the standard error, when the processor or the system does
not run the AVX-512 instructions, even in a program that computes nothing
(GAOL v5).

On every target, the initialization stops the program in the same way when
the rounding direction set upward does not round upward: `1 + 2^-60`,
computed there, has to be above 1 (GAOL v5). That is the case of a target
whose floating point is in software, which keeps rounding to nearest: on
Debian armel (32-bit ARM, GCC 12) under qemu-arm, `fesetround(FE_UPWARD)`
returns 0, glibc writing the control register of the VFP qemu emulates, which
the arithmetic in software does not read, and GAOL computed every bound to
nearest, in silence; on a processor without a VFP, `fesetround()` returns an
error, which GAOL did not read either.
It is the case too under valgrind (memcheck 3.26 on x86-64), which computes
the SSE instructions to nearest whatever MXCSR says: a program using GAOL
stops there at its start, where its bounds were wrong before. The check sets
back the flag of the inexact exception it raises.

The constants of GAOL (π, the masks of its SSE2 operations) are initialized
when compiling: a static object of the program may compute intervals, before
the files of GAOL are initialized, which with the static library of the CMake
build come after those of the program, except with MinGW-w64.

## The namespaces

GAOL's type `interval` and its functions are in the namespace `gaol_core`. A
program names them through one of two namespaces, which `gaol/gaol.h` declares
and does not open:

- `gaol`, GAOL under its own names, to stay compatible with GAOL 4: a program
  written for GAOL 4 keeps most of its names there and, but for the results
  that change (see [What differs from GAOL](differences.md), which gives the
  names that are gone too), its results, its `pow` taking the integer power for
  an integer exponent, a negative base included;
- `gaol_ieee1788`, GAOL under the names of IEEE 1788-2015, to follow the
  standard: its operations have the names, the arguments and the results the
  standard gives them (below).

The two namespaces hold the same type and compute with the same functions;
they differ mainly in the power, `pow` and `pown`, to which
[a section](#the-powers-in-the-two-namespaces) is given below, and in the
names `textToInterval`, `textToDecoratedInterval` and `textToTotalInterval`
read.

```cpp
#include <gaol/gaol.h>
using namespace gaol;

interval x(1, 2);
interval y = pow(x, 3) + sin(x);
```

`gaol/gaol.h` no longer opens `gaol` itself, as GAOL 4 did: a program that
relied on it adds `using namespace gaol;`, or names `gaol::interval`.

The two namespaces hold `interval`, and the functions that have the same name
and the same meaning in both (`sin`, `exp`, `sqrt`, `min`...) are the same
functions, those of `gaol_core`. `pow`, `textToInterval`,
`textToDecoratedInterval` and `textToTotalInterval` are the ones whose meaning
differs: each namespace has its own, and none is in `gaol_core`, the namespace where argument-dependent
lookup looks for a call `pow(x, y)` on an interval, so that each namespace finds
its own only. A program opens one of the two namespaces, not both: with both
open, `pow(x, y)` is ambiguous, and so is `textToInterval(s)`, which reads the
names of GAOL in `gaol` and those of the standard in `gaol_ieee1788`, as
`textToDecoratedInterval(s)` and `textToTotalInterval(s)` do.

`gaol` names the type and the functions of `gaol_core` one by one (GAOL v5):
the names GAOL 4 had in `gaol` that GAOL v5 still names there (the class
`interval`, the functions and the operators of intervals, the functions of doubles and the rounding
direction, `round_downward()`, `round_upward()`, `round_nearest()`,
`previous_float()`, `next_float()` and `is_finite()`, the version of the
library, `version_major`, `version_minor`, `version_micro` and `version`, and
the doubles around π and π/2, `pi_dn`, `pi_up`, `half_pi_dn` and
`half_pi_up`...), the functions on intervals GAOL v5 adds
(`exp2`, `log2`, `hypot`, `compoundm1`, `trunc`, `sinpi`, `erf`, `fma`, `cancel_minus`,
`round_ties_to_even`...), `restore_rounding()` and `exact_string()`. `rnd_keep()` (GAOL v5 adds it, and
had it in `gaol` in its 4.3 releases; GAOL 4 has none), `NaN_val`,
and the reader of strings, `parse_interval()` and
`parsing_names`, are in `gaol_core` only, as `gaol_core::rnd_keep(x)`.
`gaol_ieee1788` names the version as `gaol` does. The expressions, which GAOL 4
named in `gaol` too (`expression`, `expr_node`, its thirty nodes, `expr_eval`, `eval_stack`,
`evaluate_expr()`, the functions and the operators building an expression,
`prec_t` and `the_null_expr`), are in `gaol_core` only, as the headers that declare them
(`gaol/parser/gaol_expression.h` and the two that go with it) are not installed
(GAOL v5): a program reads a string with `textToInterval()`, and does not build
an expression. What GAOL's code uses for
itself is
in `gaol_core` only too, out of the way of the names of a program that opens
`gaol`: the functions saving and setting the rounding direction and the
flush-to-zero modes (`rounding_state`, `get_rounding()`, `set_rounding()`,
`round_upward_if_needed()` and `gaol_set_rounding_x86()`, which GAOL v5 had
in `gaol` in its 4.3 releases and GAOL 4 had not, `get_flush_modes()`...), the
functions computing the `pow` of `gaol` (below), and the internals GAOL 4 had
in `gaol` without its manual
documenting them (`gaol_signbit()`, `uintdouble`, `ullidouble`,
`Interval_struct`, `modulo_k_pi()`,
`round_upward_sse()` and the other `round_*_sse()`). A program calling one of them names it in `gaol_core`, as
`gaol_core::get_rounding()`.

The `pow` of `gaol` takes the integer power for an integer exponent, a negative
base included, and the pow of IEEE 1788-2015 for any other exponent, and is the
hull of the two over a box (see
[the powers in the two namespaces](#the-powers-in-the-two-namespaces)). In
`gaol_core`, the functions computing it are named apart from `pow`:
`gaol_pown_ll()` for every integer exponent, `gaol_pow_real()` and
`gaol_pow_hybrid()`, which are not in `gaol`. The headers of GAOL 5.0.0 to 5.0.2
declared `gaol_pown()` and `gaol_uipow()` too, for the `int` and the `unsigned`
exponents, which the library no longer has: a program compiled with those
headers is to be compiled again (GAOL v5).

## The powers in the two namespaces

The power is where `gaol` and `gaol_ieee1788` differ (GAOL v5). IEEE 1788-2015
has two powers (Table 9.1): pown(x, n), the integer power, for an integer n,
defined for every x, x^0 being 1 and 0^n having no value for n < 0; and
pow(x, y), the real power e^(y log x), for an interval y, defined for x > 0,
and for x = 0 when y > 0. GAOL 4 had a single `pow`, which took the power of
a negative base, and `gaol` keeps it: its `pow` is a hybrid of the two.

- In `gaol_ieee1788`, `pown(x, n)` is the integer power, for an n of any
  integer type (an n of a floating-point type does not compile, here as for
  `rootn(x, n)` and `pownRev(c, x, n)`, GAOL v5: `pown(x, 2.5)` was
  `pown(x, 2)`), and `pow(x, y)` the real power: only the part of x in
  [0, +∞] counts, whatever y, and `pow(x, p)` with a number p is
  `pow(x, [p])`, an integer p included, as the standard gives no other
  meaning to it.
- In `gaol`, `pow(x, y)` is the hull of the function h over x × y, h(x, y)
  being the integer power pown(x, n) where y is an integer n, and the real power
  of the standard elsewhere. An integer type n, a double p that is an integer,
  or a degenerate interval [n] holding an integer, beyond the ints too, takes
  the integer power. Any other exponent takes the real power of the standard on
  the part of x in [0, +∞], 1 where 0 is in x and in y (0^0, which pown gives
  and the standard does not), and, on the negative part of x, the integer
  powers x^n over the integers n of y, which is where the negative bases are:
  the powers at the corners of the least and the greatest even integer of y,
  and of its least and greatest odd one, the latter negated (GAOL v5, #400).
  There is no `pown` in `gaol`.

| | `gaol` | `gaol_ieee1788` |
|---|---|---|
| `pow([-4, -1], 2)`, `pow([-4, -1], [2])` | [1, 16] | ∅ (`pown([-4, -1], 2)` is [1, 16]) |
| `pow([-2, 3], 3)` | [−8, 27] | [0, 27] |
| `pow([0], [0])`, `pow([0], 0)` | [1] | ∅ (`pown([0], 0)` is [1]) |
| `pow([0], [0, 1])` | [0, 1] | [0] |
| `pow([-2, 2], -1)` | [−∞, +∞] | [0.5, +∞] |
| `pow([-2, -1], [1e10])` | [1, +∞] | ∅ |
| `pow([-1, 4], 0.5)` | [0, 2] | [0, 2] |
| `pow([0, 2], -2)` | [0.25, +∞] | [0.25, +∞] |
| `pow([-2, 2], [0.5, 3])` | [−8, 8] | [0, 8] |
| `pow([-2, -1], [0.5, 3])` | [−8, 4] | ∅ |
| `pow([-4, -1], [1.5, 2.5])` | [1, 16] | ∅ |
| `pow([-4, -1], [0.5])` | ∅ | ∅ |

The two agree on x ⊂ [0, +∞] and on every exponent that holds no integer
alone; they differ where x has a negative part and the exponent holds an
integer, and at 0^0. The `pow` of `gaol` is monotone for the inclusion of x and
of y (GAOL v5, #400: a degenerate integer exponent took the integer power and
any other the real power of the standard, so that `pow([-2, 2], [0.5, 3])`
was [0, 8], which does not hold `pow([-1], [3])`, [-1], and `pow([0], [0, 1])`
was [0], which does not hold `pow([0], [0])`, [1]); the `pow` of the standard
is too. Both give the tightest bounds, but for the integer power:
the real power from the `pow` of CORE-MATH at the corners of the box, the
integer power from exact products within the ints (one double beyond the
tightest where the power is within twice the bound of their error of a double,
never for x^2) and from the `pow` of CORE-MATH beyond them, the tightest where
n is a double and within three doubles of it otherwise, beyond 2^53 (see
[Accuracy of the operations](accuracy.md)). A degenerate integer exponent of
`gaol_ieee1788::pow` takes the integer power too, with its bounds:
`pow([0x1.fffffffffffffp+1], [7])` has its lower bound one double below the
tightest. Beyond 2^53 every double is an even integer and the odd integers lie
between doubles: a degenerate exponent [d] there has no odd integer, and an
interval of such doubles has them all, which the hull encloses.

The exponent 2 is the square of the intervals: `pow(x, 2)`, `pow(x, [2])`,
`gaol_ieee1788::pown(x, 2)` and, on the part of x in [0, +∞],
`gaol_ieee1788::pow(x, [2])` are `sqr(x)` itself (GAOL v5), with its bounds
and the sign of its zero bounds, where the integer power made its square from
exact products, the same bounds in a longer time and, for some intervals
holding 0, a zero bound of the other sign (see
[Accuracy of the operations](accuracy.md)). The exception flags it raises are
`sqr(x)`'s too. For the empty set, `pow(x, 2)`, `pow(x, 2u)`, `pow(x, 2LL)`,
`pow(x, 2.0)`, `pow(x, [2])`, `gaol_ieee1788::pown(x, 2)` and
`gaol_ieee1788::pow(x, [2])` return as `sqr` does, before any check, and leave
the rounding direction as the program had it, and the modes that flush the
subnormal numbers to zero as it had them too (GAOL v5); so do the real and
interval forms of `pow` for any exponent, an empty exponent included, and the
integer powers whose exponent is beyond the ints, as an `unsigned` or a
`long long` may be. Those whose exponent is within the ints, other than 2, check
the direction and the modes first, as the operations that set the direction do, and
leave the direction upward and the modes cleared, or both as the program had
them with `GAOL_PRESERVE_ROUNDING`: a program does not count on the direction
after an operation that computes no bound (see
[The rounding direction](#the-rounding-direction)).

The rest of GAOL follows the same split:

- `textToInterval`: `gaol::textToInterval("pow([-4,-1],2)")` is [1, 16], and
  `gaol_ieee1788::textToInterval` reads `pow` as the real power, the empty set
  there, and `pown([-4,-1],2)` as the integer power, a name `gaol` does not
  read; `textToDecoratedInterval` of each namespace reads the same names;
- the reverse functions: `powRev1` and `powRev2` reverse the real power of the
  standard, which has no negative base; `pow_rel` and `pow_exponent_rel` of
  `gaol` reverse its `pow`, the hull of the integer power and of the real power
  (GAOL v5, #400: they reversed the real power of the standard, and lost the
  solutions of `gaol::pow` with a negative base); and `nth_root_rel`
  (`pownRev`) reverses the integer power, for every integer exponent (GAOL v5:
  it took n ≥ 1 only).

A program written for GAOL 4, or for IBEX and Codac, whose intervals take
GAOL's `pow`, opens `gaol`; a program that wants the results of the standard,
or compares GAOL with other libraries of IEEE 1788-2015 (as
[doc/compare](compare/README.md) does), opens `gaol_ieee1788`.

## The names of IEEE 1788-2015

GAOL names its operations its own way: the reverse function `coshRev(c, x)` of
the standard is `acosh_rel(c, x)`, `mulRev(b, c, x)` is `div_rel(c, b, x)`,
with its arguments in another order, and `roundTiesToEven(x)` is
`round_ties_to_even(x)`. The namespace `gaol_ieee1788`, which `gaol/gaol.h`
brings along, gives each operation of the standard that GAOL provides the name
and the argument order the standard gives it. It is not in `gaol`, and it holds
the type `interval` as well, so that one line lets a program use GAOL under the
names of the standard:

```cpp
#include <gaol/gaol.h>
using namespace gaol_ieee1788;

interval x = numsToInterval(1, 2);
interval y = mulRev(numsToInterval(2, 2), x);   // x / 2
interval z = sinPi(x) + rootn(y, 3);
bool b = strictLess(x, entire());
```

The functions of GAOL that already have the name and the meaning the standard
gives them (`sin`, `exp`, `sqrt`, `min`...) are the same functions in
`gaol_ieee1788`. Where the standard and GAOL differ, these names follow the
standard:

- `pow(x, y)` is the pow of Table 9.1, and `pown(x, n)` the integer power
  (see [the powers in the two namespaces](#the-powers-in-the-two-namespaces)):
  `pow([-4, -1], [2])` is [1, 16] in `gaol` and the empty set in
  `gaol_ieee1788`. An integer exponent beyond the ints gives the pow of
  CORE-MATH at the bounds of x, `pow([2, 3], [1e10])` being [DBL_MAX, +∞], as
  the `pow` of `gaol` gives on the whole of x (GAOL v5: [−∞, +∞]).
  A double does not convert to an interval, its constructor from a double
  being explicit: `gaol::sin(0.5)` does not compile, and is written
  `gaol::sin(interval(0.5))`;
- `inf` and `sup` of the empty set are +∞ and −∞, where GAOL's bounds are NaN;
- `isMember(m, x)` is false for an infinite m;
- `mulRevToPair(b, c)`, the two-output division of 10.5.5, returns the pair
  (u, v) of the closures of the parts of {x : b'x = c'}: (∅, ∅), (u, ∅), or
  two parts on either side of 0, u before v, where 0 is strictly inside b and
  not in c; the hull of u and v is `mulRev(b, c)` (GAOL v5);
- `textToInterval` reads the names of the functions of the standard, those of
  Tables 9.1 and 10.5 that GAOL provides (`pown([2,5],5)`, `rootn(x,3)`,
  `sinPi(x)`, `logp1(x)`...) and `cancelMinus`, `cancelPlus`, `intersection`
  and `convexHull` (10.5.6, 10.5.7), `pow` being the pow of Table 9.1, and
  returns the empty set for a string that is no interval, a name of GAOL alone
  (`nth_root`, `cbrt`, `log1p`, `erf`, `hull`...), a wrong call (`pown([2,5],2.5)`) and a
  string holding a NUL character included, with or without exceptions, and
  signals `UndefinedOperation` then (GAOL v5, see [The exceptions of IEEE
  1788-2015](#the-exceptions-of-ieee-1788-2015)); it
  lets `std::bad_alloc` through. `gaol::textToInterval`, which
  replaces the constructor `interval(const char*)` of GAOL 4, reads the names
  of GAOL and throws: as for `pow`, a program calls the one of the namespace
  it opens.
  A null pointer (`textToInterval(nullptr)`, `textToInterval(std::getenv("X"))`
  of a variable that is not set, or `exactToInterval(nullptr)`) is no string,
  and the standard says nothing about it: `gaol::textToInterval` and
  `gaol_ieee1788::textToInterval` and `exactToInterval` all throw
  `std::invalid_argument` for it, after the signal of `UndefinedOperation`
  (GAOL v5; without exceptions, they print a message and abort). They took only a `const std::string&`, which the call
  builds from the pointer first, and the standard leaves that undefined:
  libstdc++ throws `std::logic_error`. They have overloads of a C string now,
  which take the null pointer before; `&gaol_ieee1788::textToInterval` needs
  a cast or a typed pointer as `&gaol::textToInterval` always did.

`erf` and `erfc`, the error function and its complement, which the standard
does not name, are not in `gaol_ieee1788` (GAOL v5): a call `erf(x)` on an
interval finds them all the same in `gaol_core`, by argument-dependent lookup,
and `erf(0.5)` remains the `erf` of C.

`overlap(a, b)` (10.6.4) is the interval overlapping function of the standard
(GAOL v5): it returns an `overlapping_state`, one of the 16 states of Table
10.7 under the names of the table, `bothEmpty`, `firstEmpty`, `secondEmpty`,
`before`, `meets`, `overlaps`, `starts`, `containedBy`, `finishes`, `equals`,
`finishedBy`, `contains`, `startedBy`, `overlappedBy`, `metBy` and `after`,
numbered from 0 to 15 in that order, which is the order of the 16 bits of the
note of the standard, where `bothEmpty` is the leftmost one: the state `s` is
the pattern `0x8000u >> static_cast<unsigned>(s)` (an `overlapping_state` is
an `enum class`, which does not convert by itself), and `disjoint(a, b)` is true
when the pattern of `overlap(a, b)` meets the mask `0xF001` of the note
(`disjointMask` there; GAOL has no name for it). The type,
`gaol::overlapping_state`, and the member `a.overlap(b)` are in `gaol` too,
which has no other name for it. `operator<<` writes a state by its name in the
table (`meets`, `containedBy`...), as a string, whatever the locale. The state
is told from the order of the bounds, compared as the integers of their bits,
so that `-0` and `+0` are the same bound and `overlap()` raises no exception
for an empty operand. A point interval on a bound of the other one is
`starts`, `finishes`, `finishedBy` or `startedBy` (`equals` for the same
point), never `meets` nor `metBy`:
`overlap(numsToInterval(2.0, 2.0), numsToInterval(1.0, 2.0))` is `finishes`.

A name of the program's own that one of the standard shadows, a constant `inf`
for instance, is to be qualified: `gaol_ieee1788::inf(x)`. So is `less(x, y)`
next to `using namespace std;`, where it is ambiguous with the class template
`std::less`. The decorated intervals have the names of the standard too (see
[The decorated intervals of IEEE 1788-2015](#the-decorated-intervals-of-ieee-1788-2015));
`gaol/gaol_ieee1788.h` lists the operations of the standard GAOL does not
provide. The exceptions of the standard are signalled to a handler: see [The
exceptions of IEEE 1788-2015](#the-exceptions-of-ieee-1788-2015).

### The names of the reverse functions

`gaol_ieee1788` names the reverse functions (GAOL v5), all but `pow_rel` and
`pow_exponent_rel`, which reverse a `pow` it does not have. Those of Table 10.1
of the standard are `sqrRev`, `absRev`, `pownRev`, `sinRev`, `cosRev`, `tanRev`,
`coshRev`, `mulRev`, `powRev1`, `powRev2`, `atan2Rev1` and `atan2Rev2`, and
`sinhRev` and `tanhRev` are named after `coshRev`. The standard has none for the
other functions: theirs are named in its style, `fRev` reversing f. They take
the other arguments of f, then c, where f must lie, then the argument that is
contracted, [−∞, +∞] when left out, and take bare, decorated or [total
intervals](#total-intervals-iota-gaol-v5).

| `gaol_ieee1788` | The x (or y) kept | `gaol` |
|---|---|---|
| `sqrtRev(c, x)`, `rSqrtRev`, `recipRev` | sqrt(x), rSqrt(x), 1/x in c | `sqr_rel`, `rsqrt_rel`, `inverse_rel` |
| `expRev(c, x)`, `exp2Rev`, `exp10Rev`, `expm1Rev`, `exp2m1Rev`, `exp10m1Rev` | exp(x)... in c | `log_rel`, `log2_rel`, `log10_rel`, `log1p_rel`, `log2p1_rel`, `log10p1_rel` |
| `logRev(c, x)`, `log2Rev`, `log10Rev`, `logp1Rev`, `log2p1Rev`, `log10p1Rev` | log(x)... in c | `exp_rel`, `exp2_rel`, `exp10_rel`, `expm1_rel`, `exp2m1_rel`, `exp10m1_rel` |
| `asinRev(c, x)`, `acosRev`, `atanRev`, `asinhRev`, `acoshRev`, `atanhRev` | asin(x)... in c | `sin_rel`, `cos_rel`, `tan_rel`, `sinh_rel`, `cosh_rel`, `tanh_rel` |
| `sinPiRev(c, x)`, `cosPiRev`, `tanPiRev`, `asinPiRev`, `acosPiRev`, `atanPiRev` | sinPi(x)... in c | `asinpi_rel`, `acospi_rel`, `atanpi_rel`, `sinpi_rel`, `cospi_rel`, `tanpi_rel` |
| `signRev(c, x)`, `ceilRev`, `floorRev`, `truncRev`, `roundTiesToEvenRev`, `roundTiesToAwayRev`, `erfRev`, `erfcRev` | sign(x)... in c | `sign_rel`, `ceil_rel`, `floor_rel`, `trunc_rel`, `round_ties_to_even_rel`, `round_ties_to_away_rel`, `erf_rel`, `erfc_rel` |
| `rootnRev(c, x, q)` | rootn(x, q) in c | `pown_rel(c, q, x)` |
| `addRev(b, c, x)`, `subRev1(b, c, x)`, `divRev1(b, c, x)` | x + b, x − b, x / b in c | `add_rel(c, b, x)`, `sub_rel_x(c, b, x)`, `div_rel_x(c, b, x)` |
| `subRev2(a, c, x)`, `divRev2(a, c, x)` | a − x, a / x in c | `sub_rel_y(c, a, x)`, `div_rel_y(c, a, x)` |
| `maxRev(b, c, x)`, `minRev(b, c, x)`, `hypotRev(b, c, x)` | max, min, hypot of x and b in c | `max_rel(c, b, x)`, `min_rel`, `hypot_rel` |
| `atan2PiRev1(x, c, y)`, `atan2PiRev2(y, c, x)` | atan2Pi(y, x) in c | `atan2pi_rel_y(c, x, y)`, `atan2pi_rel_x(c, y, x)` |
| `compoundm1Rev1(b, c, x)`, `compoundm1Rev2(a, c, x)` | compoundm1(x, b), compoundm1(a, x) in c | `compoundm1_rel(c, b, x)`, `compoundm1_exponent_rel(c, a, x)` |
| `fmaRev1(b, d, c, x)`, `fmaRev2(a, d, c, x)`, `fmaRev3(a, b, c, x)` | x·b + d, a·x + d, a·b + x in c | `fma_rel(c, b, d, x)`, `fma_rel(c, a, d, x)`, `fma_addend_rel(c, a, b, x)` |

The `pow` of `gaol`, which takes negative bases with integer exponents, is not
the `pow` of the standard, whose reverses are `powRev1` and `powRev2`: its own,
`pow_rel` and `pow_exponent_rel`, are in `gaol` alone.
`rootnRev` and `pown_rel` refuse a floating-point order, as `nth_root_rel`
does.

### The reverse functions of atan2

`atan2_rel_y(c, x, y)` and `atan2_rel_x(c, y, x)` (GAOL v5), `atan2Rev1(x, c,
y)` and `atan2Rev2(y, c, x)` in `gaol_ieee1788`, are the hulls of the
ordinates and of the abscissas of the points of the box x × y whose angle
`atan2(y, x)` is in c, the point (0, 0), which has no angle, left out. As in
`div_rel(c, b, x)`, the interval contracted comes last and the other argument
of `atan2` before it, so that the constraint θ = atan2(y, x) contracts its
three variables with

```cpp
theta &= atan2(y, x);
y = atan2_rel_y(theta, x, y);
x = atan2_rel_x(theta, y, x);
```

The angles are those of `atan2`, in (−π, π]: the half-line y = 0, x < 0 has
the angle π, not −π, and a c holding −π but not π leaves it out
(`atan2_rel_x([-4, -3], [0], [-2, 2])` is empty), while the angles of c
beyond π are no angle of any point (`atan2_rel_y([3, 4], [-1], [-1, 1])` is
[0, −tan(3)], about [0, 0.1425], the points of angles 3 to π only). A
program whose angles go around past π gives the two sides of the jump apart,
[3, π] and [−π, 4 − 2π] for [3, 4], and takes the hull of the two results.

## Coming from another library

The names of interval libraries differ, and the same symbol can mean another
relation. This table gives, for what an algorithm uses, GAOL v5's name, the one
of `gaol_ieee1788`, and those of IBEX and Codac, which share them, of C-XSC and
of Boost.Interval. A dash means that the sources read have no function of the
kind, not that the algorithm cannot be written.

| | GAOL v5 | `gaol_ieee1788` | IBEX, Codac | C-XSC | Boost.Interval |
|---|---|---|---|---|---|
| Lower bound | `x.left()` | `inf(x)` | `x.lb()` | `Inf(x)` | `lower(x)` |
| Upper bound | `x.right()` | `sup(x)` | `x.ub()` | `Sup(x)` | `upper(x)` |
| Midpoint, a double | `x.midpoint()` | `mid(x)` | `x.mid()` | `mid(x)` | `median(x)` |
| Midpoint, an interval | `x.mid()` | — | — | — | — |
| Width | `x.width()`, rounded upward; `x.width_enclosure()` | `wid(x)` | `x.diam()` | `diam(x)` | `width(x)` |
| Radius | `x.rad()` | `rad(x)` | `x.rad()` | — | — |
| Smallest, greatest absolute value | `x.mig()`, `x.mag()` | `mig(x)`, `mag(x)` | `x.mig()`, `x.mag()` | `AbsMin(x)`, `AbsMax(x)` | `norm(x)`, the greatest only |
| Hull, intersection | `x \| y`, `x & y`; `hull(x, y)`, `intersect(x, y)` | `convexHull(x, y)`, `intersection(x, y)` | `x \| y`, `x & y` | `x \| y`, `x & y` | `hull(x, y)`, `intersect(x, y)` |
| Is empty | `x.is_empty()` | `isEmpty(x)` | `x.is_empty()` | `IsEmpty(x)` | `empty(x)` |
| Subset | `x.set_leq(y)` | `subset(x, y)` | `x.is_subset(y)` | `x <= y` | `subset(x, y)` |
| Interior | `x.set_le(y)`; `y.set_strictly_contains(x)` | `interior(x, y)` | `x.is_interior_subset(y)` | `x < y`, `in(x, y)` | — |
| Contains a number | `x.set_contains(d)` | `isMember(d, x)` | `x.contains(d)` | `d <= x`, `in(d, x)` | `in(d, x)` |
| Disjoint | `x.set_disjoint(y)` | `disjoint(x, y)` | `x.is_disjoint(y)` | `Disjoint(x, y)` | `!overlap(x, y)` |
| Equal | `x == y`, `x.set_eq(y)` | `equal(x, y)` | `x == y` | `x == y` | `equal(x, y)` |
| Inflate by r | `x.inflate(r)` | — | `x.inflate(r)` | `Blow(x, eps)`, relative to the width | `widen(x, r)` |
| Bisect | `x.bisect(ratio)` | — | `x.bisect(ratio)`, ratio 0.5 (IBEX) or 0.49 (Codac) | — | `bisect(x)`, at the median only |
| Two-piece division | two `div_rel`; `mulRevToPair(b, c)` | `mulRevToPair(b, c)` | `div2` (IBEX only) | — | — |

`overlap(x, y)` of Boost.Interval is a boolean, true when x and y have a
point in common: `!x.set_disjoint(y)` in GAOL v5. The `overlap` of GAOL v5
(`x.overlap(y)`, `gaol_ieee1788::overlap(x, y)`) is the function of IEEE
1788-2015 and returns an `overlapping_state`, which does not convert to
`bool`: a Boost program that tests `overlap(x, y)` does not compile with it.

What the symbols `<`, `<=` and `==` mean is where code ported from another
library compiles and changes meaning:

| | `x < y` | `x <= y` | `x == y` |
|---|---|---|---|
| GAOL v5 | every point of x is below every point of y (`strictPrecedes`) | every point of x is at most every point of y (`precedes`) | the same bounds, the empty set equal to itself (`equal`; `x.set_eq(y)`) |
| IBEX | not defined | not defined | the same bounds, the empty set equal to itself |
| Codac | a `BoolInterval`: true, false, unknown, or empty if an operand is | not defined | the same bounds, as IBEX |
| C-XSC | x in the interior of y | x is a subset of y; `r <= x`: the number r is in x | the same bounds |
| PROFIL/BIAS | x in the interior of y | x is a subset of y; `r <= x`: r is in x | the same bounds |
| Boost.Interval | true if every point of x is below every point of y, false if none is, else it throws `comparison_error` | true if every point of x is at most every point of y, false if none is, else it throws | true if x and y are the same point, false if they are disjoint, else it throws |

So `0.0 <= f` is "0 is in f" in C-XSC and PROFIL/BIAS, and in GAOL v5 the
certainly relation "0 is at most every point of f": a program ported from them
compiles and no longer tests what it did (`f.set_contains(0.0)` does). A
Boost.Interval program that catches `comparison_error` to detect an uncertain
comparison never sees it with GAOL v5, whose `x < y` is false for overlapping
intervals, and the empty set, which Boost refuses, passes every certainly
relation (see
[Relations, sorting and containers](#relations-sorting-and-containers)).
The names are those of IBEX 2.9.1 (`ibex_Interval.h`), Codac 2
(`codac2_Interval.h`), C-XSC 2.5.4 (`interval.hpp`, `interval.inl`),
PROFIL/BIAS 2.0.8 (`Interval.h`) and Boost 1.92.0 (`boost/numeric/interval/`),
read in their sources.

## Relations, sorting and containers

The symbols `<`, `<=`, `>` and `>=` of intervals are the certainly relations
of IEEE 1788-2015: `x < y`, `strictPrecedes`, is true when every point of x is
below every point of y, and `x <= y`, `precedes`, when every point of x is at
most every point of y. They do not tell which of two intervals is the greater:
`[1, 3] < [2, 4]` and `[1, 3] >= [2, 4]` are both false, and false is not the
opposite. `==` and `!=` are the equality of two sets and its negation
(`set_eq()` compares the bounds, `set_disjoint()` and `less()` are the other
relations of the standard), and the empty set, which has no point to contradict
a certainly relation, is less than every interval, and greater, itself
included: `e < e` is true. A double is compared as `interval(d)`, which is the
empty set for an infinite d or a NaN (as in IBEX), so that all four relations
with one are true for every x: `x > +oo`, `x >= +oo`, `x < -oo` and `x <= NaN`
are, `[1, 2] > +oo` among them, and so is `x < +oo`.

**None of them is a strict weak ordering, so intervals are not given to the
algorithms and the containers of the standard library that compare with `<`**
(`std::sort`, `std::set`, `std::map`, `std::priority_queue`, `std::max`,
`std::min`, `std::clamp`...). Two overlapping intervals are equivalent for `<`,
a relation that is not transitive, and the empty set is less than itself, so
that their behavior is undefined, and differs with the implementation of the
library. A `std::set<interval>` that holds [1, 2] drops [1, 3] (two of the
three intervals [1, 2], [1, 3] and [5, 6] stay), `std::sort` of a vector that
holds an empty interval can read past the end of the vector (AddressSanitizer
stops the program with libstdc++ for 17 intervals or more, at some positions of
the empty one), and `std::max([1, 3], [2, 4])` is [1, 3], its first argument,
where `gaol::max` gives [2, 4].

`gaol::lexicographic_less` (GAOL v5, also `gaol_core::lexicographic_less`; a
program that opens `gaol_ieee1788` writes the name in full) is the comparator
to give them: a strict total order that puts the empty set first and the other
intervals by their left bound, then by their right bound, -0.0 and +0.0 being
the same bound. Two intervals with the same bounds, or two empty sets, are not
less than each other, as a container needs. Specializing `std::less` for
intervals is left to the program (issue #70), so the comparator is given
explicitly:

```cpp
#include <algorithm>
#include <iostream>
#include <set>
#include <vector>
#include <gaol/gaol.h>
using namespace gaol;

int main()
{
  const interval boxes[] = { interval(1, 2), interval(0, 5), interval::emptyset(), interval(1, 3) };
  std::set<interval, lexicographic_less> s(boxes, boxes + 4);   // 4 intervals, none dropped
  std::vector<interval> v(boxes, boxes + 4);
  std::sort(v.begin(), v.end(), lexicographic_less());
  for (const interval& x : v) {
    std::cout << x << ' ';           // [empty] [0, 5] [1, 2] [1, 3]
  }
  std::cout << s.size() << std::endl; // 4
  gaol::cleanup();
  return 0;
}
```

`gaol::max(x, y)` and `gaol::min(x, y)` are the maximum and the minimum of the
standard: the set of the greater (or the lesser) of a point of x and a point of
y, and not the greater (or the lesser) of the two arguments. An algorithm
that needs to know which of two boxes to process first, as a best-first search,
orders them by a number of its own, the lower bound of an enclosure for
instance, as `examples/06_global_optimization.cpp` does.

An interval is trivially copyable (`std::is_trivially_copyable<interval>`, GAOL
v5): a container may copy intervals as bytes, and a function passes and returns
one in registers rather than through memory, `xmm0` with the System V ABI of
x86-64 and `v0` on 64-bit ARM (Linux, macOS), two floating-point registers for
the FPU intervals (Windows and 32-bit x86 pass and return it through memory
either way; a program compiled with the headers of an earlier GAOL is to be
compiled again, see `doc/building.md`). The copy constructor that GAOL wrote out kept the class from
being so until then, with the same copy: `max(x, y)` took 2.05 ns rather than
2.39 and `pow(x, 2)` 2.28 rather than 2.78 (GCC 15, an Intel i7-1185G7).

`x = {}`, as in a container that resets one of its elements, assigns the entire
set, the value of `interval x = {}` (GAOL v5); GAOL 5.2.0 assigned [0, 0],
`{}` being converted to a double. The compound assignments (`x *= {}`,
`x &= {}`...) do not compile (GAOL v5): `{}` was the number 0 there.

## Tools of interval algorithms

GAOL v5 provides the operations that interval algorithms otherwise write for
themselves:

- `x.width_enclosure()`: the interval `interval(r) - interval(l)` enclosing the
  exact width r − l of x = [l, r], whose upper bound is `width()`, the width
  rounded upward; [MAX, +∞] for an unbounded x, as `textToInterval()` reads
  `inf`, and the empty set for the empty set.
- `x.inflate(r)`: x widened by the absolute radius r, `x + interval(-r, r)`,
  each bound rounded outward; r = +∞ gives the whole line, and r < 0 or a NaN
  r the empty set.
- `interval::centered_form(m, r)`: the interval of midpoint m and radius r,
  `interval(m) + interval(-r, r)`, which encloses [m − r, m + r], where
  `interval(m - r, m + r)` does not: both bounds are then computed in the
  upward rounding of GAOL, the lower one above m − r where it is inexact. An
  infinite m gives the empty set, as `interval(m)` does. `gaol_ieee1788` has it
  as the function `centeredForm(m, r)`, which the standard does not name
  (GAOL v5).
- `x.bisect(ratio)`: the pair of the parts of x on either side of a cut point
  at the given ratio of its width, 0 < ratio < 1, which share the cut point and
  cover x; `bisect(0.5)` cuts where `split()` does, at `midpoint()`, and so does
  every ratio for a half-line or the whole line. A ratio outside (0, 1), or
  NaN, throws `std::domain_error`. `x.is_bisectable()` tells whether a
  double lies strictly between the bounds, both parts being then smaller than
  x: not for two consecutive doubles, nor for [MAX, +∞]. `bisect(ratio)` of
  finite bounds raises no overflow exception, whatever their magnitude.
- `hull(x, y)` and `intersect(x, y)`: `x | y` and `x & y` as functions, in
  `gaol` as in `gaol_core`.

```cpp
#include <iostream>
#include <gaol/gaol.h>
using namespace gaol;

int main()
{
  const interval x = textToInterval("0.1");  // encloses 0.1
  const interval y = interval::centered_form(1.0, 1e-20);
  // y encloses [1 - 1e-20, 1 + 1e-20]
  const std::pair<interval, interval> parts = interval(0.0, 1.0).bisect(0.25);
  std::cout << x.width_enclosure() << ' ' << y << ' ' << parts.first << ' '
            << parts.second << ' ' << hull(x, y) << std::endl;
  gaol::cleanup();
  return 0;
}
```

### The reverse functions of pow (GAOL v5)

`pow_rel(K, J, I)` is the hull of the x of I with an h(x, y) in K for a y of J,
and `pow_exponent_rel(K, H, I)` the hull of the y of I with an h(x, y) in K for
an x of H, h being the function that `gaol::pow` takes the hull of: the integer
power for an integer y, the real power of the standard elsewhere. They contract
the base and the exponent of z = x^y, as `div_rel(K, J, I)` contracts a factor
of z = x·y, with their arguments in the same order.

`powRev1(b, c, x)` and `powRev2(a, c, x)` of IEEE 1788-2015 (Table 10.1) are
`gaol_core::pow_standard_rel(c, b, x)` and `gaol_core::pow_standard_exponent_rel(c, a, x)`,
x being [−∞, +∞] when left out. They reverse the pow of the standard, that of
`gaol_ieee1788::pow`: x^y is e^(y log x) for x > 0, 0 for x = 0 and y > 0, and
has no value elsewhere, so that no x < 0 is a solution, and
`powRev1([2], [1, 4], [-3, 3])` is [1, 2]. `pow_rel` and `pow_exponent_rel` add
to them the solutions of `gaol::pow` that the standard has not (GAOL v5, #400:
they were `powRev1` and `powRev2`, and lost these solutions of the `pow` of
`gaol`, so that a contractor that computed `pow` and then its reverse lost
solutions of y = pow(x, e)): the negative bases with an integer exponent, where
x^n is in K, and 0^0 = 1, so that `pow_rel([1, 4], [2], [-3, 3])` is [-2, 2],
`pow_rel([-1], [0.5, 3], [-2, 2])` is [-1] (x = -1, y = 3),
`pow_exponent_rel([-1], [-2, 2], [0.5, 3])` is [1, 3], and
`pow_rel([1], [0, 1], [0])` is [0].

The negative part needs no loop over the integers. With T = −(I ∩ [−∞, 0]),
pown(−t, n) = (−1)^n t^n, so that x^n is in K exactly when t^n is in K for an
even n, and in −K for an odd one, cut to [0, +∞]. For each parity and each side
of 0 (n ≥ 1 and n ≤ −1), the exponents y that have a solution t of T form an
interval, since they satisfy two conditions that are monotone in y, and
`pow_standard_exponent_rel` bounds it; its extreme integers of the parity are
the first and the last exponents with a solution (an integer that the rounding
of the interval let in with no solution, within a double of its end, is moved
by 2 to the inside), and the solutions of the interval between them, from
`pow_standard_rel`, have the bounds of those of the two extreme integers, the
bounds of the solutions being monotone in y. The exponent 0 comes apart: x^0 is
1 for every x < 0 when 1 is in K. The integers of the exponent are not replaced
by the whole interval J: `pow_rel([4], [2, 4], [-1.9, -1.5])` is empty, no
integer n of [2, 4] giving x^n = 4 on this base, where `-powRev1([2, 4], [4],
[1.5, 1.9])` would keep all of [-1.9, -1.5].

The `pow` of `gaol` takes the integer power for a degenerate integer exponent
[n], whose reverse is also `nth_root_rel(K, n, I)`: `pow_rel(K, [n], I)` is
within it, the bounds of `nth_root_rel` being the root and then its inverse,
which for n < 0 may be a double wider than those of `pow_rel(K, [n], I)` on a
positive base: `nth_root_rel([0.5], -3, [1, 3])` ends at `0x1.428a2f98d728cp+0`
and `pow_rel([0.5], [-3], [1, 3])` at `0x1.428a2f98d728bp+0`, which is above
2^(1/3).

`nth_root_rel(K, n, I)` and `pownRev(c, x, n)` take every integer n (they took
n ≥ 1 only, and `pownRev` threw `std::domain_error` for the others). x^0 is 1
for every x, 0 included, so that `nth_root_rel([-1, 5], 0, I)` is I and
`nth_root_rel([2, 3], 0, I)` is empty. For n < 0, x^n is 1/x^|n|, which 0 has
not: `nth_root_rel([1, 8], -3, interval::universe())` is [0.5, 1]. K is cut at 0
and each part gives its roots, as the hull of the roots of the whole of K joins
them across the gap: `nth_root_rel([-1, 2], -3, [-0.5, 0.5])` is empty, where
the roots of [-1, 2], the whole line, would keep all of [-0.5, 0.5]. The roots
reach 0 where K is unbounded, 0 being a limit there and no solution:
`nth_root_rel([1, +oo], -2, [0])` is empty, and `nth_root_rel([1, +oo], -2,
[0, 3])` is [0, 1]. The bounds are those of `nth_root(K, n)`, the root and then
its inverse: up to 4 doubles beyond the tightest ones for n < 0 (see
[Accuracy of the operations](accuracy.md)). An exponent of type `double` or
`float` is refused at compile time, as the ambiguous `nth_root(x, 2.0)` is: it
was converted to an `unsigned int`, which cut 2.5 to 2.

```cpp
#include <iostream>
#include <gaol/gaol.h>
using namespace gaol;

int main()
{
  interval x(0, 10), y(2, 3), z(4, 9);
  x = pow_rel(z, y, x);             // the x of x with x^y in z for a y of y
  y = pow_exponent_rel(z, x, y);    // the y of y with x^y in z for an x of x
  std::cout << x << ' ' << y << std::endl;   // [1.587401051968199, 3] [2, 3]
  std::cout << pow_exponent_rel(interval(3), interval(2, 4), interval::universe())
            << std::endl;           // [0.792481250360578, 1.584962500721157]
  gaol::cleanup();
  return 0;
}
```

The bounds are the tightest ones: the ends of the solutions, c^(1/y) and
log(c)/log(x) for bounds c, x and y of the arguments, are bounded by the
largest and the smallest doubles d whose powers d^y, or x^d, CORE-MATH's pow
proves to be on either side of c. A bound of I where the solutions start
between it and the next double is kept, rather than left out, when its power
is within one double of c, which only knowing whether that power is a double
would settle: `pow_rel([1 + 2^-52], [0.5], [0, 1 + 2^-51])` is
[1 + 2^-51], where (1 + 2^-52)^2 is 1 + 2^-51 + 2^-104 and no x of [0, 1 +
2^-51] is a solution. That is the tightest result for I widened by one double,
within the accuracy the standard recommends (see
[Accuracy of the operations](accuracy.md)).

## The reverse functions of max, min, sign and floor

`max_rel(z, y, x)`, `min_rel(z, y, x)`, `sign_rel(z, x)` and `floor_rel(z, x)`
contract x under the constraints z = max(x, y), z = min(x, y), z = sign(x) and
z = floor(x) (GAOL v5). Each returns the hull of the x of `x` that the function
sends into `z`, with some y of `y` for max and min: the reverse functions
IEEE 1788-2015 defines for every function (10.5.4), with the arguments in the
order of GAOL's relational functions (`div_rel(c, b, x)`, `sqrt_rel(c, x)`...),
the result first and the operand contracted last. max and min being
symmetric, `max_rel(z, x, y)` contracts y, and `max(x, y) & z` contracts z.

```cpp
#include <gaol/gaol.h>
using namespace gaol;

interval x(-5.0, 5.0), z(1.0, 2.0);
interval a = max_rel(z, interval(0.0, 1.0), x);   // [-5, 2]: y meets z
interval b = max_rel(z, interval(-1.0, 0.0), x);  // [1, 2]: y below z
interval c = max_rel(z, interval(3.0, 4.0), x);   // empty: y above z
interval s = sign_rel(interval(-1.0), x);         // [-5, 0]
interval f = floor_rel(interval(0.0, 2.0), x);    // [0, 3]
```

Each result is the tightest enclosure of its set, whose bounds are those of x
and z, 0 and integers. Two of these sets are open at an end, which the
tightest closed enclosure takes all the same: the negative x of `sign_rel` go
up to 0, whose sign is 0, so that `sign_rel([-1], [-5, 5])` is [-5, 0] and
`sign_rel([-1], [0, 5])` is empty; and the x whose floor is in z make
[ceil(inf z), floor(sup z) + 1), so that `floor_rel([0], [0.5, 2])` is
[0.5, 1] and `floor_rel([0], [1, 2])` is empty. Beyond 2^53, where every
double is an integer, floor(sup z) + 1 is no double, and the upper bound is
the double above it: `floor_rel([2^53], x)` ends at 2^53 + 2 where x goes on
to it, and `floor_rel([DBL_MAX], x)` at +oo. A z that holds no value of the
function gives the empty set: `sign_rel([0.5, 0.7], x)` and
`floor_rel([0.5, 0.7], x)`. IEEE 1788-2015 names and requires only the reverse
functions of its Table 10.1, which these four are not in: `gaol_ieee1788`
names them `maxRev`, `minRev`, `signRev` and `floorRev`, with the arguments of
`mulRev` (see [The names of the reverse
functions](#the-names-of-the-reverse-functions)).

## Integers

An integer given to GAOL is taken as the integer it is (GAOL v5):
`interval(n)` is the tightest interval containing n, [n, n] where n is a
double, as every `int` is, and the two doubles around it otherwise.
`interval(9007199254740993LL)`, 2^53 + 1, is [2^53, 2^53 + 2], where its
conversion to a double gave [2^53, 2^53] or [2^53 + 2, 2^53 + 2], according
to the rounding direction, neither of which contains it, and
`interval(ULLONG_MAX)` contains 2^64 − 1. So do `interval(a, b)` with an
integer bound, which is empty for a > b compared as numbers
(`interval(9007199254740993LL, 9007199254740992LL)` is empty, though both lie
between the same two doubles), the assignment `x = n` and `x |= n`, the
arithmetic operators (`x + n`, `n * x`, `x += n`...), `set_contains(n)`,
and `numsToInterval()` and `isMember()` in `gaol_ieee1788`;
`x &= n` is `interval(n)` where x contains n, and the empty set otherwise. The
relations and `set_strictly_contains(n)` compare n as the integer it is:
`interval(9007199254740992.0) < 9007199254740993LL`, [2^53] < 2^53 + 1, is
true, though no double lies between them. Every integer type is taken so,
`bool` aside, whatever the rounding direction (an unscoped enumeration, and
`__int128` outside the GNU modes of GCC and Clang with libstdc++, still convert to a
double). An integer that is a double gives the result the
double gives, and for the types of 53 bits or less (`int`, `short`, `char`...)
the same code. `interval(n)` is explicit, as its constructor from a double.

A `long double` is taken as the number it is too (GAOL v5), by all of the above
and by `pow(x, l)` of `gaol_ieee1788`: `interval(l)` is [l, l] where l is a
double, and the two doubles around it otherwise, [`DBL_MAX`, +∞] or
[−∞, −`DBL_MAX`] for a finite l beyond the doubles. It was converted to a double first, according to the
rounding direction: `interval(1 + 0x1p-60L)` did not contain 1 + 2^−60, nor did
`[0] + (1 + 0x1p-60L)`. An infinite or NaN `long double` is taken as the double
of the same value, and where `long double` is a double (Visual C++, 32-bit ARM,
macOS on ARM) nothing changes. A `long double` next to an unscoped enumeration,
or in a `std::reference_wrapper`, is still converted to a double. `inflate()` and `centered_form()` still convert their
arguments to doubles. `pow(x, l)` of `gaol` does not compile for a
`long double`: write `pow(x, interval(l))`.

The decorated and total intervals take a `long double` so too:
`decorated_interval(l)` is `new_dec(interval(l))`, decorated `dac` beyond the
doubles, and NaI for an infinite or NaN l, as from a double.

`pow(x, n)` of `gaol` and `pown(x, n)` of `gaol_ieee1788` take an exponent of
any integer type: `pow(x, 5L)` did not compile, a `long` being as far from an
`int` as from an `unsigned` and a `double`, and `pown(x, 3000000000u)`
converted the exponent to a negative `int`. The exponent is taken as a
`long long` (`gaol_pown_ll()`); beyond the ints, the power comes from the `pow`
of CORE-MATH at the bounds of x, as for `gaol::pow(x, [n])` (GAOL v5:
[−∞, +∞] for a nonempty x, beyond the unsigned ints): `pow(interval(1 + 0x1p-30), 1LL << 33)`, about
e^8, is [`0x1.749ea7bd26dc6p+11`, `0x1.749ea7bd26dc7p+11`], which
`interval::precision(17)` writes [2980.9579759367943, 2980.9579759367949].
Beyond 64 bits (an
`__int128`), the exponent is taken as ±(2^63 − 1) or ±(2^63 − 2), of its sign
and parity, the power of every double but 0, ±1 and ±∞ being beyond the
doubles there. So do `nth_root(x, q)` and `rootn(x, q)`, whose order beyond the ints and the
unsigned ints gives an enclosure of the roots, computed by `pow` with the
exponent 1/q (x^(1/q) is within 2^−21 of 1 for every double x > 0 there),
`pownRev(c, x, p)`, which gives the hull of the parts of x in these roots and,
for an even p, in their opposites (for a negative p, c is cut at 0 first).
`nth_root(x, 3L)` was ambiguous;
`rootn(x, 3000000000u)` and `pownRev(c, 3000000000u)` converted the order to a
negative `int`, the first giving a wrong interval ([0.99999999839,
0.99999999946] for [2, 8], rather than [1.00000000023, 1.00000000069]) and the
second the reverse of a negative power; and `rootn(x, 5000000001LL)` cut a
`long` to an `int`.

`pown()`, `rootn()` and `pownRev()` of `gaol_ieee1788` take an unscoped
enumeration as the integer it promotes to, beyond the ints too, where they cut
it to an `int`.

## A result thrown away

GAOL's functions do not change the interval they are given: they return
another one. `sqrt(x);` alone leaves x as it was, and so do `x.mid();` and
`x.emptyset();`, a static function that returns the empty set. The functions
whose result is all they do carry an attribute that makes the compiler warn
about such a call (GAOL v5): the functions and operators on intervals, their
predicates and the names of `gaol_ieee1788`.

```cpp
sqrt(x);          // warning: the result is thrown away, x is unchanged
x = sqrt(x);      // what was meant
(void)sqrt(x);    // thrown away on purpose: no warning, but with GCC before 7
```

The attribute is `GAOL_NODISCARD`, of `gaol/gaol_config.h`. It is
`[[nodiscard]]` in C++17 and later. A program is compiled in the standard its
project sets, or else in the one of its compiler, which is C++14 for GCC 6 to
10, Clang 6 to 15 and Visual C++. Before C++17, `GAOL_NODISCARD` is
`[[nodiscard]]` too where the compiler takes it there: GCC 7 and later, and
Visual C++ 2019 16.4 and later, whose warning is C4834. Clang, which warns
about `[[nodiscard]]` before C++17 with `-pedantic`, and GCC before 7 take
`__attribute__((warn_unused_result))`, whose warning is `-Wunused-result` (on
by default); older Visual C++ takes `_Check_return_` of `<sal.h>`, which only
the code analysis reports (`/analyze`, warning C6031), not the compiler. A
cast to void (`(void)sqrt(x);`) silences each of them, but the attribute of
GCC before 7: keep the result in a variable there. A program that does not
want the warnings defines `GAOL_NODISCARD` empty before including GAOL
(`-DGAOL_NODISCARD=`). The compound assignments (`x += y`), which do change x,
do not carry it.

## Errors

GAOL reports an error by throwing an exception of the standard library
(`<stdexcept>`), where GAOL 4 had classes of its own (GAOL v5):

- `std::invalid_argument`: a string that is no interval, given to
  `gaol::textToInterval()` or read by the `operator>>` of an interval, which signal
  `UndefinedOperation` first (see [The exceptions of IEEE
  1788-2015](#the-exceptions-of-ieee-1788-2015));
- `std::domain_error`: a function called with an argument it does not take,
  `nb_fp_numbers()` with a NaN, `bisect()` with a ratio outside (0, 1), or
  `nth_root(8, 1.5)` in a string.

Both derive from `std::logic_error`, which derives from `std::exception`, so
that a handler that knows nothing of GAOL says what went wrong:

```cpp
try {
  interval x = gaol::textToInterval("[1, 2");
} catch (const std::exception& e) {
  std::cerr << e.what() << '\n';   // gaol_interval.cpp:82: Syntax error in interval initialization: [1, 2
}
```

The `what()` is `file:line: explanation`: the name of the source file of GAOL,
without its directories, and the line that threw the exception (`__FILE__`,
cut after its last `/` or `\`, and `__LINE__` of `GAOL_ERROR`, in
`gaol/gaol_common.h`: the path of the machine that built GAOL is not in the
message), then what went wrong. The errors that the reader of strings finds
in a call (`nth_root(8, 1.5)`, `sin(1, 2)`) name the grammar,
`gaol_interval_parser.ypp`, and a line of it, which the `#line` directives of
the generated parser give. An exception that nothing catches ends the
program with the same text (with libstdc++: `terminate called after throwing
an instance of 'std::invalid_argument'`, then `what():  gaol_interval.cpp:82:
Syntax error in interval initialization: [1, 2`). GAOL 4 wrote `std::exception`
in both places, whatever the error. A handler that wants one kind of error
catches its class: a handler of `std::invalid_argument` does not catch a
`std::domain_error`, nor the other way round, and a handler of
`std::logic_error` catches both, and no `std::bad_alloc`. GAOL 4 had a base
class, `gaol_exception`, with `explanation()`, `file()` and `line()` and an
`operator<<`, and the classes `input_format_error`, `invalid_action_error` and
`unavailable_feature_error`, in `gaol/gaol_exceptions.h`, which are gone: a
program that caught `gaol_core::input_format_error` now catches
`std::invalid_argument`, `gaol_core::invalid_action_error` becomes
`std::domain_error`, and what `explanation()` gave is in `what()`, after the
file and the line. `unavailable_feature_error` was thrown by no operation of
GAOL v5. `gaol_warning()` and `gaol_error()`, which write on `std::cerr`,
write a null file name as `(unknown file)` and a null message as nothing.
`GAOL_ERROR(excep, msg)`, which GAOL and a program that adds its own errors
call, takes a class derived from `std::exception` and refuses any other type
when it is compiled (a `static_assert`, in a build that aborts as in one that
throws; GAOL v5). `gaol_ERROR(excep, msg)`, its name in GAOL 4, is the same
macro, kept for the programs that call it (the macros of GAOL start with
`GAOL_`; GAOL v5).

Where memory runs out, GAOL throws the `std::bad_alloc` of C++: the reader of
strings too, where, in GAOL 4, flex ended the program with `exit(2)` when it could not
allocate its buffer, and the parser read a stack it could not grow as a string
nested too deep (GAOL v5).

A build without `GAOL_EXCEPTIONS_ENABLED` (`-DGAOL_EXCEPTIONS_ENABLED=OFF` of
CMake, `--disable-exceptions` of `configure`, `-Denable-exception=false` of
meson; see [Building GAOL](building.md)) prints a message and aborts instead of
throwing. The reader of strings is the exception: an
error it finds as it computes, a wrong call (`nth_root(8, 1.5)`, `sin(1, 2)`),
an uncertain number as a bound, two different bounds in `<a, b>` or a bound of
it that is no double, makes it fail as a syntax error does, so that `parse_interval()` returns false and
`gaol_ieee1788::textToInterval()` the empty set, as IEEE 1788-2015 has it
(12.12.7), where GAOL ended the program; `gaol::textToInterval()` and
the `operator>>` of an interval print a message and abort then, as for any
string that is no interval (GAOL v5); the decorated readings give NaI, with
exceptions or without. Each signals `UndefinedOperation` first, as with
exceptions.

## The exceptions of IEEE 1788-2015

An operation of IEEE 1788-2015 returns a value, and signals besides one of
the exceptions of 12.1.3 where the standard says so, by calling a handler;
the mechanism is left to the implementation. In GAOL (GAOL v5) the handler
is a function the program installs with `set_exception_handler()`, of type
`exception_handler`, `void (*)(interval_exception)`; `get_exception_handler()`
returns it, and `nullptr` removes it. Without a handler nothing is called, and
the value is all the program gets: the same value as with one. The functions,
the `enum class interval_exception` and its `operator<<`, which writes the name
of an exception, are in `gaol_core`, `gaol` and `gaol_ieee1788` alike.

- `UndefinedOperation`: a constructor from numbers or from text fails, and
  gives the empty set (12.12.7, 13.4): `interval(l, u)` and
  `numsToInterval(l, u)` for l > u, a NaN, l = +∞ or u = −∞; `interval(d)` and
  `x = d` for an infinite d or a NaN; `centered_form(m, r)` for no interval;
  the readers (`gaol::textToInterval()`, `gaol_ieee1788::textToInterval()`,
  `exactToInterval()`, `parse_interval()`, `operator>>`) for a text that is no
  expression, an error of the reader (`<0.1, 0.1>`, `nth_root(8, 1.5)`), a null
  pointer, or a literal that holds no interval anywhere in the text (`[2, 1]`,
  `[+inf]`, `sin([2, 1])`), which gives the empty set without a throw.
  `gaol::textToInterval()` and the `operator>>` of an interval throw their
  `std::invalid_argument` or `std::domain_error` as before, after the signal.
  The value of an expression that is the empty set, `sqrt(-1)` or `[empty]`, is
  no failure, and signals nothing. The decorated constructor
  `decorated_interval(l, u)` and `decorated_interval(d)` signal it where the
  bare one fails, and give NaI, and so do `set_dec(x, decoration::ill)` and the
  decorated reading (`textToDecoratedInterval()` and `operator>>`) of a text
  that is none, a null pointer and a decoration that 11.4 forbids
  (`"[empty]_com"`) included, without a throw, `"[nai]"` signalling nothing;
  `overlap(x, y)` of decorated intervals signals it where x or y is NaI.
- `PossiblyUndefinedOperation`: the reader cannot decide whether l ≤ u in a
  literal `[l, u]`, l and u lying between the same two doubles (pi and
  another number, numbers far beyond the doubles, computed bounds as `1/3`):
  the interval from the lower bound of l to the upper bound of u, as before,
  with the signal (12.12.7, case (b)).
- `InvalidOperand`: with the InvalidOperand mode of the thread on
  (`set_invalid_operand_mode(true)`, 14.3), an operation given an object that
  holds no interval. Only the lanes of a register make one (`[2, 1]` or
  `[-0, NaN]` from `interval(const __m128d&)`, the constructor with the tag
  `unchecked_bounds`, `get_xmminterval()` and their NEON forms; the FPU
  intervals have none, and their operations check nothing). The operation
  signals once and returns the empty set, `false`, NaN or `"[empty]"`
  (`"[empty]_trv"` for a decorated interval), rather than what it would compute
  from the object; with the mode off, nothing is checked. Every operation reads
  the mode, each function and each operator taking an interval, but not the
  member functions (`x.left()`, `x.right()`, `x.is_empty()`...), except
  `x.inflate(r)` and the conversion to a `std::string`, which compute with `+`
  and `operator<<`.
- `IntvlPartOfNaI`: `x.interval_part()` and `gaol_ieee1788::intervalPart(x)`
  of NaI, which return the empty set (12.12.11; see
  [The decorated intervals of IEEE 1788-2015](#the-decorated-intervals-of-ieee-1788-2015)).

One call signals one exception at most, `UndefinedOperation` rather than
`PossiblyUndefinedOperation` for a text holding both; GAOL's own calls of its
constructors, which give them the NaN bounds of an empty operand on purpose,
signal nothing (`integer([0.2, 0.8])`, `max()` of the empty set,
`x &= INFINITY`...). The handler and the mode belong to the thread: a thread
starts with no handler and the mode off, and those of another thread are not
called for it. The handler runs in the rounding direction of the program, and
may throw a C++ exception, which then leaves the call in place of its value:
GAOL calls it after restoring the direction and outside its own `catch`, so
that a `std::invalid_argument` thrown by the handler through
`gaol_ieee1788::textToInterval()` reaches the program. These exceptions are no
floating-point exception flags: GAOL raises no `FE_*` flag for them.

The constructors of the SSE2 and NEON intervals from a register,
`interval(const __m128d&)` and `interval(const float64x2_t&)`, signal
`UndefinedOperation` too, for a lane at −∞ (l = +∞ or u = −∞), and give the
empty set.

```cpp
#include <iostream>
#include <gaol/gaol_ieee1788.h>

using namespace gaol_ieee1788;

int main()
{
  set_exception_handler([](interval_exception e) { std::cout << "signalled " << e << '\n'; });
  const interval a = textToInterval("[1, 2");   // signalled UndefinedOperation
  const interval b = textToInterval("[empty]"); // nothing
  std::cout << a << ' ' << b << '\n';           // [empty] [empty]
  set_exception_handler(nullptr);
  gaol::cleanup();
}
```

With the SSE2 and the NEON intervals, the InvalidOperand mode costs every
operation, with the mode off in every thread, the load of a number the threads
share (the number of threads with the mode on), a test and a jump: 4
instructions with GCC and Clang for x86-64, the address of the number read from
the global offset table. On an Intel i7-1185G7 (Clang 21 and GCC 15, December
2026, 9 runs of each build in turn by `.github/scripts/performance-ab.sh`),
they took 0.1 to 0.3 ns more on `x + y`, `x - y`, `x * y` and `x / y` (1.1 to
3.1 ns), 0.2 ns on `max()` and on `floor()` with Clang, 0 to 0.3 ns on `sqrt()`
and `exp()` (4 to 21 ns), and 0.5 to 1.4 ns on `sin()` (31 to 33 ns). `cos()`
took 1 ns more with GCC, and 5.7 ns more with Clang (29 to 35 ns), whose code,
read in the program, is the same as without the mode but for the jump: the
place of the code, not its instructions. The chains of operations of
[doc/compare](compare/README.md) (`sum16`, `mix13`...) took at most 5 % more,
and the lines whose operations do not wait for one another (`mul8_tree`,
`mix_tree`), which the processor computes side by side, took 5 to 12 % more:
there the 4 instructions add to those of each operation, where in a chain they
run while the processor waits for the result of the one before. The operators
whose code is in the headers, `x &= y`, `x | y`, the relations, call a function
of their own where some thread has the mode on, which keeps the call out of
their usual path: `x | y` took 0.35 ns more with Clang and 0.2 ns with GCC,
`x &= y` 0.1 and 0.7 ns, `x <= y` 0.1 and 0.4 ns. The FPU intervals check
nothing and pay nothing. A thread whose mode is on makes the operations of the
other threads check their own mode, a call: a thread turns it off before it
ends. A failing construction costs a call to the library, which reads the
handler: in a loop that builds intervals, `interval(a, b)` took 0.8 ns rather
than 0.4 with GCC, which reloads at each turn the addresses it kept in
registers, the loop holding a call on the path of the failure (seen in its
code), and Clang's 0.7 ns did not change. On an Apple M2 (Apple clang 21,
December 2026, 5 runs of each build), `x + y` and `x - y` took the same time,
but the line of 15 sums 11 % more, the lines of 16 sums and of 16 differences
of [doc/compare](compare/README.md) 16 to 18 %, `floor()` and `interval(a, b)`
15 % and `sqrt()` 10 %: its loops are bound by the number of their
instructions, to which the test adds.

## The decorated intervals of IEEE 1788-2015

A decorated interval (Clause 11) is an interval and a decoration, which tells
what the evaluation that gave the interval proved of the function evaluated
over its inputs (GAOL v5): `com`, defined and continuous at each point of
bounded nonempty inputs, with a bounded result; `dac`, defined and continuous
on the inputs; `def`, defined on them; `trv`, nothing; `ill`, no interval at
all, NaI. The type `decorated_interval` and the `enum class decoration`, whose
values compare in that order (`ill` < `trv` < `def` < `dac` < `com`), are in
`gaol_core`, `gaol` and `gaol_ieee1788` (`gaol/core/gaol_decorated.h`, which
`gaol/gaol.h` includes), with the functions that make and take them apart. A
decorated interval is a marked interval (GAOL v5): `decorated_interval` derives
from `marked_interval<decorated_interval, interval, ...>`
(`gaol/core/gaol_marked_interval.h`), an interval and a mark that the
operations compute beside it, here the decoration, and the operators and the
functions are written once on the rules of the mark, inline in this header and
in `gaol/core/gaol_marked_functions.h`. A program uses `decorated_interval`,
and has nothing to do with its base:

- the decorated functions that have the name of a bare one are templates over
  the base (GAOL v5). They take a `decorated_interval` or an object of a class
  derived from it, not one that only converts to it, `std::reference_wrapper`
  included (`sqrt(std::cref(x))` does not compile, `sqrt(x.get())` does), and
  not braces round one (`sqrt({x})`). No pointer to a function takes their
  address (see [The address of a function](#the-address-of-a-function)). And a
  function template of the program with the same name, such as
  `template <class T> T sqr(const T&)`, is taken instead of GAOL's for a
  decorated argument, without a message; `gaol::sqr(x)` names GAOL's.
  `gaol::pow()`, `exact_string()` and the functions that only the standard
  names (`recip`, `pown`...) convert their arguments;
- the operators, and `min()` and `max()` called without a namespace, are
  functions of the base, found by the type of an argument: they convert the
  other one, and win over such a template. No name calls a decorated operator
  or takes its address (`gaol::operator+(x, y)` does not compile for a
  decorated `x`), and an operator between two objects that only convert to
  decorated intervals does not compile;
- `new_dec(x)`, newDec of 11.5.1: x with `com` for a nonempty bounded x,
  `dac` for an unbounded one, `trv` for the empty set, and for an object that
  holds no interval, whatever the InvalidOperand mode;
- `set_dec(x, d)`, setDec of 11.5.2: x with d, but for the pairs 11.4
  forbids: the empty set with `def`, `dac` or `com` gets `trv`, an unbounded x
  with `com` gets `dac`, and `ill` gives NaI after a signal of
  `UndefinedOperation`;
- `nai()`, NaI, whose interval part is the empty set (not in `gaol_ieee1788`,
  where `textToDecoratedInterval("[nai]")` gives it);
- `decorated_interval(l, u)`, the decorated numsToInterval of 12.12.7:
  `new_dec(interval(l, u))`, or NaI after a signal of `UndefinedOperation`
  where the bare constructor fails; `decorated_interval(d)`, [d] with `com`
  for a finite d; an integer, alone or as a bound whose other bound is an
  integer, a double or a float, is contained in the interval, as with the bare
  constructors (`decorated_interval(n)` for the
  integer n = 2^53 + 1 is `[2^53, 2^53 + 2]_com`); `decorated_interval()`, the
  entire line with `dac`. No constructor takes an interval and a decoration:
  `set_dec()` does;
- braces make bare intervals alone (GAOL v5): `sqrt({1.0, 2.0})` is the
  `sqrt()` of `interval(1.0, 2.0)`, and so for every function that takes the
  two types. `decorated_interval{1.0, 2.0}`, `x = {1.0, 2.0}` and
  `max(x, {1.0, 2.0})`, for a decorated x, do not compile:
  `decorated_interval(1.0, 2.0)` does. Braces round a decorated interval copy
  it, `decorated_interval{}` is `decorated_interval()`, as C++ has it, and
  `x = {}` assigns it, the entire line with `dac`. `x += {}`, `x *= {}` and
  the other compound assignments of empty braces do not compile: `{}` would
  be the number 0 there;
- `x = 2.0` and `x = n`, for an integer n, assign `decorated_interval(2.0)` and
  `decorated_interval(n)`, and `x = y`, for a bare interval y, assigns
  `new_dec(y)` (GAOL v5). Initialisation is unchanged:
  `decorated_interval x = 2.0;` does not compile;
- the members of `interval` that read a value (GAOL v5): `left()`, `right()`,
  `midpoint()`, `mid()`, `width()`, `rad()`, `mig()`, `mag()`..., the
  predicates `is_empty()`, `is_entire()`, `certainly_positive()`..., the
  relations `set_contains()`, `set_eq()`, `less()`, `certainly_leq()`...,
  and `overlap()`, so that code written once with them takes `interval`,
  `decorated_interval` and `total_interval`. Each computes on the interval
  part what the member of `interval` does. Those that tell what set x is count
  iota among its elements, as `==` does: {iota} is not empty, and a set that
  holds iota is not entire, common, canonical, `{0}`, one double or one
  integer. The others read the interval part alone, as `gaol_ieee1788` does
  for the numbers and the orders. For NaI the numbers are NaN, `mid()` and
  `width_enclosure()` are NaI, and the relations and predicates false, but
  `set_neq()`, the negation of `set_eq()`. `mid()` and `width_enclosure()`
  give a value of the type of x, without iota, decorated as `new_dec()` does,
  so that `x - x.mid()` is written for the three types. `inverse()`,
  `inflate()`, `split()`, `bisect()`, `split_left()`, `split_right()` and the
  constants such as `interval::emptyset()` are those of `interval` alone;
- `x.interval_part()`, which signals `IntvlPartOfNaI` for NaI and returns the
  empty set, `x.decoration_part()` and `x.is_nai()`; `gaol_ieee1788` names
  them `newDec`, `setDec`, `intervalPart`, `decorationPart` and `isNaI`;
- `textToDecoratedInterval(s)`, the decorated textToInterval of 12.12.7, which
  is in `gaol` and in `gaol_ieee1788`, each reading its own names of functions,
  and not in `gaol_core`, and the writing: see
  [the decorated literals](#the-decorated-literals).

The operations take decorated intervals under the names they have for the bare
ones: the operators `+`, `-`, `*`, `/` (and `+=`..., the unary `-`), the
functions of Table 9.1 and of Table 10.5 that GAOL has, under GAOL's names in
`gaol_core` and `gaol` (`sqrt`, `exp`, `nth_root`, `sinpi`...) and under those
of the standard in `gaol_ieee1788` (`add`, `recip`, `pown`, `rootn`,
`sinPi`...). The interval part of a result is that of the bare operation on the
interval parts; its decoration is the smallest of the decorations of the inputs
and of the one the operation finds for itself (the min rule of 11.6): `trv`
where an input leaves its domain (`sqrt([-1, 4])` is `[0, 2]` with `trv`);
`def` where the function is defined over the inputs but its restriction to them
is not continuous (`floor([1.5, 2])` is `[1, 2]_def`, the jump at 2 being
reached from inside the input); `dac` where that restriction is continuous
though the function is not, at a bound of an input (`ceil([1.1, 2])` is
`[2]_dac`, its jump at 2 being reached from beyond the input; `atan2` over a
box that reaches the half-line y = 0, x < 0 from above), or where a result of
`com` inputs overflows (`[DBL_MAX] + [DBL_MAX]` is `[DBL_MAX, +∞]_dac`); `com`
otherwise for `com` inputs. NaI gives NaI through every operation. The domains
are tested on the bounds compared as bounds, which the modes that flush the
subnormals to zero do not change, and before the bare operation, which clears
these modes, where its result does not tell the domain (the tangents and the
steps read it): `log([2^-1074, 1])` keeps `com` under denormals-are-zero.

GAOL's own operations follow one rule each (GAOL v5): a double is the exact
parameter `[d]` with `com` (`x + 2.0`, `pow(x, 2.5)`), and one that is no
finite number gives NaI; an integer that is no double, beyond 2^53, is for the
operators and `gaol_ieee1788::pow` the tightest interval containing it, with
`com`, and the integer itself for the integer powers and the roots; `x / 0.0`
and `nth_root(x, 0)` are the empty set with `trv`, the quotient and the root
having no value; `gaol::pow`, the hybrid power, is decorated as the function it
computes, the integer power for a point integer exponent, `dac` for the
exponent `[0]` or `0.0` over a base that holds 0 (`pow([0, 1], [0])` is
`[1]_dac`, the function being 1 there but not
continuous at (0, 0); `pow(x, 0)` with an integer exponent is the integer power
x^0, `[1]_com`), and `def` for a box that holds (0, 0) otherwise
(`pow([0, 1], [0, 1])` is `[0, 1]_def`), where `gaol_ieee1788::pow` is the
standard one (`trv` there). The operations that are no interval extensions of
point functions, the intersection `&`, the union `|`, `cancel_minus()`,
`cancel_plus()`, `integer()`, the relational division `%` and the reverse
functions, decorate their results `trv` (11.7.1), and give NaI for a NaI input
whatever the bare operation gives for the empty set (the union of the empty
set and `[1, 2]` is `[1, 2]`, that of NaI and `[1, 2]` NaI). `mulRevToPair`
follows 12.12.3: the quotient decorated as the division where it is one, `trv`
otherwise. The numeric functions of `gaol_ieee1788` return NaN for NaI, its
boolean functions `false` (`equal(NaI, NaI)` included), and `==` and `!=` of
`gaol_core` are false where an operand is NaI (11.7.2), and compare the iota
of the [total intervals](#total-intervals-iota-gaol-v5) besides the interval
parts; `overlap()`, to which the standard gives no value for NaI, takes it as
the empty set after a signal of `UndefinedOperation`. `operator<<` writes the
name of a decoration.

```cpp
#include <iostream>
#include <gaol/gaol.h>

int main()
{
  using namespace gaol;
  const decorated_interval x(1.0, 2.0), y = set_dec(interval(-1.0, 1.0), decoration::dac);
  std::cout << (x + 2.0).decoration_part() << ' '  // com
            << (x / y).decoration_part() << ' '    // trv: y holds 0
            << floor(x).decoration_part() << ' '   // def: floor jumps at 2
            << (x + nai()).is_nai() << '\n';       // 1
  gaol::cleanup();
}
```

A decorated operation costs its bare operation and a few instructions more, the
decoration being computed after the result (the min of the decorations, then
the test of an infinite bound, on the two lanes at once with the SSE2 and the
NEON intervals). On an Intel i7-1185G7 (Clang 21 and GCC 15, December 2026, 5
runs of `gaol_performance`, whose rows `..., decorated` take `com` operands),
`x + y`, `x * y` and `x / y` took 0.9 to 1.6 ns more than the bare ones (1.3 to
3.2 ns), `sqrt()` and `exp()` 0.8 to 2.5 ns more (4 to 23 ns), `floor()` 3.4 to
4.8 ns more (1.8 to 2.6 ns), and the lines of 15 sums and of 13 operations 12
to 18 ns more (15 to 26 ns), 0.8 to 1.4 ns for each operation. The inline
operators keep a decorated result in registers; one of 32 bytes comes back
through memory from a function of the library (`sqrt()`, `floor()`...), which
calls the bare function in its turn.

### The decorated literals

`textToDecoratedInterval(s)` reads a decorated interval (GAOL v5), with the
names of the functions of GAOL in `gaol` and with those of the standard in
`gaol_ieee1788`: C++ has no two functions `textToInterval(s)` that differ by
their results only. The text is

- a decorated literal (12.11.4): an interval literal (`[1, 2]`, `[1, inf]`,
  `[empty]`, `[entire]`, `3.56?1`...) followed by `_com`, `_dac`, `_def` or
  `_trv`, whatever the case of the letters. The pairs that 11.4 forbids are no
  literals: the empty set with a decoration other than `trv`, and `com` with a
  literal that writes an infinite bound, `inf`, a bound left out, `[entire]` or
  the radius `??` (`[1, inf]_com`). `com` becomes `dac` where the literal
  writes no infinite bound and its interval of doubles is unbounded all the
  same: `[1, 1e400]_com` is `[1, +∞]_dac`. GAOL reads more than the standard
  has: blanks before the decoration, `[1, 2] _com`, the literal `<a, b>` of
  GAOL, `<4, 4>_def`, and bounds that are expressions, as in a bare literal; a
  bound computed from an infinity is one that overflows, `[1, 2*inf]_com` being
  `[1, +∞]_dac`;
- `[nai]`, which gives NaI, and signals nothing;
- any other text that `textToInterval(s)` reads without a signal of
  `UndefinedOperation`, as an interval y: `new_dec(y)`, as 12.12.7 has it for a
  bare literal: `[1, 2]_com` for `"[1, 2]"`. An expression is decorated as its
  value, not as its evaluation: `"sqrt([-1, 4])"` gives `[0, 2]_com`, as
  `new_dec(sqrt(interval(-1, 4)))` does, where
  `sqrt(decorated_interval(-1, 4))` is `[0, 2]_trv`, with
  [iota](#total-intervals-iota-gaol-v5). A decoration does not follow an
  expression: `"1+[1, 2]_com"`, `"sqrt([1, 2])_com"` and `"0.5_com"` are
  refused.

Any other text gives NaI in both namespaces, after a signal of
`UndefinedOperation`: a text that is no expression, for which
`gaol::textToInterval()` throws `std::invalid_argument`, a null pointer, for
which it does too, and a text that holds a literal of no interval (`"[2, 1]"`,
`"hull([2, 1], 3)"`), which it reads with the empty set in the place of that
literal. A decorated reading throws nothing but `std::bad_alloc`: NaI, unlike
the empty set, is the value of no text but `"[nai]"`. A bare reading
(`textToInterval()`, `operator>>` of an `interval`) reads no decorated literal.

`operator<<` writes the interval part in the format of the intervals
(`interval::format()`), its decoration after it, and `[nai]` for NaI; the width
of the stream applies to the whole. The formats `bounds`, the default one, and
`hexa` write decorated literals. `operator>>` reads a line, as it does for an
interval, with the names of GAOL; one that gives NaI, but for `[nai]`, sets
`failbit` besides the signal, and throws no error of GAOL.
`gaol_ieee1788::intervalToText(x)`
(13.3) writes `[1, 2]_com` whatever the format and the locale, and
`exact_string(x)`, `intervalToExact(x)` of `gaol_ieee1788`, the exact text
`[0x1p+0, 0x1p+1]_com`, which `textToDecoratedInterval()` or
`exactToDecoratedInterval()` reads back as x, a zero bound but for its sign (the
standard asks for it for the bare intervals only, 13.4).

```cpp
#include <iostream>
#include <gaol/gaol.h>

int main()
{
  using namespace gaol;
  std::cout << textToDecoratedInterval("[1, 2]_def") << ' '      // [1, 2]_def
            << textToDecoratedInterval("[1, inf]") << ' '        // [1, inf]_dac
            << textToDecoratedInterval("sqrt([-1, 4])") << ' '   // [0, 2]_com
            << sqrt(textToDecoratedInterval("[-1, 4]")) << ' '   // [0, 2]_trv U {iota}
            << textToDecoratedInterval("[empty]_com") << '\n';   // [nai]
  gaol::cleanup();
}
```

## Total intervals: iota (GAOL v5)

A function applied outside its domain has no value there: -1 has no square root,
and `sqrt([-1, 4])` is `[0, 2]`, which says nothing of it. Total interval
arithmetic (P. Filiol, T. Bollengier, L. Jaulin and J.-C. Le Lann,
[A new interval arithmetic to generate the complementary of
contractors](https://webperso.ensta.fr/jaulin/paper_iota.pdf))
adds one element to the real numbers, iota, "not a number", with
f(iota) = iota, and f(x) = iota for an x outside the domain of f. The image of
a set X, which may hold iota, is then f(X ∩ dom f), with iota where X holds
iota or is not inside dom f.

Two types hold it: `total_interval`, an interval and the flag iota, without
decoration, and `decorated_interval`, whose decoration keeps the flag too
(`x.has_iota()`; `x.decoration_part()` is then `trv`). iota is no part of
IEEE 1788-2015.

```cpp
#include <iostream>
#include <gaol/gaol.h>

int main()
{
  using namespace gaol;
  const total_interval x(-1.0, 4.0);
  std::cout << sqrt(x) << '\n'                         // [0, 2] U {iota}
            << sqrt(x) + 1.0 << '\n'                   // [1, 3] U {iota}
            << sqrt(total_interval(1.0, 4.0)) << '\n'  // [1, 2]
            << log(total_interval(-2.0, -1.0)) << '\n' // [empty] U {iota}
            << sqrt(decorated_interval(-1.0, 4.0)).has_iota() << '\n'; // 1
  gaol::cleanup();
}
```

- **Making one.** `total_interval` is made from an interval, from numbers as an
  interval is (`total_interval(1.0, 2.0)`, `total_interval(3)`), or from a
  decorated interval, whose interval part and iota it takes (for NaI, the
  empty set without iota, after the signal of `IntvlPartOfNaI`). From numbers
  and from a bare interval it does not hold iota:
  `total_interval::only_iota()` is {iota} and `total_interval::with_iota(x)` is
  x ∪ {iota}. Braces round numbers or an interval, bare or decorated, make no
  `total_interval`: `total_interval x{y}` does not compile and is written
  `total_interval x(y)`. `x = {}` assigns `total_interval()`, the entire line
  without iota, and nothing converts to a `total_interval` implicitly.
  `x = 2.0`, `x = 3` and `x = y`, for a bare interval y, assign an interval
  without iota, and `x = d`, for a decorated interval d, takes its iota. `x += {}`, `x *= {}` and the other compound
  assignments of empty braces do not compile.
  `x.interval_part()` and `x.has_iota()` take it apart. It is in `gaol_core`,
  `gaol` and `gaol_ieee1788` (`gaol/core/gaol_iota.h`, which `gaol/gaol.h`
  includes).
  A decorated interval holds iota too: `decorated_interval::with_iota(x)` and
  `decorated_interval::only_iota()` are x ∪ {iota} and {iota}, decorated
  `trv`, and `decorated_interval d(t)`, for a total interval t, takes its
  interval part and its iota, decorated `trv` with iota and as `new_dec()`
  decorates the interval part without it. That constructor is explicit, and
  braces make no decorated interval from t: `decorated_interval d{t}` does not
  compile. A total interval holds no decoration, so that without iota the one
  of the result is that of a new input, and says nothing of the computation
  that led to t: `floor` of `[1.1, 2.5]` is `[1, 2]_def`, and comes out
  `[1, 2]_com` after a total interval.
- **Calling them.** `total_interval` is a marked interval, as
  `decorated_interval` is: what
  [is said there](#the-decorated-intervals-of-ieee-1788-2015) of the functions
  that take no type which only converts to theirs, of pointers to functions, of
  a function template of the program and of the operators holds for it.
- **Operations.** The operators and the functions of the decorated intervals,
  under GAOL's names, in `gaol_core` and `gaol`; the interval part of a result
  is that of the bare operation. It holds iota where an input holds it, or
  where an input leaves the domain. An empty input adds none: `sqrt([empty])`
  and `[empty] / [0, 0]` are `[empty]`. A function defined everywhere adds
  none where it jumps (`floor`, `sign`...): iota is about the domain, not about
  continuity. `nth_root(x, 0)` and `x / 0.0` have no value anywhere: {iota} for
  an x whose interval part is not empty. `gaol::pow`, the hybrid power, adds
  none over (0, 0), which is in its domain, where it has the value 1.
- **A double that is no real number.** `x + INFINITY`, `x * NAN` and
  `pow(x, NAN)` give {iota} for a `total_interval` (a decorated interval gives
  NaI).
- **Sets.** `x & y` holds iota where both x and y do, `x | y` where one does.
  `cancel_minus()`, `cancel_plus()`, `integer()` and `%` keep the iota of their
  inputs.
- **Equality.** `==` and `!=` compare sets, for both types: `[1, 2]` and
  `[1, 2]` ∪ {iota} are not equal. The decoration is not compared, and `==` and
  `!=` of decorated intervals stay false for NaI. `equal()` and the other
  relations of `gaol_ieee1788`, and its numeric functions, read the interval
  part of a decorated interval alone, as the standard has them.
- **The names of the standard.** `gaol_ieee1788` takes total intervals under
  the names of its operations, functions, reverse functions, numeric functions
  and relations, which compute what those of `gaol` do, `pow` being the power
  of the standard:
  `pow(total_interval(-4.0, -1.0), 2)` is [empty] ∪ {iota}. The numeric
  functions and the order relations (`less`, `strictLess`, `precedes`,
  `strictPrecedes`, `overlap`) read the interval part alone. `isEmpty`,
  `equal`, `subset`, `interior` and `disjoint` are those of the sets, iota
  among their elements: `isEmpty` of {iota} is false, and [1, 2] is a subset of
  [1, 2] ∪ {iota}, not the other way round. `isEntire`, `isCommonInterval` and
  `isSingleton` are false where x holds iota, which is no number:
  `isSingleton` of {iota} is false. `isMember(m, x)` asks about a number, which
  iota is not. A reverse function without x takes [-∞, +∞] without iota, as for
  a bare interval, and its result holds none: `mulRev(b, c, x)` with an x that
  holds iota keeps it by the rules of `div_rel()`. `mulRevToPair(b, c)` is
  ([-∞, +∞], [empty]) where b and c both hold iota.
  `intervalToText()` writes `" U {iota}"` after the literal, and
  `gaol_ieee1788::textToTotalInterval()` reads it, and the expressions, with
  the names of the standard, iota being that of these functions:
  `"pow([-4, -1], 2)"` is `[empty] U {iota}` there, and `[1, 16]` for `gaol`,
  whose `pow` takes an integer exponent. It gives the empty set for a string
  that is no total interval, where that of `gaol` throws. The functions of the decorations (`newDec`, `setDec`,
  `decorationPart`, `isNaI`) and the constructors (`numsToInterval`,
  `exactToInterval`) take none.
- **What gives no iota.** `new_dec()` and `set_dec()` make decorated intervals
  without it, NaI holds none, and the reverse functions of the decorated
  intervals give `trv` without it.

**Texts.** `operator<<` writes `" U {iota}"` after the interval part of a
`total_interval`, or after a decorated literal: `[0, 2] U {iota}`,
`[0, 2]_trv U {iota}`; `exact_string()` too. `textToTotalInterval(s)` and
`operator>>` read it back, after an interval literal, whatever the case of the
letters. They read any other text that `textToInterval(s)` reads, with the same
bounds, and iota where the same operations on total intervals give it:
`"sqrt([-1, 4])"` is `[0, 2] U {iota}`, `"sqrt([4, 9])"` is `[2, 3]`, and a
literal holds the iota of its bounds. A decorated reading of an expression
[decorates its value](#the-decorated-intervals-of-ieee-1788-2015), without
iota. A decorated reading takes `U {iota}` after a literal with `_trv` or
without decoration (`"[1, 2] U {iota}"` is `[1, 2]_trv` with iota); with
`_com`, `_dac`, `_def` or after `[nai]` the text is no literal,
and gives NaI. `textToInterval()` refuses `U {iota}`.

### The reverse functions of the total intervals (GAOL v5)

A contractor removes from an argument the values that a constraint rules out.
With iota, the operators are not enough for it: z = x + y is not equivalent to
x = z − y, since 1 + iota = iota. Each reverse function of a `total_interval`
returns the hull of the values of its **last** argument for which the
constraint holds, iota among them; the first argument is where the result of
the reversed function must lie, and the others hold its other arguments, in the
order of `div_rel(c, b, x)`.

| Reversed | Reverse |
|---|---|
| `sqr`, `abs`, `sin`, `cos`, `tan`, `cosh`, `sinh`, `tanh`, `floor`, `sign` | `sqrt_rel`, `invabs_rel`, `asin_rel`, `acos_rel`, `atan_rel`, `acosh_rel`, `asinh_rel`, `atanh_rel`, `floor_rel`, `sign_rel` |
| `sqrt`, `rsqrt`, `inverse`, `pow(x, n)`, `nth_root(x, q)` | `sqr_rel`, `rsqrt_rel`, `inverse_rel`, `nth_root_rel`, `pown_rel` |
| `log`, `log2`, `log10`, `log1p`, `log2p1`, `log10p1` | `exp_rel`, `exp2_rel`, `exp10_rel`, `expm1_rel`, `exp2m1_rel`, `exp10m1_rel` |
| `exp`, `exp2`, `exp10`, `expm1`, `exp2m1`, `exp10m1` | `log_rel`, `log2_rel`, `log10_rel`, `log1p_rel`, `log2p1_rel`, `log10p1_rel` |
| `asin`, `acos`, `atan`, `asinh`, `acosh`, `atanh` | `sin_rel`, `cos_rel`, `tan_rel`, `sinh_rel`, `cosh_rel`, `tanh_rel` |
| `sinpi`, `cospi`, `tanpi`, `asinpi`, `acospi`, `atanpi` | `asinpi_rel`, `acospi_rel`, `atanpi_rel`, `sinpi_rel`, `cospi_rel`, `tanpi_rel` |
| `ceil`, `trunc`, `round_ties_to_even`, `round_ties_to_away`, `erf`, `erfc` | `ceil_rel`, `trunc_rel`, `round_ties_to_even_rel`, `round_ties_to_away_rel`, `erf_rel`, `erfc_rel` |
| x + y, x − y, x × y, x / y, `fma` | `add_rel`, `sub_rel_x`, `sub_rel_y`, `div_rel`, `div_rel_x`, `div_rel_y`, `fma_rel`, `fma_addend_rel` |
| `max`, `min`, `hypot`, `atan2`, `atan2pi` | `max_rel`, `min_rel`, `hypot_rel`, `atan2_rel_y`, `atan2_rel_x`, `atan2pi_rel_y`, `atan2pi_rel_x` |
| `pow`, `pow_standard`, `compoundm1` | `pow_rel`, `pow_exponent_rel`, `pow_standard_rel`, `pow_standard_exponent_rel`, `compoundm1_rel`, `compoundm1_exponent_rel` |

```cpp
#include <iostream>
#include <gaol/gaol.h>

int main()
{
  using namespace gaol;
  const total_interval x = total_interval::with_iota(interval(0.0, 10.0));
  const total_interval y = total_interval::with_iota(interval(1.0));
  // x + y = 5: y = iota would give iota, so y = 1
  std::cout << add_rel(total_interval(5.0), y, x) << '\n';  // [4]
  // x + y in {5, iota}: every x goes with y = iota
  std::cout << add_rel(total_interval::with_iota(interval(5.0)), y, x) << '\n';  // [0, 10] U {iota}
  // sqrt(x) in [-1, 2] or iota, x in [-2, 9]
  std::cout << sqr_rel(total_interval::with_iota(interval(-1.0, 2.0)), total_interval(-2.0, 9.0)) << '\n';  // [-2, 4]
  gaol::cleanup();
}
```

- **The values of x.** A real x is kept where the function has a value in the
  constraint; where the constraint holds iota, it is kept too where the
  function has no value (outside its domain, `sqr_rel` keeping the negative x),
  or where another argument can be iota: then nothing is contracted. An x that
  holds iota keeps it where the constraint does, and nowhere else. An argument
  with no value at all (the empty set without iota) leaves nothing.
- **The contraction of x + y = z.** `add_rel(z, y, x)` contracts x and
  `add_rel(z, x, y)` contracts y. With R(x) the real part of x:

  ```text
  real parts
    if y and z hold iota:  R(x) is kept
    otherwise:             R(x) = R(x) ∩ (R(z) − R(y))
    if x and z hold iota:  R(y) is kept
    otherwise:             R(y) = R(y) ∩ (R(z) − R(x))
  iota
    x keeps it if x and z hold it and y is not empty
    y keeps it if y and z hold it and x is not empty
  ```

  R(z) − R(y) is empty where y or z holds no real number, and y is not empty
  where it holds a real number or iota. Since x + iota = iota, every real x
  goes with y = iota where z holds iota. The other reverses of two arguments
  follow the same scheme, with their own contraction of the reals, to which
  they add, where the result holds iota, the reals where the function has no
  value.
- **Against the article.** These are the minimal contractors. The "optimal"
  algorithm of the article (page 7) does not keep R(x) where y and z hold
  iota, nor R(y) where x and z do, and loses solutions so: (7, iota, iota) for
  x = [0, 10], y = [1] ∪ {iota} and z = [5] ∪ {iota}. Its algorithm 5, which
  contracts nothing where z holds iota, is sound and wider.
- **Tightness.** The reals of the reverses of the first line, which GAOL had
  for bare intervals, are computed as before. For arguments that are normal
  doubles, the others are a few doubles wider than the tightest enclosure at
  most, but `compoundm1_rel`: its last `expm1` multiplies the
  error of its argument by that argument, at most 710, as the power of
  `pow_rel` does, hence some thousands of doubles for a result next to the
  largest double. A subnormal argument leaves `log1p` few bits, and the
  `compoundm1` reverses no more than that. Going through `log1p` and `expm1`,
  both keep the precision next to 0. `erf_rel` and `erfc_rel` keep x or empty
  it, GAOL having no reverse of `erf()`.
- **Bare and decorated intervals.** Every reverse function takes them too
  (GAOL v5). The bare one gives the interval part that the total one gives
  where nothing holds iota. The decorated one gives that of the interval parts
  decorated `trv`, and NaI for a NaI argument (11.7.1); it does not use the iota
  of its arguments. A contractor that needs the values outside the domain takes
  total intervals.
- **Names.** They are in `gaol_core` and `gaol`; `gaol_ieee1788` has them under
  [the names of the standard](#the-names-of-the-reverse-functions).
- **Not provided.** `integer()`, `cancel_minus()`, `cancel_plus()` and
  `pow(x, p)` for a double p have none (`pow_rel` takes `total_interval(p)`);
  that of −x is `x & -c`, which is exact.

## Common errors

The "Common errors" of the manual (chapter 3) give each of these with an
example; they are listed here for the reader who looks in this page first.

- **A constant, a function of a number.** `interval(0.1)` is the double nearest
  to 0.1, one point, not 1/10: `textToInterval("0.1")` encloses it.
  `sqrt(2.0)` is the C function, and `interval(sqrt(2.0))` a point that misses
  √2: `sqrt(interval(2.0))` encloses it. `gaol::sin(0.5)` does not compile.
- **Code inside `namespace gaol { }`.** The using-declarations of `gaol` are
  visible there: a call `sqrt(2.0)` finds `gaol::sqrt`, which hides `::sqrt`,
  and does not compile. With GAOL 4, whose `interval(double)` was implicit, the
  call compiled and computed `gaol::sqrt(interval(2.0))`.
- **A midpoint and a radius.** `interval(m - r, m + r)` does not enclose
  [m − r, m + r], the program computing both bounds in the direction it is in:
  `interval::centered_form(m, r)` does (GAOL v5).
- **The program's own doubles** are rounded upward after an operation of GAOL
  until `gaol::cleanup()` (see
  [What the upward rounding does to the program](#what-the-upward-rounding-does-to-the-program)).
- **The sign of a zero bound** differs between the SSE2, the NEON and the
  FPU intervals: `sqr(interval(-1, 2))` is [−0, 4] with the first two and
  [0, 4] with the third, `1.0 / x.left()` being −∞ or +∞, and so is
  `pow(interval(-1, 2), 2)`, which is `sqr(x)` (GAOL v5); the sign of a zero
  bound of a product of the FPU intervals is the compiler's (see
  [The FPU intervals](#the-fpu-intervals)). A program compares bounds with `==`
  and `<` and does not read the sign.
- **The empty set and the domain.** A function keeps the part of its argument
  in its domain, silently: `sqrt([-1, 4])` is [0, 2], `log([-1, 0])` is empty.
  The empty set passes every certainly relation and every inclusion test
  (`e < z`, `z.set_contains(e)` and `e.set_disjoint(z)` are all true): a
  program tests `is_empty()` first.
- **Relations, sorting and containers.** `<` is `strictPrecedes`, `==` is the
  equality of sets, and `<=` is not the inclusion of C-XSC and PROFIL/BIAS; `<`
  is no ordering for `std::sort`, `std::set` or `std::max`: they take
  `gaol::lexicographic_less` (see
  [Coming from another library](#coming-from-another-library) and
  [Relations, sorting and containers](#relations-sorting-and-containers)).
- **Both namespaces open.** `pow(x, y)` and `pow(x, 2.0)` are ambiguous, but
  `pow(x, 2)`, with an `int` or an `unsigned int`, compiles and takes the `pow`
  of `gaol`: `pow(interval(-4, -1), 2)` is [1, 16], not the empty set of
  `gaol_ieee1788::pow`.
- <a name="the-address-of-a-function"></a>**The address of a function.**
  `gaol::sqrt` names the function of the bare intervals and the template of the
  decorated ones (GAOL v5): `auto f = &gaol::sqrt;` and
  `std::transform(b, e, b, gaol::sqrt)` do not compile. For the bare function
  the type of the pointer tells which,
  `interval (*f)(const interval&) = &gaol::sqrt;`. No pointer to a function of
  `decorated_interval` takes the decorated one, nor one of `total_interval` the
  total one: a lambda calls it,
  `[](const decorated_interval& x) { return sqrt(x); }`, and converts to such a
  pointer. A reverse function takes the three types (GAOL v5), so that
  `auto f = &gaol::sqrt_rel;` does not compile. There the type of the pointer
  takes any of the three, for instance
  `total_interval (*g)(const total_interval&, const total_interval&) = &gaol::sqrt_rel;`.
- **Bisection.** `bisect()` and `split()` cut [1, +∞] at `DBL_MAX`, and
  [DBL_MAX, +∞] at `DBL_MAX` again: a loop on `width() > eps` never ends on an
  unbounded interval, and stops on `is_bisectable()` (GAOL v5), which is also
  false for two consecutive doubles.
- **Newton's method.** `/` is the set of the quotients a/b, b ≠ 0:
  `interval(0.0) / interval(-1.1, 0.9)` is [0], which "proves" a unique root.
  `%`, or `div_rel()`, the reverse of the product, is [−∞, +∞] there, rightly.
- **Reading text.** `nth_root(8, 1.5)` in a text throws
  `std::domain_error`, which is no `std::invalid_argument`. The
  `textToInterval` of `gaol_ieee1788` throws neither: it gives the empty set for
  any text that is no interval, the answer it gives for `"[empty]"` too; the
  handler of the exceptions of IEEE 1788-2015 tells them apart, the first
  signalling `UndefinedOperation` and the second nothing (GAOL v5). A null
  pointer is no text, and throws `std::invalid_argument` with both.
- **A sign next to an uncertain number.** `10-3.56?1` and `10+3.56?1` throw
  `std::invalid_argument`: the lexer reads `-3.56?1` (`+3.56?1` too) as one token,
  and `10 -3.56?1` throws too. A blank is needed after the sign: `10 - 3.56?1`,
  or `10- 3.56?1`.
- **A long number.** Reading a long number takes a time quadratic in its
  number of digits: `"0."` followed by 20 000 digits `3` takes 0.011 s,
  80 000 digits 0.18 s, 320 000 digits 2.8 s (about 28 s expected for a
  million), and the uncertain form 2.2 to 2.4 times as long (Intel i7-1185G7,
  GCC 15.2, the best of five runs, 7 November 2026). A text from elsewhere
  can thus block a program. A number far beyond the doubles (10^311 or more,
  below 10^-331, or, in base 16, 8 or 2, about 2^1026 or more and below about
  2^-1081, for certain from 2^1029 and below 2^-1084 in base 16) is the
  exception: its digits are counted and not put in an integer,
  and it is read in a time linear in their number (GAOL v5).
- **Threads and the global settings.** `interval::format()` and
  `interval::precision()` are plain variables of the program, shared by its
  threads: setting one while another thread writes an interval (`operator<<`,
  the conversion to a `std::string`, `intervalToText()`) is a data race. The
  program sets them before starting its threads, or takes a lock of its own
  around the setting and around each output. Without a setting in between,
  several threads write intervals at once safely (checked with
  ThreadSanitizer), and read strings too. The handler of the exceptions of
  IEEE 1788-2015 and the InvalidOperand mode are not among these settings:
  each thread has its own, and a thread starts with none and with the mode
  off (GAOL v5).

## The rounding direction

Each operation of GAOL that computes a bound sets the rounding direction upward
when it is not, whichever way GAOL is built but for the operations of the
AVX-512 path (below), and leaves it upward unless GAOL is built to preserve it.
The bounds are then right whatever rounding direction the calling code left. The check is an addition,
1 + 2^-60, above 1 only when rounded upward, rather than a reading of the
rounding direction, which cost far more under Rosetta 2 and with 32-bit Visual
C++ (see [What differs from GAOL](differences.md)); on x86-64 processors, and on
ARM processors with GCC and Clang, it is 1 + (2^-1060 + 0), which shows the
modes that flush the subnormal numbers to zero as well (below); with the NEON
intervals of 64-bit ARM processors (see
[The NEON intervals](#the-neon-intervals)) it is a read of the control register
FPCR, which holds both, and on 32-bit x86 processors a read of the control
registers of the two units that round (see
[The control registers of x86 processors](#the-control-registers-of-x86-processors))
(GAOL v5). Code that needs
its own rounding direction after GAOL's operations builds GAOL with
`GAOL_PRESERVE_ROUNDING` (`--enable-preserve-rounding`,
`-Denable-preserve-rounding=true`): each operation then also restores the
rounding direction it found, and the modes flushing the subnormals to zero it
cleared, which makes the arithmetic operations slower, 1.2 to 1.6 times with
the AVX-512 path and several times without it (see
[What the upward rounding does to the program](#what-the-upward-rounding-does-to-the-program)).

Without it, the rounding direction stays upward from the initialization of
GAOL on, for the whole program, and `gaol::cleanup()`, which every program
calls right after its last use of GAOL (see
[Initialization and cleanup](#initialization-and-cleanup)), sets back the one
that the first `gaol::init()` found when GAOL initialized itself: to nearest,
as a program starts, on x86 for the x87 unit and the SSE instructions each, in
the thread calling it. The rest of the floating-point
environment is left as it is, the exception flags raised in particular.

Some operations set no direction, and leave the one they found, with or
without `GAOL_PRESERVE_ROUNDING` (GAOL v5): a program that wants a direction
after one of them sets it itself.

- Those that round nothing and make no check: the negation and the unary plus,
  `abs()`, `min()`, `max()`, `sign()`, the roundings to an integer (`floor()`,
  `ceil()`, `trunc()`, `integer()`, `round_ties_to_even()`...), `&` and `|`,
  `hull()` and `intersect()`, `invabs_rel()`, `mig()` and `mag()`,
  `nth_root(x, 0)` and `nth_root(x, 1)`, the constructors from bounds, the
  access to the bounds, `is_empty()`, the relations and the other predicates,
  `exact_string()`.
- Those that return before their check. Some return the empty set at once for
  an empty operand, and some do not: `y * empty` and `exp(empty)` leave the
  direction, where `empty + y` and `sqrt(empty)` set it upward, and leave it so
  without `GAOL_PRESERVE_ROUNDING` (`empty + y` not with the AVX-512 path), so
  that a program counts on neither. And `hausdorff(x, y)` returns +∞ when a bound is
  infinite in one of the two intervals only, where it sets the direction
  upward otherwise.
- The operations of the AVX-512 path (below), which set none.

### What the upward rounding does to the program

The rounding direction is the processor's, and the whole program shares it.
GAOL's results do not depend on it, each operation setting it upward when it is
not, in every thread, but the doubles the program computes do. Unless GAOL is
built with `GAOL_PRESERVE_ROUNDING`, they are rounded upward from GAOL's
initialization, before `main()`, until `gaol::cleanup()`, and again after each
operation of GAOL that follows it and sets the direction: in a build that takes
the AVX-512 path (below), which without `GAOL_PRESERVE_ROUNDING` only the
developers ask for, the arithmetic operations set none, and the direction after
one of them is the program's.

The compiler takes no part in it with `-frounding-math` (`/fp:strict` with
Visual C++ and clang-cl), which `gaol::gaol`, `gaol.pc` and `gaol_dep` give
without `GAOL_PRESERVE_ROUNDING` (GAOL v5; GAOL 5.1.0 did not give it): the
doubles of the program are then computed when it runs, in the direction in
effect, but for what the compiler must evaluate when compiling, a `constexpr` or
the constant initializer of a static variable, always rounded to nearest.
Without it, in a source that does not get the flags of `gaol::gaol`, `gaol.pc`
or `gaol_dep`, an inexact operation on constants written in a function,
`1.0 / 3.0`, is evaluated when compiling, to nearest, and the same operation on
values it does not know when the program runs, upward: the two may differ by one
double, and an optimization may change which is which, or count to nearest the
turns of a loop on a double that the program runs upward (see
[the flags at the beginning of this page](#using-gaol)). A program whose own
results have to be the same in both cases gives such sources `-frounding-math`,
and `-ffp-contract=off` to all of them; or it sets the direction back, with
`gaol::cleanup()`, `gaol::restore_rounding()` or a GAOL built with
`GAOL_PRESERVE_ROUNDING`. The bounds of GAOL are the same in every case: an
interval built from such a constant is that of the double the program computed.

What the program computes, with GCC 9.4 or Clang 18 and the GNU C library 2.31
on x86-64
([examples/13_rounding_environment.cpp](../examples/13_rounding_environment.cpp)
computes each row and checks it, but for `printf("%.2f")` and the stream, which
it reports; it is compiled with `-frounding-math -ffp-contract=off`):

| The program computes | While GAOL is initialized | After `gaol::cleanup()` |
|---|---|---|
| `1.0 / 3.0` | 0.33333333333333337 | 0.33333333333333331 |
| `std::stod("0.3") == 0.3` | false | true |
| `std::lrint(2.3)` | 3 | 2 |
| `std::printf("%.2f", 2.675)` | 2.68 | 2.67 |
| `std::cout << std::setprecision(3) << 3.14159265358979` | 3.15 | 3.14 |
| 0.1 added 10⁷ times | 1000000.0005483569 | 999999.99983897537 |
| 20 000 doubles written with `%.17g`, read back by `std::strtod` | 20 000 come back different | none |
| `TwoSum(1e20, 1e-20)`, the error of a sum | s + e ≠ a + b | s + e = a + b |
| `TwoSum(a, b)`, 50 000 pairs of doubles of exponents from −60 to 60 | s + e ≠ a + b for 10 717 pairs | none |
| `TwoProd(a, b)`, Dekker's splitting, 50 000 pairs of doubles of [1, 2) | p + e ≠ a·b for 1 888 pairs | none |
| `TwoProd(a, b)`, `e = gaol::gaol_fma(a, b, -a*b)`, the same pairs | none | none |

The quotient is the double above 1/3, where the program expects the nearest.
The C library rounds in the direction in effect too, as the C standard
recommends: with the GNU C library, `std::rint(-2.7)` is −2 where it is −3 to
nearest, and `strtod()`, `stod()`, `printf()` and the streams round the decimal
digits they read and write up. A double written with 17 digits, which reads
back to itself to nearest, then comes back one double above, and one more at
each round trip. Another C library may convert to nearest whatever the
direction: the example reports what the one it runs with does. Sums are
biased: each addition rounds up, so 0.1 added ten million times ends 5.5·10⁻⁴
above the exact 10⁷ × 0.1, where to nearest it ends 1.6·10⁻⁴ below. And
TwoSum, the algorithm that recovers the error of a sum,

```cpp
s = a + b;  bb = s - a;  e = (a - (s - bb)) + (b - bb);
```

gives s + e = a + b only to nearest. Rounded upward, the exact error of
10²⁰ + 10⁻²⁰, 10⁻²⁰ − 16384, is no double: s is 10²⁰ + 16384 and e is
−16383.999999999998, whose sum is not 10²⁰ + 10⁻²⁰. TwoProd, which recovers
the error of a product from Dekker's splitting of the operands, breaks the
same way (1 888 of the 50 000 pairs of the table, drawn in [1, 2), lose their
exactness upward; pairs of very different magnitudes keep it, the error of
the product of the split parts they drop staying below the error of the
rounded product), and is exact in every direction when it is computed with
`std::fma` instead: the error of a rounded product is a double, which
`std::fma` computes however it rounds (provided it is correctly rounded: the
instruction, or a call of a C library whose `fma()` is; with GCC, `std::fma`
without optimization is a call of the library, and the `fma()` of Cygwin, and
that of the MinGW-w64 before version 12 or linked with `msvcrt.dll` (MSYS2
MINGW64 and MINGW32), are not correctly rounded, where `__builtin_fma` is the
instruction with `-mfma`: a program of yours that computes with `std::fma` on
those toolchains needs `-mfma`, which it gives itself where
the processor has the instructions).
`gaol::gaol_fma(a, b, c)`, which `gaol_ieee1788` has too, spares a program that
trouble, and is what the example `13_rounding_environment.cpp` computes the
error of a product with: it is `a*b + c` rounded once in the direction in effect, the same on
every platform, the instruction where GAOL is compiled with it (`-mfma`, any
64-bit ARM), the `fma()` of the C library where that is right, and GAOL's own
computation with integers where it is not (those toolchains, without
`-mfma`). Where GCC or Clang compiles the program and the library has the
instruction (`GAOL_USING_FMA_INSTRUCTIONS` of `gaol/gaol_configuration.h`, or a
64-bit ARM), it is the instruction itself, in a volatile asm statement of the
program, whatever its flags; a call of the library otherwise (GAOL v5). The
compiler neither computes the statement nor takes one for another:
`__builtin_fma()`, which it was in GAOL 5.0 where the program had `-mfma`, was
computed to nearest for three constants in a program compiled without
`-frounding-math`, and GCC 11 and 15, with `-frounding-math` too, took the product of
two values rounded downward for the same product rounded upward after
`fesetround()` (GCC bug 34678). The statement costs what the instruction does;
a call of the library, 0.5 ns more where the products are independent, 1.3 ns
through a shared library (i7-1185G7, GCC 15 and Clang 21). It is not
called `fma`, which would be ambiguous with `std::fma` for a program with
`using namespace gaol;` and `using namespace std;`.
Compensated sums, and the
double-double arithmetic built on such algorithms, lose their accuracy the
same way. Built with `GAOL_PRESERVE_ROUNDING`, the program computes the right-hand
column all the time.

Other consequences:

- a thread created after GAOL's initialization starts upward too (`std::thread`
  gives a new thread the floating-point environment of the thread constructing
  it), and `gaol::cleanup()` sets back the direction of the calling thread only;
- the libraries the program calls run upward as well: the `exp`, `log` and
  `pow` of the GNU C library 2.31 go from 0.51 ulp to 1.01 ulp from the exact
  value, its `cbrt` from 2.8 to 3.8 ulp (20 000 random arguments each, against
  mpmath), and its `sin`, `cos`, `tan` and `atan` give the same results;
- GCC does not model the rounding direction, even with `-frounding-math`
  ([GCC bug 34678](https://gcc.gnu.org/bugzilla/show_bug.cgi?id=34678)), and
  reuses after `gaol::cleanup()` a double computed before it, still rounded
  upward, where the program computes it again: from `-O1`, GCC 9.4 does it for
  `a / b` written on both sides of the call, where Clang 18 computes the
  quotient again. A program cannot rely on either.

What to do:

- **Call `gaol::cleanup()` right after the last use of GAOL**, before the
  program prints, converts or sums what it computed: its doubles are then
  computed to nearest. A program that goes back to GAOL afterwards calls
  `gaol::restore_rounding()` (or `std::fesetround(FE_TONEAREST)`) after each
  use, since an operation of GAOL sets the direction upward again and
  `gaol::cleanup()` sets it back once only.
- **Read and write numbers through GAOL**, not through the C library:
  `gaol::textToInterval("0.3")` encloses 3/10 in every direction, where
  `std::stod("0.3")` does not, and `exact_string()` and `%a` write a number that
  reads back to the same bits in every direction (a zero but for its sign,
  which `exact_string()` writes `0x0p+0`). GAOL writes its intervals rounded
  outward whatever the direction.
- **Compute in a block the doubles that need rounding to nearest** (an
  error-free transformation, `std::lrint()`, a decimal conversion, a call of a
  library written for that): save the direction with `std::fegetround()`, set
  `FE_TONEAREST`, and set the saved one back when the block ends, with no
  operation of GAOL inside, which would set the direction upward again. The
  example writes such a guard, `nearest_scope`.
- **Do not count on the compiler** to compute a double where the source code
  does. One that has to be computed on this side of a change of direction is
  computed from operands read again through `gaol_core::rnd_keep()`, which writes its
  argument to volatile memory and returns it: `gaol_core::rnd_keep(a) /
  gaol_core::rnd_keep(b)` after `gaol::cleanup()` is the quotient to nearest with
  GCC too, where `gaol_core::rnd_keep(a / b)` may be the one computed before.
- **Or build GAOL with `GAOL_PRESERVE_ROUNDING`**, and the program keeps its
  own direction: each operation reads it, sets it upward, and sets it back when
  it is done (the operations of the AVX-512 path set none). Nothing else
  changes: the bounds are the same, and the program still calls
  `gaol::cleanup()`. It costs time, less with the AVX-512 path, which this
  option turns on by default where the machine has the instructions. On an
  Intel i7-1185G7 with Clang 21.1.8 (`tests/performance.cpp` and the long
  lines of `doc/compare/code/run_lines.sh`, the median of 9 interleaved runs of
  7 November 2026), with that path `x + y` and `x - y` take 1.2 times longer,
  `x * y` and `x / y` 1.6 times, `sqr(x)` 1.0 times, `pow(x, 3)` 1.2 times,
  `exp(x)` 1.2 times, `log(x)` 1.1 times, `sin` and `cos` 1.2 times, and
  `sqrt(x)` 0.6 times (it is faster); without it (a build for a machine
  without the instructions, or one that refuses the path with
  `GAOL_PREFER_AVX512=OFF`, a setting of the developers) `x + y` and `x - y`
  take 7.2 and 7.1 times longer, `x * y` 4.4 times, `x / y` 3.4 times, `sqr(x)` 4.3
  times, `pow(x, 3)` 1.6 times, `sqrt(x)` 1.6 times, `exp(x)` 1.2 times,
  `log(x)` 1.1 times, and `sin` and `cos` 1.2 times. A line of 15
  additions of intervals takes 8.9 times longer without the path, and 1.9 times
  with it.

### The AVX-512 path

Taken by the build where the rounding direction is preserved, whose every
operation of `+`, `-`, `*`, `/`, `sqrt` and `sqr`, and the integer powers
(below), the path relieves of the store of that direction (GAOL v5:
`GAOL_PREFER_AVX512`, `--enable-prefer-avx512` and `-Denable-prefer-avx512`
were options of the user, and are now settings of the developers: `=ON` asks
for the path without the preserved direction, and `-DGAOL_PREFER_AVX512=OFF`,
`--disable-prefer-avx512` and `-Denable-prefer-avx512=false` refuse it there,
for a package for any processor, see [Building
GAOL](building.md#the-settings-of-the-developers); the measures that decide it
are in [SIMD, FMA and the rounding
direction](simd.md#when-the-build-takes-the-avx-512-path)), on a machine that runs
the AVX-512 instructions (`GAOL_AVX512_ARITHMETIC` in
`gaol_configuration.h`), GAOL has `x + y`, `x - y`, `x * y`, `x / y`,
`sqrt(x)` and `sqr(x)`, and the operations of `+`, `-`, `*` and `/` with a
double, computed by the rounding
direction the instructions carry in themselves, and so are, with the fused
multiply-add instructions, `pown(x, n)` and
`pow(x, n)` for an integer n of 2 or more (n = 2 is `sqr(x)`), or of -2 or
less where x has no zero, whose two corners are within the range of the exact products of their
kernel (the exponents 0, 1 and -1, and the powers beyond the range, which a
corner near 0 or a large exponent makes, take the path of the direction) (GAOL v5).
These operations
set no rounding direction: the program keeps its own, with or without
`GAOL_PRESERVE_ROUNDING`, and the other operations — `%`, the elementary
functions, the reading of a number, the integer powers beyond the range —
set it upward, and leave it so, or set back the direction of the program with
`GAOL_PRESERVE_ROUNDING`, as they always do. The instructions of the path
raise no floating-point
exception flag, the architecture requiring the exception suppression with
the embedded rounding; the check of the modes below raises those of the
other operations (see
[The floating-point exceptions](#the-floating-point-exceptions)). The modes
that flush the subnormal numbers to zero, which the embedded rounding
honours as the other
instructions do (measured on an Intel i7-1185G7: with flush-to-zero set,
the difference of 3e-308 and 2.9e-308 is 0), are cleared before the
operation reads a bound when a program or a plug-in has set them, as the
other operations clear them, and set back after its result with
`GAOL_PRESERVE_ROUNDING`: with Clang 18, the difference of `x - y` was
computed once flush-to-zero was set back, and `[3e-308] - [2.9e-308]` was
[0, 0] (GAOL v5).

The bounds are those of the other path, bit for bit, but for the sign of a
zero bound in one case: `x * d`, `x *= d` and `d * x`, which is computed as
`x * d` (GAOL v5), of an interval whose zero bounds have different signs,
`[+0, -0]`, are `[-0, +0]` with the AVX-512 path and `[+0, -0]` with the SSE2
one, +0 and −0 being the same number (the rounding rule is the same, and the
tests of `tests/`, which a job of the continuous integration runs with the
option on, check it, with `==`, which does not see the sign of a zero;
`rounding_direction` checks the bits of that one case, in
each path, GAOL v5; every result of the operations of intervals and with a
double on the intervals of two bounds among 0 of either sign, ±1, ±2.5, ±3,
±1e-310, ±1e300 and ±∞ was compared bit for bit). The path is decided when GAOL
is configured, as the fused multiply-add instructions are: the
machine building has to run the AVX-512 instructions, a cross-compilation
leaves the path out, and the operations test nothing as they run. A library
built with the path then needs a processor with the instructions, and
`gaol::init()` stops a program run on another one, with a message, rather
than letting its first operation stop on an illegal instruction (an
operation made before GAOL initializes itself, as
[Initialization and cleanup](#initialization-and-cleanup) describes, still
does); one for
any processor of the architecture is built with `-DGAOL_PREFER_AVX512=OFF`, a
setting of the developers and of those who build a package (see [Building
GAOL](building.md#the-settings-of-the-developers); GAOL v5: `gaol::init()`
chose the path as the program ran, and every operation tested the flag it set,
in the default build too). Without
`GAOL_PRESERVE_ROUNDING` the operations of the path cost more time than the
SSE2 ones, on a processor that halves its AVX-512 instructions as on one that
does not: on an Intel i7-1185G7 (halved), `x * y` takes
3.3 ns rather than 2.1 in the default build, `x / y` 3.8 ns rather than 2.3
and `x + y` 1.4 rather than 1.1, but `sqrt(x)` 4.6 rather than 6.4, the
instruction rounding each root where the SSE2 path checks the root of the C
library with a product; and with `GAOL_PRESERVE_ROUNDING`, where the SSE2 path
saves and restores the direction, `x + y` takes 1.4 ns rather than 8.3,
`sqr(x)` 2.2 rather than 8.3 and `pown(x, 3)` 7.0 rather than 9.2
(`gaol_performance`, Clang 21.1, the best of 9 interleaved runs; the
benchmark of [doc/compare/performance.md](compare/performance.md) has the
preserved column of the other operations); a
Xeon of a virtual machine, whose units are presumably full width, loses more
without the option (the operations take 37 and 45 % longer, against 20 % on the
i7) and gains more with it (3.9 and 4.2 times at the median, against 2.9).
Which of the paths a GAOL took, the example 13
tells.

### The NEON intervals

On 64-bit ARM processors (AArch64), GAOL computes its intervals with NEON
instructions, as it does with SSE2 instructions on x86 (GAOL v5): the two
bounds of an interval are the two lanes of one `float64x2_t`, the lower bound
negated as in the `__m128d` of the SSE2 intervals, and `+`, `-`, `*`, `/`,
`sqr()` and `sqrt()` are kernels that take and return their bounds in
registers. The sum and the difference are one vector addition rounded upward;
the product is the maximum of the four products of the bounds, with no branch
on their signs; the quotient is one vector division when the divisor has no
zero, and single divisions otherwise; the square root of both bounds is one
vector square root rounded upward, the lower bound being that root where it is
exact, and the double below it otherwise.

They are the intervals of GAOL on 64-bit ARM with every compiler: GCC, Clang
and AppleClang under Linux and macOS, clang-cl and the Clang of MinGW-w64 and
MSYS2, and Visual C++ (GAOL v5), by default (`GAOL_SIMD`
of CMake, `--enable-simd` of configure, `-Denable-simd` of meson, as for the
SSE2 intervals of x86; `GAOL_USING_NEON_INSTRUCTIONS` is then 1 in
`gaol_configuration.h`), and need no flag beyond those the library is compiled with
(GAOL v5: `GAOL_ARM64`, `--enable-arm64` and `-Denable-arm64` were an option of
their own, independent of `GAOL_SIMD`, and are gone). Visual C++ writes the control register
FPCR through the intrinsics `_ReadStatusReg()` and `_WriteStatusReg()`, where
GCC and Clang have `mrs` and `msr` in an asm statement; it has no asm statement
to order its operations with respect to those writes, and relies on `/fp:strict`
to keep them where the source puts them, which `tests/rounding_direction.cpp`
checks. With `/W4`, Visual C++ for arm64 warns (C4324, "structure was padded
due to alignment specifier") of each structure that holds an interval, its
`float64x2_t` being aligned on 16 bytes there: the warning is harmless, and no job of
the continuous integration compiles with `/W4 /WX` for arm64 (GAOL v5). 32-bit
ARM, whose NEON has no vector of doubles, does not take them: the option is
ignored there, and the FPU computes the intervals, as before. A universal build
of macOS made by CMake takes them for its arm64 part, and the SSE2 intervals for
its x86_64 part.

64-bit ARM has no instruction that carries its own rounding direction, as the
AVX-512 path has: the direction is the field RMode of the control register
FPCR (bits 23 and 22, upward being 0x400000), which the scalar and the vector
instructions share, and which holds the modes that flush the subnormal numbers
to zero as well (FZ, bit 24, and from Armv8.7 FIZ, bit 0). The NEON intervals
therefore check the direction by reading FPCR with `mrs`, which raises no
exception flag, and write it with `msr` only if it is not upward with the
flush modes clear, where the FPU intervals add 1 + (2^-1060 + 0), which raises
the inexact one (see
[The floating-point exceptions](#the-floating-point-exceptions)). `msr` on
FPCR is a serializing instruction, slower than `mrs`, which is why it is
written when needed only. With `GAOL_PRESERVE_ROUNDING`, each operation reads
FPCR once, and writes back the direction and the modes it found at its end
only if they differ from what the operation left: a program that computes
upward already, with the flush modes clear, pays no write. `round_upward()`,
`round_nearest()` and `round_downward()` write FPCR as well, and not through
`fesetround()`, and only if the direction changes. `fegetround()` and
`fesetround()` of the C library read and write the same bits (the `FE_*`
values of the C libraries of 64-bit ARM are these bits, which a static
assertion checks), so that a program may use either.

The FPU intervals of 32-bit ARM processors with GCC and a floating-point unit
of doubles do the same for `round_upward()`, `round_nearest()`, `round_downward()` and
for the direction that `GAOL_PRESERVE_ROUNDING` restores (`GAOL_RND_FPSCR_DIRECT` of `gaol/gaol_config.h`, 1 there, and
`-DGAOL_RND_FPSCR_DIRECT=0` gives the C library back): the register is FPSCR,
read with `vmrs` and written with `vmsr`, with the same field RMode (the `FE_*`
values of the C libraries of 32-bit ARM are its bits, which the same assertion
checks), and the flags of the exceptions and of the comparisons are in it too,
so that the functions that write it from the value they read at once
(`round_nearest()`, `round_upward()`, the end of an operation) read it again
just before, and no flag raised since is lost. With `GAOL_PRESERVE_ROUNDING`,
each operation reads FPSCR once at its start, writes it only if the direction
is not upward or a flush mode is set, and writes back what it found at its end
only if it differs. On the Debian armhf jobs of the continuous integration,
which run on the arm64 runners of GitHub, `x + y` took 22.5 ns rather than 49
with `GAOL_PRESERVE_ROUNDING`, a line of 15 additions 318 ns rather than 721,
and `midpoint()` 38 ns rather than 63 (GAOL v5). The check of every operation
without it stays the addition: `vmrs` took longer than the two additions
there, `x + y` 6.1 ns rather than 4.1 and a line of 15 additions 87 ns rather
than 57, and the 32-bit ARM intervals keep their time.

The bounds are those of the FPU intervals but for the sign of a zero bound,
which the maximum of 64-bit ARM, ranking +0 above −0, can set otherwise than
the SSE2 and the FPU intervals do, where the `maxpd` of x86 returns its second
operand: the lower bound of `[-1, 0] * [-1, 0]` is −0 with the NEON intervals
and +0 with the SSE2 ones (the FPU intervals leave it to the compiler, see
[The FPU intervals](#the-fpu-intervals)), and `interval::zero()` is stored
`<+0, +0>`, as with SSE2, so that its lower bound is −0 (+0 and −0 being the
same number, `==` does not see the difference). The tool `tests/tools/arith`
compares the NEON and the FPU intervals on a grid of operands, with the calling
code in each of the four rounding directions: it found no other difference. The same kind of caveat exists for the
AVX-512 path (above, and [Accuracy](accuracy.md)).

### The FPU intervals

The intervals of the processors that have neither SSE2 nor NEON keep their two
bounds as two doubles, the lower one negated as in the SSE2 and the NEON
intervals, and compute with the scalar floating-point unit. They are the
intervals of 32-bit ARM, POWER, s390x, RISC-V and the other processors; of
Windows on 32-bit x86 with a compiler that takes no flag asking for the aligned
memory the SSE2 intervals need (MinGW-w64 with GCC and Clang takes the SSE2
intervals there, with `-faligned-new=8`, and so do Visual C++ and clang-cl,
whose intervals need no aligned memory, and 64-bit Windows); and of the builds
that ask for them (`-DGAOL_SIMD=OFF`, `--disable-simd` or
`-Denable-simd=false`, which leave `GAOL_USING_SSE2_INSTRUCTIONS` and
`GAOL_USING_NEON_INSTRUCTIONS` at 0 in `gaol_configuration.h`). The first
measurements below are those of an Apple M2 with AppleClang; the processors of
the continuous integration come after them.

`x * y`, `x / y` and `x % y` of a divisor without zero, and `sqr(x)` take no
branch on the signs of the bounds in the source (GAOL v5): GAOL 4 took one of
nine cases of the signs for a product, and went down a chain of up to eight
tests for a quotient, which a processor mispredicts when the signs come at
random. The product is the largest of four products for the upper bound and of
four others for the lower one, each with a factor negated, a product and its
opposite not being rounded the same way where the only direction is upward;
the quotient divides each bound of the dividend by the bound of the divisor
that its sign chooses, two divisions whatever the signs; the square is the
largest of two squares for each bound, the lower one being 0 for an interval
that straddles 0. They are the kernels of the SSE2 and the NEON intervals on
two doubles each, and give the bounds of the SSE2 ones bit for bit, but for the
sign of a zero bound of a product (below), for the product of finite bounds
and the quotient by a divisor without zero (checked against a model of their
kernels, not by running them).
An interval with an infinite bound, whose 0 times an infinity is no product to
form, takes a function that sets both factors of such a product to 0 (the nine
cases of GAOL 4 took 12.4 ns for operands with an infinite bound drawn at
random, and it takes 9.2), and a divisor with a zero takes the table of the
NEON intervals, one division at most. `x - y` reads the bounds of `y` after the
check of the rounding direction, as `x + y` does: it took three times as long
as the sum, the bounds being kept across the calls of the rare path of the
check.

Measured with `gaol_performance` on an Apple M2 with AppleClang 21
(`-DGAOL_SIMD=OFF`), the median of nine runs of each program, in turn with the
others, on 6 November 2026, in nanoseconds (the code before the kernels: the tree
of 22 October 2026):

| | Before the kernels | Kernels |
|---|---:|---:|
| `x - y` | 3.54 | 1.15 |
| `x * y` | 3.25 | 3.25 |
| `x * y`, random signs | 6.39 | 3.31 |
| `x / y` | 3.98 | 3.23 |
| `x / y`, random signs | 3.17 | 3.21 |
| `sqr(x)`, random signs | 2.64 | 1.78 |
| line of 7 `*` | 23.3 | 35.0 |
| line of 7 `/` | 35.1 | 32.9 |
| line of 13 `+ - * /` | 49.6 | 50.4 |

The operands of `gaol_performance` are 1 024 intervals that the processor
learns by heart, so that a branch on their signs costs less than it does on
other operands. On 100 000 intervals centred at random (the benchmark of
`doc/compare`), `x * y` took 13.9 ns and takes 3.5, `x / y` 8.5 and 3.2,
`sqr(x)` 6.9 and 1.8, `x - y` 3.7 and 2.0, and Shekel 5 took 298 ns and takes 138.

A line of products of operands of one sign, which a processor predicts, takes
**more** time: 7 products in a line took 23.3 ns and take 35.0 (23.7 and 35.2
in the benchmark of `doc/compare`, `pos_mul8`; Apple M2). Each product waits for the one
before it, and the largest of four products waits for its products and for two
comparisons, where one product on a predicted branch waits for one. The
maximum of 64-bit ARM (`fmax`, one instruction, which ranks +0 above −0) would
shorten the wait: it is not used, being a call with GCC for 32-bit ARM and x86.
With `GAOL_PRESERVE_ROUNDING` the write of the control register waits for the
result, so that the longer wait of the product shows there as well: `x * y`
takes 42.4 ns rather than 39.7 and the line of 7 `*` 297 rather than 279, 6 to
7 % more (`sqr(x)` 42.4 rather than 39.5; `x / y` 43.6 rather than 43.1; `x * y`
of random signs 42.4 rather than 47.5, where the branches of the former code
were mispredicted; the median of nine runs of each code, in turn, on 6 November
2026). The operators write their result into the
bounds of `*this`, memory of the caller that is also given by address to the
functions of the rare cases, which a call or an asm with a "memory" clobber
that restores the direction finds written: the products they hold are computed
before it, with the direction upward. That is how the compilers treat it (GCC
15 for 32-bit ARM, the stores precede `bl fesetround`), not a rule of the
language: `GAOL_RND_KEEP()` would make it one, for 2.6 ns more with
`GAOL_PRESERVE_ROUNDING`, and the former product and `x + y` did without.
Tests hold it instead: the checks of `tests/rounding_direction.cpp` that run
`x *= y`, `x /= y` and `x %= y` in a loop changing the rounding direction fail
where a product is computed after the direction is restored, and the jobs of
GCC and Clang with the FPU intervals and `GAOL_PRESERVE_ROUNDING`
(`.github/workflows/linux.yml`) run them.

The processors and compilers of the continuous integration that took the FPU
intervals were measured in turn too (Visual C++ and clang-cl for arm64 take the
NEON intervals since; GAOL v5; run 39817973814 of GitHub
Actions, on an experiment branch that is not to be merged): each job builds the
code before the kernels (`c89c2ac`) and after them (`711ec1a`), and runs
`gaol_performance` five times with each, alternately, with the tools of
`.github/scripts/performance-ab.sh` and `compare-performance.py`. The compilers
are GCC 13.3 and Clang 18.1 on Ubuntu 24.04 for x86-64 (`-DGAOL_SIMD=OFF`), GCC
14.2 on Debian 13 for 32-bit ARM, run natively on an arm64 runner, Visual C++
19.51 for x86 and arm64, clang-cl 22.1 for x86 and arm64, and AppleClang 21 on
macOS 26 (`-DGAOL_SIMD=OFF`). The table gives the ratio of the median before
the kernels to the median after them, so that a ratio above 1 means that the
kernels are faster, and, in parentheses, the spread of the five runs where it
exceeds 1.15 (the ratio is then noise, as it is on the macOS runner); the
ratios below 0.9 of a stable row are in bold. These are figures of shared
runners, of one run, of the FPU intervals as they were: Visual C++ and clang-cl
for x86 have the SSE2 intervals since (GAOL v5), with their two bounds as two
doubles, and their columns here are no longer those of the default build:

| | Ubuntu GCC 13 | Ubuntu Clang 18 | armhf GCC 14 | VS x86 | VS x86, direction preserved | VS arm64 | clang-cl x86 | clang-cl arm64 | macOS FPU |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| `x * y` | 1.29 | 1.18 | 1.41 | 1.68 (1.16) | 1.18 | 1.53 | 1.06 | **0.77** | 0.92 (2.71) |
| `x * y`, random signs | 1.64 | 1.67 | 2.28 | 3.47 | 1.64 (1.18) | 2.41 | 1.23 | 1.75 | 1.98 (1.93) |
| `x / y` | 1.25 | 1.47 | 1.63 | 1.11 | 1.02 (1.42) | **0.82** | 1.24 | 1.29 | 1.13 (1.49) |
| `sqr(x)` | 1.09 | **0.85** | 1.17 | 1.39 | 1.09 (1.21) | 2.36 | 1.06 | **0.84** | 1.03 (1.30) |
| `x - y` | 1.02 | 0.99 | **0.86** | 1.06 | 1.02 (1.37) | 1.08 (1.16) | 1.04 | 1.01 | 2.49 (1.52) |
| line of 7 `*` | **0.58** | 0.98 | 1.11 | 1.43 | 1.18 | 1.71 | 1.04 | **0.57** | 0.60 (1.62) |
| line of 7 `/` | 1.13 | 1.05 | 1.25 | 1.16 | 1.04 | 1.05 | 1.16 | 1.24 | 1.04 (1.40) |
| line of 13 `+ - * /` | **0.76** | 1.01 | 1.04 | 1.22 (1.75) | **0.53** | 1.41 | 1.05 | **0.86** | 0.83 (1.95) |

The product wins where the signs are random (1.23 to 3.47 times) and, alone, of
positive operands on 32-bit ARM, Visual C++ and Ubuntu. It loses on the lines of
products of positive operands with GCC 13 on Ubuntu for x86-64 (0.58 for the line of 7 `*`,
that is 1.7 times slower, where the Apple M2 above gives 23.3 and 35.0 ns, 1.5
times) and with clang-cl for arm64 (0.57), and alone with clang-cl for arm64
(0.77): there, the branch of the former code is well predicted and the kernel
of eight products adds latency. The macOS runner is too noisy to say (spreads of
1.30 to 2.71). The quotient wins from 1.11 to 1.63 times on six
configurations, is within the noise on two (the direction preserved, 1.02, and
macOS, 1.13) and loses with Visual C++ for arm64 (0.82, spread 1.04). `sqr(x)` is mixed:
0.84 with clang-cl for arm64 and 0.85 with Clang on Ubuntu, 2.36 with Visual C++
for arm64. `x - y` does not change where the rows are stable (0.86 to 1.06;
the 3.54 to 1.15 ns of the M2 does not show), 0.86 on 32-bit ARM where `x + y`,
whose code did not change, gives 0.92 in the same job. With the direction
preserved on Visual C++ for x86, the line of 13 operations is 1.9 times slower
(0.53, spread 1.08), where each operation wins or stays: the cause was not
searched. POWER, s390x, RISC-V and MinGW-w64 for arm64 are not measured.

**Visual C++ and clang-cl against their default intervals** (GAOL v5). The columns of Visual C++ and clang-cl above are those of the FPU intervals as they were. The same jobs measured, on 12 November 2026 (run 43264694580 of GitHub Actions, on an experiment branch that is not to be merged, at the commit `1afb90a` and one workflow file), the FPU intervals (`-DGAOL_SIMD=OFF`) against the intervals these compilers take by default, SSE2 for x86 and x64 and NEON for arm64, of the same source: each job builds both and runs `gaol_performance` five times with each, alternately, with the same tools. The compilers are Visual C++ 19.51 and clang-cl 22.1.3 of Visual Studio 2026. The table gives the ratio of the median time of the FPU intervals to that of the default ones, so that a ratio above 1 means that the default intervals are faster, and, in parentheses, the spread of the five runs where it exceeds 1.15 (the ratio is then noise); no ratio of a stable row is below 0.9:

| | VS x86 | VS x86, direction preserved | VS x64 | VS arm64 | clang-cl x86 | clang-cl x64 | clang-cl arm64 |
|---|---:|---:|---:|---:|---:|---:|---:|
| `x * y` | 1.15 | 1.20 | 1.40 | 3.03 (1.56) | 1.19 (1.28) | 1.68 | 2.10 |
| `x * y, random signs` | 1.14 (1.18) | 1.20 | 1.41 | 3.07 | 1.18 | 1.65 (1.62) | 1.97 |
| `x / y` | 1.17 | 0.97 | 1.65 | 2.05 | 1.10 (1.20) | 1.08 | 1.03 |
| `sqr(x)` | 1.07 | 1.09 | 1.23 | 1.26 | 1.11 | 1.27 (1.45) | 1.30 |
| `x - y` | 1.04 (1.17) | 0.99 | 1.01 | 1.28 (1.28) | 1.20 | 1.48 | 2.42 |
| `line of 7 *` | 2.14 | 1.38 | 3.08 | 2.49 | 1.97 | 3.05 | 2.25 |
| `line of 7 /` | 2.07 | 1.16 | 2.46 | 1.59 | 1.83 | 2.61 | 1.25 |
| `line of 13 + - * /` | 2.07 | 1.20 | 3.26 | 2.51 | 1.80 (1.19) | 4.34 | 2.30 |

The default intervals are faster in 54 of the 56 cells, from 1.01 to 4.34 times. The two others are the quotient (0.97) and the difference (0.99) with Visual C++ for x86 and the direction preserved, the same within the noise. The lines gain most, 1.16 to 4.34 times (the line of 13 operations 1.20 with Visual C++ for x86 and the direction preserved, 1.80 with clang-cl for x86, 3.26 and 4.34 for x64, 2.51 and 2.30 for arm64), and the product on arm64 2.1 times with clang-cl and 3.0 with Visual C++; the quotient gains least with clang-cl (1.03 to 1.10). The losses of the table above for clang-cl for arm64 (0.57 and 0.77) are those of the kernels of the FPU intervals against the former code; against the NEON intervals, the same FPU intervals take 2.25 times longer on the line of 7 products.

What a compiler makes of the choices is its own, and was read in the assembly
on Compiler Explorer, not run. The maxima of the product are conditional moves
with GCC (13 to 16) for 32-bit ARM, arm64 and x86, with Clang, and with Visual
C++ for x86 and arm64, `xsmaxcdp` instructions with GCC 13 for POWER9 (see
below), and branches on the products with GCC for POWER8, s390x and RISC-V,
which have no conditional move of doubles. The choices of the quotient and of
the square are conditional moves with GCC for POWER and with Clang and Visual
C++ for arm64, and branches on a sign with GCC for 32-bit ARM at `-O2` and
`-O3` (two in the quotient with GCC 13 to 15, four with GCC 16, none in the
square; at `-Os`, two in the square with GCC 14 and 15), arm64 (one in the
quotient), s390x and RISC-V, and with Visual C++ for x86.

The sign of a zero bound of a product is **not specified** for the FPU
intervals: where two products are zeros of opposite signs, +0 and −0, the
maximum of the two is a comparison and a selection, and the compiler decides
which of the two it returns. The `maxsd` of x86 returns its second operand, and
the compilers that keep the order written do the same (the lower bound of
`[-1, 0] * [-1, 0]` was +0 on the jobs of the continuous integration with GCC
for 32-bit ARM and for arm64, with Clang for arm64 and with Visual C++ for x86),
but GCC 13 for POWER9 compiles `(a > b) ? a : b` into `xsmaxcdp`, whose result
for a +0 and a −0 is its first operand (the lower bound was −0 on the POWER9
jobs under QEMU, and the assembly of Compiler Explorer shows six `xsmaxcdp` in
the product and no other maximum; not run on a processor). The lower bound of `[-1, 0] * [-1, 0]`
is therefore +0 with the SSE2 intervals, −0 with the NEON ones, and +0 or −0
with the FPU ones, by the compiler and the target (+0 and −0 are the same
number: `==` and `<` do not see it, and a program does not read it); so is the
upper bound of `[-1, 0] * [0, 1]`. The sign of the zero bound of a quotient and
of a square does not depend on a tie, and is fixed: `[0, 1] / [-2, -1]` has the
upper bound −0 (the zero bound of the dividend is divided by a number whose
sign the divisor's bounds choose), and `sqr(interval(-1, 2))` has the lower
bound +0, which a selection of a constant sets. The other bounds and the flags
are those of the former code, as
`tests/tools/arith` (the four rounding directions of the caller) and 1.2
million random operands of every kind, with and without the mode that flushes
the subnormals to zero, show: `x * y` computes every corner product, as the
SSE2 and the NEON intervals do, so that a corner that is not a bound of the
result and underflows raises the underflow exception (`FE_UNDERFLOW`) which the
former code did not, for 135 808 of the 1.2 million `x * y`, and a corner that
overflows raises the overflow exception (`FE_OVERFLOW`) for 23 672 more, whose
result has an infinite bound all the same; no operation raises the
invalid-operation or the division-by-zero exception it did not.

### The control registers of x86 processors

A 32-bit x86 processor has two units that round, each with a direction of its
own: the x87 unit, in the field RC of its control word (bits 11 and 10), and the
SSE instructions, which compute GAOL's doubles, in the field RC of MXCSR (bits
14 and 13), where the modes that flush the subnormals to zero are too (FTZ, bit
15, and DAZ, bit 6). Both have to be upward: the square root and the `fma()`
of a C library, and a `long double`, follow the direction of the x87 unit (the
elementary functions of CORE-MATH read MXCSR, as on x86-64, after having read
the one of the x87 unit with `fegetround()`: the one of glibc, and `-1` with the
C runtime of Windows when the two differ), and the addition that shows the
direction elsewhere sees the SSE instructions only.
Each operation therefore reads the two registers, the control word with `fnstcw`
and MXCSR with `stmxcsr`, in one asm statement (inline assembly with Visual
C++), where it called `fegetround()` and read MXCSR (GAOL v5). A GAOL built
for a processor without SSE2 (`GAOL_USING_X87_UNIT`, GAOL v5) computes its
doubles on the x87 unit, and with GCC reads and writes its control word alone:
MXCSR, which the processors before the Pentium III have not, rounds none of its
doubles there, and is left as it is. With Visual C++, MXCSR is read and written
with the control word where the processor has it (`cpuid`), as with
`/arch:SSE2`: the C runtime computes its own functions with SSE2 there, and its
`fegetround()` gives -1 when the two units differ. Computing on the x87 unit,
GAOL writes the field RC of its control word alone, and leaves its field PC, the
precision of the unit, as the program has it: 64 bits by default with glibc, and
53 with Visual C++; at either precision, CORE-MATH gave no wrong result rounded
upward at 2.4 million random arguments (GCC 12.2). A program may set 24 bits
(Direct3D 9 does, unless it is given `D3DCREATE_FPU_PRESERVE`): 93 % of the
results of CORE-MATH rounded upward are then wrong, and so are the bounds of
GAOL (see [Building GAOL](building.md#what-the-configuration-decides)). The call
of `fegetround()` took about 80 ns with Visual C++ for x86: `x + y` took 81 to
100 ns, and a line of 15 additions 1 211 to 1 546 ns, in the step of the
continuous integration that runs `gaol_performance`. The registers are written
(`fldcw`, `ldmxcsr`) only when the direction of one is not upward or a flush
mode is set, and the one that differs only; MXCSR is written once for the
direction and the flush modes. With `GAOL_PRESERVE_ROUNDING`, an operation reads
them once at its start, and writes back at its end what it found, in the
register that differs from what the operation left: a program that computes
upward already, with the flush modes clear, pays no write. The SSE2 operations
(`+`, `-`, `*`, `/`, `sqr()`...), which use no x87 instruction, keep MXCSR alone
with `GAOL_PRESERVE_ROUNDING` and leave the x87 unit as it is, and write it only
if it is not upward with the flush modes clear, and give back what they found
only if it was not (GAOL v5): a program that computes upward already pays no
write there either, `x + y` taking 1.7 ns rather than 8.2 and `x * y` 2.5 rather
than 8.3 (GCC 15.2, an i7-1185G7, the best of 15 runs of a loop; a program to
nearest pays 0.2 ns more, 8.4 for `x + y`). `round_upward()`, `round_nearest()`
and `round_downward()` write the register whose direction is not the one they
set (both, as `fesetround()` does, when neither is), and `gaol::cleanup()` and
`gaol::restore_rounding()` set back the direction that `gaol::init()` found in
each unit. The values are those of the hardware (0x0800 for upward in the
control word, 0x4000 in MXCSR), not the `FE_*` constants of `<fenv.h>`, which
are 0x0400 and 0x0800 for downward and upward with glibc and 0x0100 and 0x0200
with the C runtime of Windows and with mingw-w64 13 and later.

An x86-64 processor has the two units too, and GAOL reads and writes their
registers itself there, as above, where it restores a direction
(`GAOL_PRESERVE_ROUNDING`, `gaol::cleanup()`, `gaol::restore_rounding()`, and
the operations that set the direction to nearest and back: `midpoint()`,
`chi()`, the writing and the reading of an interval), rather than call
`fegetround()` and `fesetround()` (GAOL v5; mingw-w64 alone did so before),
which write both registers whatever they hold, and then
MXCSR once more for the direction of the SSE instructions: three writes and a
call, where a program that computes to nearest needs one and a program that
computes upward none. The register that differs is written only, with `fldcw`
or `ldmxcsr`, which keep the flags; Visual C++ for x64, which has no inline
assembly and uses no x87 unit, reads and writes MXCSR alone. mingw-w64 had its
reasons: from version 13, `fegetround()` joins the fields RC of the two units
by OR, which is the direction of both only where they agree (to nearest and
upward give upward, `FE_DOWNWARD | FE_UPWARD` is `FE_TOWARDZERO`), and
`fesetround()` clears the six exception flags of MXCSR when it changes its
value, so that the program's flags were lost in `midpoint()`, `chi()`, and the writing
and the reading of an interval with `GAOL_PRESERVE_ROUNDING`, and in
`gaol::cleanup()` and `gaol::restore_rounding()` with it or without it.

## Flush-to-zero and denormals-are-zero

Processors have modes that flush the subnormal numbers, those below 2^-1022 in
magnitude, to zero. On x86, the flush-to-zero (FTZ) and denormals-are-zero
(DAZ) modes of the SSE instructions, two bits of the control register MXCSR,
make every subnormal result a zero (FTZ) and read every subnormal operand as a
zero (DAZ), in the comparisons too; on ARM, the mode FZ of the control
register (FPCR, FPSCR) does both. With one of them set, the bounds of every
operation with a subnormal result or operand miss the exact result, whatever
the rounding direction: `interval(1e-300) * interval(1e-20)` is [0, 0], and so
are `sqr(interval(1e-160))` and `interval(3e-308) - interval(2.9e-308)`.

They are set by a program linked with `-Ofast`, `-ffast-math` or
`-funsafe-math-optimizations`: GCC and Clang then link `crtfastmath.o`, on x86
and on ARM Linux, whose constructor sets them for the whole program. GCC links
it last, and it runs after GAOL initialized itself; Clang links it first, and
the initialization of a static GAOL, which follows, clears the modes again,
unless GAOL is built with `GAOL_PRESERVE_ROUNDING`, or is a shared library,
initialized before the program. `-fno-fast-math` does not always prevent it: it
keeps `crtfastmath.o` out of the link when
it comes after `-ffast-math`, but not after `-Ofast` (GCC 9.4 and 13 and
Clang 18 link it all the same, and the `#error` of `gaol/gaol_config.h`
against `-ffast-math`, which `-Ofast` raises, is silenced) nor, with GCC 9.4
and 13, after `-funsafe-math-optimizations`. Loading a
plug-in or a Python module built with `-Ofast` sets the modes too, when it is
loaded, where its compiler linked `crtfastmath.o` into it: Clang 18 does, GCC
did before version 13.

**Linking a program that uses GAOL with `-Ofast`, `-ffast-math` or
`-funsafe-math-optimizations`, or loading code built with them, makes the
bounds wrong**, and GAOL defends itself:

- On x86 processors, and on ARM processors with GCC and Clang and with the NEON
  intervals of Visual C++, each operation
  of GAOL that computes bounds clears the modes when it starts, in the check
  that sets the rounding direction upward: the check is one comparison with a
  subnormal number, which shows the modes as well as the direction (see
  [The rounding direction](#the-rounding-direction)), or, with a 32-bit x86
  processor, a read of the control word and of MXCSR (see
  [The control registers of x86 processors](#the-control-registers-of-x86-processors)),
  or, with the NEON intervals, a read of FPCR, which holds both; the modes stay
  cleared for the rest of the program, as the rounding direction stays upward.
  The check comes before the operation reads, compares or copies a bound, the
  test of the empty set aside, and the compiler is kept from making a
  comparison before it, which it would do, not knowing that the check changes
  how a subnormal compares: with GCC 13 at `-O3`, `asinpi()` compared the
  bounds it had read with 0 before its check, and with the modes set
  `asinpi(interval(100*2^-1074))` was [32*2^-1074], above the exact value. With
  `GAOL_PRESERVE_ROUNDING`, each operation sets the modes back as it found
  them, once it has made its result, its maxima and minima of bounds included.
  The bounds of every operation that makes the check are then the ones it gives
  with the modes cleared, the tightest ones, and the modes are cleared, or set
  back, after it (GAOL v5, checked for each of them by
  `tests/rounding_direction.cpp`). `gaol.pc` and `gaol::gaol` gave the link
  `-mno-daz-ftz` too, where the compiler takes it (GCC 13 and Clang 20 for x86),
  which keeps `crtfastmath.o` out of it; they no longer do (GAOL v5), as this is
  enough, and the only defence against a plug-in, which sets the modes after GAOL
  initialized itself, and with the other compilers. A program may give the option
  to its own link, for its own subnormal numbers. On an Intel Xeon of the Cascade
  Lake generation, with Clang 18, an addition with a subnormal operand and
  result took as long as one of normal numbers (1.2 ns in a chain of dependent
  additions), as on the Intel i7-1185G7 of the review of 2026-09-27, and the
  check as long as the one of the direction alone, 1 + 2^-60, in front of the
  addition of two SSE2 intervals. Through the library (`gaol_performance`,
  medians of 9 interleaved runs), `x * y` took 4.0 ns rather than 3.4 ns,
  `sqrt` 11.0 ns rather than 10.3 ns and `pow(x, 3)` 13.7 ns rather than
  13.0 ns, and as long with the same check made of a normal number: the cost
  of its second addition, not of the subnormal; `x + y`, `x - y`, `x / y`,
  `sqr`, `exp`, `log`, `sin` and `cos` stayed within the noise of the
  machine. Some x86 processors take a microcode assist, of the order of a
  hundred cycles, for an operation with a subnormal operand or result: each
  operation would pay it there. `gaol_performance` (`tests/performance.cpp`)
  prints the time of the check and of the same check made of 2^-60, a
  normal double: on the 68 jobs of the continuous integration that run on
  processors (x86-64, i386, arm64 and armhf, under Linux, Windows and macOS,
  Rosetta 2 included), the first took 0.35 to 1.43 ns and the second 0.40 to
  1.38 ns, the two differing by -0.63 to +0.44 ns, either way from one job
  to another: none of these processors took such an assist (GAOL v5). Under qemu
  (ppc64le, riscv64, s390x), both took 25 to 83 ns.

On the other processors (POWER, s390x, RISC-V, MIPS...), whose FPU intervals
use the generic `round_upward()` of `gaol/gaol_fpu_fenv.h` (a call to
`fesetround(FE_UPWARD)`, whose return value is not read), this defence does not
exist (GAOL v5): the mode NI (non-IEEE) of the FPSCR of POWER and the bit FS
of the FCSR of MIPS, modes of the kind of FTZ and DAZ that may flush the
subnormal numbers, are not cleared, and a program that sets them may get
bounds that miss the exact result for subnormal operands and results. What
they do depends on the processor, whether the toolchains of these processors
set them in a program linked with `-Ofast` was not checked, and nothing of
GAOL was tested with them set.

The functions that only read, compare or copy the bounds of an interval make
no check, which made each of them 3 to 4.5 ns slower in a micro-benchmark on
an Intel i7-1185G7, two to three times the constructor or `certainly_le()`:
they compare the bounds as bounds, whatever the modes (GAOL v5). A mode that reads a subnormal
operand as a zero (DAZ, FZ) can make two different doubles compare equal,
both zero or subnormal, but never puts two doubles in the wrong order: the
doubles are compared first, and only where they compare equal are they
compared as integers, by their bits, which no mode changes. These functions
are the constructor from two bounds, the relations (`set_contains()`,
`certainly_le()`, `set_eq()`, `is_zero()`, `lexicographic_less`...), the
intersection `&` and the hull `|`, `max()`, `min()`, `abs()`, `sign()`,
`floor()`, `ceil()`, `integer()` and the other roundings to an integer,
`invabs_rel()`, `mig()`, `mag()`, `is_canonical()`, `feven()`,
`nb_fp_numbers()`, and `inf()` and `sup()` of `gaol_ieee1788`; the roundings
to an integer round a subnormal bound from its bits, which musl's `floor()`
and `ceil()` would return as it is. They give the results they give with the
modes cleared, and leave the modes as they found them, writing nothing to
the control register, with `GAOL_PRESERVE_ROUNDING` or without. On the Intel
i7-1185G7, with Clang 18 (`gaol_performance`, medians of 9 interleaved runs),
this left the constructor as fast as before, and made `x <= y`,
`x.set_contains(y)`, `x &= y` and `x | y` 0.5 to 0.8 ns slower, and
`floor()` 1.7 ns (inline then; a function of the library since, as `ceil()`,
`integer()`, `trunc()` and the two roundings to the nearest integer: GAOL v5).
Before, under
denormals-are-zero, `max()` of `interval(3*2^-1074, 100*2^-1074)` and
`interval(200*2^-1074)` was the first one, `abs(interval(-1e-309, -1e-310))`
stayed negative, `interval(2^-1073, 2^-1074)` kept its bounds in the wrong
order, and the hull `|` of the same two intervals, inline in the headers of
GAOL, depended on how the compiler of the program arranged its comparisons. With
a constant bound in the program, a subnormal one or 0, some were still wrong, the
compiler reading the constant in the place of the bound that the processor finds
equal to it: `x | interval(0x32p-1074, 0x64p-1074)` was [200, 200]·2^-1074 for x =
[200]·2^-1074 under denormals-are-zero with GCC 11 to 16, with Clang 17 and 18
without `-frounding-math`, and with Visual C++ for 64-bit ARM; it is
[50, 200]·2^-1074 (GAOL v5). The comparisons of doubles of the program itself stay
those of its compiler, which those of GAOL tell nothing: after a test of the program
`a < C`, the lower bound of `interval(a, C)` was read as `C` with GCC 15, for a
subnormal `a` below `C`, `is_empty()` telling it `a <= C` (GAOL v5).
`midpoint()`, `split()` and `chi()`, which compute, and the writing of an
interval (`operator<<`, `intervalToText()`) make the check, which clears the
modes, or sets them back after them with `GAOL_PRESERVE_ROUNDING` (1.3 ns
more for `midpoint()`): the
midpoint of `interval(2*2^-1074, 4*2^-1074)` was 0, outside it, and a
subnormal upper bound was written rounded to nearest, below the bound, where
gdtoa (FreeBSD, macOS) and the Debug runtime of Visual C++ write it 0
(`tests/rounding_direction.cpp` checks all of them).

What remains: the reader, which makes no check of the modes, takes the
numbers apart by their bits, and compares the two numbers of `<a, b>`, which
have to be the same double, by theirs too (GAOL v5), so that under
denormals-are-zero `<0x1p-1070, 0x1p-1071>` is refused, as without it. The unary
minus makes no check either, but it only exchanges the stored bounds, which
the modes do not change, as they do not change the test of the empty set,
made before the check
of every operation (an operation with an empty operand may return before its
check, the modes left as it found them), nor the test by which `hausdorff()`
returns +oo before its check when a bound is infinite in one of its two
intervals only. The modes of other processors, and
of ARM with the FPU intervals of Visual C++, are neither checked nor cleared, though the functions
above compare the bounds right there too, and `operator<<` writes a subnormal
bound outward, as 2^-1022 away from zero and 0 toward it; GCC links
`crtfastmath.o` for none of the other processors GAOL is tested on. Link a
program that uses GAOL without these options, or with `-mno-daz-ftz`, and
compile the code that needs them apart from it.

## The floating-point exceptions

GAOL computes with the floating-point exceptions masked, as a program starts,
and leaves them so: an operation that raises one only sets its flag. **A
program that enables them (`feenableexcept()` of glibc, `_controlfp_s()` of
Visual C++, `fesetenv()` with an environment that traps) disables them while
GAOL computes**, and enables them again afterwards if it wants them: GAOL's
operations raise some, as listed below, and the processor then stops the
program (with SIGFPE on Linux) instead of letting the operation give its
bounds.

- `log([0, 1])`, which is `[-oo, 0]`, raises the divide-by-zero exception;
  `[1e308]*10`, which is `[DBL_MAX, +oo]`, raises the overflow exception.
- With the AVX-512 path (see [The AVX-512 path](#the-avx-512-path)), `+`,
  `-`, `*`, `/`, `sqr()`, `sqrt()` and the integer powers it takes raise no
  flag of IEEE 754: `[1e308]*10` raises no overflow exception there, and
  `x + y` no inexact one (GAOL v5). Their check of the flush modes,
  2^-1060 + 0, is exact, but where flush-to-zero alone is set: the sum,
  flushed to zero, then raises the underflow and the inexact exceptions, as
  the check of the other operations does. An empty operand takes `sqrt()`
  and the integer powers but the square off the path, and they then raise
  the inexact exception as the other operations do: without
  `GAOL_PRESERVE_ROUNDING`, where the rounding direction is checked with an
  addition, and with it when the fused multiply-add instructions are left
  out, where it is checked so too and these powers are never on the path
  (measured with GCC 15.2 on an Intel i7-1185G7 for `sqrt()`,
  `pow(x, 3)` and `pow(x, -3)` of the empty set; with
  `GAOL_PRESERVE_ROUNDING` and these instructions, they raise none).
- Reading a number above the largest double (`1e400`, `1.8e308`, `0x1p1024`)
  raises no overflow exception (GAOL v5): the reader gave it to `strtod()`,
  which computes +oo and raises it, so that `1e400*0`, which is `[0]`, raised
  the flag that stands for an infinite bound, and a program that had enabled
  the exception died while it read. The interval read is `[DBL_MAX, +oo]`; an
  operation on it raises the flag where its own result overflows (`1e400*2`,
  `exp(1e400)`), as for any other interval. Nor does the reading of a number
  below the least normal double (`1e-310`, `1e-400`, `0x1p-1075`) raise the
  underflow exception, which `strtod()` raises when it rounds such a number to
  a subnormal or to 0. A program for 32-bit x86 that enabled that exception may
  still die where a function that is not inlined, `x.left()` without
  optimization (`-O0`, or `-fno-inline`), returns a subnormal: it is in a
  register of the x87 unit, whose store signals every subnormal, in any program
  (GAOL v5); with a GAOL built for a processor without SSE2
  (`GAOL_USING_X87_UNIT`), every double is computed there and stored from
  there, and the reading of such a number dies too.
- Almost every operation, but those of the AVX-512 path, raises the inexact
  exception: most bounds are rounded results, and where GAOL checks the
  rounding direction with an addition, 1 + 2^-60 or 1 + (2^-1060 + 0), whose
  result is inexact (see [The rounding direction](#the-rounding-direction)),
  even an operation whose bounds are exact raises it. On x86-64, the addition
  of the subnormal 2^-1060 also raises the denormal-operand flag of the SSE instructions, which is none
  of the five flags of IEEE 754 (not in `FE_ALL_EXCEPT`), and its exception
  stops the program where the program enabled it; and with flush-to-zero set,
  the sum 2^-1060 + 0, flushed to zero, raises the underflow exception
  (`FE_UNDERFLOW`) too, before the check clears the mode (GAOL v5). With the
  NEON intervals the check is a read of FPCR (see
  [The NEON intervals](#the-neon-intervals)), which raises no flag: `+`, `-`,
  `/` and `sqrt()` raise the inexact one only when a bound they compute is
  rounded, `*`, `sqr()` and `pow(x, 2)`, which is `sqr()` (GAOL v5), also when
  a corner product that is not a bound of the result is (`[-a, 128] * [-a, 4]` for a = 1 + 2^-52 has the exact bounds
  −128a and 512, and the corner a² is rounded) (GAOL v5).
- An empty operand raises no invalid-operation exception, though the bounds
  of the empty interval are NaN (GAOL v5): every operation, relation, function
  and output of `gaol::interval` and of `gaol_ieee1788` takes it without
  raising that exception. `is_empty()` and the relations compare the bounds
  with the quiet comparisons of `<cmath>` (`std::islessequal()`...), each one
  instruction, as `<=` is, with GCC and Clang on x86-64, and so does the first
  comparison of the constructor `interval(l, r)`, which gives the empty set
  for NaN bounds. With Visual C++, where these are calls to the C library,
  which made `x * y` and `sqrt()` 34 to 61% slower on x64, GAOL compiles them
  itself into the same instruction, `ucomisd`, on x64 and on x86 with SSE2;
  on arm64 they stay calls. With the invalid-operation exception enabled, `is_empty()`
  of an empty interval killed the program, and so did about 50 operations
  with an empty operand, which compared its NaN bounds: `x & y` for an empty
  `y`, `sqrt`, `exp`, `min`, `max`, `floor`, `set_contains()`,
  `set_disjoint()`, the output of the empty set...; and `interval::emptyset()`
  itself in a build without optimization. A NaN the program gives GAOL, the
  empty set for `interval(d)`, raises it no longer either: `interval(NAN)`,
  `interval(NAN, 1)`, `x = NAN`, `x += NAN` (and `-=`, `*=`, `/=`, `%=`),
  `x &= NAN`, `x <= NAN` and `pow(x, NAN)` compared it with `<` or `<=`. An
  empty operand may still raise the inexact exception: the sum of two empty
  intervals does where GAOL checks the rounding direction with an addition.
  The vector comparisons of 64-bit ARM (`fcmgt`, `fcmge`) signal the invalid-operation
  exception on a NaN: the NEON operations tell the empty set, the infinite
  bounds and the zeros from the bits of the bounds, and compare no bound as a
  double before they know it is no NaN.
- A compiler may compile a quiet comparison into a signaling one, or compute
  a comparison that follows a test of the empty set before it, and GAOL is
  written against the cases seen. GCC turns a choice made on a quiet
  comparison into a conditional move with a signaling comparison on 32-bit ARM
  (`vcmpe`, GCC 12 to 14;
  [GCC bug 52258](https://gcc.gnu.org/bugzilla/show_bug.cgi?id=52258) is of
  this kind) and on POWER9 (`xscmpgedp`, GCC 13 with `-mcpu=power9`): there
  `is_empty()`, the intersection and the constructors of the FPU intervals
  tell NaN bounds with `std::isunordered()` first, which stays quiet, so that
  the choice a program makes on `is_empty()` (`x.is_empty() ? a : b` for an
  empty `x`), `x &= y` for an empty `y` and `floor()`, `max()`... of an empty
  interval raise nothing (the armhf jobs of the continuous integration and a
  POWER9 job under qemu check them, built for size too, where GCC calls the
  intersection rather than inlining it). GCC 9.4 at `-O3` computed the comparisons of the
  bounds of `x &= y` before its test of the empty set, in a loop of
  intersections: they are quiet ones. And GCC vectorizes loops of comparisons
  of bounds into vector comparisons that raise the exception for an empty
  element: GCC 9.4 and 13 where AVX is on (`-mavx`, or `-mfma`, which the
  three builds give where the processor has FMA) and GCC 13 to 15 for 32-bit
  x86 with SSE2 alone (MinGW-w64) make the quiet comparisons signaling
  predicates (`vcmpnlepd`, `cmpnlepd`...), GCC 14 for POWER8 uses `xvcmpgedp`,
  and GCC 11 to 15 for 64-bit ARM compute the second and third comparisons of
  the constructor for an empty element too. GCC 12 to 15 make a signaling
  predicate (`cmpnltpd`) of the negation of `x.is_entire()` too, with the FPU
  intervals, where `left() == -oo` is compared, and Clang 14, without
  `-frounding-math`, made signaling comparisons with +oo (`cmplesd`) of the
  tests of both bounds, in a choice of doubles made on `x.is_entire()`, with
  the SSE2 intervals: `is_entire()` tests the bits of the bounds, with every
  compiler (GAOL v5). With GCC and the FPU or the NEON
  intervals, on every processor, the bounds `is_empty()` compares, those of the relations
  that do not call it (`straddles_zero()`, `set_contains(d)`...) and the
  doubles given to the constructors go through an empty asm statement, which
  keeps GCC from vectorizing such loops: loops of `x.set_contains(d)` and of
  `x.straddles_zero()` took 0.8 and 1.3 ns per element rather than 0.5 ns with
  GCC 13 on x86-64, about as long as with GCC 9.4, which did not vectorize
  them and took as long as before. Clang, in a program compiled without
  `-frounding-math`, as one is with `GAOL_PRESERVE_ROUNDING` or without
  `gaol::gaol`, `gaol.pc` and `gaol_dep`, makes signaling predicates of the
  quiet comparisons of `<cmath>` too (`cmplesd`, `cmplepd`, and `fcmge` on
  64-bit ARM): the comparisons of the headers are the intrinsics of `ucomisd` on
  x86 and an asm statement of `fcmp` on 64-bit ARM, elsewhere the bits of the
  two doubles are compared as integers, and `tests/rounding_direction.cpp`,
  compiled without the flag, passes (GAOL v5). A
  choice the program makes on a relation, `x.set_contains(y) ? a : b`, and a loop of relations other than those of
  `tests/rounding_direction.cpp` are not known to raise the exception, but
  nothing keeps a compiler from compiling them so.
- Nonempty operands raised the invalid-operation exception as well, and the
  cases found no longer do (GAOL v5): with the SSE2 intervals, multiplying a
  zero bound by an infinite one did, `[0]*[1, +oo]` and `[0, +oo]*[0]` (the
  FPU intervals gave the same product without it), and through that product
  `pow([1], [1, +oo])`; `pow` did in every build, through CORE-MATH's `pow`,
  for an exponent of extreme magnitude (`pow([1, 2], [4.9e-324])`,
  `pow([1, 2], [1e-300])`, an exponent interval with a bound near `DBL_MAX`
  such as `[1e300, 1e308]`), which the CORE-MATH of GAOL v5 no longer does, and
  for a power next to the largest double (`pow([2], [1023.9999])`,
  `pow([0x1.000003f82a1fp+0], 3000000001LL)`), where CORE-MATH multiplied its
  first approximation by 2^1024, an infinity, and computed Inf - Inf (changed
  in the vendored sources, see [3rd/README.md](../3rd/README.md)); and with
  the SSE2 intervals, `div_rel(K, J, I)` did where it divided an infinite
  bound of `K` by an infinite bound of `J` in a half of the register it did
  not keep (`div_rel([2, +oo], [-oo, 2], I)`), and raised the
  division-by-zero exception where it divided a bound by a zero one there
  (`div_rel([-2], [-2, 0], I)`), and so did the division, the relational
  division and the inverse of a divisor with a zero bound (`[1, 2]/[0, 2]`,
  `[1, 2]%[-2, 0]`, `inverse([0, 2])`, `pow([0, 2], -1)`). This list is not
  exhaustive.
- The overflow and the division-by-zero exceptions are no longer raised for a
  result that has no infinite bound (GAOL v5). Some functions computed beyond
  the largest double on the way, or divided by zero, and raised them for a
  finite result, the empty set included: `sqrt([1, DBL_MAX])`,
  `nth_root([DBL_MAX], 3)` and the roots of order 4 and more, and the relational
  `sqrt_rel()` and `nth_root_rel()` (the product that proves a root exact is
  2^1024 for the square root of `DBL_MAX`), `sin([-1, DBL_MAX])` and `cos()`
  (the width of the interval), `tan([DBL_MAX])` (x + pi/2),
  `div_rel([1], [2^-1074, 1], [1, 2])` (the quotient by a divisor next to
  2^-1074), `atan_rel()`, `atan2_rel_x()` and `atan2_rel_y()`, `pow_rel()` and
  `pow_exponent_rel()` (the powers beyond the largest double that their searches
  try, the exponents next to 2^-1074, and, for `pow_rel()` and `powRev1()`, the
  step of Newton's method toward a root just above the largest double,
  `pow_rel([2^-1022, 0.5], [-0.998046875], [1, 10])`), and `atanh_rel()`
  (atanh at -1 and 1). A quotient, a product or a power that would overflow is
  the infinity, or the largest double, that the operation gives, without being
  computed, where it is only an intermediate value: the exceptions still tell
  an infinite bound of the result, as above. This list is not exhaustive
  either, and the tests check these functions and the others of the same kind
  on operands next to the limits of the doubles
  (`tests/rounding_direction.cpp`).

An empty operand, and the nonempty operands tested, raising no
invalid-operation exception therefore does not make that exception safe to
leave enabled: every exception stays disabled while GAOL computes.

The flags tell nothing of the results: after most operations of GAOL,
`fetestexcept(FE_INEXACT)` is raised whatever the result (not after `-x`,
`abs()`, `&`, `|`, `floor()`, `max()` or `min()`, which round nothing and
check no rounding direction, nor after `+`, `-`, `/` and `sqrt()` with the
NEON intervals when their bounds are exact, nor after the operations of the
AVX-512 path), and `FE_OVERFLOW` or `FE_DIVBYZERO` stands for
an infinite bound of the interval, or for the infinite width of a finite one
(`interval(-DBL_MAX, DBL_MAX).width()`), not for an infinite number the program
computed, and an infinite bound does not always raise them (`interval(1, 2) /
interval(0, 2)`, which is [0.5, +∞], raises none): `midpoint()` and
`mid()` of `[DBL_MAX]`, which overflowed the sum of the bounds, raise none
(GAOL v5). IEEE 1788-2015 leaves the flags of its operations unspecified. A
program that reads them for its own computations clears them
(`std::feclearexcept(FE_ALL_EXCEPT)`) just before, and reads them before its
next operation of GAOL.

GAOL's initialization, which runs before `main()`, sets the default
environment (`fesetenv(FE_DFL_ENV)`), which masks every exception, unless GAOL
is built with `GAOL_PRESERVE_ROUNDING`: the initialization then leaves the
whole environment as it found it, and an exception a static object enabled
before it stays enabled. A program enables the exceptions in `main()` or later,
whichever the build, not in a static object initialized before GAOL.
`gaol::cleanup()` leaves the exceptions and the flags as they are, and so does
every operation, whichever way GAOL is built: it leaves the exceptions the
program enabled enabled, and the flags it raised raised, and adds the flags it
raises itself. With `GAOL_PRESERVE_ROUNDING` and the SSE2 intervals, `+`, `-`,
`*`, `/`, `%`, `div_rel()`, `sqr()`, `inverse()`, the integer powers and
`+= d`, `-= d`, `*= d`, `/= d`, `%= d` wrote the SSE control register whole,
every exception masked and every flag cleared: an exception the program had
enabled was masked again by the first of these operations, and the flags it
had raised were lost (GAOL v5, checked by `tests/rounding_direction.cpp`).
