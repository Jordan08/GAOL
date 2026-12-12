<!-- Copyright (c) 2026 ENSTA, France

     By: Jordan NININ (created 2026-09-20)

     GAOL is a software distributed WITHOUT ANY WARRANTY. Read the associated
     COPYING.LIB file for information. -->
# Continuous integration

Part of the documentation of [GAOL v5](../README.md#documentation).

The workflows of `.github/workflows/` build GAOL with CMake and run the tests
(a job is a group of configurations: see
[Jobs and configurations](#jobs-and-configurations)),
with `make test` (`cmake --build <build> --target test`, `RUN_TESTS` with
Visual Studio and Xcode). They run for each pull request, and for each push to
the branches `master` and `dev` only: a push to another branch
runs nothing until it is proposed, which halves the jobs of a pull request (GAOL
v5), and neither does a push to `dev` that changes only the notes of the work on
GAOL v5 (`TODO*.md`, `process.md` and `STEP.md`: `paths-ignore` of the five
workflows that build GAOL), which would otherwise
cancel the checks of the commit before it; `workflow_dispatch` runs them on any
branch. `performance.yml`
is an exception: it runs for the pull requests into `dev` that change what it
measures only (see
[The speed of a pull request](#the-speed-of-a-pull-request)); so is
`manual.yml`, which runs for the pushes and the pull requests that change
`manual/`, itself, or a file that holds the rules of the target `pdf` outside
`manual/` (`CMakeLists.txt`, `meson.build`, `meson_options.txt`, `configure.ac`,
`configure` and `VERSION.txt`); and so is `release.yml`, which runs for every
tag of a commit of `master`: it builds the library of the version on 39
configurations and 9 variants with the AVX-512 path, makes their archives and
packages, tests them installed, and attaches them to the GitHub Release of the
tag; a pull request that changes it, its script
(`.github/scripts/release-package.sh`) or the files of CPack builds them without
a Release (see
[doc/building.md](building.md#the-archive-of-the-sources-and-the-packages);
GAOL v5). The badges of
[README.md](../README.md) show their state on `master`. They build on:

- **Linux:** Ubuntu 24.04 and 26.04 on x86_64 and arm64, with GCC and Clang,
  with Clang 18 and libc++ on x86_64 (where `__int128` is an integer type in
  `-std=c++17`, so that `tests/ieee1788.cpp` checks the powers and the roots of
  an order beyond 64 bits, as on macOS, GAOL v5),
  also with the address and undefined behaviour sanitizers, with `-Wall
  -Wextra -Werror` (see below), with CMake 3.14, with the self-test of
  the check of the assembly (`tests/tools/asm-order/check_order.py --selftest`,
  Python alone, the check of the library itself with GCC 13.3 and Clang 18,
  with and without the rounding direction preserved, and that of the inline
  functions of the headers it installs, `check_inline.py`, GAOL v5),
  with the compilers of Ubuntu 22.04 (GCC 11 and Clang 14 on x86_64, GCC 11
  on arm64), whose images GitHub retires by April 2027, with GCC 9, which has
  no `__builtin_roundeven()` (see [3rd/README.md](../3rd/README.md)), and as a
  shared library (`BUILD_SHARED_LIBS`, `--enable-shared` and
  `-Ddefault_library=shared`: the static library is the default of the three
  builds, GAOL v5), and with the interprocedural optimization
  (`-DCMAKE_INTERPROCEDURAL_OPTIMIZATION=ON`, GCC of Ubuntu 24.04, the rounding
  direction preserved, and again with the arithmetic on the SSE2 path, in a job
  of its own, whatever the runner has), which GAOL neither offers nor refuses (see
  [Three builds](three-builds.md#interprocedural-optimization-is-not-offered),
  GAOL v5); the AVX-512 path without the fused multiply-add instructions is
  built, not run, with `-Wall -Wextra -Werror` (GCC of Ubuntu 24.04, whose
  default target has no FMA, unlike the x86-64-v3 of the GCC of the runner
  ubuntu-26.04; the path taken on the word of `-DGAOL_MACHINE_RUNS_AVX512=1`,
  since a runner may have no AVX-512; GAOL v5); the AVX-512 path, which the
  configurations above take where the runner has the instructions, is run
  whatever the runner has by four configurations under Intel SDE (GCC with
  `GAOL_PREFER_AVX512`, GCC and Clang with `GAOL_PRESERVE_ROUNDING`, GCC again
  with it and `-flto`), which run the unit tests that compute with intervals
  on an emulated Skylake-X, as the five of Windows below (GAOL v5); the test `automatic_configuration` configures GAOL several
  times, with the settings of a user and of a developer and in a
  cross-compilation, and holds the header and the messages to what the checks
  found (the fused multiply-add instructions, the AVX-512 path, the 128-bit
  integer, the debugging, the vector intervals); the test `cpack_stale_configure` also
  runs with `CC="ccache gcc"` and a Ninja outside `PATH`, which it has to pass
  on to the copies of the tree it configures; and the tests run with the
  `FE_*` values of Cygwin (newlib, 0 to 3) put over those of glibc for the
  sources of CORE-MATH (`.github/scripts/newlib-fe-values.h`), Cygwin, which
  defines `__x86_64__` but not `__WIN32__`, as Linux (see
  [3rd/README.md](../3rd/README.md), item 6; and a job builds it, below), and
  with `fma()` computed by `gaol_fma_upward()` of `gaol/math/gaol_fma.h`
  (`-DGAOL_FMA_SOFTWARE=ON`, GCC of Ubuntu 24.04 x86_64 with `-mfma`, which the
  test `core_math` compares `gaol_fma()` with, and Clang with `-DGAOL_FMA=OFF`,
  where it compares it with the `fma()` of glibc, GAOL v5): the code that the
  MinGW-w64 whose `fma()` is wrong run without the instruction, built here where
  the library's `fma()` is right, with every source of CORE-MATH compiled with
  the macro and no object of the library calling `fma()`.
- **Linux containers:**
  - Debian 12 and 13 on amd64, arm64 and armhf, and Debian 12 and 13 on i386,
    with the GCC 14.2 of the second and, on Debian 14 (forky), the GCC 15: the
    GCC 14.2, 15.3 and 16.2 for 32-bit x86 miscompile the choice between two
    `_BitInt(128)` values, which `gaol/math/gaol_u128.h` does not give them, as
    `tests/u128_select.c` checks (issue #394);
  - Debian 11 on arm64, with GCC 10.2, its packages taken from
    archive.debian.org (GAOL v5): GCC 9.3 and 10.2 for 64-bit ARM stopped
    with an internal compiler error on the constructors and the kernels of
    the NEON intervals (below, *Crashes and builds that failed*);
  - manylinux_2_28 on x86_64 and aarch64;
  - Alpine (musl) on x86_64 and aarch64;
  - Debian 13 under qemu on s390x, ppc64le and riscv64, and Ubuntu 24.04
    (GCC 13) under qemu for POWER9 (`-mcpu=power9`);
  - Debian 12 on i386 with GAOL built for a processor without SSE2
    (`-DGAOL_SSE2=OFF`): the doubles computed on the x87 unit, with
    `-ffloat-store`, no instruction of the library reading an SSE register or
    MXCSR, and no object calling the `fma()` of the C library (GAOL v5);
  - Debian 12 armel, 32-bit ARM with the floating point in software,
    cross-compiled by its GCC 12 and run under qemu-arm, where GAOL has to stop
    at its initialization with the message saying that the rounding direction
    cannot be set upward (GAOL v5): `fesetround(FE_UPWARD)` returns 0 there
    and changes nothing;
  - built for size (`MinSizeRel`, `-Os`) on Debian 13 armhf and for POWER9,
    where GCC calls the intersection rather than inlining it, and
    `tests/rounding_direction.cpp` checks the choices a program makes on
    `is_empty()` of an empty interval there too.
  - Debian 13 on amd64 with the relations between intervals testing the empty
    sets before the bounds (`-DGAOL_RELATION_BOUNDS_FIRST=0`, the order of
    RISC-V), where GCC 14 raised the invalid-operation flag for an empty
    operand when the equal bounds were found by `==`
    (`tests/rounding_direction.cpp`).
- **macOS:** 15 and 26, on arm64 and x86_64 (natively or under Rosetta), 27 on
  arm64 (on the runner labelled `xcode-27`; no job of these workflows builds
  macOS 27 on x86_64, GitHub having no Intel runner for it, but `release.yml`
  builds its package there for x86_64, its tests under Rosetta), a
  universal build (arm64 and x86_64, GAOL v5: the macros of each part, the tests
  of the arm64 part natively and the test programs of the x86_64 part under
  Rosetta, and the intervals each part says it has) with CMake, with autotools
  (`-arch` twice in `CFLAGS`, `CXXFLAGS` and `LDFLAGS`) and with meson (in
  `c_args`, `cpp_args` and the link arguments), on macOS 15 and 26; the
  generator of Xcode, with the list `arm64;x86_64` (universal) and without any
  (CMake gives Xcode the architecture of the machine: `lipo` says `arm64`
  alone); and the sanitizers with AppleClang, LLVM's Clang and GCC (GCC 15 on
  x86_64, which the runner has: Homebrew no longer builds its packages for
  macOS on Intel).
- **Windows:**
  - Visual Studio 2022 and 2026, on x86, x64 and arm64, Release and Debug (on
    arm64, the compiler of Visual Studio 2022, MSVC 14.44, installed with
    Visual Studio 2026: GitHub has no image with Visual Studio 2022 on arm64
    any more). On x64 and x86 the intervals are the SSE2 ones (GAOL v5; on x86
    their two bounds are two doubles, which need no aligned memory), on arm64
    the NEON ones (Visual C++ and clang-cl), which a step of each job checks. A
    job on x86 asks for the FPU intervals (`GAOL_SIMD=OFF`), so that their code,
    and the rounding direction they keep through the x87 unit and MXCSR, stay
    covered, and a job on arm64 with Visual C++ and another with clang-cl do
    the same (`GAOL_SIMD=OFF`). A configuration builds GAOL, its tests and its
    examples with Visual Studio 2022 for 32-bit ARM (`-A
    "ARM,version=10.0.22621.0"`, the FPU intervals) and runs nothing, no runner
    running a program for 32-bit ARM Windows (GAOL v5; see
    [Compilers and options refused](three-builds.md#compilers-and-options-refused)).
    No job builds GAOL for a processor without
    SSE2 with Visual C++ (`GAOL_SSE2=OFF`, `/arch:IA32`), whose wrong values
    at the edges of the range of the doubles the configuration warns of (see
    [The three builds](three-builds.md#compilers-and-options-refused); GAOL
    v5). Four x64 configurations, three with Visual C++
    (2022 Debug, 2026 Release, 2026 Release with `/W4 /WX`) and one with
    clang-cl, ask for the AVX-512 path (`GAOL_PREFER_AVX512`, a setting of the
    developers), as the one with the rounding direction preserved gets it from
    the configuration: they take it where the runner has the
    instructions, which the step tells, with a warning where it has not. The
    runners have them or not, according to the machine GitHub gives, so that
    five more configurations run the unit tests that compute
    with intervals under Intel SDE, which emulates a processor with them
    (Visual Studio 2022 and 2026, Release and Debug, and clang-cl, with
    `GAOL_PRESERVE_ROUNDING` or `GAOL_PREFER_AVX512`);
  - clang-cl, the Clang of Visual Studio (toolset `ClangCL`): of Visual
    Studio 2022 on x64, Release and Debug, and of Visual Studio 2026 on x86,
    x64 and arm64, Release. On x64 it defines `__x86_64__` and `_WIN32` but
    not `__WIN32__`, which upstream CORE-MATH tests to read the rounding
    direction in `cbrt`, `rsqrt` and `asinpi` (see
    [3rd/README.md](../3rd/README.md), item 6); on x86, GAOL gives it
    `-msse2`, without which it computes doubles on the x87 unit;
  - MinGW-w64 15 on x86 and x64, Release and Debug (SSE2 intervals on both,
    `-faligned-new=8` on x86, which a step checks; GAOL v5), 14 on x86 and x64,
    and, in Release, 11, 12 and 13 on x86 and on x64 (GAOL v5: the mingw-w64
    before 12 give their programs the `fma()` and `round()` of mingw-w64's own
    math library, which GAOL does not call: `fma()` is the instruction, with
    the `-mfma` that `GAOL_FMA` gives them, and `gaol_fma_upward()` without it,
    and `round()` is `gaol_round()`), and, with `GAOL_FMA=OFF` and
    `gaol_fma_upward()`,
    GCC 13.2 on x64 and on x86 and GCC 11.2 on x86; on x86, Release, GCC 15.2
    with `GAOL_PRESERVE_ROUNDING` (with `-mfma`, GAOL v5); for each of them a
    step checks that no object of the library calls the `fma()` of the C
    library (`.github/scripts/check-no-fma-call.sh`) and that `GAOL_SOFT_FMA`
    is what the flags of the library say (`.github/scripts/library-flags.sh`);
  - MSYS2 MINGW64 (GCC and Clang) and MINGW32, which link `msvcrt.dll` and so
    have the `fma()` and `round()` of mingw-w64's own math library: built and
    tested with `-mfma` (MINGW32 with autotools and meson only, in
    `build-systems.yml`) and, for MINGW64 (GCC) and MINGW32, with
    `GAOL_FMA=OFF`, where `gaol_fma_upward()` computes `fma()` (GAOL v5);
  - MSYS2 UCRT64 (GCC, and GCC again with `GAOL_PRESERVE_ROUNDING`, with and
    without `GAOL_FMA`: with `-mfma`, `__FMA__` is defined, so that the rounding
    direction goes through MXCSR alone, which Linux, clang-cl and Visual C++
    x64 with `/arch:AVX2` run, and mingw-w64 13 and later read it with a
    `fegetround()` that joins the two
    units and set it with a `fesetround()` that clears the exception flags,
    which GAOL does not call there; GAOL v5) and CLANG64 (Clang, and Clang
    again with `GAOL_PRESERVE_ROUNDING`, which takes `-mfma` and the same path,
    but the AVX-512 one where the runner has the instructions, GCC for Windows
    never taking it),
    and CLANGARM64 on the arm64 runners (Clang, the NEON intervals, and Clang
    again with `GAOL_PRESERVE_ROUNDING`);
  - llvm-mingw 20230320 on the arm64 runners (GAOL v5): Clang 16 and mingw-w64
    11 (20230427 is the last release of llvm-mingw that calls itself 11; those
    of 20230504 to 20240518 call themselves 12, and those of 20240606 to
    20250305 13), whose `libmingwex` holds its own `fma()` and `round()`
    (`GAOL_MINGW_OWN_MATH`). The toolchain is the archive of its release,
    checked against its SHA-256. GAOL calls its own `gaol_round()` and the
    instruction for `fma()`, which the job reads in the code
    (`.github/scripts/check-arm64-fma.sh`: the `fma()` of `libmingwex` is one
    `fmadd`, the objects of the library hold fused instructions, and none calls
    `fma()` or `round()`); `tests/core_math.cpp` calls that `fma()` as a function
    against exact values; the NEON intervals, the tests, the installed GAOL and
    the tests built again with it follow;
  - llvm-mingw 20250305 in the same job (GAOL v5): Clang 20 and a mingw-w64
    built from its development branch, which calls itself 13 (alpha), whose
    `fma()` and `round()` are those of `ucrtbase.dll` (`GAOL_MINGW_OWN_MATH` is
    0, and the job checks that `libmingwex` defines neither). The functions of
    `<fenv.h>` of both releases take FPCR for the exception flags (mingw-w64
    before its commit `5c5973cf5f` of March 2025): the job reads that their
    `FE_*` values are the bits of FPSR and that the `feraiseexcept()` of
    `libmingwex` writes FPCR, and requires the line of `tests/core_math.cpp`
    where CORE-MATH raises its exceptions in FPSR, with the functions that
    `gaol/math/gaol_core_math_port.h` writes on it. 20250305 is one of the
    releases (20240606 to 20250305) that call themselves 13, which a test of
    `__MINGW64_VERSION_MAJOR`, rather than of the `FE_*` values, would miss;
    the NEON intervals, the tests, the installed GAOL and the tests built
    again with it follow, as for 20230320;
  - Cygwin, GCC for x86-64, Release and Debug (GAOL v5): `-mfma
    -mprefer-vector-width=128` in the flags, the objects read as below, all the
    tests passing but `cpack_stale_configure`, which is skipped (the CPack of
    Cygwin not making an archive), in both build types, and a build with
    `GAOL_FMA=OFF`, where `gaol_fma_upward()` computes `fma()` (the flags, the
    macro `GAOL_SOFT_FMA`, no call of the library's `fma()` in the objects, the
    tests); with autotools and meson as well, and the tests built again with
    the installed GAOL (`tests.sh`);
  - Clang with the target of Visual C++ and the driver of GCC (`clang++`, not
    clang-cl), in the environment of Visual Studio (GAOL v5): CMake and meson
    for x64 and x86 (meson with a file of cross-compilation for x86, which
    names the machine and the target), and autotools for x64 (in a shell of
    MSYS2, with `lld` and `llvm-ar`); the library is built in C++14 there, the
    standard library of Visual C++ needing it;
  - With GCC on x64 and on x86, in Release, MinGW-w64 15, 14, 13, 12 and 11,
    MSYS2 UCRT64 and MINGW64 and Cygwin (with CMake, and with meson on Cygwin), a
    step reads the objects with `objdump`
    (`.github/scripts/check-gcc-windows-fma.sh`, GAOL v5):
    `gaol_interval_core.cpp` and the `cos` of CORE-MATH have to hold fused
    multiply-add instructions (`GAOL_FMA` gives these compilers `-mfma
    -mprefer-vector-width=128`), and no object, the tests' included, an
    instruction on a `%ymm` or `%zmm` register, which GCC would spill to a stack
    Windows x64 aligns on 16 bytes (GCC bug 54412); on x86 such lines are
    listed and noticed, not an error.

They also build GAOL with autotools and meson on Ubuntu (x86_64, arm64),
Debian (i386, armhf), macOS (arm64, x86_64), MSYS2 (UCRT64 for x64, MINGW32
for x86, GAOL v5; and the DLL `libgaol-5.dll` with autotools on UCRT64, which
`configure --enable-shared` builds since `-no-undefined`, the tests built with
the installed GAOL linking it)
and Cygwin, and with meson and
Visual Studio 2022 (x64, x86) and 2026 (x64, arm64), and with meson 0.53.2, the oldest the
meson build takes (Ubuntu x86_64, GAOL v5), run the tests (`make test`,
`ninja test`), and build them again with the
GAOL they install (but with Clang for the target of Visual C++, with autotools
and meson), which is the only library installed, CORE-MATH being
compiled into it; build GAOL as a part of another project, brought in by
FetchContent (`tests/fetch_content`), and the tests with the GAOL that project
installs, and check that GAOL and CORE-MATH are compiled as in Release where
that project gives no build type (`tests/release_flags.py`, GAOL v5); build
GAOL as a subproject of a meson project (`tests/meson_subproject`, Ubuntu
x86_64, with the meson of pipx and the meson 1.3 of Ubuntu), whose code
compiled with `gaol_dep` has to get none of the flags of GAOL but
`-fno-fast-math` and, without `enable-preserve-rounding`, `-frounding-math`,
and GAOL to be built in release in the default build type of
meson (GAOL v5); check that `GAOL_DEBUG` and `enable-debug` build GAOL for
debugging, alone and brought into another project, and that GAOL built alone
with Ninja Multi-Config builds
Release by default (`linux.yml`, `build-systems.yml`, configured only, GAOL
v5); check that the three builds agree on Ubuntu (x86_64 and arm64, GCC and
Clang), Debian (i386, armhf), macOS (arm64, x86_64), MSYS2 (UCRT64, MINGW32)
and Cygwin (GAOL v5: the Cygwin one); check that
configure and meson, and autoconf when it generates configure (Linux), read a
`VERSION.txt` that starts with a byte order mark or has the line ends of
Windows (`.github/scripts/version-file.sh`), and that meson reads it with
no Python on `PATH` (Linux); check that `make distclean` gives the source tree
back as git has it, after the autotools have built, installed and tested GAOL
in it (Ubuntu, macOS); check that the builds
refuse Clang on 32-bit ARM and Clang 14 on 64-bit ARM, even with
`-frounding-math` in the flags of the user, saying to build with GCC or with
Clang 18, accept Clang 18 on 64-bit ARM, and accept GCC with a warning in
them (`-fprofile-use`: GAOL v5, meson refused it), that they refuse the targets
of Windows that `gaol/gaol_config.h` refuses (ARM64EC, Windows on 32-bit ARM
with a compiler other than Visual C++, mingw-w64 for 64-bit ARM of version 12 or
later linked with `msvcrt.dll`), their macros defined by hand, and say what to
build instead (`.github/scripts/refused-targets.sh`, GAOL v5), that
`gaol/gaol_config.h` refuses `-ffinite-math-only` and `-ffast-math` with GCC and Clang (the tests
`refused_*` of the three builds, see [Tests](tests.md)), and the sources of GAOL
Visual C++ and clang-cl without `/fp:strict`. Jobs of each build
restore the rounding direction (`GAOL_PRESERVE_ROUNDING`): Ubuntu x86_64 GCC
and Clang (which take the AVX-512 path where the runner has it, and under Intel
SDE whatever the runner has, Clang having
computed a difference of that path once flush-to-zero was set back, GAOL v5)
and arm64 GCC and Clang (GCC too since the NEON intervals, GAOL v5: it does not
model the direction they write into FPCR), Debian i386 and armhf, macOS arm64,
Visual Studio x86 and x64, autotools and meson.
Jobs of autotools and of meson on Ubuntu x86_64 build GAOL
without exceptions (`--disable-exceptions`, `-Denable-exception=false`),
where an error of GAOL ends the program, and run the examples and the tests,
which leave out there the checks of an exception (GAOL v5). The jobs built in
Release print the time per operation in their summary, a table that no other run
compares: `performance.yml` compares the base of a pull request with its head
(see [The speed of a pull request](#the-speed-of-a-pull-request)).

On 64-bit ARM processors the intervals are the NEON ones by default
(`GAOL_SIMD`, `--enable-simd`, `-Denable-simd`; GAOL v5: `GAOL_ARM64`,
`--enable-arm64` and `-Denable-arm64` were an option of their own), so that the jobs of
Ubuntu arm64, macOS arm64 and the aarch64 containers, and those of autotools
and meson on arm64, test them. A few jobs build the FPU intervals instead,
which the NEON ones replace on these processors, so that their code stays
covered, the preserved rounding direction included: the GCC and the Clang of
Ubuntu 24.04 arm64 (`-DGAOL_SIMD=OFF`), and both with the rounding direction
preserved too, macOS 15 arm64 (`-DGAOL_SIMD=OFF`), and autotools
(`--disable-simd`) and meson (`-Denable-simd=false`) on Ubuntu 24.04 arm64.
The GCC and the Clang of Ubuntu 24.04 x86-64 build them too
(`-DGAOL_SIMD=OFF`), GCC without and with the direction preserved and Clang
with it: the compound products and quotients of the FPU intervals hold the
direction only by the order of their stores, which the checks of
`tests/rounding_direction.cpp` run with the direction preserved make a rule
(GAOL v5). A build that fell back to
the FPU intervals without saying so would keep every test green, so the jobs
check which intervals the configuration took, in a step "The intervals"
(`.github/scripts/check-intervals.sh`, which reads
`GAOL_USING_NEON_INSTRUCTIONS` and `GAOL_USING_SSE2_INSTRUCTIONS` in
`gaol_configuration.h`, and fails if they are not the expected ones): the main
jobs of `linux.yml`, those of `macos.yml`, autotools and meson expect the NEON
intervals on 64-bit ARM, the SSE2 intervals on x86-64, and the FPU intervals
where the option (`GAOL_SIMD`) is off; the Visual Studio jobs
of `windows.yml`, those of clang-cl included, expect the SSE2 intervals on x64
and on x86 (GAOL v5) and the NEON intervals on arm64; the MSYS2 jobs, the SSE2
ones on x64 and the NEON ones on arm64; four jobs of `linux.yml` give the SSE2
intervals of Linux the form they have on x86 with Visual C++ and clang-cl
(`-DGAOL_SSE2_UNALIGNED_STORAGE=ON`), and check that the configuration has it;
the
Linux containers make the check before the build, from the triplet that
`c++ -dumpmachine` gives: the NEON intervals for `aarch64-*`, the SSE2
intervals for `x86_64-*` and `i?86-*` (i386 included), and the FPU intervals
for `arm*`, `s390x-*`, `powerpc64le-*` and `riscv64-*`; for any other triplet
the check is left out, without a message.

Six jobs of `linux.yml`, with the GCC and the Clang of Ubuntu 26.04 on x86_64
and on arm64, and on x86_64 again with the SSE2 intervals in the form they have
on x86 with Visual C++ and clang-cl (`-DGAOL_SSE2_UNALIGNED_STORAGE=ON`, GAOL
v5), and one of `macos.yml`, with the AppleClang of macOS 26 arm64,
build the library, the sources of CORE-MATH included, the tests and the
examples with `-Wall -Wextra -Werror`, and four of `windows.yml` with `/W4 /WX`,
with the Visual C++ of Visual Studio 2026: x64 in Release, and again asking for the
AVX-512 path (compiled where the runner has the instructions), x64 in Debug,
and x86 in Release. Each runs the 16 examples too (`ctest -L example`, GAOL v5),
which check what they print, as do the six configurations of
`build-systems.yml` that build them, on Ubuntu 24.04 x86_64 (autotools and meson
without exceptions, autotools and meson with the rounding direction preserved,
meson 0.53.2, and `make distcheck`), and two more with the direction preserved,
which example 13 reports: macOS 15 arm64 in `macos.yml`, and Visual Studio
2026 x64 Release in `windows.yml`; the `-Werror` configuration of `linux.yml`
that builds the AVX-512 path on the word of `-DGAOL_MACHINE_RUNS_AVX512=1`
compiles them only. On arm64, the check of the installed headers below compiles
the header of the NEON intervals, which `gaol/core/gaol_interval_core.h`
includes, with the warnings of the headers (`-Wold-style-cast`, `-Wundef`) that
the intrinsics of `<arm_neon.h>` have to stay clear of (GAOL v5). The first seven,
those of `linux.yml` and of `macos.yml`, check the headers GAOL installs with
`.github/scripts/headers.sh` (GAOL v5): each compiles alone with `-std=c++11`, the
oldest standard GAOL takes, and
`-Wall -Wextra -Wold-style-cast -Wundef -Werror` (they have no cast of C,
nor any `#if` on a macro that may be undefined), but the
three that other headers include in the middle of their code, and the macros they define start with `GAOL_` or `gaol_`. The two jobs
with `-DGAOL_SSE2_UNALIGNED_STORAGE=ON` check the configuration has that form
before they build, and make the check for the installation in that form:
`gaol/core/gaol_interval_detail.h` did not compile alone there (GAOL v5).
`-Werror` and `/WX` go to the targets only (`CMAKE_COMPILE_WARNING_AS_ERROR`),
so that no check of CMake fails on a warning of its test program. Until then,
the library was compiled with `-Wall -Wconversion`, and no job failed on a
warning.

`tests/numbers.cpp` reads numbers and writes exact texts under a locale
writing a decimal comma where the system has one (see [Tests](tests.md)), and
says so and passes where it has none. The jobs on Ubuntu and in the Debian
containers generate `fr_FR.UTF-8` before the tests, with `localedef`
(`.github/scripts/comma-locale.sh`): their systems have no such locale; macOS
has `fr_FR.UTF-8`, and Windows `French_France.1252`. After the tests, each job
that runs them fails if the output of `numbers` holds no check under such a
locale: the output ctest keeps in `Testing/Temporary/LastTest.log`,
`tests/numbers.log` with the autotools, `meson-logs/testlog.txt` with meson
(GAOL v5: only the CMake jobs of `linux.yml` checked it). Alpine and
manylinux have no locale writing a decimal comma to generate, and check
nothing of the kind; nor do the configurations under Intel SDE, which run each
test program by `.github/scripts/sde-tests.sh`, and the x86_64 part of the
universal builds of macOS, whose programs run one by one under Rosetta (the
arm64 part is checked). `numbers` has 300 s (`GAOL_NUMBERS_TIMEOUT`), 400 in the
four jobs of `linux.yml` with the sanitizers, where it took 109 to 287 s and
once more than 300, 900 in the job of macOS 15 x86_64 GCC with the sanitizers,
where it took 182 to 577 s in 30 runs, and more than 400 six times, and 600
in the job of macOS 26 arm64 LLVM Clang with the sanitizers, where it took 162
to 297 s in 28 runs, and once more than 300; and 600 too in the configuration
of the coverage of `linux.yml`, where it took 66 to 86 s in 10 runs, 145 in one
and 244 to 257 s in 13, according to the runner, and once more than 300 (GAOL
v5). These are the times from before the products of the exact numbers of the
tests (`tests/gaol_tests.h`) read their digits through pointers. Under the
coverage, in a `ctest` of four tests at once, as that of the job, `numbers` now
takes 16 to 19 s on the AMD EPYC 7763 and 9V74 of the runners (66 to 77 before),
33 to 38 s on the EPYC 9V45 (138 to 154) and 70 to 86 s on the Intel Xeon (256
to 321): the counters are incremented by locked instructions
(`-fprofile-update=atomic`), which take 2.0 to 2.4 ns on the first two and 4.4
to 6.1 ns on the others, and four copies of `numbers` at once took 1.8 to 2.3
times as long as one on the Xeon, and 1.1 to 1.2 times on the EPYC (12 runners,
29 November 2026; GAOL v5).

The manual of GAOL v5 (`manual/v5/manual_gaolv5.tex`) is built with the LaTeX of
Ubuntu 24.04, by the autotools, the CMake and the meson builds, when `manual/`
or a file that holds the rules of the target changes (`manual.yml`), each build
writing `manual/Manual_GAOLv5.pdf` of the sources; the PDF is an artifact of the
run. The manual of GAOL 4 is not built: its PDF, `manual/v4/Manual_GAOLv4.pdf`, was built once. The examples of the manual of GAOL v5 that show
what they print are compiled in C++11 with the GAOL that the job Ubuntu 24.04
x86_64 GCC of `linux.yml` installs, at each run, so that a change of the
library that changes one of their outputs shows, and have to print what the
manual shows (`manual/check_examples.py`, GAOL v5).

## Jobs and configurations

A job of `linux.yml`, `containers.yml`, `macos.yml`, `windows.yml` and
`build-systems.yml` is a group of configurations: they run one after the other
on the same image of runner, so that a pull request lists about sixty checks
instead of two hundred (GAOL v5). A configuration is a step of the job that
calls an action of `.github/actions/` (`<workflow>-<job>`, and
`buildsystems-<job>` for `build-systems.yml`: the steps of what was a job of
its own) with the row of the matrix that job had, and it has the name that job
had. Where this document says "job" for something that is
checked (the jobs of `windows.yml` that ask for `/W4 /WX`, for example), it
means such a configuration.

- A configuration that fails does not stop the next ones of its job (`if: ${{
  !cancelled() }}`). The job fails at the end; its summary has a table with the
  result of each configuration, its log a step for each. Running the failed
  job again runs all its configurations again.
- Each action starts by giving its configuration the tree as git has it
  (`git clean`, `git reset --hard`; `sudo chown` first on Linux, the containers
  writing as root) and a temporary directory from which the names the actions
  write there (`gaol`, `audit`, `configure.log`...) are removed. What a
  configuration changes outside of those is
  dealt with where it changes it: the CMake 3.14.7 of `cmake-3-14` is put first
  in the PATH of its own steps only, and `launcher-ninja` puts back the Ninja
  it removes; the MinGW-w64 of Chocolatey replaces the previous one, each
  configuration installing its own, with up to four tries (the site answers 503
  or 504 at times, GAOL v5), and checking that its `g++` is the first in PATH;
  the llvm-mingw of a configuration stays in PATH behind that of the next
  one, which checks that its compilers are the first there, from the
  directory of its release;
  MSYS2 is installed once for the group, the configurations choosing their
  environment with `MSYSTEM` (the action refuses a second installation); meson
  is installed with `pipx install --force`, so that 0.53.2 and the latest follow
  each other; the macOS sanitizers set `CC` and `CXX` for every compiler.
- These downloads have up to four tries, 30, 60 and 120 s apart, as the
  MinGW-w64 of Chocolatey above: the NSIS of Chocolatey (`release.yml`), and
  Ninja, CMake 3.14.7 and llvm-mingw from the releases of their repositories,
  where `curl -f` fails on an error of the server (GAOL v5: one try, and
  without `-f` an error page was saved as the archive of Ninja, which `unzip`
  refused, three times).
- These steps that run tests fail where none ran (GAOL v5). `ctest` does with
  `--no-tests=error`, which `.github/scripts/release-package.sh` gives in
  `release.yml`, and which the build of GAOL,
  `tests/find_package` and `tests/fetch_content` give to their target `test`
  (`RUN_TESTS` with Visual Studio; CMake 3.17 and later, not the CMake 3.14.7
  of `cmake-3-14`). `make check` and `meson test` pass without a test, and the
  steps count the tests that passed there: the examples with autotools and
  meson, the unit tests and the examples with meson 0.53.2, the tests and the
  examples of `make distcheck`, and the unit tests of `meson dist`, which its
  `meson setup` gives `with-tests` (it built its archive without any test).
- The groups are of about fifteen minutes of work. The configurations that
  change the machine come last in their group, and the ones that need it as it
  is come first (the meson of Ubuntu before any `pipx install meson`, the
  archives of the sources before `apt-get install autoconf`, the setup of MSYS2
  before the calls of `ilammy/msvc-dev-cmd`, whose environment grows at each
  call until the `xargs` of MSYS2 refuses it; the x86 configurations with the
  clang of LLVM before the x64 ones, whose call puts the clang of Visual
  Studio first in PATH, and which a step of the clang configurations checks:
  an x86 one fails if the `clang++` it finds is the one of Visual Studio for
  x64). Intel SDE is set up by each
  configuration that runs under it, on Windows and on Linux: the action extracts
  it into the tree, which the next configuration cleans.
- Each configuration keeps on its step the `timeout-minutes` its job had, and
  the job has their sum (at most the 6 hours GitHub allows): a configuration
  that hangs is stopped as before, and the ones after it still run.
- To add a configuration, add a step to the job of the machine it runs on, with
  the name it is to have and the row of its matrix as `with:`. A new kind of
  job is a new action; a configuration longer than the others, or that has to
  start from a machine of its own (Cygwin), is a job of its own.
- Four configurations of `build-systems.yml` are alone in their job, besides
  the three of Cygwin. *Meson, Visual Studio 2026 x64* (`windows-2025-vs2026`)
  and *Meson, Visual Studio 2026 arm64* (`windows-11-vs2026-arm`), 2.4 minutes
  each, have no other of their image of runner in this workflow. They stay so:
  joining a group of `windows.yml` would put actions of another workflow in it
  and bring back what one configuration leaves to the next on Windows (the
  environment of `ilammy/msvc-dev-cmd`, the installs of `pipx`). *Autotools,
  Clang for Visual C++ x64 (clang++)* (`windows-2022`) installs MSYS2 after a
  call of `ilammy/msvc-dev-cmd` for x64: in *Clang for Visual C++ and Visual
  Studio 2022* it would have to come both first and after the x86
  configurations, and the two groups of MSYS2 have already installed it.
  *Meson, macOS 15 x86_64* (`macos-15-intel`), 7 minutes, would take
  *macOS 15 x86_64, autotools* further beyond the fifteen minutes of a group:
  that job takes 19 minutes on the image of August 2026, and on that of 7
  December 2026 (Homebrew 7), where `brew` compiles `coreutils` and OpenSSL 4,
  its autotools configuration alone takes 22 (measured in December 2026).
- The actions that the workflows use are on the moving tag of their release
  (`actions/checkout@v7`, `msys2/setup-msys2@v2`, `ilammy/msvc-dev-cmd@v1`...),
  which is how a fix of theirs reaches the jobs; only `petarpetrovt/setup-sde`
  is pinned, to the commit of its release.

## The speed of a pull request

The times of the continuous integration cannot be compared from one run to the
next (GAOL v5). The runners are virtual machines shared with other jobs, whose
speed changes by several times between two runs of the same code: `x * y` with
Visual C++ x64 took 7.9 ns and then 16.3, and `sqrt` with MSYS2 and GCC 16
6.8 ns and then 170. The step "Performance" of the jobs of `linux.yml`,
`macos.yml`, `windows.yml`, `containers.yml` and `build-systems.yml` prints the
table of `gaol_performance` in their summary (and never fails a job): it tells
what a platform costs at that moment, and nothing else. Showing the best of
several passes would not help: a pull request is to be compared with its base,
which is not measured at the same moment.

`performance.yml` measures two builds in turn, in the same job, so that what the
runner does between two moments reaches both. It runs for a pull request into
`dev` that changes what is measured, not for one that changes the documentation
and not for the one that brings a version of `dev` into `master`, which receives
the versions only, and whose changes the pull requests into `dev` have measured
one by one: `gaol/`, `3rd/` (CORE-MATH), `tests/performance.cpp`, the files of
the benchmark `doc/compare/code/bench*` and `doc/compare/code/run_perf.sh`, the
files `CMakeLists.txt` and `cmake/`, and the scripts and the workflow
themselves. A job:

1. checks out the merge commit of the pull request and its first parent, which
   is the base it is merged into: the difference between the two is the pull
   request alone, whatever the base branch has gained since the pull request
   was started;
2. configures both with CMake in Release and builds `gaol_performance` alone,
   with the options of the job; the programs of the base are kept from one run
   to the next (`actions/cache`, `--before-cache` of `performance-ab.sh`), so
   that the next push of the same pull request builds only the pull request
   (GAOL v5). What is kept is the programs, not the times, which are measured in
   turn in every run. The key of the cache has the name of the job, the commit
   of the base, the image of the runner, the model of the processor and
   whether it has the AVX-512 instructions (processors of one model do not all
   have them), so that the two builds come from the same tools and the same
   choices (the AVX-512 path and the fused multiply-add instructions are taken
   where the machine building runs them, and a program built on a runner with
   AVX-512 stops on one that has none); a digest of the versions of the packages
   on Linux, of those of MinGW-w64 with MSYS2, which may change while the image
   of the runner does not (GAOL v5); and a digest of the workflow and of
   `performance-ab.sh`, which hold the options, so that a pull request that
   changes them does not read the base that its previous push built with the
   former ones (GAOL v5: the key had the name of the job, not its options). A key
   has no comma, which the names of the jobs have, so they are written with
   underscores in it;
3. runs `gaol_performance` three times with each build, the base first in the
   first and third runs and the pull request first in the second
   (`.github/scripts/performance-ab.sh`);
4. writes in the summary of the job the table of the median of each row for the
   base and for the pull request, their ratio (base over pull request: above 1,
   the pull request is faster) and the spread of the runs, the largest ratio of
   the slowest run to the fastest of either build
   (`.github/scripts/compare-performance.py`).

The jobs are Ubuntu 24.04 x86_64 with GCC, with Clang, with GCC and the
rounding direction preserved, and with GCC and with Clang and the FPU
intervals; Ubuntu 24.04 arm64 with GCC and with Clang (the
NEON intervals) and with GCC and the FPU intervals (the kernels of #157); macOS
26 arm64 (the NEON intervals) and macOS 15 x86_64; Visual Studio 2026 x64, x86,
arm64, and x64 with the rounding direction preserved (with the AVX-512 path
left out too, which measures the macros that write MXCSR alone), and with
clang-cl for x64, x86 and arm64; MSYS2 UCRT64 (GCC) and CLANG64 (Clang);
and Debian 13
containers for i386 and armhf, `gaol_performance` alone and no cache there (the
image of Debian changes under the job). The other platforms (POWER, s390x,
RISC-V, MinGW-w64 of Chocolatey, the 32-bit Windows of MSYS2) are not compared,
nor are the autotools and meson builds: the three builds give the same flags,
which `.github/audit` checks.

The table never fails a job because of a time. Only a large difference, on rows
that share their code, means something on a shared runner (the same code has
given a ratio of up to 1.17), and a ratio within the spread of the runs is
noise: under the table, the rows whose ratio is 1.5 or more, or 2/3 or less, and
beyond the spread of the runs (for a spread of 3, a ratio of 0.5 is not listed,
one of 0.25 is) are listed, or none is; a row of two times of 0 has no ratio,
and a run of 0 makes the spread infinite. A job fails when a build or a program
does, and when the tables cannot be compared: an output with no row, or no row
common to the base and the pull request (the format of the output of
`gaol_performance` changed), which `compare-performance.py` says and fails on.
The comparison has its test, which needs Python alone and runs first in each
job, before the builds (`.github/scripts/test-performance-tools.py`): tables
made for the purpose, with rows on one side only, a `|` in a name, one run,
times of 0, empty outputs and the spread, and `processor_name()` of
`doc/compare/code/run_perf.sh` with other `/proc/cpuinfo` (not on Windows). It
fails if the median is replaced by the mean or the threshold is inverted.

On Linux, macOS and with Visual Studio the job also runs the ten long lines of
`doc/compare/code/run_lines.sh` with `gaol_bench`, the program of the benchmark
(the CMake target `gaol_bench`, which `make perf` builds too): 200 000 intervals
drawn by `bench.py` (Python 3 with numpy, which the script installs with pip
where it is missing), 3 repeats of each line, 3 runs of each build, and a second
table under the first. Both builds are tried: the lines are left out, with a
warning of the job, where one of them has no `gaol_bench` that builds (on macOS
and Windows, a base older than the target: the head is built all the same, so
that Visual C++ compiles `gaol_bench` from the first pull request) or numpy
cannot be installed, and that table is a notice, not an error, where it cannot
be made. `make perf` runs the same ten lines (see
[doc/compare/code/README.md](compare/code/README.md)).

The configuration `control-register-performance` of `containers.yml` (Debian 13 armhf and
arm64) uses the same scripts to compare two builds of one tree that differ by a
CMake option, both with `GAOL_PRESERVE_ROUNDING`, and only the rows that the
register can change. On armhf the option is `GAOL_RND_FPSCR_DIRECT`: FPSCR
written directly (`vmrs`, `vmsr`), or the functions of the C library. On arm64
it is `GAOL_SIMD`: the NEON intervals, which write FPCR directly (`mrs`, `msr`),
or the FPU intervals (`-DGAOL_SIMD=OFF`), which use the functions of the C
library, so that the table compares the two kinds of intervals as much as the
two ways of writing the register.

The same comparison runs anywhere with CMake, a C++ compiler and, for the long
lines, Python 3 with numpy:

```sh
sh .github/scripts/performance-ab.sh --before-src ../base --after-src . --lines
python3 .github/scripts/compare-performance.py base perf-before-1.md perf-before-2.md perf-before-3.md \
  -- PR perf-after-1.md perf-after-2.md perf-after-3.md
python3 .github/scripts/compare-performance.py base perf-lines-before-1.csv perf-lines-before-2.csv perf-lines-before-3.csv \
  -- PR perf-lines-after-1.csv perf-lines-after-2.csv perf-lines-after-3.csv
```

(`--options` and `--before-options` give CMake options to both builds or to the
base alone; the script describes them all.)

## Configurations refused or left out, and why

The configurations GAOL v5 refuses, and those the continuous integration
leaves out. The builds refuse the compilers among them when configuring, or
`gaol/gaol_config.h` when compiling (see
[Compilers and options refused](three-builds.md#compilers-and-options-refused)),
and the last column says which job checks the refusal. What a configuration
gives with GAOL v5 was measured on 21 September 2026, building it past its
refusal.

| Configuration | Why | What GAOL v5 does |
|---|---|---|
| Clang for 32-bit ARM processors (Debian armhf) | **Wrong bounds.** Clang does not honour the rounding direction there. Built by Clang 19 (Debian 13) and Clang 21 (Debian sid), GAOL v5 fails `arithmetic`, `elementary`, `reverse`, `other_functions` and `rounding_direction`: bounds of `atan2()`, `sin()`, `cos()`, `pow()`, `nth_root()` and `div_rel()` do not enclose the exact values, and the products are not the tightest ones in any rounding direction. | Refused by the three builds and by `gaol/gaol_config.h`, which say to build with GCC; a job checks that CMake, configure and meson refuse it, for the C compiler alone as for the C++ compiler alone, and say so (`containers.yml`). GCC builds the armhf jobs. |
| Clang 14 on 64-bit ARM (Ubuntu 22.04 arm64, and Clang 14 on Ubuntu 24.04 arm64), and any compiler saying of `-frounding-math` "overriding currently unsupported rounding mode on this target" | **Wrong bounds.** Clang 14 does not honour the rounding direction on 64-bit ARM, and says so. Built by it, GAOL v5 fails `arithmetic`, `elementary`, `reverse` and `other_functions` in Release, bounds of `nth_root()`, `pow()`, `atan2()`, `cos()`, `div_rel()` and `mid()` not enclosing the exact values, and `elementary` in Debug, a bound of `atan2()`. Clang 18 honours the rounding direction there. | Refused by the three builds, which say to build with GCC or with Clang 18; a job checks it for the C compiler alone, the C++ compiler alone and both, checks that the messages name Clang 18, and that the three builds accept Clang 18 (`linux.yml`). Of the compilers of Ubuntu 22.04, GCC 11 alone is built on 64-bit ARM (on Ubuntu 24.04 arm64); Ubuntu 24.04 and 26.04 arm64 are built with their Clang too. |
| MinGW-w64 for 32-bit ARM, and for 64-bit ARM of version 12 or later linked with `msvcrt.dll` rather than the UCRT | **Not built.** Its `fma()` and `round()` are those of mingw-w64's own math library, which are wrong on x86 (see [The fma() and round() of mingw-w64](three-builds.md#the-fma-and-round-of-mingw-w64)): the `round()` is computed in doubles and depends on the rounding direction there too, and the `fma()` of 32-bit ARM is not fused (`fmacd`, which is `vmla.f64`, a product and a sum each rounded). On 64-bit ARM the `fma()` is the instruction `fmadd`; no toolchain links `msvcrt.dll` there (llvm-mingw has none), so that the case is not built. | Refused by `gaol/gaol_config.h`, and by the three builds when configuring, which refuse Windows on 32-bit ARM with any compiler but Visual C++ (GAOL v5), each saying what to build with instead (a build for 64-bit ARM, or Linux with GCC; a mingw-w64 that links the UCRT). The refusals are tested with the macros of such a toolchain defined by hand on an x86 system that is not Windows (`refused_mingw_arm32` and `refused_mingw_arm64_msvcrt`, with `tests/refused_mingw_arm.cpp`, and the end of `refused_options.sh` for the autotools and meson builds; `.github/scripts/refused-targets.sh` for the three builds when configuring, in `build-systems.yml`): that checks the logic of the refusals, not a real toolchain for ARM, which no job builds. mingw-w64 for 64-bit ARM before version 12 is accepted: llvm-mingw 20230320 (Clang 16, mingw-w64 11) is built and tested, with the instruction and `gaol_round()`; MSYS2 CLANGARM64, which links the UCRT, is built and tested too. On x86 the same toolchains are built and tested, with the instruction and with `gaol_fma()`. |
| ARM64EC, the 64-bit ARM code of Windows that keeps the conventions of x64 | **Not targeted.** GAOL would take its paths for x64 there, which set the rounding direction through the MXCSR of the SSE instructions, not known to reach the FPCR that rounds the ARM64 instructions the code runs. | Refused by `gaol/gaol_config.h`, and by the three builds when configuring (GAOL v5), which say to build for ARM64 (`-A ARM64` rather than `-A ARM64EC`, `vcvarsall.bat arm64` without `/arm64EC`, `--target=aarch64-pc-windows-msvc` with clang-cl). Tested with `_M_ARM64EC` defined by hand (`refused_arm64ec`, `refused_options.sh`, `.github/scripts/refused-targets.sh`). |
| Visual C++ for 32-bit ARM (`-A ARM`) | **Not run.** No runner of GitHub runs a program for 32-bit ARM Windows: the Windows 11 25H2 of the arm64 runners (Azure Cobalt 100) answers "The specified executable is not a valid application for this OS platform". The Windows SDK 10.0.26100 no longer builds for 32-bit ARM (MSB8087), and the image `windows-2025-vs2026` has no other SDK and no tools of Visual Studio 2026 for 32-bit ARM (`-A ARM` stops there). | Accepted, and built only (GAOL v5): a configuration of `windows.yml` builds the library, the tests and the examples with Visual Studio 2022 and the SDK 10.0.22621, checks that the programs are code for 32-bit ARM, and runs none, so that nothing checks the bounds GAOL computes there. Its `CL.exe` (MSVC 19.44) crashes on `tests/reverse.cpp` and `tests/compoundm1.cpp`, which the configuration tolerates. CMake gives it no `/EHsc` there, which `CMakeLists.txt` adds; a warning C4530 fails the configuration. |
| GAOL itself built by Visual C++, or by clang-cl from Clang 16, without `/fp:strict` (`/fp:precise`, their default) | **Bounds not certified.** They then assume rounding to nearest, and may evaluate or rewrite floating-point operations accordingly, while GAOL computes with the rounding direction set upward. | Refused by the headers of its sources (`gaol/math/gaol_double_op.h`, `gaol/math/gaol_core_math_port.h`); the code using GAOL is compiled with the model of its project, `/fp:fast` refused, and with the `/fp:strict` that `gaol::gaol` gives it without `GAOL_PRESERVE_ROUNDING`, and each Visual Studio job checks both (`tests/fp_strict`), those of clang-cl included (GAOL v5, where the code using GAOL was refused without it, and `gaol::gaol` gave it). |
| The SSE2 intervals on 32-bit Windows, compiled without aligned `new` | **Crash.** GCC takes the memory of `new` to be aligned on 16 bytes, which the C runtime of 32-bit Windows aligns on 8, and a `std::vector` of SSE2 intervals crashes on its first `movaps`: with MinGW-w64 14.2 and 15.2 for x86, in Release and in Debug, `arithmetic`, `other_functions`, `reverse` and `rounding_direction` crash. With `-faligned-new=8` the tests pass, but the code using GAOL needs that flag too. Visual C++ and clang-cl have no such flag: `/Zc:alignedNew` does nothing in C++14 with `cl` (the warning C4316 stays, and `std::allocator` calls `operator new(size_t)`), and with clang-cl it makes the STL fail to compile (`align_val_t` is not an enumeration there); only `/std:c++17` turns the aligned `new` on (Compiler Explorer, MSVC 19.51 and clang-cl 22 for x86). | CMake, configure and meson take the SSE2 intervals on 32-bit Windows with GCC and Clang (MinGW-w64, MSYS2), with `-faligned-new=8` given to the library and to the code using it (`gaol::gaol`, `gaol.pc`, `gaol_dep`); `gaol/gaol_config.h` refuses them compiled without (the tests `refused_aligned_new*` check it). Visual C++ and clang-cl take them with their two bounds kept as two doubles of alignment 8 (`GAOL_SSE2_UNALIGNED_STORAGE`), which need no aligned memory: `test_intervals_aligned_on_8_bytes` of `tests/misc.cpp` runs a representative set of operations on intervals at an address of 8 modulo 16, and stops the program with an aligned load. A compiler that does not take the flag keeps the FPU intervals. On 64-bit Windows (MinGW-w64, MSYS2, Visual C++, clang-cl) the SSE2 intervals are compiled and pass the tests. |
| The NEON intervals on 32-bit ARM | **Not offered.** The NEON intervals need the vectors of two doubles of 64-bit ARM, which the NEON of 32-bit ARM does not have, and write the rounding direction into FPCR with `mrs` and `msr` in the inline assembly of GCC and Clang, or through `_ReadStatusReg()` and `_WriteStatusReg()` with Visual C++ (`gaol/gaol_config.h`). | `GAOL_ARM64`, `--enable-arm64` and `-Denable-arm64` are ignored there, and the FPU computes the intervals, as before; `gaol/gaol_config.h` stops the compilation of NEON intervals elsewhere (GAOL v5). The Visual Studio jobs check that Visual C++ and clang-cl take the NEON intervals on arm64, and those of MSYS2 CLANGARM64 too (`windows.yml`), and the armhf jobs the FPU ones (`containers.yml`). |
| Doubles computed on the x87 unit of 32-bit x86 | **Wrong results rounded to nearest, and wrong bounds.** The x87 unit computes with 64-bit significands and 15-bit exponents, and CORE-MATH assumes every operation on doubles rounded to a double (`FLT_EVAL_METHOD` 0, see `3rd/math-core/README.md`). With GCC 12 on Debian 12 i386, CORE-MATH rounded to nearest gives the other neighbour of the exact value at 175 of the arguments compared with SSE2, its results being rounded twice: `exp(-0x1.74910d52d3051p+9)` is 0 rather than 2^-1074, `tanh(0x1.30fc1931f09c9p+4)` 1 rather than 1 − 2^-53. With GCC 9 on x86-64 (`-mfpmath=387`), which turns into doubles at compile time, rounded to nearest, the constants CORE-MATH rounds in the direction in effect (`0x1p-1074 * 0.5`, `-1.0 + 0x1p-54`), GAOL's bounds of `exp2(-1075)`, `exp10(-400)`, `expm1(-800)` and of `atan2()` of a tiny and a huge number do not enclose the exact values. | Refused by `gaol/gaol_config.h`; the builds compile with `-msse2 -mfpmath=sse` on 32-bit x86. `tests/extended_precision.cpp` checks these arguments, CORE-MATH in the four rounding directions and GAOL's bounds, and fails on the x87 unit. Built for a processor without SSE2 (`GAOL_USING_X87_UNIT`, GAOL v5), GAOL computes there with GCC and `-ffloat-store -fexcess-precision=fast`, and with `gaol_fma_upward()` for `fma()`: the test checks CORE-MATH rounded upward, which is right, and GAOL's bounds (see [The three builds](three-builds.md#compilers-and-options-refused)). |
| Debian 11 Bullseye (amd64, armhf) | **Out of support** since August 2026: deb.debian.org lists packages of its security repository that it no longer serves (`libc-dev-bin 2.31-13+deb11u14`...), so that `g++` cannot be installed from it; without that repository the packages are broken. archive.debian.org had both repositories on 24 November 2026, and not yet in September. On 21 September 2026, GAOL v5 built and passed its tests there, with GCC 10.2 and CMake 3.18.4 installed from snapshot.debian.org. | Left out of the continuous integration: Debian 12 and 13 are built. Debian 11 arm64 is built, from archive.debian.org, for its GCC 10.2, which the NEON intervals made stop (GAOL v5, see the containers above). |
| The intervals of floats (`gaol::intervalf`, `gaol::interval2f`) | **Unfinished.** `sqrt(intervalf)` returns its argument and `interval2f::inverse()` aborts; neither IBEX nor Codac uses them. | Compiled by none of the three builds, which have no option for them: only a developer of GAOL defines `GAOL_FLOAT_INTERVALS` (`gaol/gaol_config.h`). The audit still compares it between the builds, none of which defines it. |

## What these platforms showed

What building and testing GAOL on these platforms showed, while the workflows
were written and since their first run in September 2026, and what was
changed in GAOL for it; [What differs from GAOL](differences.md) gives each
change with its measures.

- **Bounds that were wrong on some platforms only.**
  - The hyperbolic functions, taken from the libm of the system: the libms
    of glibc 2.31, musl and MinGW-w64 are sometimes more than one double from
    the exact value. They are now those of CORE-MATH, correctly rounded, on
    every platform ([issue #1](https://github.com/Jordan08/GAOL/issues/1)).
  - The numbers read from text: the C runtime of Windows and musl on 64-bit
    ARM round `strtod()` to nearest in every direction, and
    `interval("0.1")` did not enclose 1/10 there. Numbers are now read
    exactly, and intervals written in decimal are rounded outward by GAOL
    rather than by the C library
    ([issue #3](https://github.com/Jordan08/GAOL/issues/3)).
  - `mid()` with Visual C++ (`/O2 /fp:strict`), which rewrote
    `(-.5)*x + y` into `y - .5*x`: `mid([2^-1074, MAX])` was wrong in the
    seven Release jobs of Visual Studio.
  - `mid()` on 64-bit ARM with autotools and meson, which did not give
    `-ffp-contract=off`: the compilers fused its multiplications and
    additions, and it returned a single double. The three builds now give
    the same flags, which the audit jobs check, on 64-bit ARM too (Ubuntu,
    macOS).
  - Square roots with Visual C++ for 32-bit x86, whose `sqrt` rounds to
    nearest in every rounding direction.
- **Operations that were slow on some platforms only**, which the table of
  `gaol_performance` in the summary of each Release job showed.
  - Reading the rounding direction before each operation made `x + y` take
    800 ns under Rosetta 2 and 82 to 98 ns with 32-bit Visual C++: an
    addition shows whether it is upward instead.
  - `fesetround()` cost 130 ns with mingw-w64 13, and 50 to 250 ns with
    Visual C++: on x86 processors the control registers are written
    directly.
  - `-ffloat-store`, given to GCC on every target, 64-bit ARM included,
    made `x * y` take 18.3 ns rather than 4.9 on x86-64: it is given only
    where doubles are still computed on the x87 unit.
- **Crashes and builds that failed.**
  - configure and meson did not install the headers for MinGW and Visual
    C++, and meson did not compile on Linux (`GETRUSAGE_IN_HEADER`).
  - The agreement jobs passed while a build had not configured in the
    containers, a pipe hiding the failure: they now fail, and print the
    logs.
  - `configure --enable-debug` did not compile: with `GAOL_DEBUGGING`,
    `gaol/parser/gaol_expression.h` wrote on `std::cout` without `<iostream>`. The
    Debug jobs of CMake, which now define `GAOL_DEBUGGING` too, and the test
    `debugging` compile that code.
  - `minimum()` and `maximum()` of two zeros of different signs gave +0 and
    -0 with Visual C++ in Release, rather than -0 and +0, which the unit
    test of GAOL 4 `float_functions` checks, built with Visual C++ since the
    tests of `check/` are in `tests/`.
  - A shared `libgaol` (configure, meson) did not export the classes and
    functions of the expressions (`gaol/parser/gaol_expression.h`), and a program
    building one did not link with it. The shared library jobs of CMake,
    autotools and meson, whose tests link with `libgaol.so`, build
    `tests/expressions.cpp`; `tests.sh`, which links them with the installed
    one, does not any more, the headers of the expressions being no longer
    installed (GAOL v5).
  - GCC 9.3 and 10.2 for 64-bit ARM (Debian 11 has GCC 10.2) stopped with an
    internal compiler error in `output_constant_pool_2`, from `-O1` on, on
    `gaol_interval_core.cpp`, `gaol_interval_pow.cpp` and
    `gaol_interval_relational.cpp`, once the NEON intervals were the
    default: for `vcombine_f64()` of a constant other than +0 and a
    variable, as in `interval(0.0, r)`, they put into the constant pool the
    constant with an integer 0 as its other half (GCC bugs 99037 and 100441,
    fixed in GCC 9.4 and 10.3). The constructors and the kernels set the
    two lanes with `vsetq_lane_f64()` instead (`neon_detail::stored()` of
    `gaol/core/gaol_interval_neon.h`), which gives the same instructions
    with Clang 18 and 21, and with GCC 12.2 for two variables, and *Debian
    11 Bullseye arm64 (GCC 10.2)* builds and tests GAOL with that compiler
    (GAOL v5).
- **Reports of the sanitizers that were suppressed at first**, and are fixed
  now: the nodes the parser did not free (`lsan.supp`,
  [issue #4](https://github.com/Jordan08/GAOL/issues/4)). Nothing is
  suppressed any more.
