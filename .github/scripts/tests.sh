#!/bin/sh
# Builds the tests of tests/ and tests/performance.cpp with a GAOL installed by
# the autotools or the meson build, and runs the tests, as the continuous
# integration does. To be run from the root of GAOL's sources:
#
#   sh .github/scripts/tests.sh <prefix of GAOL> static|shared
#
# static links libgaol.a, shared links libgaol.so (or .dylib) with an rpath,
# or on Windows the DLL, which the programs find on the PATH.
# No other library is linked: the elementary functions of CORE-MATH are
# compiled into libgaol itself. The flags of the tests are those of
# TEST_FLAGS, the flags of interval arithmetic, with which GAOL itself is
# compiled and which a project may give its own code (see CMakeLists.txt);
# on a 32-bit x86 processor, -msse2 -mfpmath=sse too, without which
# gaol/gaol_config.h refuses to compile (-mfpmath=387 -ffloat-store
# -fexcess-precision=fast where GAOL is built for a processor without SSE2,
# GAOL v5), and on 32-bit Windows -faligned-new=8
# too, which the SSE2 intervals need there and gaol/gaol_config.h checks; and
# -Wno-psabi where the compiler takes it, as tests/CMakeLists.txt gives it.
# Where pkg-config finds the gaol.pc that was installed, its Cflags are given
# too. Where the fma() of the C library is not correctly rounded (MSYS2 MINGW32,
# msvcrt: 44 of the 100000 checks of fma failed there), gaol_fma() of
# gaol/math/gaol_fma.h, a header of the sources that is not installed (-I., after
# the installed headers, which are found first), takes its place in the tests,
# where gaol_config.h says so (GAOL_SOFT_FMA, without -mfma) (GAOL v5).
#
# Four of the tests are built once more without any of these flags (GAOL v5),
# nor the -fno-fast-math that gaol.pc and gaol::gaol give the code of a project,
# but those that a 32-bit x86 processor needs: what rounds in GAOL is compiled
# in the library, and the headers compare the bounds without raising an
# exception whatever the flags. With -O2, and on
# x86-64 with -O3 and the instructions of the processor, where Clang computed
# the std::round() of an inline function of GAOL with an addition, which the
# rounding direction changes, and GCC and Clang the fma() of constants to nearest.
#
# Copyright (c) 2026 ENSTA, France
#
# By: Jordan NININ (created 2026-09-20)
#
# GAOL is a software distributed WITHOUT ANY WARRANTY. Read the associated
# COPYING.LIB file for information.
#
# The flags and the libraries are lists of words, which the shell has to split
# shellcheck disable=SC2086,SC2046
set -e
prefix=$1
linking=$2
flags="${TEST_FLAGS:--std=c++17 -O2 -frounding-math -fno-fast-math -ffp-contract=off}"
case "$(${CXX:-c++} -dumpmachine 2>/dev/null)" in
  i?86-*mingw*|i?86-*windows*) x86_32="-msse2 -mfpmath=sse -faligned-new=8" ;;
  i?86-*)
    if grep -q '^#define GAOL_USING_X87_UNIT 1' "$prefix/include/gaol/gaol_configuration.h"; then
      x86_32="-mfpmath=387 -ffloat-store -fexcess-precision=fast"
    else
      x86_32="-msse2 -mfpmath=sse"
    fi ;;
  *) x86_32="" ;;
esac
flags="$flags $x86_32"
# The flags of gaol.pc, which the code using GAOL is given (GAOL v5)
if command -v pkg-config > /dev/null && PKG_CONFIG_PATH="$prefix/lib/pkgconfig" pkg-config --exists gaol; then
  flags="$flags $(PKG_CONFIG_PATH="$prefix/lib/pkgconfig" pkg-config --cflags gaol)"
fi
# -Wno-psabi where the compiler takes it, as tests/CMakeLists.txt gives it,
# to every test below, the one built with gaol.pc included (GAOL v5)
psabi=""
if echo 'int main() { return 0; }' | ${CXX:-c++} -Werror -Wno-psabi -x c++ -c -o /dev/null - 2>/dev/null; then
  psabi="-Wno-psabi"
fi
if [ "$linking" = shared ]; then
  libs="-L$prefix/lib -lgaol -Wl,-rpath,$prefix/lib"
  # On Windows the programs find the DLL on the PATH (configure and meson
  # install it in bin), as a Unix path under MSYS2, where the colon of a
  # Windows path breaks the PATH (GAOL v5: no job ran the tests with a DLL)
  if command -v cygpath > /dev/null; then
    unix_prefix=$(cygpath -u "$prefix")
    PATH="$unix_prefix/bin:$unix_prefix/lib:$PATH"
  else
    PATH="$prefix/bin:$prefix/lib:$PATH"
  fi
  export PATH
else
  libs="$prefix/lib/libgaol.a"
