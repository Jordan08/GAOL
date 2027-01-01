<!-- Copyright (c) 2026 ENSTA, France

     By: Jordan NININ (created 2026-09-20)

     GAOL is a software distributed WITHOUT ANY WARRANTY. Read the associated
     COPYING.LIB file for information. -->
# Building GAOL

Part of the documentation of [GAOL v5](../README.md#documentation).

GAOL computes its elementary functions with
[CORE-MATH](https://core-math.gitlabpages.inria.fr/), whose sources are in
`3rd/math-core` and are compiled into `libgaol` itself: **there is no
mathematical library to install, to find or to link along with GAOL**, and no
choice to make. See [3rd/README.md](../3rd/README.md) for the version taken and
what differs from it.

The bounds GAOL computes are the same on every architecture and with every
compiler, and they are the tightest ones (see
[Accuracy of the operations](accuracy.md)).

The CMake build is the one to use; the autotools and meson builds of GAOL are
kept for those who use them.

## The version of GAOL

The file `VERSION.txt` holds the version of GAOL, three numbers without
leading zeros such as `5.0.0`, and nothing else: the three builds read it, and
it is the only file to change for a new version (GAOL v5). It is not named
`VERSION`: the root of the sources is on the include path of the three builds,
and on file systems that ignore case (macOS, Windows), `#include <version>`,
which the headers of libc++ write, would find it instead of the standard
header.

- CMake reads it before `project()`, which gives it to `PROJECT_VERSION`, with
  `gaol_read_version()` of `cmake/gaol_version.cmake`; a change of
  `VERSION.txt` configures again. Where GAOL is the project built,
  it reads the line `PACKAGE_VERSION=` of `configure` too, and warns when it
  configures that `configure` was generated for another version than
  `VERSION.txt` holds: the archive of the sources that CPack makes holds
  `configure` as it is committed (see
  [below](#the-archive-of-the-sources-and-the-packages)). It says nothing for
  a tree without `configure`, or with a `configure` that has no such line.
- meson reads it in `project()`, with Python (see [With meson](#with-meson)
  for the Python it takes), which works with meson 0.53 as with later ones
  (`version: files()` needs meson 0.57); a change of `VERSION.txt` configures
  again.
- `configure` reads it when it runs, whence all that follows, and make runs it
  again when `VERSION.txt` changes (`CONFIG_STATUS_DEPENDENCIES` of
  `Makefile.am`). Only what `AC_INIT` writes when autoconf generates
  `configure` (`configure --version`, `configure --help`,
  `config.status --version` and the head of `config.log`) keeps the version of
  the last generation: `configure` is committed, and is to be generated again
  before a new `VERSION.txt` is committed, with the versions of autoconf,
  automake and libtool given [below](#with-autotools) and
  `AUTOHEADER=true autoreconf` (without `--force --install`, the other files
  stay as they are committed; `configure.ac` includes `VERSION.txt` with
  `m4_include`, so that autoconf sees its change despite its cache,
  `autom4te.cache`). Until then, `configure` configures GAOL with the version
  of `VERSION.txt` and warns, twice, that it was generated for another one, and
  the continuous integration fails (`.github/workflows/build-systems.yml`
  compares `configure --version` with `VERSION.txt`). With
  `--enable-maintainer-mode`, `make` generates `configure` again itself, and
  runs no autoheader over `gaol/gaol_configuration.h.in`, which is written by
  hand.

From `VERSION.txt` come the macros `GAOL_MAJOR_VERSION`, `GAOL_MINOR_VERSION`,
`GAOL_MICRO_VERSION` and `GAOL_VERSION` of `gaol/gaol_configuration.h`
(`gaol_core::version_major`... of `gaol/gaol_version.h`), the shared library
`libgaol.so.<major>.<minor>.<micro>` and its soname `libgaol.so.<major>`,
the `Version` of `gaol.pc`, `gaolConfigVersion.cmake` (`find_package(gaol
<version>)` takes a version of the same major number, not older than the one
asked for), the names of the archive and of the packages of CPack, and the
`\version` of the manual of GAOL v5. Each build refuses a
`VERSION.txt` that does not hold three numbers without leading zeros, which
the macros write as C integers, and the three read it by the same rules, as
autoconf does for `configure --version`. The blanks and empty lines around
the version are ignored, the blanks being the six of ASCII (space, tab, line
feed, vertical tab, form feed and carriage return, the CR of the line ends of
Windows), not those of Unicode such as a no-break space; so is a UTF-8 byte
order mark (the bytes EF BB BF) at the start of the file, which some editors
of Windows write. The message of a build that refuses the file quotes
what it read and gives the first bytes of the file in hexadecimal,
`VERSION.txt holds "5.0.x" (bytes in hexadecimal: 35 2e 30 2e 78 0a), where it
should hold the version of GAOL...`, which show what the quotation may hide:
CMake and configure quote a second byte order mark, or a zero-width space, as
it is, and it cannot be seen (meson writes it `\ufeff`, `\u200b`). A file of
UTF-16 characters, which Windows PowerShell 5 writes for a redirection
(`"5.0.0" > VERSION.txt`), is not decoded but refused, whether it starts with
its byte order mark (FF FE, FE FF) or not (it then holds NUL bytes, which a
text file does not hold): the message gives its bytes
(`ff fe 35 00 2e 00`...) and ends with
`the file is UTF-16: save it as UTF-8 or ASCII`, or, without the mark,
`the file holds a NUL byte as UTF-16 does: save it as UTF-8 or ASCII`. The
test `version_file` (`ctest -R version_file`) checks the reading of CMake,
and `.github/scripts/version-file.sh configure|meson|autoconf`, which the
continuous integration runs on a copy of the sources, those of configure,
meson and autoconf.

A program compiled with the headers of the released GAOL 5.0.0 to 5.0.2 is to
be compiled again with those of this library, shared or static: the inline
integer powers of those headers, `gaol::pow(x, n)` and `gaol_ieee1788::pown(x,
n)` of an integer n of any type (`int`, `unsigned`, `long`...), call
`gaol_core::gaol_pown()` or `gaol_core::gaol_uipow()`, which the library no
longer has, although the soname of the shared library is the same
(`libgaol.so.5`). On Windows, linked with the static library (always the case
with Visual C++), the linker may also refuse the older objects that hold a copy
of a function that was inline in 5.0.x and is in the library now: `width()`,
`rad()`, `mid_rad()`, `is_an_int()`, `floor()`, `ceil()`, `integer()`,
`trunc()` and `round_ties_to_away()`. On ELF, the older copy is a weak symbol
that the definition of the library overrides; on PE/COFF, it is a COMDAT copy,
which the linker does not reconcile with an ordinary definition. With
MinGW-w64, the GNU linker says for instance `multiple definition of
gaol_core::interval::mid_rad(double&, double&) const`, and LLD `duplicate
symbol` (GAOL v5).

A program compiled with the headers of GAOL 5.0.0 to 5.2.x and linked with the
shared library of this one is to be compiled again too, and nothing says so:
an interval is trivially copyable (GAOL v5), and the functions of the library
that return one, or a `std::pair` of two (`bisect()`), return it in registers
where they returned it through memory, at an address the caller gave, with the
System V ABI of x86-64 (Linux, macOS), on 64-bit ARM (Linux, macOS), and, with
the FPU intervals, on 32-bit ARM with hardware floating point, ppc64le and
RISC-V. The names of the functions and the soname of the shared library are
the same: such a program loads the library and gets wrong results. Windows,
32-bit x86 and a program compiled again with the static library are not
concerned by that. On every system, though, such a program that subtracts
SSE2 or NEON intervals does not run with the shared library of this one:
its `x - y` and `x -= y` called `gaol_detail::sub_bounds()`, which the library
no longer has (the operators call `add_bounds()` with the bounds of the right
operand exchanged, GAOL v5), and the loader stops it on the undefined symbol,
when it starts or at its first subtraction. With GCC 9 on 64-bit ARM and on POWER, a program compiled in C++17
or later expects the `std::pair` of `bisect()` through memory, where the
library, compiled in C++11, returns it in registers (the change of GCC 10.1
that `-Wpsabi` notes): it is compiled in C++11 or C++14 there, or with GCC 10
or later.

A program compiled with the headers of GAOL 5.0.0 to 5.2.x that writes an
`overlapping_state` with `operator<<` is to be compiled again as well: its
underlying type is `int` (GAOL v5; `unsigned char` up to 5.2.x), and a program
compiled by GCC may leave in the rest of the register it passes it in bits that
the shared library of this one reads.

The edition of the manual of GAOL v5 (`GAOL_V5_EDITION`) is its own, set in
`configure.ac`, `manual/meson.build` and `CMakeLists.txt`.

## The options

The three builds have the same options (GAOL v5; each had options of its own,
and those of the fused multiply-add instructions, of the AVX-512 path, of the
128-bit integer, of the debugging and of the NEON intervals are gone as options:
the configuration decides them, see [below](#what-the-configuration-decides)).
The standard options of each tool do the rest:

| CMake | configure | meson | Default | |
|---|---|---|---|---|
| `GAOL_PRESERVE_ROUNDING` | `--enable-preserve-rounding` | `-Denable-preserve-rounding=true` | off | Restore the rounding direction found after each operation, rather than leaving it upward (see [The rounding direction](using.md#the-rounding-direction)); off, `gaol::gaol`, `gaol.pc` and `gaol_dep` give the code using GAOL `-frounding-math` (`/fp:strict` with Visual C++ and clang-cl), for its doubles computed upward (see [Using GAOL](using.md#using-gaol); GAOL v5) |
| `GAOL_SIMD` | `--enable-simd` | `-Denable-simd=true` | on | Compute the intervals with the vector instructions of the processor, as soon as it has them: SSE2 on x86 (`-msse2`, no flag with Visual C++ and clang-cl for x64; on 32-bit Windows with GCC and Clang, with `-faligned-new=8`, which `gaol::gaol` gives to the code using GAOL too, and with Visual C++ and clang-cl, whose intervals keep their two bounds as two doubles, which need no aligned memory), NEON on 64-bit ARM with every compiler (GCC, Clang and AppleClang under Linux and macOS, clang-cl, Visual C++, the Clang of MinGW-w64 and MSYS2; no flag; GAOL v5: `GAOL_ARM64`, `--enable-arm64` and `enable-arm64` were an option of their own, independent of `GAOL_SIMD`). Off, or on any other processor (32-bit ARM, POWER, s390x, RISC-V...), the FPU computes them (see [The three builds](three-builds.md)) |
| `GAOL_COVERAGE` | `--enable-coverage` | `-Denable-coverage=true` | off | Compile GAOL and its tests with the counters of gcov, and add the target that runs the tests and writes `coverage/coverage.html` and the page of conclusions [coverage/README.md](../coverage/README.md): `cmake --build <build> --target coverage`, `make coverage`, `ninja -C <build> gaol-coverage` (meson keeps `coverage` for its own report). GCC and Clang, with the Debug build, `gcovr` and Python 3; the tests have to be built (`WITH_TESTS`, `--with-tests`, `with-tests`) |
| `WITH_TESTS` | `--with-tests` | `-Dwith-tests=true` | off | Build the unit tests of `tests/`, which `make test` and `make check` run (see [below](#tests-examples-performance-and-the-parser)) |
| `WITH_EXAMPLES` | `--with-examples` | `-Dwith-examples=true` | off | Build the examples of `examples/`, which `make check` runs |
| `WITH_DOC` | `make -C manual pdf` (no option) | `-Dwith-doc=true` | off | Add the target `pdf`, which builds the manual of GAOL v5 with pdflatex, bibtex and makeindex, in `manual/Manual_GAOLv5.pdf` (see [below](#tests-examples-performance-and-the-parser)) |
| `BUILD_SHARED_LIBS` | `--enable-shared` | `-Ddefault_library=shared` | off | A static library `libgaol.a`; on, the shared library `libgaol.so.<major>.<minor>.<micro>` (`libgaol.so.5.2.0` for GAOL 5.2.0, soname `libgaol.so.5`). With configure the static library is built too unless `--disable-static` (as with `-Ddefault_library=both` of meson); always static with Visual C++ (GAOL v5: configure and meson built both by default) |
| `CMAKE_BUILD_TYPE` | `--enable-debug` | `--buildtype=debug` | `Release` | `Debug` (in any case, `debug` too, as CMake reads it) builds GAOL without optimization, with debugging information, and without `NDEBUG`, so that `assert()` stays active; the Release build is `-O3` and `NDEBUG`, and for the library alone `-funroll-loops -fomit-frame-pointer -fexpensive-optimizations` and `-falign-functions=64` (not for the tests, the examples and the benchmarks, which are compiled as the code using GAOL; GAOL v5: configure and meson gave them to everything). With configure, `--enable-debug` brought into another project with `AC_CONFIG_SUBDIRS` is the `--enable-debug` of its configure, which passes on its options (and which that configure may read too), for the tests of GAOL as well. Brought in as a subproject by a project that leaves the build type to its default, GAOL is built in release (see [Using GAOL](using.md#from-pkg-config)) |
| `CMAKE_POSITION_INDEPENDENT_CODE` | `--enable-pic` (`--disable-pic`; `--with-pic` too) | `-Db_staticpic=true` | on | Compile GAOL as position-independent code (`-fPIC`), which linking it into a shared library needs (the three builds compile a shared library so whatever the setting, configure refusing `--disable-pic` with `--enable-shared`); a project building GAOL with FetchContent that sets it is followed (GAOL v5: configure compiled the static library without it) |
| `CMAKE_OSX_ARCHITECTURES` | `-arch` several times in `CFLAGS`, `CXXFLAGS` and `LDFLAGS` | `-arch` several times in `-Dc_args`, `-Dcpp_args`, `-Dc_link_args` and `-Dcpp_link_args` | the machine's | A universal build of macOS, one configuration compiled for each architecture: SSE2 for x86_64 and NEON for arm64, where `GAOL_SIMD` allows them, and no fused multiply-add instructions nor AVX-512 path (GAOL v5: CMake only; configure and meson are not checked on a Mac of ours, only by the continuous integration). The generator of Xcode, which builds arm64 and x86_64 by itself when no list is given, is given the architecture of the machine, as the other generators build for it; the list `arm64;x86_64` asks for the universal build |
| `CMAKE_INSTALL_PREFIX` | `--prefix` | `--prefix` | the system's | Where GAOL is installed |

### What the configuration decides

The rest of the configuration is decided by checks of the compiler and of the
machine, the same with the three builds, each told in the messages of `cmake`,
`configure` and `meson setup`. They assume that the compiler, the architecture
and the system that configure and compile GAOL are those of the code using it
(GAOL v5): a program compiled and run by the configuration tells what the
machine does, and the headers hold the type of intervals it chose.

- **The fused multiply-add instructions** (was `GAOL_FMA`, `--enable-fma`,
  `enable-fma`): GAOL and CORE-MATH are compiled with them whenever the C++ and
  the C compiler take their flag and the machine building runs a program
  compiled with them (a program that runs the
  instruction itself: `__builtin_fma()`, and the intrinsic `_mm_fmadd_sd()` with
  Visual C++ and clang-cl for x64, which a processor without FMA3 stops on). `-mfma` on x86 (with
  `-mprefer-vector-width=128` with GCC for Windows, on x86-64 and on 32-bit
  x86), `/arch:AVX2` with Visual C++ for x64, `-mfpu=neon-vfpv4
  -mfloat-abi=hard` on 32-bit ARM; 64-bit ARM, POWER, s390x and RISC-V have
  them without a flag. The library then needs a processor with them (on x86,
  Intel Haswell and AMD Piledriver, 2012-2013, and later). The code using GAOL
  is not given the flag (GAOL v5; `gaol::gaol` and `gaol.pc` gave it), and
  `-ffp-contract=off` stays (see [The three builds](three-builds.md)). Where no program can be run,
  in a cross-compilation, they are left out, with a message. A universal build
  of macOS leaves the flag out, its arm64 part refusing `-mfma` while it has the
  instructions without a flag: the x86_64 part is then built without them, runs
  on any x86_64 processor, Rosetta 2 included, but CORE-MATH and GAOL's exact
  products call the `fma()` of the system library, and the integer powers beyond
  1 and -1 do not take the packed kernel that uses the instruction; a build for
  x86_64 alone (`CMAKE_OSX_ARCHITECTURES=x86_64`) takes `-mfma` where the
  machine building runs a program compiled with it.
- **The doubles of a 32-bit x86 processor without SSE2** (GAOL v5): they are
  computed with SSE2 (`-msse2 -mfpmath=sse`, `/arch:SSE2` with Visual C++)
  wherever the machine building runs a program compiled for it, and on the x87
  unit where it does not, which a warning of the configuration says: with GCC,
  `-ffloat-store`, which stores each double variable in memory and so rounds
  it to a double, and `-fexcess-precision=fast`, which keeps GCC 13 and later
  from leaving the temporaries in `long double` (`-mfpmath=387 -ffloat-store
  -fexcess-precision=fast`, which `gaol::gaol`, `gaol.pc` and `gaol_dep` give
  to the code using GAOL too), or with Visual C++ and `/arch:IA32`; Clang,
  which ignores `-ffloat-store`, and MinGW-w64 and Cygwin, which no job runs
  there, are refused. With Visual C++ (`/arch:IA32`), which has no
  `-ffloat-store` and keeps the intermediate values of an expression with the
  15-bit exponent of the x87 registers, some functions give wrong values at
  the edges of the range of the doubles, whose bounds may not enclose the
  exact results (22 checks of the tests: `cancel_minus()` and `cancel_plus()`
  next to `DBL_MAX`, the floors of the division of a subnormal by pi, `pown()`
  beyond the long longs, `atan2_rel()`), which a second warning of the
  configuration says; no job of the continuous integration builds that
  configuration (GAOL v5). The intervals are then those of the FPU, without
  the fused multiply-add instructions, which compute in the SSE registers, and
  `fma()` is `gaol_fma_upward()`, computed with integers. Rounded upward
  twice, in the registers and then to a double, a result is rounded upward
  once; rounded to nearest twice, a result can be the other neighbour of the
  exact value, so that on this kind of processor nothing ensures that every
  interval GAOL computes is the tightest one. GAOL leaves the precision of the
  x87 unit as the program has it, 64 bits by default with glibc and 53 with
  Visual C++; at 24 bits the bounds are wrong (see [The three
  builds](three-builds.md#compilers-and-options-refused)). A program that does
  not run, with the flags of the machine and without SSE2, keeps SSE2, as a
  cross-compilation does; `-DGAOL_SSE2=OFF` asks for the x87 unit (see [The
  settings of the developers](#the-settings-of-the-developers)).
- **The AVX-512 path** (was `GAOL_PREFER_AVX512`, `--enable-prefer-avx512`,
  `enable-prefer-avx512`): +, -, *, /, sqr, sqrt and, with FMA, the integer
  powers beyond 1 and -1 within the range of their kernel (see
  [The AVX-512 path](using.md#the-avx-512-path)) take the AVX-512 instructions
  and the rounding direction they carry in themselves, which sets no rounding
  direction, where
  `GAOL_PRESERVE_ROUNDING` is on, the compiler takes the instructions (a
  program that uses them, linked) and the machine building runs them; otherwise
  the SSE2 intervals compute them. The
  rule comes from the measures of [SIMD, FMA and the rounding
  direction](simd.md#when-the-build-takes-the-avx-512-path): the path spares the
  store of the rounding direction that every operation pays with
  `GAOL_PRESERVE_ROUNDING`, where it gains 1.3 to 6.1 times at the median of 2.9
  on an Intel i7-1185G7, whose AVX-512 units are halved, and takes 20 % longer
  at the median without it. On an Intel Xeon of a virtual machine, whose units
  are presumably full width, it gains 3.9 and 4.2 times at the median with the
  option and takes 37 and 45 % longer without it (Clang 18 and GCC 13.3): the
  rule stands on both processors. The library then needs a
  processor with the instructions, as with the fused multiply-add instructions,
  and `gaol::init()` stops a program run on another one with a message (see
  [The AVX-512 path](using.md#the-avx-512-path)). In a cross-compilation, where
  no program can be run, the path is left out, with a message.
- **The 128-bit integer** (was `GAOL_U128_EMULATION`): the type of the compiler
  where it has one, else two 64-bit halves (Visual C++, and GCC for a 32-bit
  target), which `gaol/math/gaol_u128.h` takes by itself and the configuration says.
- **Clang with the target of Visual C++** (`clang++` for
  `x86_64-pc-windows-msvc` or `i686-pc-windows-msvc`, with the driver of GCC,
  not clang-cl; GAOL v5): it defines `_MSC_VER`, which the three builds read
  (`CMAKE_CXX_SIMULATE_ID` of CMake) to compile GAOL in C++14, the standard
  library of Visual C++ needing it, with the `unistd.h` of `cmake/msvc` for the
  lexer and without the warnings of the C runtime, and to build the static
  library alone, as with Visual C++ (a DLL would export nothing).
- **The debugging** (was `GAOL_DEBUG`, `GAOL_DEBUGGING`): GAOL and CORE-MATH are
  built for debugging, without optimization nor `NDEBUG`, with debugging
  information and `GAOL_DEBUGGING`, for the Debug build type (`CMAKE_BUILD_TYPE`,
  `--enable-debug`, `--buildtype=debug`); there is no target `perf` in the Debug
  build of CMake nor with `-DGAOL_DEBUG=ON`, nor with `-Denable-debug=true` of meson (`--enable-debug` of
  configure and `--buildtype=debug` of meson keep it). Each
  configuration keeps its other flags (the C runtime of Visual C++,
  sanitizers...); the tests and the examples, and the code of a project bringing
  GAOL in, keep their build type.
- **The memory and the flags of the intervals**: the aligned memory the SSE2
  intervals need on 32-bit Windows, the flags of interval arithmetic, which GAOL
  and CORE-MATH alone are compiled with (GAOL v5), `<fenv.h>`, the visibility,
  the type of the intervals
  of a universal build. The flags of interval arithmetic (`-frounding-math`,
  `-ffp-contract=off`, `-fno-fast-math`) come after the flags of the user in
  the three builds, so that a `-ffp-contract=fast` of `CXXFLAGS` cannot undo
  them (GAOL v5: meson put the user's `cpp_args` and `c_args` last). GCC and
  Clang take them all: where a flag of the user makes their checks fail, as a
  warning for an option of the other language does (`-Wstrict-prototypes` in
  `CMAKE_CXX_FLAGS` or `cpp_args`, `-Wnon-virtual-dtor` in `CMAKE_C_FLAGS`),
  CMake and meson stop and say which flag to take out, where they built GAOL
  without them, with no word of it (GAOL v5); configure checks each flag
  alone. The checks of CMake 3.14 do not count that warning (their pattern
  reads "command line option", which GCC no longer writes): they pass, and
  GAOL has the flags.

### The settings of the developers

The checks above decide by themselves. A developer who wants to run a path the
machine would not take, or a package for any processor, gives one of these. They
are not options of the user: `configure --help` does not list them, and
`meson configure` lists them with the mark \[developers\] since meson cannot
leave them out. CMake reads them where they apply, without having them in the
cache unless they were given.

| CMake | configure | meson | |
|---|---|---|---|
| `-DGAOL_FMA=OFF` | `--disable-fma` | `-Denable-fma=false` | No flag of the fused multiply-add instructions: a library for any processor of the architecture, with `-march=x86-64` as well where the compiler targets more by default, in `CMAKE_CXX_FLAGS` and `CMAKE_C_FLAGS` with CMake, `CXXFLAGS` and `CFLAGS` with configure, `cpp_args` and `c_args` with meson (the GCC of the runner ubuntu-26.04 of GitHub targets x86-64-v3, which has the instructions; CMake warns of a compiler whose default target has them, and configure and meson do not) |
| `-DGAOL_SSE2=OFF`, `=ON` | `--disable-sse2`, `--enable-sse2` | `-Denable-sse2=false`, `=true` | On a 32-bit x86 target, the doubles computed on the x87 unit, with GCC and `-ffloat-store` or with Visual C++ and `/arch:IA32`: a library for any 32-bit x86 processor, those without SSE2 included, where nothing ensures that every interval is the tightest one (a warning says so); or with SSE2 on a machine building that has none. Elsewhere it changes nothing, with a warning (GAOL v5) |
| `-DGAOL_PREFER_AVX512=ON`, `=OFF` | `--enable-prefer-avx512`, `--disable-prefer-avx512` | `-Denable-prefer-avx512=true`, `=false` | The AVX-512 path asked for without `GAOL_PRESERVE_ROUNDING`, or refused with it (a package for any processor); asked for where the compiler cannot take it, an error |
| `-DGAOL_U128_EMULATION=ON` | `CPPFLAGS=-DGAOL_U128_FORCE_EMULATION=1` | `-Dc_args=-DGAOL_U128_FORCE_EMULATION=1 -Dcpp_args=-DGAOL_U128_FORCE_EMULATION=1` | The two 64-bit halves where the compiler has a 128-bit type: the code of Visual C++ and of the 32-bit targets on an ordinary machine |
| `-DGAOL_FMA_SOFTWARE=ON` | `CPPFLAGS=-DGAOL_FMA_FORCE_SOFTWARE=1` | `-Dc_args=-DGAOL_FMA_FORCE_SOFTWARE=1 -Dcpp_args=-DGAOL_FMA_FORCE_SOFTWARE=1` | `fma()` computed by `gaol_fma_upward()` (`gaol/math/gaol_fma.h`), with integers, rounded upward, whatever the machine has: what GAOL does where the `fma()` of the C library is wrong (mingw-w64 before version 12 or linked with `msvcrt.dll`, Cygwin) and the build has no fused multiply-add instruction (`-DGAOL_FMA=OFF` with it, and `-march=x86-64` where the compiler targets more by default, for a library for any processor of the architecture) |
| `-DGAOL_DEBUG=ON` | (none: `--enable-debug` is the build type) | `-Denable-debug=true` | GAOL and CORE-MATH built for debugging whatever the build type, a project bringing GAOL in included (`-Dgaol:enable-debug=true` for a subproject of meson); the tests and the examples keep the build type |
| `-DGAOL_EXCEPTIONS_ENABLED=OFF` | `--disable-exceptions` | `-Denable-exception=false` | GAOL aborts to signal an error instead of raising an exception |
| `-DGAOL_VERBOSE_MODE=ON` | `--enable-verbose-mode` | `-Denable-verbose-mode=true` | A line on the standard error when GAOL initializes and cleans up; GAOL is silent by default |
| `-DGAOL_SSE2_UNALIGNED_STORAGE=ON` | `CXXFLAGS=-DGAOL_SSE2_UNALIGNED_STORAGE=1` | `-Dcpp_args=-DGAOL_SSE2_UNALIGNED_STORAGE=1` | The SSE2 intervals with their two bounds as two doubles, as on 32-bit Windows with Visual C++ and clang-cl: that layout on another system. CMake alone writes the macro into the installed `gaol/gaol_configuration.h`: given to configure or meson by the flags, it reaches what the build compiles, not a program compiled later with the installed GAOL, which then has to be compiled with the same flag, or its layout differs from the library's; with CMake, a program must not define the macro |
| `-DCMAKE_CXX_FLAGS=-DGAOL_RELATION_BOUNDS_FIRST=0` | `CXXFLAGS=-DGAOL_RELATION_BOUNDS_FIRST=0` | `-Dcpp_args=-DGAOL_RELATION_BOUNDS_FIRST=0` | The relations between intervals (`<`, `<=`, `>`, `>=`) test the empty sets before they compare the bounds, as they do on RISC-V; `=1`, the default elsewhere, compares the bounds first. The answers are the same; the order of the tests changes, which a processor may run faster or slower, and which decided whether GCC 14 raised the invalid-operation flag for an empty operand on RISC-V (the reason for its default there). It is to be defined the same in every file that includes GAOL (`gaol/gaol_port.h`) |
| `-DGAOL_MACHINE_RUNS_FMA=1`, `-DGAOL_MACHINE_RUNS_AVX512=1` | `gaol_cv_machine_runs_fma=yes`, `gaol_cv_machine_runs_avx512=yes` | `-Dmachine-runs-fma=true`, `-Dmachine-runs-avx512=true` | In a cross-compilation, or under an emulator, where no program can be run: the machine running GAOL has the fused multiply-add instructions or runs the AVX-512 ones |

An option that GAOL had and no longer has is refused or warned of: meson refuses
`-Denable-arm64`, CMake and configure warn that `GAOL_ARM64=OFF` and
`--disable-arm64` are no longer read, and say `GAOL_SIMD=OFF` and
`--disable-simd`. A build directory of CMake configured before this holds the
entries of the options that are gone (`GAOL_FMA`, `GAOL_DEBUG`...), which stay
harmless, and `GAOL_PREFER_AVX512`, which the older CMake kept with the value it
had derived: the record `GAOL_PREFER_AVX512_DERIVED` tells it, and both entries
go.

## With CMake

```bash
cmake -S . -B build -DCMAKE_INSTALL_PREFIX="$HOME/.local" -DWITH_TESTS=ON
cmake --build build --config Release
cmake --build build --target test      # make test with the Makefiles of CMake
cmake --install build --config Release
```

CMake 3.14 or later (`cmake --install` is CMake 3.15: with 3.14,
`cmake --build build --config Release --target install` installs, as the job
`cmake-3-14` of the continuous integration does). The build compiles the
thirty-eight sources of CORE-MATH
into `libgaol`, which is static unless `BUILD_SHARED_LIBS` is `ON`: there is
nothing else to build and nothing else to install. The build type is Release
unless another is given; brought in by a project that gives none
(`add_subdirectory`, FetchContent), GAOL and CORE-MATH are compiled as in
Release all the same: `-O3` (`/O2` with Visual C++), `NDEBUG` and the
optimizations of configure (the earlier versions of GAOL v5 had `-O3` alone,
and CORE-MATH no optimization). With a generator of several configurations (Visual Studio,
Xcode, Ninja Multi-Config), GAOL built alone puts Release first among them,
which Ninja Multi-Config builds by default, unless `CMAKE_CONFIGURATION_TYPES`
is given; `cmake --build` with Visual Studio builds Debug all the same without
`--config` (GAOL v5). The Debug build type builds GAOL for debugging (see
[What the configuration decides](#what-the-configuration-decides)).

The options are those of [The options](#the-options), with the variables of
CMake that are not GAOL's: `CMAKE_BUILD_TYPE`, `CMAKE_INSTALL_PREFIX`,
`BUILD_SHARED_LIBS`, `CMAKE_POSITION_INDEPENDENT_CODE` and
`CMAKE_OSX_ARCHITECTURES`. The settings of the developers are given with
`-D`, as the table above says.

### The archive of the sources and the packages

The three builds make the archive of the sources, `gaol-<version>.tar.gz`,
with the same files: those of the repository but the notes of the work on
GAOL v5 that the development branch `dev` holds (GAOL v5; `master`, which
receives its versions, no longer holds them since GAOL 5.1.0):

```bash
git clone https://github.com/Jordan08/GAOL.git gaol && cd gaol
# CMake: dist, or package_source (make dist with the Makefile generators)
cmake -S . -B build && cmake --build build --target dist
# autotools: make dist, and make distcheck to build and test the archive
./configure && make dist
# meson: the commit, built and its unit tests run (--no-tests leaves them out)
meson setup build-meson -Dwith-tests=true && meson dist -C build-meson --formats gztar
```

Each takes its files its own way. CPack takes the source tree less what git
ignores and the notes (`CPACK_SOURCE_IGNORE_FILES` of `CMakeLists.txt`):
made from a clean checkout, it holds the files of the commit. `make dist`
takes the sources and the headers that the variables of the `Makefile.am`
name, and the files their `EXTRA_DIST` list: a file added to the repository
goes into the `EXTRA_DIST` of the `Makefile.am` of its directory, or of the
top one for a directory without its own. `meson dist` archives the commit with
`git archive`, which reads `export-ignore`, and refuses a tree with changes not
committed (`--allow-dirty`), with a recent meson: the 0.53.2 of Ubuntu 20.04
copies the files of git itself, without the ones whose name starts with a dot
(`.github/`, `.gitignore`) and with the notes of the branch `dev`, so that its
archive is not the one of the other two; without `--formats gztar` it makes
`gaol-<version>.tar.xz`, as `ninja dist` of meson does. The job *Archives of
the sources* of the continuous integration makes the three and checks that
they hold the same files, the archive of CPack being made after a file was
written in the tree for each pattern of the `.gitignore` files, and one in a
directory below for a pattern that holds at any depth, as `perf.data` in
`3rd/math-core/` (GAOL v5: the lock files of `gcore`, and a `perf.data` below
`3rd/math-core/`, went into it). The archives are not the same bytes: the
order and the dates of the entries are those of each tool, and `make dist`
writes `README`, a symbolic link to `README.md` in the repository, as a copy
of the file, where the other two keep the link.

The packages are CPack's, from the CMake build:

```bash
cmake -S . -B build -DCMAKE_INSTALL_PREFIX=/usr -DGAOL_FMA=OFF -DGAOL_PREFER_AVX512=OFF
cmake --build build --config Release
cmake --build build --config Release --target package
```

| File | What it holds |
|---|---|
| `gaol-<version>.tar.gz` (`dist`, `package_source`, `make dist`, `meson dist --formats gztar`) | The sources, in `gaol-<version>/`, with `configure` and the `Makefile.in`: the three builds build them. The files of the commit less the notes of the work on GAOL v5 of the branch `dev`, `configure` as it was generated among them: if that was for another version than `VERSION.txt` holds, `configure --version` in the archive gives the old one, and CMake warns of it when it configures (see [The version of GAOL](#the-version-of-gaol)). |
| `gaol-<version>-<system>.tar.gz` (`package`) | What `cmake --install` installs, in `gaol-<version>-<system>/`: the headers, `libgaol.a` (or `libgaol.so*` with `BUILD_SHARED_LIBS`), the CMake package of GAOL, `gaol.pc`, and the licences in `share/doc/gaol` (`COPYING.LIB`, and `LICENSE.CORE-MATH` for the functions of CORE-MATH that `libgaol` holds, which the three builds install), to extract anywhere, `gaol.pc` finding its directories from where it is. |
| `libgaol-dev_<version>_<arch>.deb` (`package`, on Linux) | The same files in `/usr`, for `apt install ./libgaol-dev_<version>_<arch>.deb`: by default a static library and its headers, hence the name and the section `libdevel` of the development packages of Debian. `cpack -G DEB -D CPACK_DEBIAN_PACKAGE_RELEASE=<revision>` gives it a Debian revision, `libgaol-dev_<version>-<revision>_<arch>.deb`, as the Release does. |
| `gaol-<version>-<name>.pkg` (`cpack -G productbuild -D CPACK_PACKAGING_INSTALL_PREFIX=/usr/local -D CPACK_PACKAGE_FILE_NAME=gaol-<version>-<name>`: without the first the files go in `/Applications`, without the second CPack names the file `gaol-<version>-<system>.pkg`) | The same files in `/usr/local`, for the Installer of macOS, or `sudo installer -pkg gaol-<version>-<name>.pkg -target /`. Not signed: Gatekeeper blocks it until *Open Anyway* in System Settings > Privacy & Security allows it (no right click since macOS 15). No uninstaller: `pkgutil --only-files --files fr.ensta.gaol.Development` lists the files it installed, relative to `/`, and `sudo pkgutil --forget fr.ensta.gaol.Development` forgets the package once they are removed. |
| `gaol-<version>-<name>.exe` (`cpack -G NSIS -D CPACK_PACKAGE_FILE_NAME=gaol-<version>-<name>`, without which CPack names it `gaol-<version>-<system>.exe`) | The same files in `C:\Program Files\gaol` (`C:\Program Files (x86)\gaol` for a 32-bit library), where `find_package(gaol)` finds them, with an uninstaller; `/S` installs it without a window. Built with `/MD` (`-DCMAKE_MSVC_RUNTIME_LIBRARY=MultiThreadedDLL`): a program built in Debug, with `/MDd`, does not link with it. Microsoft guarantees the link of a static library only with a linker at least as recent as the compiler that built it, and the program then needs a Visual C++ Redistributable at least as recent: the library of Visual C++ 2026 for Visual Studio 2026 or later, that of Visual C++ 2022 for Visual Studio 2022 or later. |

The workflow Release (`.github/workflows/release.yml`) builds the library for
each tag of a commit of `master`, the tag being the version of `VERSION.txt`
(`5.0.0` or `v5.0.0`), and attaches the packages to the GitHub Release of the
tag, which it makes if there is none, with the notes GitHub generates (GAOL
v5). It builds it in Release on 39 configurations, the systems, processors and
compilers of the Release of Codac, and 9 variants with the AVX-512 path, each
on the system it is for, not cross-compiled, but macOS 27 x86_64, for which
GitHub has no Intel runner (`.github/scripts/release-package.sh` builds, tests
and packages one):

| Configurations (`<name>`) | Built | Files |
|---|---|---|
| Ubuntu 22.04, 24.04 and 26.04, amd64 and arm64 (`ubuntu-26.04-amd64`...) | On the runner of that Ubuntu, with its GCC (11, 13, 15) | `.tar.gz`, `libgaol-dev_<version>-0<codename>0_<arch>.deb` (`0jammy0`, `0noble0`, `0resolute0`) |
| Debian 11, 12 and 13, amd64 and arm64 (`debian-12-arm64`...) | In a container of the official image, on a runner of the processor, with the GCC of Debian (10, 12, 14) | `.tar.gz`, `.deb` (`0bullseye0`, `0bookworm0`, `0trixie0`) |
| Raspbian 11, 12 and 13, armhf (`raspbian-13-armhf`...) | In a container of the image `lebarsfa/pi:<codename>` (the Release of Codac builds in its `<codename>-for-codac`), whose 32-bit ARM programs the arm64 runner runs, with the GCC of Raspbian | `.tar.gz`, `.deb` |
| manylinux_2_28, x86_64 and aarch64 (`manylinux_2_28-x86_64`...) | In a container of the image of the PyPA (AlmaLinux 8, GCC 14) | `.tar.gz` |
| macOS 15, 26 and 27, arm64 and x86_64 (`macos-15-arm64`...) | On the runner of that macOS, AppleClang, for that macOS and the later ones (`CMAKE_OSX_DEPLOYMENT_TARGET`, which the job checks in the objects of the library); macOS 27 x86_64 compiled for x86_64 on its arm64 runner, whose configuration and tests run under Rosetta | `.tar.gz`, `.pkg` |
| Visual C++ 2022 (toolset v143) and 2026 (v145), x64, x86 and arm64 (`windows-x64-vc18`, `windows-arm64-vc17`...) | On the runner of that Visual Studio, `/MD`; arm64 on the arm64 runner, whose Visual Studio 2026 has the toolset v143 too | `.zip`, `.exe` |
| MinGW-w64 GCC 11.2, 12.2, 13.2, 14.2 and 15.2 of Chocolatey, x64 and x86 (`windows-x86-mingw13`...) | On the runner of Windows Server 2022 | `.zip` |
| AVX-512 variants, `-avx512`: Ubuntu and Debian amd64, manylinux_2_28 x86_64, Visual C++ 2022 and 2026 x64 | As their configuration, with `GAOL_PRESERVE_ROUNDING`; their tests that compute with intervals run under Intel SDE, which emulates a processor with the AVX-512 instructions (not `numbers`, `core_math` and `u128`) | `.tar.gz` or `.zip`; `.deb` (`0<codename>0avx512`) or `.exe` |

The processor running GAOL is said to have the fused multiply-add
instructions (`-DGAOL_MACHINE_RUNS_FMA=1`, so that the configuration takes
them without running its check), which every configuration but Visual C++ x86
takes: `-mfma` on x86-64, `-mfma -mprefer-vector-width=128` with MinGW-w64
(x64 and x86), `/arch:AVX2` with Visual C++ x64, `-mfpu=neon-vfpv4
-mfloat-abi=hard` on Raspbian; 64-bit ARM has them without a flag, and GAOL
refuses `/arch:AVX2` for Visual C++ x86, where it breaks the rounding
direction. The job fails if the configuration leaves them out, takes other
intervals than the SSE2 ones on x86 and x86-64, the NEON ones on 64-bit ARM,
the FPU ones on 32-bit ARM, or is made by another compiler than the one of the
configuration. Only the processors that have these instructions run the
packages: Intel Haswell and AMD Piledriver (2012-2013) and later ones for
those of x86-64 and of MinGW-w64 for x86; an ARMv7 with VFPv4 and NEON for
Raspbian, a Raspberry Pi 2, 3, 4 or 5 or a Zero 2 W (not the Pi 1 and the
Zero, whose ARMv6 has no VFPv4). `/arch:AVX2` takes AVX2 as well as FMA, and
the GCC of the runner ubuntu-26.04 targeted x86-64-v3 by default when it was
measured (AVX2, BMI and FMA: on 19 November 2026, `-DGAOL_FMA=OFF` gave the
same `libgaol.a`, byte for byte), so AMD Piledriver, which has FMA without
AVX2, runs neither the `.exe` of Visual C++ x64 nor the packages of Ubuntu
26.04 amd64: Intel Haswell and AMD Excavator (2013-2015) and later ones do. A
package for any processor is built as above, with `-DGAOL_FMA=OFF`, and with
`-march=x86-64` where the default of the compiler is higher.

The AVX-512 path, which needs a processor with those instructions, is in the
variants alone (`-DGAOL_PREFER_AVX512=OFF` for the others). They are built
with `GAOL_PRESERVE_ROUNDING`, for the programs that need GAOL to give them back
their rounding direction after each operation (the code using them is not
given `-frounding-math`): that is the setting where the path makes `+`, `-`,
`*`, `/`, `sqr`, `sqrt` and the integer powers faster, 2.9 times at the median
against the SSE2 path with the direction preserved. A program that leaves GAOL
the direction upward, as the other packages do, is faster with them than with
a variant at these operations but `sqrt` (see [doc/simd.md](simd.md)).

Each job runs the unit tests, makes the packages, installs the package of the
system (on the runner, or in the container), and builds and runs six of the
unit tests again with the installed GAOL (`arithmetic`, `elementary`,
`rounding_direction`, `numbers`, `other_functions` and `reverse`:
`tests/find_package`), then with the GAOL of the archive, extracted, which
CMake has to find where it is. A pull request that changes the workflow, its
scripts, `CMakeLists.txt` or `cmake/` builds them all and keeps them as
artifacts of the run. The containers of 32-bit ARM stop now and then on an
"exec format error" of the arm64 runner, which a new run of the job (`gh run
rerun --failed`) has passed so far: no Release is made until every job passes.

The archive takes its name from the version CMake read when it configured, and
CMake warns of a `configure` generated for another version at that moment.
On Cygwin `package_source` did not work in the job of the continuous
integration (23 October 2026, CMake 4.4.4): CPack, with TGZ, TBZ2 and ZIP
alike, failed to add `README` to the archive, a symbolic link to `README.md` in
the repository, with "Couldn't list extended attributes" (libarchive). The
cause was not found: `cmake -E tar` and `tar` make an archive of the
checked-out tree, and `listxattr()` finds nothing wrong with its link. `git
archive` makes the archive from the repository (GAOL v5).

After a change of `VERSION.txt`, `package_source` configures the build
directory again first, whatever the generator: Ninja does before it runs CPack,
and CPack does when `VERSION.txt` holds another version than the build
directory was configured for (`cmake/gaol_package_source.cmake`, GAOL v5),
where the Makefile generators ran CPack at once.

The packages hold `libgaol` as the build compiled it: where the machine
building has the fused multiply-add instructions, only the processors that have
them run it;
`-DGAOL_FMA=OFF` makes packages for any processor of the architecture, with
`-march=x86-64` in `CMAKE_CXX_FLAGS` and `CMAKE_C_FLAGS` as well where the
compiler targets more by default (as the GCC of the runner above, x86-64-v3;
CMake warns of a compiler whose default target has the fused multiply-add
instructions). `-DGAOL_PREFER_AVX512=OFF` makes packages for any processor
too where `GAOL_PRESERVE_ROUNDING` is `ON`, whose AVX-512 path makes a library
that only the processors with the AVX-512 instructions run, when the machine
building has them (GAOL v5; Visual C++ and clang-cl for x64 too). See [The
settings of the developers](#the-settings-of-the-developers).
`-DCMAKE_INSTALL_PREFIX=/usr` gives the library directory of Debian and Ubuntu
(`lib/x86_64-linux-gnu`); with another prefix, the `.deb` puts the files in
`/usr/lib`.

## With autotools

```bash
./configure --prefix="$HOME/.local" --with-tests
make
make test
make install
```

configure compiles the thirty-eight sources of CORE-MATH into `libgaol`
(`3rd/Makefile.am`, a convenience library that `gaol/Makefile.am` puts into
`libgaol`), with the flags it gives GAOL's C code: there is nothing
else to build, nothing else to install and nothing else to link.

`make clean` erases what `make` built, and keeps what configure made, so that
`make` builds again without configure: the `Makefile`, `config.status`,
`config.log`, `libtool`, `gaol.pc`, `gaol/gaol_configuration.h`, the
`manual/v*/gaol_version.tex`, the `.deps` directories of the dependencies and
the `.dirstamp` of the directories of CORE-MATH. `make distclean` erases them
too, the `.deps` directories included, which it left empty (GAOL v5), and
gives the source tree back as git has it, configure to be run again; the
continuous integration checks it (`build-systems.yml`).

See also `INSTALL`. `configure`, `aclocal.m4`, the `Makefile.in`, `ltmain.sh`,
`m4/*.m4` and the scripts `compile`, `config.guess`, `config.sub`, `depcomp`,
`install-sh`, `missing` and `test-driver` are committed, so that a checkout
builds without the autotools, and `make` never regenerates them
(`AM_MAINTAINER_MODE([disable])`). They are generated by autoconf 2.72,
automake 1.18.1 and libtool 2.5.4, with `AUTOHEADER=true autoreconf --force
--install` followed by `git checkout INSTALL`, which `--install` replaces by
the text of automake; `AUTOHEADER=true` keeps `gaol/gaol_configuration.h.in`,
written by hand, which autoheader 2.72 overwrites (2.73 leaves it). `config.guess`
and `config.sub` are those of 2026-05-17 from
[GNU config](https://git.savannah.gnu.org/cgit/config.git), newer than the ones
libtool installs. The versions matter: the files of GAOL 4.2.2 came from
libtool 2.4.2, which linked `libgaol` with `-flat_namespace -undefined
suppress` on macOS 11 and later, taking them for Mac OS X 10.0, and from a
`config.sub` of 2016, which refused `loongarch64`. `make dist` makes the
archive of the sources, and `make distcheck` builds it in a directory of its
own with the unit tests and the examples, runs them, installs and uninstalls
it (see [above](#the-archive-of-the-sources-and-the-packages); GAOL v5: there
was neither, `no-dist` in `configure.ac`). The options, with their defaults:

| Option | Default | |
|---|---|---|
| `--enable-simd` | `yes` | The vector intervals, SSE2 or NEON, as `GAOL_SIMD` |
| `--enable-preserve-rounding` | `no` | Restore the rounding direction after each operation, as `GAOL_PRESERVE_ROUNDING` |
| `--enable-coverage` | `no` | The counters of gcov and the target `make coverage`, as `GAOL_COVERAGE` |
| `--enable-debug` | `no` | The Debug build of CMake |
| `--enable-shared`, `--enable-static` | `no`, `yes` | The shared library `libgaol.so.<major>.<minor>.<micro>` too (the DLL `libgaol-5.dll` with MinGW-w64, GAOL v5: none before), refused with `--disable-pic`; the static library alone by default, as CMake (libtool's options) |
| `--enable-pic` | `yes` | Position-independent code, as `CMAKE_POSITION_INDEPENDENT_CODE` (`./configure --help` gives the default of libtool, "use both", which the option `pic-only` of `LT_INIT` in `configure.ac` turns into `yes`; `--disable-pic` gives the code that is not position-independent, for the static library alone: configure refuses it with `--enable-shared`) |
| `--with-tests` | `no` | Build the unit tests of `tests/`, which `make test` and `make check` run, as `WITH_TESTS` |
| `--with-examples` | `no` | Build the examples of `examples/`, which `make check` runs, as `WITH_EXAMPLES` |

These are [the options](#the-options) of the three builds, and
`configure --help` lists them (with the options of libtool and automake).
`--enable-optimize` (the Release build, which is the default, and `-O` with
`--disable-optimize`) and `--enable-arm64` (GAOL v5: the NEON intervals follow
`--enable-simd`) are no longer options; `--enable-verbose-mode` and `--enable-exceptions` of GAOL 4 are [settings of the
developers](#the-settings-of-the-developers), as are `--enable-fma` and
`--enable-prefer-avx512`, options in its earlier days, and `--disable-sse2`,
none of which `--help` lists; the
other options of GAOL 4 (`--with-mathlib`, `--with-mathlib-include`,
`--with-mathlib-lib`, `--with-cppunit-include`, `--with-cppunit-lib`,
`--enable-fast-math`, `--enable-asm`, `--enable-relations`) are gone, and
configure warns that it does not know them (as CMake does for a variable that
the project does not use, whereas meson refuses an option it does not know). A
universal build of macOS is configured with `-arch` several times in the flags
of the compilers (GAOL v5): `./configure CFLAGS="-arch arm64 -arch x86_64"
CXXFLAGS="-arch arm64 -arch x86_64" LDFLAGS="-arch arm64 -arch x86_64"`; the
dependency tracking of automake, which the compilers do not take with several
`-arch`, is turned off then.

`make` builds `libgaol.a`, and with `--enable-shared` the shared library
`libgaol.so.<major>.<minor>.<micro>` too (`libgaol.so.5.2.0` for GAOL 5.2.0),
whose soname is `libgaol.so.5`, as CMake (`BUILD_SHARED_LIBS`) and meson name
them; it was `libgaol-5.0.so.0`. It built the shared library by default before
GAOL v5. `configure --help` ends with where to report bugs, the issues of
GAOL v5 (https://github.com/Jordan08/GAOL/issues), and the page of GAOL v5
(https://github.com/Jordan08/GAOL).

## With meson

```bash
meson setup build --prefix="$HOME/.local" -Dwith-tests=true
meson compile -C build
meson test -C build
meson install -C build
```

meson compiles the thirty-eight sources of CORE-MATH into `libgaol`
(`gaol/meson.build`), as CMake and configure do, and the lexer and the parser
committed (`gaol/parser/gaol_interval_lexer.cpp`,
`gaol/parser/gaol_interval_parser.cpp`): neither flex nor bison is needed.
`meson compile` needs meson 0.54; with an older one, as the meson 0.53 of
Ubuntu 20.04, `ninja -C build` builds GAOL as well. The options
(`-D<option>=<value>`), with their defaults:

| Option | Default | |
|---|---|---|
| `enable-simd` | `true` | The vector intervals, SSE2 or NEON, as `GAOL_SIMD` |
| `enable-preserve-rounding` | `false` | Restore the rounding direction after each operation, as `GAOL_PRESERVE_ROUNDING` |
| `enable-coverage` | `false` | The counters of gcov and the target `ninja gaol-coverage`, as `GAOL_COVERAGE` |
| `buildtype` | `release` | `-O3` and `NDEBUG`, and for the library alone `-funroll-loops -fomit-frame-pointer -fexpensive-optimizations` and `-falign-functions=64` (GAOL v5: the first three went to the tests, the examples and the benchmarks too), as the Release build of CMake and configure; `debug` builds GAOL without optimization, with debugging information, and without `NDEBUG`, so that `assert()` stays active, as the Debug build of CMake and `configure --enable-debug`. The option `enable-optimize` is gone. Brought in as a subproject, GAOL is built in `release` too where the project leaves the build type to its default (GAOL v5, see [Using GAOL](using.md#from-pkg-config)) |
| `default_library` | `static` | `shared` builds the shared library `libgaol.so.<major>.<minor>.<micro>`, `both` the two, as `BUILD_SHARED_LIBS` (it was `both`; GAOL v5) |
| `b_staticpic` | `true` | Position-independent code, as `CMAKE_POSITION_INDEPENDENT_CODE` |
| `with-tests` | `false` | Build the unit tests of `tests/`, which `meson test` and `ninja check` run, as `WITH_TESTS` (it was `with-test`) |
| `with-examples` | `false` | Build the examples of `examples/`, which `ninja check` runs, as `WITH_EXAMPLES` |
| `with-doc` | `false` | The target `pdf`, which builds the manual of GAOL v5, `manual/Manual_GAOLv5.pdf`, with pdflatex, bibtex and makeindex (`make -C manual pdf` with autotools, the target `pdf` of `WITH_DOC` with CMake) |

These are [the options](#the-options) of the three builds. `enable-fma`,
`enable-prefer-avx512`, `enable-debug`, `enable-exception`,
`enable-verbose-mode`, `machine-runs-fma`, `machine-runs-avx512` and
`enable-sse2` are [settings of the developers](#the-settings-of-the-developers),
which `meson configure` lists with the mark [developers]; `enable-arm64` (GAOL
v5: the NEON intervals follow `enable-simd`) is gone. A universal build of macOS
is configured with `-arch` several times in `c_args`, `cpp_args`, `c_link_args`
and `cpp_link_args` (GAOL v5).

meson builds `libgaol.a`, and with `-Ddefault_library=shared` the shared library
`libgaol.so.<major>.<minor>.<micro>` (`both` the two), whose soname is
`libgaol.so.5`, as configure and CMake name them; with Visual C++, the static
library alone, as CMake does, and `gaol_dep` and `gaol.pc` no longer give the
code using it `__GAOL_PUBLIC__` defined empty (GAOL v5, see [Using
GAOL](using.md#from-cmake)). The summary of `meson setup` gives where to report
bugs, the issues of GAOL v5 (https://github.com/Jordan08/GAOL/issues), and the page of
GAOL v5 (https://github.com/Jordan08/GAOL). The option `check-perf` and the options
`enable-relations`, `with-test` and `enable-arm64`, gone, are refused.

`meson setup` runs Python once, in `project()`, to read `VERSION.txt` (see
[The version of GAOL](#the-version-of-gaol)), and twice more for the message
of a file it refuses: the first of `python3` and `python` that it finds in
`PATH` or, when it finds neither, the Python that runs meson (the case of the
`meson.exe` of the Windows installer when no Python is installed).
`meson.build` names `python3` first because meson falls back on its own
Python for that name alone; the continuous integration checks it on Linux
with a `meson setup` whose `PATH` holds no Python.

On Windows, none of what follows was checked, but read in the sources of
meson. The directory `%USERPROFILE%\AppData\Local\Microsoft\WindowsApps` can
hold aliases of Python, `python3.exe` and perhaps `python.exe` too, which only
open the Microsoft Store when Python was not installed from it. meson 0.53.1
and later (the 0.53.2 of Ubuntu 20.04 and the meson of pip among them) leave
that directory out of their search for programs, as long as `PATH` names it
by that path (not for a profile whose directory differs from `USERPROFILE`).
meson 0.53.0 and earlier may take such an alias, and `meson setup` then stops
on the failure of the command that reads `VERSION.txt`: use a later meson
(`pip install meson`), or turn off the aliases of Python in the Windows
settings ("Manage app execution aliases").

## Tests, examples, performance and the parser

The three builds have the same targets:

| | CMake | configure | meson |
|---|---|---|---|
| The unit tests of `tests/` | `make test` (`cmake --build <build> --target test`; `RUN_TESTS` with Visual Studio and Xcode), with `WITH_TESTS` | `make test`, with `--with-tests` | `meson test` or `ninja test`, with `with-tests` |
| The unit tests and the examples of `examples/` | `make check` (`--target check`), with `WITH_TESTS` and `WITH_EXAMPLES` | `make check`, with `--with-tests` and `--with-examples` | `ninja check` (`meson test --setup check`), with `with-tests` and `with-examples` |
| GAOL v5 measured on the benchmark of [performance.md](compare/performance.md) | `make perf` | `make perf` | `ninja perf` |
| The lexer and the parser regenerated with flex and bison | `make parser` | `make parser` | `ninja parser` |
| The manual of GAOL v5 | `make pdf` (`--target pdf`), with `WITH_DOC` | `make -C manual pdf` | `ninja pdf`, with `with-doc` |

- **The tests** are the unit tests of GAOL v5, which compare its bounds with the
  exact results, and those of GAOL 4, which were in `check/` and needed
  CppUnit: they are in `tests/` now, and need nothing (see
  [The tests](tests.md)). `ctest` runs the tests and the examples of a CMake
  build; `make test` leaves the examples out (label `example`, CMake 3.17 and
  later), and runs the compile tests `refused_*` and `nodiscard_*` too. With
  meson before 0.57, `meson test` runs the examples too, and
  `meson test --suite unit` the tests alone.
- **The examples** check what they print and fail otherwise (see
  [examples/examples.md](../examples/examples.md)).
- **`make perf`** compiles `doc/compare/code/bench_gaol.cpp` with the flags and
  the library of the build, runs it on the intervals of the benchmark, and
  writes its times into the tables of `doc/compare/performance.md`, with the
  times of the other libraries measured by the last whole run, which
  `doc/compare/code/results.csv` keeps: GAOL 4.2.3, filib++, libieeep1788,
  PROFIL/BIAS, Solaris Studio and Boost.Interval are not run (see
  [doc/compare/code/README.md](compare/code/README.md)); it runs the ten long
  lines of `doc/compare/code/run_lines.sh` too (GAOL v5). Bash, and Python 3 with
  numpy; with CMake and meson, Linux and macOS (GAOL v5: Linux only before),
  and with configure wherever bash is.
- **`make parser`** regenerates `gaol/parser/gaol_interval_lexer.cpp`,
  `gaol/parser/gaol_interval_parser.cpp` and
  `gaol/parser/gaol_interval_parser.h` from
  `gaol/parser/gaol_interval_lexer.lpp` and
  `gaol/parser/gaol_interval_parser.ypp` with the flex and the bison of the
  system, where the CMake build finds them (`find_program`, not required).
  The three files are committed and no build needs flex nor bison otherwise;
  flex 2.6.4 and bison 3.8.2 give them again byte for byte.
  `sh gaol/parser/regenerate_parser.sh` runs the same commands without a
  build (`FLEX` and `BISON` give other programs).
- **`make pdf`** builds the manual of GAOL v5 with pdflatex, bibtex and
  makeindex, by `manual/build-pdf.sh`, which the three builds run: with CMake,
  after `cmake -S . -B build -DWITH_DOC=ON`, by `cmake --build build --target
  pdf` (GAOL v5; CMake had no such target before). The PDF is written in
  `manual/` of the sources, `manual/Manual_GAOLv5.pdf`, and not in the build
  directory, which keeps the files of LaTeX. The manual of GAOL 4 is not built:
  its PDF, `manual/v4/Manual_GAOLv4.pdf`, was built once. The target is not
  part of `all`. It needs `sh` and the LaTeX packages that
  `manual/build-pdf.sh` names. The manual of GAOL v5 can also be compiled by
  hand in `manual/v5`: `pdflatex --file-line-error --synctex=1
  manual_gaolv5.tex`, then `bibtex manual_gaolv5`, `makeindex manual_gaolv5.idx
  -o manual_gaolv5.ind` and `pdflatex` twice. Without `gaol_version.tex`, which
  the builds write, the title page takes the version of `VERSION.txt`, the
  edition 5.2 and today's date; git ignores the files LaTeX writes there.

## The configuration of GAOL

Each build writes `gaol/gaol_configuration.h`, which `gaol/gaol_config.h`
includes with every compiler: CMake from `cmake/gaol_configuration.h.in`,
configure from `gaol/gaol_configuration.h.in` (written by hand, not by
autoheader), meson from `gaol/gaol_configuration_meson.h.in`. The three define
the same macros, and nothing else, but for the two switches of a developer that
CMake alone writes, `GAOL_FMA_FORCE_SOFTWARE` (`-DGAOL_FMA_SOFTWARE=ON`) and
`GAOL_SSE2_UNALIGNED_STORAGE` (`-DGAOL_SSE2_UNALIGNED_STORAGE=ON`:
the SSE2 intervals keep their two bounds as two doubles, as they do on 32-bit
Windows with Visual C++ and clang-cl, whose target decides it by itself; a
program must not define that macro, a mismatch with the library being a
mismatch of the layout of the intervals; GAOL v5); the continuous integration
checks that they
write the same header (`.github/audit`, on the machines listed in
[The three builds](three-builds.md)). The sources of
GAOL read all of them but `GAOL_HAVE_AVX512_TARGET` and `GAOL_PREFER_AVX512`,
which the three builds use to decide `GAOL_AVX512_ARITHMETIC` and the
continuous integration prints, and `GAOL_UNIVERSAL_SSE2` and
`GAOL_UNIVERSAL_NEON`, which only the configuration header reads, to define the
macros of the architecture being compiled.
Each macro of the table but the version, `GAOL_UNIVERSAL_SSE2` and
`GAOL_UNIVERSAL_NEON`, which stay undefined outside a universal build, is 1
where the table says, and 0 otherwise (GAOL v5): it was left undefined, so that a header reading it with
`#if` warned under `-Wundef`, and a program could not include GAOL under
`-Wundef -Werror`. A program tests these macros with `#if` as well: `#ifdef` is
now true of each of them.

| Macro | 1 when | CMake | configure | meson |
|---|---|---|---|---|
| `GAOL_MAJOR_VERSION`, `GAOL_MINOR_VERSION`, `GAOL_MICRO_VERSION`, `GAOL_VERSION` | Always, from `VERSION.txt` (see [above](#the-version-of-gaol)): `5`, `0`, `0` and `"5.0.0"` for GAOL 5.0.0 | `project()` | `VERSION.txt`, read when configure runs | `project()` |
| `GAOL_DEBUGGING` | In a Debug build: `GAOL_DEBUG_VERBOSE(level, command)` runs its commands | `CMAKE_BUILD_TYPE=Debug` (`GAOL_DEBUG=ON`, a setting of the developers) | `--enable-debug` | `--buildtype=debug` (`enable-debug`) |
| `GAOL_EXCEPTIONS_ENABLED` | GAOL raises exceptions rather than abort | by default (`GAOL_EXCEPTIONS_ENABLED=OFF`, a setting of the developers) | by default (`--disable-exceptions`) | by default (`enable-exception=false`) |
| `GAOL_PRESERVE_ROUNDING` | The operations restore the rounding direction they found | `GAOL_PRESERVE_ROUNDING` | `--enable-preserve-rounding` | `enable-preserve-rounding` |
| `GAOL_PREFER_AVX512` | +, -, *, /, sqr, sqrt and, with FMA, the integer powers beyond 1 and -1 within the range of their kernel (see [The AVX-512 path](using.md#the-avx-512-path)) are to take the AVX-512 instructions | with `GAOL_PRESERVE_ROUNDING` (`GAOL_PREFER_AVX512=ON` or `OFF`, a setting of the developers) | with `--enable-preserve-rounding` (`--enable-prefer-avx512`, `--disable-prefer-avx512`) | with `enable-preserve-rounding` (`enable-prefer-avx512`) |
| `GAOL_AVX512_ARITHMETIC` | +, -, *, /, sqr, sqrt and, with FMA, the integer powers beyond 1 and -1 within the range of their kernel (see [The AVX-512 path](using.md#the-avx-512-path)) take the AVX-512 instructions: `GAOL_PREFER_AVX512`, `GAOL_HAVE_AVX512_TARGET`, and a machine building that runs them, not when cross-compiling; the library then needs a processor with them (GAOL v5) | checked | checked | checked |
| `GAOL_VERBOSE_MODE` | A line on the standard error when GAOL initializes and cleans up | `GAOL_VERBOSE_MODE=ON`, a setting of the developers | `--enable-verbose-mode` | `enable-verbose-mode` |
| `GAOL_USING_SSE2_INSTRUCTIONS` | The intervals computed with SSE2 (x86; on 32-bit Windows with GCC and Clang told to ask for aligned memory, `-faligned-new=8`, and with Visual C++ and clang-cl, whose bounds are two doubles there) | `GAOL_SIMD` (default) | `--enable-simd` (default) | `enable-simd` (default) |
| `GAOL_USING_NEON_INSTRUCTIONS` | The intervals computed with NEON (64-bit ARM, with every compiler; not 32-bit ARM) (GAOL v5; `GAOL_ARM64`, `--enable-arm64` and `enable-arm64` were options of their own) | `GAOL_SIMD` (default) | `--enable-simd` (default) | `enable-simd` (default) |
| `GAOL_UNIVERSAL_SSE2`, `GAOL_UNIVERSAL_NEON` | A universal build of macOS (several architectures in `CMAKE_OSX_ARCHITECTURES`, or `-arch` several times in the flags of configure and meson): the two macros above are then those of the architecture being compiled, `GAOL_USING_SSE2_INSTRUCTIONS` for x86_64 and `GAOL_USING_NEON_INSTRUCTIONS` for arm64, where `GAOL_SIMD` allows them; the fused multiply-add (`GAOL_USING_FMA_INSTRUCTIONS`) and the AVX-512 path stay off, their tests failing for one of the architectures (GAOL v5) | `CMAKE_OSX_ARCHITECTURES` | `-arch` several times | `-arch` several times |
| `GAOL_USING_X87_UNIT` | The doubles computed on the x87 unit of a 32-bit x86 processor without SSE2, with GCC and `-ffloat-store -fexcess-precision=fast` or with Visual C++ and `/arch:IA32`, and `fma()` computed by `gaol_fma_upward()`: the code using GAOL has to compute there too, which `gaol/gaol_config.h` checks (GAOL v5) | the machine building, or `GAOL_SSE2=OFF` | the machine building, or `--disable-sse2` | the machine building, or `enable-sse2=false` |
| `GAOL_USING_FMA_INSTRUCTIONS` | The library compiled for x86 with the fused multiply-add instructions (`-mfma`, `/arch:AVX2`), which then runs only on a processor that has them: `gaol_fma()` is the instruction in an asm statement of the code using GAOL that GCC or Clang compiles, a call of the library otherwise; a 64-bit ARM has it whatever this macro (GAOL v5) | where the machine building runs them (`GAOL_FMA=OFF`, a setting of the developers) | where the machine building runs them (`--disable-fma`) | where the machine building runs them (`enable-fma=false`) |
| `GAOL_HAVE_AVX512_TARGET` | The compiler takes `__attribute__((target("avx512f")))` and `__builtin_cpu_supports("avx512f")`, which the AVX-512 path of +, -, *, /, sqr, sqrt and, with FMA, the integer powers beyond 1 and -1 within the range of their kernel (see [The AVX-512 path](using.md#the-avx-512-path)) needs, on the 64-bit ABI of x86-64 (not x32, whose pointers have 32 bits); never GCC for Windows (MinGW-w64, Cygwin), which does not align the stack for the AVX-512 registers (GCC bug 54412); Visual C++ for x64 takes the instructions in any function and tells the processor by `cpuid` and `xgetbv`, clang-cl has the attribute and does the same (GAOL v5) | checked | checked | checked |
| `GAOL_HAVE_VISIBILITY_OPTIONS` | The library is compiled with `-fvisibility=hidden` | checked | checked | checked |
| `GAOL_HAVE_FENV_H` | The compiler has `<fenv.h>` | checked (required) | checked | checked |

What GAOL needs to know of the processor and the system comes from the
compiler, in `gaol/gaol_config.h`: `GAOL_IX86_MACOSX` and `GAOL_ARM_MACOSX`,
the sizes of the integer types (`GAOL_SIZEOF_INT`,
`GAOL_SIZEOF_LONG_LONG_INT`, from `<limits.h>`) and the order of the bytes
(`GAOL_WORDS_BIGENDIAN`), the names of the systems and the order of the bytes
being 1 or 0 (GAOL v5). `GAOL_IX86_LINUX` and `GAOL_AARCH64_LINUX` are defined
as well, though no code of GAOL reads them. These macros, and the
`GAOL_USING_SSE*` and `GAOL_HAVE_*` of the table, were named without `GAOL_`
before GAOL v5.

The configure and meson builds defined some fifty other macros, of GAOL 4 or
of autoconf, which nothing read, and they are gone (GAOL v5): the checks of
C headers (`HAVE_STDLIB_H`, `HAVE_UNISTD_H`, `STDC_HEADERS`...), of functions
(`HAVE_FLOOR`, `HAVE_POW`, `HAVE_MALLOC`, `HAVE_REALLOC`, `HAVE_FINITE`...), of
types and sizes (`HAVE__BOOL`, `SIZEOF_LONG`...), `const`, `inline`, `size_t`,
`malloc` and `realloc` (`rpl_malloc()` and `rpl_realloc()` of
`AC_FUNC_MALLOC` and `AC_FUNC_REALLOC` in a cross-compilation), `CLOCK_IN_HEADER`,
`LT_OBJDIR`, `PACKAGE`, `VERSION` and `PACKAGE_*`, which `gaol/gaol_config.h`
undefined, undefining those of the code including GAOL. `HAVE_LIMITS`,
`HAVE_CASSERT`, `HAVE_CLOCK` and `GETRUSAGE_IN_HEADER` were read, but are true
with every compiler of C++11, and `HAVE_NEXTAFTER` and `HAVE_ISNAN` were read
for Visual C++, which has both: the code that read them no longer does.
