<!-- Copyright (c) 2026 ENSTA, France

     By: Jordan NININ (created 2026-10-24)

     GAOL is a software distributed WITHOUT ANY WARRANTY. Read the associated
     COPYING.LIB file for information. -->
# The scripts of the repository

Part of the documentation of [GAOL v5](../README.md#documentation).

Every script of the repository, by what it is for. Each one starts with a
comment that says how to run it and what it needs; this page says what it is
good for, so that the right one is found without opening them all. The scripts
written for GAOL are in the first seven sections, and the files taken from other
projects, which GAOL does not document one by one, are at the end. The scripts
that are sourced, not run, say so.

## Generated files, manual and coverage

| Script | What it is for |
|---|---|
| [gaol/parser/regenerate_parser.sh](../gaol/parser/regenerate_parser.sh) | Regenerates the lexer and the parser from `.lpp` and `.ypp` (flex 2.6.4, bison 3.8.2). Run it after any change of these sources. |
| [gaol/float/gaol_generator_mul_i2f.py](../gaol/float/gaol_generator_mul_i2f.py) | Writes the 256 cases of the multiplication of `interval2f` by the signs of the operands. A tool of the author (Python 3 and `ply`), which no build runs. |
| [manual/build-pdf.sh](../manual/build-pdf.sh) | Builds the manual v5 with `pdflatex`, in `manual/Manual_GAOLv5.pdf`. `make pdf` and the target `pdf` of CMake and meson call it. |
| [manual/check_examples.py](../manual/check_examples.py) | Compiles and runs each example of the manual v5 with an installed GAOL, and compares what it prints with what the manual shows. |
| [coverage/coverage_summary.py](../coverage/coverage_summary.py) | Reads the JSON of gcovr (7 or 8) and writes `coverage/README.md`: lines and branches by file, GAOL apart from CORE-MATH, and the lines never run. With `--fail-under 80`, fails where the tests run less than 80 % of the lines of GAOL. |
| [cmake/gaol_version.cmake](../cmake/gaol_version.cmake) | CMake module: `gaol_read_version()` reads `VERSION.txt` before `project()`, as `configure.ac` and `meson.build` do. |
| [cmake/gaol_package_source.cmake](../cmake/gaol_package_source.cmake) | Included by CPack: brings the name and the version of the archive of the sources up to date after a change of `VERSION.txt`. |

## Continuous integration: the audit of the three builds

In [.github/audit/](../.github/audit/).

| Script | What it is for |
|---|---|
| [audit.sh](../.github/audit/audit.sh) | Configures GAOL with CMake, autotools and meson with the default options and with five sets of options (the rounding direction preserved, with and without the AVX-512 path, the FPU intervals, no fused multiply-add instruction, no exceptions and the verbose mode), and writes `OUT/LABEL.json` and `OUT/LABEL-<variant>.json` (with `probe_build.py`). |
| [probe_build.py](../.github/audit/probe_build.py) | For the three configured builds, reads the compiler flags and the configuration GAOL sees, for a C++ source and for a C source of CORE-MATH. |
| [make_probe.py](../.github/audit/make_probe.py) | Writes a C++ file which, preprocessed with the flags of a build, shows the configuration GAOL sees, or with the argument `c` a C file for the C sources. |
| [compare.py](../.github/audit/compare.py) | Compares the macros and the flags of the three builds, and with `--check` fails if they differ, if a build did not configure, if a probe failed or if a build has no `gaol_configuration.h`. |
| [test_compare.py](../.github/audit/test_compare.py) | Runs `compare.py --check` on made-up results: builds that agree, a probe that failed, a build without `gaol_configuration.h`, builds that differ. |
| [logs.sh](../.github/audit/logs.sh) | When the audit fails, prints the end of the logs of the three builds, then exits with the same status. |

## Continuous integration: the checks

In [.github/scripts/](../.github/scripts/).

| Script | What it is for |
|---|---|
| [tests.sh](../.github/scripts/tests.sh) | Builds the tests with a GAOL installed by autotools or meson (`static` or `shared`), then runs them. |
| [headers.sh](../.github/scripts/headers.sh) | Checks that each installed header compiles alone in C++11 with `-Wall -Wextra -Wold-style-cast -Wundef -Werror`. |
| [check-intervals.sh](../.github/scripts/check-intervals.sh) | Fails unless the build computes with the expected intervals (`neon`, `sse2` or `fpu`), so that a silent fall back to the FPU does not leave the CI green. |
| [check-gcc-windows-fma.sh](../.github/scripts/check-gcc-windows-fma.sh) | Checks that no object of GCC for Windows names a 256-bit or 512-bit register (GCC bug 54412, the stack aligned on 16 bytes), and that the objects of `gaol_interval_core.cpp` and of the `cos` of CORE-MATH hold fused multiply-add instructions (`vfmadd`). |
| [library-flags.sh](../.github/scripts/library-flags.sh) | Prints the flags `-m*` and `-f*` that a CMake build of GAOL gives the C++ sources of the library, which `gaol.pc` no longer holds, but `-fno-fast-math`, and `-frounding-math` without `GAOL_PRESERVE_ROUNDING`. |
| [check-no-fma-call.sh](../.github/scripts/check-no-fma-call.sh) | Fails if an object of the library (`CMakeFiles/gaol.dir`, `CMakeFiles/gaol_core_math.dir`) calls the `fma()` of the C library, which GAOL does not call where that is mingw-w64's own or Cygwin's: the instruction, or `gaol_fma_upward()` and `gaol_fma()` (`gaol/math/gaol_fma.h`), take its place. It counts the undefined symbols too, so that a count of zero is no mere failure to read the objects. |
| [check-arm64-fma.sh](../.github/scripts/check-arm64-fma.sh) | On 64-bit ARM with the mingw-w64 whose math library is its own (before version 12), reads in the code that `fma()` is the fused instruction: the `fma()` of `libmingwex.a` is one `fmadd` and nothing else that computes, the objects of the library hold fused instructions, and none calls `fma()` or `round()`. It fails on a library without an `fma()` of its own, and counts the undefined symbols, as `check-no-fma-call.sh`. Uses `llvm-nm`, `llvm-ar` and `llvm-objdump` (`NM`, `AR` and `OBJDUMP`). |
| [comma-locale.sh](../.github/scripts/comma-locale.sh) | Generates or finds a locale that writes a decimal comma, so that `tests/numbers.cpp` does not pass without having tried one. |
| [sde-tests.sh](../.github/scripts/sde-tests.sh) | Runs the tests that compute with intervals under Intel SDE, which emulates AVX-512: the runners of GitHub for Windows and for Linux have it or not, according to the machine they get, and this covers the AVX-512 path there whichever they get. |
| [release-package.sh](../.github/scripts/release-package.sh) | Builds, tests and packages one configuration of the GitHub Release (`release.yml`), on the runner or in its container: checks what the configuration took (the intervals, the fused multiply-add instructions, the AVX-512 path of the variants, `/MD`, the version of macOS), runs the unit tests (under SDE for the AVX-512 path), makes the archive and the package of the system, then builds the tests of `tests/find_package` with the GAOL installed and with the one of the archive, checking that CMake found it there. |
| [refused-targets.sh](../.github/scripts/refused-targets.sh) | Checks that the three builds refuse, when configuring, the targets of Windows that `gaol/gaol_config.h` refuses (ARM64EC, Windows on 32-bit ARM with a compiler other than Visual C++, mingw-w64 for 64-bit ARM of version 12 or later linked with `msvcrt.dll`), their macros defined by hand for the C and for the C++ compiler, that each message says what to build instead, and that the neighbours GAOL takes (mingw-w64 for 64-bit ARM linking the UCRT or before version 12, Visual C++ for 32-bit ARM) configure. On x86, from the root of the tree. |
| [version-file.sh](../.github/scripts/version-file.sh) | Checks how `configure`, meson and autoconf read `VERSION.txt` written in several ways (UTF-8 byte order mark...). |
| [performance-ab.sh](../.github/scripts/performance-ab.sh) | Builds and measures two builds in turn in the same job: the base and the head of a pull request, or one source with two options. |
| [compare-performance.py](../.github/scripts/compare-performance.py) | Compares two series of measures (median, ratio, spread) and writes a Markdown table for the summary of a job. |
| [test-coverage-summary.py](../.github/scripts/test-coverage-summary.py) | Tests `coverage/coverage_summary.py` on made-up reports, in the forms of gcovr 7 and gcovr 8, in Python alone and without a build. |
| [test-performance-tools.py](../.github/scripts/test-performance-tools.py) | Tests `compare-performance.py` and `processor_name()` of `run_perf.sh`, in Python alone and without a build. |

The workflows of [.github/workflows/](../.github/workflows/) are read by
[actionlint](https://github.com/rhysd/actionlint), which runs `shellcheck` on
the steps that have a script, and reports nothing (GAOL v5):

```sh
docker run --rm -v "$PWD:/repo:ro" --workdir /repo rhysd/actionlint:latest
```

[.github/actionlint.yaml](../.github/actionlint.yaml) lists the one remark it
leaves out, with the reason. The scripts of [.github/](../.github/) and of
[doc/compare/code/](compare/code/) are read by `shellcheck`, run from the root
of the repository (its options are in [.shellcheckrc](../.shellcheckrc)), which
reports nothing either: the lists of flags that the shell has to split carry a
`# shellcheck disable=` with the reason.

## The work on the repository

In [.github/scripts/](../.github/scripts/), for the people who work on GAOL, not
for the CI (GAOL v5).

| Script | What it is for |
|---|---|
| [check_branch](../.github/scripts/check_branch) | Checks a branch before it is pushed, from the tree that holds it: `check_branch <branch> [base]`, the base being `origin/dev`. It reads the messages of the commits (two lines at most, no line that credits a tool), the files that a pull request must leave alone (the notes of the work, which the base marks `export-ignore` in `.gitattributes`, `ChangeLog`, `doc/differences.md` and the PDF of the manual) and the build products that were committed, and the whitespace. |
| [gcore](../.github/scripts/gcore) | Runs a command while holding some of the four core tokens that the sessions working on the machine share, so that their builds and their tests never use more than four cores in all: `gcore [-n N] <command>`. Copy it out of the tree before running it: it makes a `corelocks` directory in the parent of the directory that holds it. |

## Tests

In [tests/](../tests/). The eight `*_values.py` scripts write the headers of
reference values that the test programs include; they are run by hand when a
table changes, and need [mpmath](https://mpmath.org), but `fma_values.py`,
which computes with the rational numbers of Python alone. See [Tests](tests.md)
for what the programs check.

| Script | What it is for |
|---|---|
| [elementary_values.py](../tests/elementary_values.py) | Writes `elementary_values.h`: for each f(x), the greatest double below and the least double above, computed with mpmath, for `elementary.cpp`. |
| [extended_precision_values.py](../tests/extended_precision_values.py) | Writes `extended_precision_values.h`: the bounding values and the nearest double, to compare CORE-MATH and GAOL. |
| [compoundm1_values.py](../tests/compoundm1_values.py) | Writes `compoundm1_values.h`: the greatest double below and the least double above (1 + x)<sup>y</sup> − 1 at pairs (x, y), the hull over boxes, and the values of log(1 + x) and exp(t) − 1 to 256 bits, computed with mpmath and fractions, for `compoundm1.cpp`. |
| [hull_values.py](../tests/hull_values.py) | Writes the `TEST_HULL()` statements of `trigonometric.cpp`, `reverse_mappings.cpp` and `non_arithmetic.cpp`: the greatest double below and the least double above the hull of a function over an interval (the relational functions by `reverse_values.py`), computed with mpmath, with `TEST_HULL_EXACT_LO`, `TEST_HULL_EXACT_HI` or `TEST_SEQ` where a bound of the hull is a double; `--check` verifies they are in the three files. |
| [reverse_values.py](../tests/reverse_values.py) | Writes `reverse_values.h`: the cases of the reverse functions of IEEE 1788-2015 (10.5.4) for `reverse.cpp`. |
| [atan2_rel_values.py](../tests/atan2_rel_values.py) | Writes `atan2_rel_values.h`: the cases of `atan2Rev1` and `atan2Rev2`, for `reverse.cpp`. |
| [pow_rel_values.py](../tests/pow_rel_values.py) | Writes `pow_rel_values.h`: the cases of `powRev1` and `powRev2`, for `reverse.cpp`. |
| [fma_values.py](../tests/fma_values.py) | Writes `fma_values.h`: a*b + c rounded once in the four rounding directions, computed exactly with fractions, at triples on which a fused multiply-add goes wrong, for `core_math.cpp`, which checks against them the `fma()` of the C library and GAOL's own (those of `gaol/math/gaol_fma.h` and the `gaol_fma()` of its interface). |
| [refused_options.sh](../tests/refused_options.sh) | Checks that autotools and meson refuse the options and the targets `gaol/gaol_config.h` refuses, as the tests `refused_*` of CMake do: `-ffast-math`, `-ffinite-math-only`, and, where the compiler shows them by macros (GCC from 12 on), `-fno-signed-zeros`, `-fno-trapping-math`, `-funsafe-math-optimizations` and `-freciprocal-math`. |
| [release_flags.py](../tests/release_flags.py) | Checks that a project which brings GAOL in without a build type compiles it in release (`-O3`, `NDEBUG`, `GAOL_DEBUGGING` at 0). |
| [meson_subproject/check_flags.py](../tests/meson_subproject/check_flags.py) | Checks that a meson project which takes GAOL as a subproject gets the flags of its `gaol.pc`, `-fno-fast-math` with GCC and Clang, `-frounding-math` (`/fp:strict` with Visual C++ and clang-cl) without `enable-preserve-rounding`, and those of 32-bit x86, and none of the others GAOL is compiled with. |
| [compile_error.cmake](../tests/compile_error.cmake) | A `cmake -P` script that compiles a source whose compilation has to fail (the tests `refused_*` and `nodiscard_discard_cxx<N>`). |
| [cpack_stale_configure.cmake](../tests/cpack_stale_configure.cmake) | Tests the warning of CPack when the committed `configure` was generated for another version. |
| [automatic_configuration.cmake](../tests/automatic_configuration.cmake) | Tests the configuration that GAOL decides by itself (the fused multiply-add instructions, the AVX-512 path, the 128-bit integer, the debugging, the vector intervals) and the settings of the developers, in several configurations of one directory and in a cross-compilation. |
| [version_file.cmake](../tests/version_file.cmake) | Tests the reading of `VERSION.txt` by `gaol_read_version()` (byte order mark and other ways of writing it). |

## Tools for the tests

In [tests/tools/](../tests/tools/), with a `README.md` in each directory.

| Script | What it is for |
|---|---|
| [arith/diffarith.py](../tests/tools/arith/diffarith.py) | Differential test of the arithmetic: compiles `diffarith.cpp` against two builds or more and compares the outputs. |
| [cos/accurate_values.py](../tests/tools/cos/accurate_values.py) | Computes the roundings of cos(x) with mpmath and checks the table of `cos_accurate_path()` of `tests/core_math.cpp`. |
| [cos/mutate.py](../tests/tools/cos/mutate.py) | Mutation testing of the port of `cos.c` to `gaol_u128`: the test `core_math` has to fail. |
| [pow/beyond_values.py](../tests/tools/pow/beyond_values.py) | Computes the roundings of x<sup>y</sup> with mpmath and checks the values of the calls of `rounded_pow()` in `pow_beyond_the_doubles()` of `tests/core_math.cpp`. |
| [pow/build.py](../tests/tools/pow/build.py) | Compiles a program of `tests/tools/pow` against a build of GAOL, with the flags that build gives its own tests. |
| [pow/diffpow.py](../tests/tools/pow/diffpow.py) | Differential test of `pow`, on the same principle as `diffarith.py`. |
| [pow/gen_table.py](../tests/tools/pow/gen_table.py) | Reads and rewrites the table `pow_on_boxes()` of `tests/ieee1788.cpp` as lines "X \| Y \| S \| H". |
| [pow/checkrows.py](../tests/tools/pow/checkrows.py) | Checks the bounds of `pow` in a file of such lines against the exact power (mpmath, 500 bits). |
| [pow/mutate.py](../tests/tools/pow/mutate.py) | Mutation testing of `pow`: puts one deliberate error in the code, and the tests have to fail. |
| [pow/pown_bound.py](../tests/tools/pow/pown_bound.py) | Checks, with rationals, the bound K of the error of the integer powers of `pown_products()`. |
| [pow/negative_power_rows.py](../tests/tools/pow/negative_power_rows.py) | Writes rows `{ x, n, lo, hi }` for the table `negative[]` of `large_powers()` in `tests/arithmetic.cpp`: the tightest bounds of x<sup>n</sup> for a large negative n, computed with mpmath on 2000 bits, for x where GAOL's bounds are the tightest. |
| [asm-order/check_inline.py](../tests/tools/asm-order/check_inline.py) | Reads the assembly of the inline functions of the installed headers (GCC for x86-64), compiled without the flags of interval arithmetic, for an instruction that rounds: what rounds is in the library. |
| [asm-order/check_order.py](../tests/tools/asm-order/check_order.py) | Reads the assembly of the library (x86-64, GCC and Clang) for an instruction that rounds on the wrong side of a write of the control register (GCC bug 34678), and for the conversion of a subnormal constant through the x87 unit (a microcode assist on Intel, #224). |
| [ibex_codac/ibex_forward_cases.py](../tests/tools/ibex_codac/ibex_forward_cases.py), [ibexb_cases.py](../tests/tools/ibex_codac/ibexb_cases.py), [codac_cases.py](../tests/tools/ibex_codac/codac_cases.py) | The cases of the tables of `tests/test_ibex_codac.cpp` (unit tests of IBEX and Codac), their exact results (rationals, mpmath), and the check that the rows of the test are those the cases give. |
| [x86-csr/mutants.py](../tests/tools/x86-csr/mutants.py) | The mutants of `gaol_core::x86_*()` of `gaol/gaol_fpu.h`, the writes of the control registers of an x86 processor, and of the functions that give them the registers (`get_rounding()`, `set_rounding()`...), for `pow/mutate.py`: `rounding_direction` has to fail on each. |
| [x86-csr/amalgamate.py](../tests/tools/x86-csr/amalgamate.py) | One source file from three units of GAOL (the core of the intervals, the common code and `rounding_direction.cpp`), to compile with a compiler that takes one file, such as those of Compiler Explorer. |

## Comparisons with other libraries

In [doc/compare/](compare/README.md). The scripts of `code/` need `setup.sh`
first, which downloads and builds what the comparisons need under `$WORK`.

| Script | What it is for |
|---|---|
| [code/setup.sh](compare/code/setup.sh) | Downloads and builds GMP, MPFR, libieeep1788, filib++, PROFIL/BIAS and GAOL (with and without `GAOL_PRESERVE_ROUNDING`) for the comparisons. |
| [code/env.sh](compare/code/env.sh) | The variables shared by the scripts of `code/` (`WORK`, `PREFIX`, `FILIB_DIR`...). Sourced, not run. |
| [code/build_benchmarks.sh](compare/code/build_benchmarks.sh) | Compiles the programs of the benchmark and describes the machine. Sourced by `run_bench.sh` and `run_lines.sh`. |
| [code/run_all.sh](compare/code/run_all.sh) | Runs the whole comparison: setup, special cases, enclosure, benchmark, long lines. |
| [code/run_bench.sh](compare/code/run_bench.sh) | Draws the intervals, compiles and runs the benchmark of each library, and writes the tables of `performance.md`. |
| [code/run_lines.sh](compare/code/run_lines.sh) | Measures the long lines of `+ - * /` (`bench_ops.h`) and writes their tables in `performance.md`. |
| [code/run_lines_arm64.sh](compare/code/run_lines_arm64.sh) | The same lines on a 64-bit ARM processor (an Apple M2 under macOS, or an arm64 Linux), for GAOL v5 with and without the rounding direction preserved and for GAOL 4.2.3, the only libraries it builds (`setup.sh` builds libraries for x86): the table at the end of `performance.md`. |
| [code/run_perf.sh](compare/code/run_perf.sh) | `make perf`: measures GAOL v5 alone again on the benchmark and rewrites the tables with its new times. |
| [code/run_cases.sh](compare/code/run_cases.sh) | Generates and runs the programs of special cases for each library, and writes `special_cases.md`. |
| [code/run_enclosure.sh](compare/code/run_enclosure.sh) | Tests the enclosure of the elementary functions (GAOL, Boost) against mpmath, and writes `enclosure.md`. |
| [code/bench.py](compare/code/bench.py) | Draws the random intervals of the benchmark and turns its results into tables. |
| [code/cases.py](compare/code/cases.py) | Writes each special case once, generates a program per library, and computes the result the standard gives with mpmath. |
| [code/enclosure.py](compare/code/enclosure.py) | Draws the arguments of the elementary functions and checks their bounds against mpmath at 2000 bits. |
| [itf1788/fetch.sh](compare/itf1788/fetch.sh) | Fetches ITF1788, the test suite of IEEE 1788-2015, at a fixed commit, without copying it into the repository. |
| [itf1788/run.sh](compare/itf1788/run.sh) | Builds GAOL (SSE2 or NEON, then FPU), generates a program per `.itl` file, runs them and writes `itf1788.md`. |
| [itf1788/itf1788.py](compare/itf1788/itf1788.py) | The back end of GAOL v5 for ITF1788: reads the `.itl` files, generates the test programs and writes the report. |
| [tang2021/env.sh](compare/tang2021/env.sh) | The variables shared by `fetch.sh` and `run.sh` (`WORK`, `N`, `CC`, `CXX`, `JOBS`). Sourced, not run. |
| [tang2021/fetch.sh](compare/tang2021/fetch.sh) | Fetches the benchmark of Tang et al. (2021), without its 1.5 GB of inputs, and adds GAOL to it with a patch. |
| [tang2021/run.sh](compare/tang2021/run.sh) | Builds GAOL for each variant (`sse`, `fpu`), builds the benchmark with it, runs its queries and writes the tables of the results. |
| [tang2021/check.py](compare/tang2021/check.py) | Checks the queries `lo <= expression <= hi` of the benchmark with exact rationals, without Mathematica. |

## Taken from other projects

GAOL does not change these files, and does not document them one by one
([3rd/README.md](../3rd/README.md) lists what it changed in CORE-MATH).

| Files | What they are for |
|---|---|
| `config.guess`, `config.sub`, `configure`, `depcomp`, `compile`, `install-sh`, `ltmain.sh`, `missing`, `test-driver` at the root | Provided or generated by autoconf, automake and libtool, for the autotools build. |
| [3rd/math-core/](../3rd/math-core/): `check.sh`, `ci.sh`, `perf.sh`, `perf-all.sh`, `prof.sh`, `doc/Fortran.sh` | The tools of CORE-MATH: checking against MPFR, its CI, speed measures, profiling, and the Fortran module. |
| `3rd/math-core/ci/` (12 scripts) | The CI of CORE-MATH: Docker images, LLVM and RLIBM, and comparisons with these libraries. |
| `3rd/math-core/src/binary64/*/doit*.sh` (8), `log/logtiny.sh` and `log/lognearzero.sh` | The author's scripts of CORE-MATH: fits of polynomials with Sollya, the error bound of `log` (the last two run Gappa on `logtiny.g` and `lognearzero.g`, for the four rounding directions). |
