<!-- Copyright (c) 2026 ENSTA, France

     By: Jordan NININ (created 2026-09-20)

     GAOL is a software distributed WITHOUT ANY WARRANTY. Read the associated
     COPYING.LIB file for information. -->

# GAOL: not Just Another Interval Library
[![Linux](https://github.com/Jordan08/GAOL/actions/workflows/linux.yml/badge.svg?branch=master)](https://github.com/Jordan08/GAOL/actions/workflows/linux.yml?query=branch%3Amaster)
[![macOS](https://github.com/Jordan08/GAOL/actions/workflows/macos.yml/badge.svg?branch=master)](https://github.com/Jordan08/GAOL/actions/workflows/macos.yml?query=branch%3Amaster)
[![Windows](https://github.com/Jordan08/GAOL/actions/workflows/windows.yml/badge.svg?branch=master)](https://github.com/Jordan08/GAOL/actions/workflows/windows.yml?query=branch%3Amaster)
[![Linux containers](https://github.com/Jordan08/GAOL/actions/workflows/containers.yml/badge.svg?branch=master)](https://github.com/Jordan08/GAOL/actions/workflows/containers.yml?query=branch%3Amaster)
[![Autotools and meson](https://github.com/Jordan08/GAOL/actions/workflows/build-systems.yml/badge.svg?branch=master)](https://github.com/Jordan08/GAOL/actions/workflows/build-systems.yml?query=branch%3Amaster)
[![Manual](https://github.com/Jordan08/GAOL/actions/workflows/manual.yml/badge.svg?branch=master)](https://github.com/Jordan08/GAOL/actions/workflows/manual.yml?query=branch%3Amaster)

GAOL is a C++ [Interval Arithmetic](https://en.wikipedia.org/wiki/Interval_arithmetic) library that strives to offer fast and reliable operators for constraint solvers. 

![x (1 − x) for x between 0.4 and 0.6, enclosed by GAOL with two expressions](doc/images/first-program.svg)

## What is GAOL?

GAOL v5, this version of [GAOL](https://github.com/goualard-f/GAOL), adds a CMake build,
tests of the bounds GAOL computes, and the changes GAOL needs to compile and
compute right on every system it can: Linux, macOS and Windows, on x86, x86_64,
ARM, arm64 and the other processors of Debian. It was written for
[Codac](https://github.com/codac-team/codac) and
[IBEX](https://github.com/ibex-team/ibex-lib), whose intervals are built upon
GAOL. The autotools and meson builds of GAOL are kept, and the three builds
configure GAOL the same way (see [The three builds](doc/three-builds.md)).

GAOL v5 follows [IEEE 1788-2015](https://doi.org/10.1109/IEEESTD.2015.7140721),
the standard for interval arithmetic, in the operations GAOL provides: the
empty set, infinite bounds, the domains of the functions, the comparisons,
the interval literals, and the accuracy of each operation, which
[Accuracy of the operations](doc/accuracy.md) documents.

## Quick start

```bash
git clone https://github.com/Jordan08/GAOL.git
cd GAOL
cmake -S . -B build -DCMAKE_INSTALL_PREFIX="$HOME/.local" -DWITH_TESTS=ON
cmake --build build
cmake --build build --target test
cmake --build build --target install
```

The target `test` prints `100% tests passed, 0 tests failed out of N`, where
N depends on the compiler, then lists `intervalf` and `interval2f` as not run
(Skipped): they test the intervals of floats, which only a developer of GAOL
compiles. GAOL is
installed in `$HOME/.local`, which needs no administrator rights; another
directory will do, and without `-DCMAKE_INSTALL_PREFIX`, GAOL goes in
`/usr/local` on Linux and macOS.

What the build needs is in [Prerequisites](#prerequisites). With Visual
Studio or Xcode, which build Debug unless told otherwise, `--config Release`
goes at the end of the three `cmake --build` commands, and the target
`RUN_TESTS` replaces `test`.

The main options of the build are in [Configuration](#configuration), all of
them in [Build GAOL](doc/building.md).

Each build compiles the sources of
[CORE-MATH](https://core-math.gitlabpages.inria.fr/), the mathematical library
GAOL computes its elementary functions with (`3rd/math-core`, see
[3rd/README.md](3rd/README.md)), into `libgaol` itself: there is no
mathematical library to install or to link along with GAOL. A CMake project
configured with `-DCMAKE_PREFIX_PATH="$HOME/.local"`, so that CMake finds
GAOL there, then uses the installed GAOL with:

```cmake
find_package(gaol REQUIRED)
target_link_libraries(my_target PRIVATE gaol::gaol)
```

`gaol::gaol`, and `gaol.pc` for pkg-config, carry the headers and the library,
`-fno-fast-math` with GCC and Clang, which turns off the fast-math options of
the project, and no other flag of compilation but on 32-bit x86: what rounds
is in the library. A project can also build GAOL for itself, with FetchContent
(see [Using GAOL](doc/using.md#from-cmake)), or as a meson subproject (see
[Using GAOL](doc/using.md#from-pkg-config)).

A program calls `gaol::cleanup()` right after its last use of GAOL:
GAOL's initialization, which runs by itself before `main()`, sets the
rounding direction upward for the whole program (unless GAOL is built with
`GAOL_PRESERVE_ROUNDING`), and `gaol::cleanup()` sets back the one the
program started with (see
[Using GAOL](doc/using.md#initialization-and-cleanup)).

## Prerequisites

- A C++ compiler for C++11 and a C compiler for C99. The continuous
  integration builds GAOL with GCC from version 9, Clang from version 14,
  AppleClang, Visual C++ 2022 and 2026, clang-cl, MinGW-w64 (MSYS2) and
  Cygwin; `c++ --version` and `cc --version` give the version of yours. The
  three builds refuse a few, such as Clang for 32-bit ARM (see
  [Compilers and options refused](doc/three-builds.md#compilers-and-options-refused)).
- CMake 3.14 or later (`cmake --version`); or `make` for the autotools build,
  whose `configure` is in the repository; or meson 0.53.2 or later, with
  Ninja (see [Build GAOL](doc/building.md)).
- On 32-bit x86, a processor with SSE2: GAOL does not compute on the x87
  unit, whose extended precision gives wrong bounds.
- Nothing else: CORE-MATH is compiled into `libgaol`, and the tests and the
  examples need no other library.

## Key features

- **Enclosures**: each interval GAOL computes contains the exact result,
  whatever the rounding direction the program is in.
- **IEEE 1788-2015**: the empty set, infinite bounds, the domains of the
  functions, the comparisons and the literals of the standard, and its names
  in the namespace `gaol_ieee1788`.
- **Elementary functions on CORE-MATH**: GAOL computes them with the correctly
  rounded functions of CORE-MATH, compiled into `libgaol`;
  [Accuracy of the operations](doc/accuracy.md) gives the tightness of each
  operation.
- **Vector instructions**: by default, the two bounds of an interval are one
  vector of two doubles, with SSE2 on x86-64 and NEON on arm64
  ([SIMD, FMA and the rounding direction](doc/simd.md)).
- **GAOL 4, IBEX and Codac**: the namespace `gaol` keeps most of the names of
  GAOL 4, which IBEX and Codac use
  ([What differs from GAOL](doc/differences.md)).
- **Three builds, many systems**: CMake, autotools and meson configure GAOL the
  same way, and it is tested on Linux, macOS and Windows, from x86 and arm64 to
  s390x, ppc64le and riscv64
  ([Continuous integration](doc/continuous-integration.md)).

## Usage

### A first program

Once GAOL is installed, this program, `first.cpp`, encloses the values of
x (1 − x) for x in [0.4, 0.6] (`examples/tutorial.md` goes on from it):

```cpp
#include <iostream>
#include <gaol/gaol.h>
using namespace gaol;

int main()
{
  const interval x (0.4, 0.6);              // the interval [0.4, 0.6]
  std::cout << x * (1.0 - x) << '\n';       // [0.16, 0.36]
  std::cout << 0.25 - sqr(x - 0.5) << '\n'; // [0.2399999999999999, 0.25]
  gaol::cleanup();                          // right after the last use of GAOL
}
```

```bash
export PKG_CONFIG_PATH="$HOME/.local/lib/pkgconfig:$HOME/.local/lib64/pkgconfig"
c++ -std=c++11 -O2 $(pkg-config --cflags gaol) first.cpp -o first $(pkg-config --libs gaol)
./first
```

`PKG_CONFIG_PATH` tells pkg-config where the quick start put `gaol.pc`: in
`lib`, or in `lib64` on the 64-bit Linux systems whose libraries go there
(Fedora, RHEL, openSUSE...).

Each value printed is an interval that contains the exact one, whatever the
rounding direction the program is in. The first, x written twice, is 20 times wider than the range of the
function, [0.24, 0.25], because each occurrence of x ranges over [0.4, 0.6] on its
own (the dependency problem); the second, the same function with x written
once, encloses the range itself. The bounds are written rounded outward, so
that the text encloses the interval: `[0.2399999999999999, 0.25]` encloses
[0.24, 0.25]. [Using GAOL](doc/using.md) gives the pitfalls and the names of
IBEX, Codac, C-XSC and Boost.Interval next to GAOL's.

### Two namespaces: `gaol` and `gaol_ieee1788`

A program uses GAOL v5 through one of two namespaces, which hold the same
`interval` and compute with the same functions:

- `gaol`, GAOL under its own names, to stay compatible with GAOL 4: a program
  written for GAOL 4, or for IBEX and Codac, keeps most of its names and, but
  for the results that change, its results ([What differs from
  GAOL](doc/differences.md) gives the names that are gone and the results that
  change);
- `gaol_ieee1788`, GAOL under the names of IEEE 1788-2015 (`numsToInterval`,
  `mulRev`, `sinPi`, `pown`...), to follow the standard.

The main difference between the two is the power. The `pow` of
`gaol_ieee1788` is the real power of the standard, e^(y log x), defined for
x > 0 only (and x = 0 when y > 0), and its `pown(x, n)` the integer power;
the `pow` of `gaol` is GAOL's, which takes the integer power for an integer
exponent, a negative base included, and, for an interval exponent, the hull of
the integer power over its integers and of the real power:
`pow([-4, -1], 2)` is [1, 16] in `gaol` and the empty set in
`gaol_ieee1788`, where `pown([-4, -1], 2)` is [1, 16]. The other few cases
where `gaol` differs from the standard are listed in
[the special cases](doc/compare/special_cases.md#what-the-cases-show), and
[Using GAOL](doc/using.md#the-powers-in-the-two-namespaces) gives the powers of
both namespaces side by side.

```cpp
#include <gaol/gaol.h>

gaol::interval x(-4, -1);
gaol::interval a = gaol::pow(x, 2);           // [1, 16]
gaol::interval b = gaol_ieee1788::pow(x, 2);  // the empty set
gaol::interval c = gaol_ieee1788::pown(x, 2); // [1, 16]
```

## Configuration

The table gives the options of the CMake build that a user of GAOL may want,
each given as `-D` to the first `cmake` command. The autotools and meson
builds have the same ones under other names, but for `WITH_DOC`, which
configure has not (see [The options](doc/building.md#the-options)).

| Option | Default | What it changes |
| --- | --- | --- |
| `CMAKE_INSTALL_PREFIX` | `/usr/local` on Linux and macOS | Where the target `install` puts GAOL |
| `CMAKE_BUILD_TYPE` | `Release` | `Debug` builds GAOL without optimization, with debugging information and with `assert()` active |
| `BUILD_SHARED_LIBS` | `OFF` | `ON` builds the shared library (`libgaol.so.5` on Linux) rather than the static `libgaol.a`; always static with Visual C++ |
| `GAOL_SIMD` | `ON` | `OFF` computes the intervals on the FPU rather than with SSE2 or NEON |
| `GAOL_PRESERVE_ROUNDING` | `OFF` | `ON` makes each operation restore the rounding direction it found, rather than leave it upward |
| `WITH_TESTS` | `OFF` | `ON` builds the tests of `tests/` |
| `WITH_EXAMPLES` | `OFF` | `ON` builds the examples of `examples/` |
| `WITH_DOC` | `OFF` | `ON` adds the target `pdf`, which builds the manual with pdflatex, bibtex and makeindex |

At run time, the library reads no environment variable and no configuration
file. The program chooses how intervals are written: `interval::precision(n)`,
16 digits by default, and `interval::format(f)`, `interval_format::bounds` by
default (or `width`, `center`, `hexa` or `agreeing`); both hold for the
whole program.

## Examples

The [tutorial](examples/tutorial.md) writes four algorithms of interval
computing with GAOL: the range of a function by subdivision, the interval
Newton method, a contractor and a branch and bound. The sixteen programs of
[`examples/`](examples/examples.md#12-the-programs), which check what they
print, go further: the dependency problem, centered forms, the Krawczyk
operator, global optimization, set inversion, enclosures of ODEs and affine
arithmetic; they follow IBEX, Codac, C-XSC and the textbooks. In the
directory `GAOL` of the quick start, this builds them and runs them with the
tests:

```bash
cmake -S . -B build -DWITH_TESTS=ON -DWITH_EXAMPLES=ON
cmake --build build
cmake --build build --target check
```

With Visual Studio or Xcode, `--config Release` goes at the end of the two
`cmake --build` commands.

## Troubleshooting

- **`Package gaol was not found in the pkg-config search path`**, from
  pkg-config, followed by a line that depends on its version (`Package 'gaol'
  not found` with pkgconf 2): pkg-config does not look in `$HOME/.local`. The `export PKG_CONFIG_PATH=...` of
  [A first program](#a-first-program) tells it where `gaol.pc` is; meson, on
  Debian and Ubuntu, puts it in `lib/<multiarch>/pkgconfig` (see
  [Using GAOL](doc/using.md#from-pkg-config)).
- **`Could not find a package configuration file provided by "gaol"`**, from
  `find_package(gaol REQUIRED)`: CMake looks in `$HOME/.local` only when
  `$HOME/.local/bin` is in the `PATH`. The project is configured with
  `-DCMAKE_PREFIX_PATH="$HOME/.local"`, or with the prefix GAOL was installed
  in.
- **`error while loading shared libraries: libgaol.so.5: cannot open shared
  object file`**, when a program compiled with pkg-config starts, on Linux,
  GAOL being a shared library (`BUILD_SHARED_LIBS=ON`) installed in
  `$HOME/.local`: the loader does not look there. Adding
  `-Wl,-rpath,"$(pkg-config --variable=libdir gaol)"` at the end of the
  command that compiles the program writes the directory into it, as CMake
  does in its build directory for a program that links `gaol::gaol` (see
  [Using GAOL](doc/using.md#from-pkg-config)).

The mistakes of a program that compiles, such as `interval(0.1)`, the one
double nearest to 0.1 rather than an enclosure of 1/10, are in
[Common errors](doc/using.md#common-errors).

## Documentation

- [A short tutorial](examples/tutorial.md): four algorithms of interval
  computing written with GAOL, and [the examples](examples/examples.md) they
  come from: sixteen programs that use intervals as IBEX, Codac, C-XSC and the
  textbooks do, a review of how intervals are used with GAOL v5, and a comparison
  with other libraries.
- [Building GAOL](doc/building.md): the CMake, autotools and meson builds, and
  their options.
- [Using GAOL](doc/using.md): what the code using GAOL is compiled with, GAOL
  from CMake and from pkg-config, the call of `gaol::cleanup()` at the end of a program,
  the rounding direction, the names of other libraries next to GAOL's, and the
  common errors.
- [The three builds](doc/three-builds.md): what CMake, configure and meson
  agree on, and the compilers and options they refuse.
- [Tests](doc/tests.md): what the programs of `tests/` check, and what they
  show of GAOL.
- [Accuracy of the operations](doc/accuracy.md): the tightness of each
  operation, from its algorithm, as IEEE 1788-2015 requires it to be
  documented (12.10.3).
- [SIMD, FMA and the rounding direction](doc/simd.md): what GAOL computes with
  vector instructions, where the time of a program goes, and what the other
  processors offer for a rounding direction carried by the instruction.
- [What differs from GAOL](doc/differences.md): each change GAOL v5 brings, and
  where it comes from.
- [Continuous integration](doc/continuous-integration.md): the systems,
  processors and compilers GAOL is built and tested on.
- [Comparison with libieeep1788, filib++, PROFIL/BIAS, Solaris Studio and Boost.Interval](doc/compare/README.md):
  the [special cases](doc/compare/special_cases.md) of the six libraries
  against IEEE 1788-2015, the [enclosure](doc/compare/enclosure.md) of the
  elementary functions of GAOL and Boost.Interval, and their
  [performance](doc/compare/performance.md), with the scripts to run the
  comparison again.
- The manual of GAOL v5: `manual/Manual_GAOLv5.pdf`, with its LaTeX sources in
  `manual/v5/`: the layout in `manual_gaolv5.tex`, one file per chapter in
  `manual/v5/chapters/`. It keeps the text of the manual of GAOL 4 by
  Frédéric Goualard where GAOL v5 behaves as GAOL 4, takes up the content of
  the pages of `doc/`, and describes GAOL v5: the notions it relies on, its
  installation and use, each operation with examples, the names of IEEE
  1788-2015, the accuracy of the operations, how the intervals are computed,
  the tests, and what a program written for GAOL 4 has to change.
- The manual of GAOL 4, by Frédéric Goualard: `manual/v4/Manual_GAOLv4.pdf`,
  with its LaTeX sources in `manual/v4/`, kept as they were when the manual of
  GAOL v5 was started from them, on 22 September 2026: those of GAOL 4 with the
  changes made to them from 15 to 21 September (`git log --follow
  manual/v4/gaol.tex`). Among them: `manual.cls` prints the references with
  `bibentry` rather than `marginbib` and takes the Latin Modern fonts, so that
  the LaTeX of today compiles it (issue #13); `gaol.tex` describes `mid()`,
  `nth_root()`, `width()`, `rad()`, `atan2()`, the reader and the hexadecimal
  output as GAOL v5 had them then, and its library of elementary functions
  built along with GAOL rather than installed beforehand. It still describes
  the options of GAOL 4.
- `make -C manual pdf` after `./configure`, `cmake --build <build> --target pdf`
  after `cmake -S . -B <build> -DWITH_DOC=ON`, or `meson compile -C <build> pdf`
  after `meson setup <build> -Dwith-doc=true`, builds the manual of GAOL v5
  again (`manual/build-pdf.sh`) and writes it in `manual/Manual_GAOLv5.pdf`. The
  manual of GAOL 4 is built by none of them.

## Roadmap

The tasks to come are in issue
[#179](https://github.com/Jordan08/GAOL/issues/179), and what is postponed,
waiting for a decision or for hardware, in issue
[#178](https://github.com/Jordan08/GAOL/issues/178), both in French. A
request goes to the [issues](https://github.com/Jordan08/GAOL/issues).

Not planned: decorated intervals (issue
[#67](https://github.com/Jordan08/GAOL/issues/67)); GAOL has bare intervals
only (see [Using GAOL](doc/using.md#the-names-of-ieee-1788-2015)). Out of
scope: intervals of floats (`intervalf`, `interval2f`), which only a
developer of GAOL compiles; computing on the x87 unit of 32-bit x86; and the
interprocedural optimization (`-flto`) as an option of the build (see
[The three builds](doc/three-builds.md#interprocedural-optimization-is-not-offered)).

## Contributing

Bug reports and questions go to the
[issues](https://github.com/Jordan08/GAOL/issues). A pull request goes to the
branch `dev`, where GAOL is developed (`master` receives `dev` at each
version). Before opening one, build GAOL with its tests and its examples and
run them, as in [Examples](#examples); [Tests](doc/tests.md) says what each
program of `tests/` checks. A bug fixed comes with a test that fails without
the fix; the code compiles without warning with `-Wall -Wextra -Werror` (GCC
and Clang, and `-Wconversion` for the library) and `/W4 /WX` (Visual C++); a
source, a header, a test or an option added
goes into the three builds ([The three builds](doc/three-builds.md)). The
[continuous integration](doc/continuous-integration.md) builds and tests each
pull request on Linux, macOS and Windows.

## Authors

GAOL v5 was written by [Jordan Ninin](https://webperso.ensta.fr/ninin/), Associate Professor in Computer Science at
ENSTA (Lab-STICC, UMR CNRS 6285), who has been its main developer since 2026.
Its page is the repository [Jordan08/GAOL](https://github.com/Jordan08/GAOL), and
lists his publications on [webperso.ensta.fr/ninin](https://webperso.ensta.fr/ninin/).

GAOL v5 continues GAOL v4 as
[Frédéric Goualard](https://frederic.goualard.net/) developed it, from its
version 4.2.2 (see [What differs from GAOL](doc/differences.md)).

GAOL was written by Frédéric Goualard, Associate Professor in Computing
Science at Nantes Université (LS2N, UMR CNRS 6004), who has been its main
developer since 2001. Its page is the
[GAOL section](https://frederic.goualard.net/#research-software-gaol) of
Frédéric Goualard's site, and its original repository is
[goualard-f/GAOL](https://github.com/goualard-f/GAOL). His publications,
those related to GAOL among them, are in the
[full list](https://frederic.goualard.net/#Publications) of his site.

## License

GAOL, by [Frédéric Goualard](https://frederic.goualard.net/) and 
[Jordan Ninin](https://webperso.ensta.fr/ninin/), is distributed
under the GNU LGPL v2 (`COPYING.LIB`).
[CORE-MATH](https://core-math.gitlabpages.inria.fr/), whose sources are in
`3rd/math-core` and provide every elementary function of GAOL, is distributed
under the MIT licence (`3rd/math-core/LICENSE`).

The files GAOL v5 adds, which are neither GAOL's nor CORE-MATH's, carry the
copyright of ENSTA and are distributed under the same GNU LGPL v2 as GAOL. Most
of them say so in a header, in the comment marks of their language:

    Copyright (c) 2026 ENSTA, France

    By: Jordan NININ (created 2026-09-20)

    GAOL is a software distributed WITHOUT ANY WARRANTY. Read the associated
    COPYING.LIB file for information.

The header of most C and C++ sources starts with `GAOL -- not Just Another
Interval Library` between two lines of dashes, and a description of the file may
come before the three fields. A file of GAOL 4 that GAOL v5 changes and that has
a header keeps the copyright lines of its authors above that of ENSTA, and their
names in the `By:` line (`By: Frederic Goualard, Jordan NININ`). A chapter of
the manual of GAOL v5 that follows one of the manual of GAOL 4 without taking
text of it names no author but Jordan NININ, and says in its comment that it is
based on the manual of GAOL 4. The files of the meson build, by Raphaël
Chenouard, name him there too. The files of CORE-MATH keep their own.