fi
grep -H -E "GAOL_PRESERVE_ROUNDING|GAOL_USING_SSE2_INSTRUCTIONS|GAOL_USING_SSE3_INSTRUCTIONS|GAOL_USING_NEON_INSTRUCTIONS|GAOL_VERBOSE_MODE" "$prefix/include/gaol/gaol_configuration.h" || true
status=0
# test_ibex_codac: the cases of the unit tests that IBEX and Codac run on their
# intervals (GAOL v5). Not expressions, which builds the expressions of
# gaol_core with the headers of the sources of GAOL, that are not installed
for test in arithmetic elementary numbers other_functions reverse rounding_direction test_ibex_codac; do
  ${CXX:-c++} $flags $psabi -I"$prefix/include" -I. -Itests tests/$test.cpp $libs -o $test
  # The checks that failed, which the last lines do not show
  if ./$test > $test.log 2>&1; then
    tail -1 $test.log
  else
    grep -E "checks, [1-9][0-9]* failed|^FAILED" $test.log | head -60
    status=1
  fi
done
${CXX:-c++} $flags $psabi -I"$prefix/include" tests/performance.cpp $libs -o performance
# The tests without the flags (see above). Not -march=native with GCC for
# Windows, which keeps 256-bit registers on a stack it does not align (GCC bug
# 54412)
native=""
case "$(${CXX:-c++} -dumpmachine 2>/dev/null)" in
  x86_64-*linux*|x86_64-*darwin*)
    if echo 'int main() { return 0; }' | ${CXX:-c++} -march=native -x c++ -c -o /dev/null - 2>/dev/null; then
      native="-march=native"
    fi ;;
esac
for options in "-O2" ${native:+"-O3 $native"}; do
  for test in elementary other_functions rounding_direction test_ibex_codac; do
    ${CXX:-c++} -std=c++17 $options $x86_32 $psabi -I"$prefix/include" -I. -Itests tests/$test.cpp $libs -o ${test}_bare
    if ./${test}_bare > ${test}_bare.log 2>&1; then
      echo "without the flags of interval arithmetic, $options: $test: $(tail -1 ${test}_bare.log)"
    else
      echo "without the flags of interval arithmetic, $options: $test failed"
      grep -E "checks, [1-9][0-9]* failed|^FAILED" ${test}_bare.log | head -20
      status=1
    fi
  done
done
# The same test built with the flags and libraries of gaol.pc alone, and
# -Wno-psabi, where pkg-config exists; where it does not, and gaol.pc was
# installed, the script fails (below). The Cflags of gaol.pc carry the include
# directory, -fno-fast-math with GCC and Clang (GAOL v5: after the options of
# the project, it turns off their fast-math options), -frounding-math where
# GAOL is built without GAOL_PRESERVE_ROUNDING, and only there (GAOL v5: GAOL
# leaves the doubles of the program rounded upward), and, on 32-bit x86 alone,
# the flags that the headers need, and its Libs the library (GAOL v5: Cflags
# carried the flags of interval arithmetic, and Libs -mno-daz-ftz): another flag
# there, or -frounding-math missing, fails the script
if command -v pkg-config > /dev/null; then
  export PKG_CONFIG_PATH="$prefix/lib/pkgconfig"
  # -lgaol takes the shared library where there is one: on Windows, its DLL
  # has to be on the PATH (meson installs it in bin), as a Unix path under
  # MSYS2, where the colon of a Windows path breaks the PATH
  if command -v cygpath > /dev/null; then
    unix_prefix=$(cygpath -u "$prefix")
    export PATH="$unix_prefix/bin:$unix_prefix/lib:$PATH"
  else
    export PATH="$prefix/bin:$prefix/lib:$PATH"
  fi
  echo "pkg-config --cflags --libs gaol: $(pkg-config --cflags --libs gaol)"
  rounding=""
  if ! grep -q '^#define GAOL_PRESERVE_ROUNDING 1' "$prefix/include/gaol/gaol_configuration.h"; then
    rounding="-frounding-math"
    case " $(pkg-config --cflags gaol) " in
      *" -frounding-math "*) ;;
      *) echo "gaol.pc does not give -frounding-math to the code using a GAOL built without GAOL_PRESERVE_ROUNDING"
         status=1 ;;
    esac
  fi
  for flag in $(pkg-config --cflags --libs gaol); do
    case " $x86_32 -lgaol -fno-fast-math $rounding " in *" $flag "*) continue ;; esac
    case "$flag" in
      -I*|-L*) ;;
      *) echo "gaol.pc gives the code using GAOL the flag $flag"
         status=1 ;;
    esac
  done
  ${CXX:-c++} -std=c++17 -O2 $psabi $(pkg-config --cflags gaol) -I. -Itests tests/rounding_direction.cpp $(pkg-config --libs gaol) \
    -Wl,-rpath,"$prefix/lib" -o rounding_direction_pc
  if ./rounding_direction_pc > rounding_direction_pc.log 2>&1; then
    echo "with pkg-config: $(tail -1 rounding_direction_pc.log)"
  else
    echo "with pkg-config: rounding_direction failed (exit code $?)"
    grep -E "checks, [1-9][0-9]* failed|^FAILED" rounding_direction_pc.log | head -20
    status=1
  fi
elif [ -f "$prefix/lib/pkgconfig/gaol.pc" ]; then
  # gaol.pc was installed and cannot be checked: a failure, which a job
  # without pkg-config hid (GAOL v5: a line on the output, and success)
  echo "pkg-config not found: the gaol.pc installed in $prefix/lib/pkgconfig is not checked"
  status=1
else
  echo "pkg-config not found, and no gaol.pc installed in $prefix/lib/pkgconfig: gaol.pc not checked"
fi
exit $status
