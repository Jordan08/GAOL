#!/bin/sh
# The options gaol/gaol_config.h refuses where GCC and Clang define a macro for
# them, in the autotools and meson builds (GAOL v5), as the tests
# refused_finite_math_only, refused_fast_math and refused_positive of
# tests/CMakeLists.txt check them in the CMake build: refused_options.cpp, a
# program using GAOL, is compiled with the compiler and the flags the build
# gives the code using GAOL ($GAOL_CXX and $GAOL_CXXFLAGS), followed by
# -ffinite-math-only, then by -ffast-math, and the compilation has to fail with
# the message of the refusal; with neither, it has to succeed. The same for
# -fno-signed-zeros, -fno-trapping-math, -funsafe-math-optimizations and
# -freciprocal-math, where the compiler shows them by a macro (below). The option comes
# after the flags, as in a program that gives it. A compilation
# fails for many reasons, so its exit status only counts for the one that has
# to succeed. Only the preprocessor and the parser run (-fsyntax-only): the
# refusal is an #error. Not with Visual C++, which has neither option nor
# macro: neither build runs it there. As CMake runs its tests with GCC and Clang
# only, a compiler that does not define __GNUC__ skips it (exit status 77).
#
# Copyright (c) 2026 ENSTA, France
#
# By: Jordan NININ (created 2026-10-06)
#
# GAOL is a software distributed WITHOUT ANY WARRANTY. Read the associated
# COPYING.LIB file for information.

: "${GAOL_CXX:?the compiler of the code using GAOL}"
source=$(dirname "$0")/refused_options.cpp
status=0

case $($GAOL_CXX $GAOL_CXXFLAGS -dM -E -x c++ /dev/null 2>/dev/null) in
  *__GNUC__*) ;;
  *) echo "SKIP: neither GCC nor Clang"; exit 77 ;;
esac

if output=$($GAOL_CXX $GAOL_CXXFLAGS -fsyntax-only "$source" 2>&1); then
  echo "PASS: compiled without a refused option"
else
  printf '%s\n' "$output"
  echo "FAIL: not compiled without a refused option"
  status=1
fi

for option in -ffinite-math-only -ffast-math; do
  output=$($GAOL_CXX $GAOL_CXXFLAGS $option -fsyntax-only "$source" 2>&1)
  case $output in
    *"GAOL cannot be compiled with $option"*)
      echo "PASS: $option refused" ;;
    *)
      printf '%s\n' "$output"
      echo "FAIL: $option not refused"
      status=1 ;;
  esac
done

# -fno-signed-zeros, -fno-trapping-math, -funsafe-math-optimizations and
# -freciprocal-math (GAOL v5), as the tests refused_no_signed_zeros,
# refused_no_trapping_math, refused_unsafe_math and refused_reciprocal_math of
# tests/CMakeLists.txt check them: where the compiler shows the option by its
# macro (__NO_SIGNED_ZEROS__, __NO_TRAPPING_MATH__, __ASSOCIATIVE_MATH__,
# __RECIPROCAL_MATH__), which GCC defines from GCC 12 on and GCC 9.4 and 11.4
# and Clang do not, the compilation has to fail with the message of the refusal
for case in "-fno-signed-zeros:__NO_SIGNED_ZEROS__:-fno-signed-zeros" \
            "-fno-trapping-math:__NO_TRAPPING_MATH__:-fno-trapping-math" \
            "-funsafe-math-optimizations:__ASSOCIATIVE_MATH__:-fassociative-math or -freciprocal-math" \
            "-freciprocal-math:__RECIPROCAL_MATH__:-fassociative-math or -freciprocal-math"; do
  option=${case%%:*}
  rest=${case#*:}
  macro=${rest%%:*}
  refused=${rest#*:}
  case $($GAOL_CXX $GAOL_CXXFLAGS $option -dM -E -x c++ /dev/null 2>/dev/null) in
    *"$macro"*) ;;
    *) echo "SKIP: $option, which the compiler shows by no macro"; continue ;;
  esac
  output=$($GAOL_CXX $GAOL_CXXFLAGS $option -fsyntax-only "$source" 2>&1)
  case $output in
    *"GAOL cannot be compiled with $refused"*)
      echo "PASS: $option refused" ;;
    *)
      printf '%s\n' "$output"
      echo "FAIL: $option not refused"
      status=1 ;;
  esac
done

# The SSE2 intervals on 32-bit Windows (GAOL v5), which gaol/gaol_config.h
# refuses where the compiler is not told to ask for aligned memory, as the
# tests refused_aligned_new, refused_aligned_new_cxx17 and
# refused_aligned_new_positive of tests/CMakeLists.txt check them in the CMake
# build: refused_aligned_new.cpp, which includes that header alone, is compiled
# with -D_WIN32 -U_WIN64 for the target and without -faligned-new=8, which the
# flags carry on 32-bit Windows, in C++11 and in C++17 (the flags of the
# autotools build are in C++17 already, which would leave out the case where GCC
# has no __cpp_aligned_new), and the compilation has to fail with the message
# of the refusal; with the option it has to succeed. Only where the intervals
# are the SSE2 ones, but not in the form of Visual C++ and clang-cl
# (-DGAOL_SSE2_UNALIGNED_STORAGE=1 in the flags, whose bounds need no aligned
# memory: tests/CMakeLists.txt leaves that case out too, GAOL v5), and on a
# system that is not Windows, whose headers take no -U_WIN64.
aligned_source=$(dirname "$0")/refused_aligned_new.cpp
aligned_message="need the compiler to ask for aligned memory"
aligned_flags=$(printf '%s\n' "$GAOL_CXXFLAGS" | sed 's/-faligned-new=8//g')
case $(uname -s 2>/dev/null) in
  MINGW*|MSYS*|CYGWIN*|Windows*)
    echo "SKIP: aligned new, on a system of Windows" ;;
  *)
    if printf '#include <gaol/gaol_config.h>\n#if !GAOL_USING_SSE2_INSTRUCTIONS || GAOL_SSE2_UNALIGNED_STORAGE\n#error not the SSE2 intervals in aligned memory\n#endif\n' \
         | $GAOL_CXX $GAOL_CXXFLAGS -x c++ -fsyntax-only - > /dev/null 2>&1; then
      for standard in -std=c++11 -std=c++17; do
        output=$($GAOL_CXX $aligned_flags $standard -D_WIN32 -U_WIN64 -fsyntax-only "$aligned_source" 2>&1)
        case $output in
          *"$aligned_message"*)
            echo "PASS: the SSE2 intervals on 32-bit Windows refused without -faligned-new=8 ($standard)" ;;
          *)
            printf '%s\n' "$output"
            echo "FAIL: the SSE2 intervals on 32-bit Windows not refused without -faligned-new=8 ($standard)"
            status=1 ;;
        esac
      done
      if output=$($GAOL_CXX $aligned_flags -D_WIN32 -U_WIN64 -faligned-new=8 -fsyntax-only "$aligned_source" 2>&1); then
        echo "PASS: the SSE2 intervals on 32-bit Windows accepted with -faligned-new=8"
      else
        printf '%s\n' "$output"
        echo "FAIL: the SSE2 intervals on 32-bit Windows refused with -faligned-new=8"
        status=1
      fi
    else
      echo "SKIP: aligned new, the intervals are not the SSE2 ones in aligned memory"
    fi ;;
esac

# ARM64EC (GAOL v5), which gaol/gaol_config.h refuses and no build targets, as
# the test refused_arm64ec of tests/CMakeLists.txt checks it: _M_ARM64EC is
# defined by hand, and the message says how to build for ARM64 instead
output=$($GAOL_CXX $GAOL_CXXFLAGS -D_M_ARM64EC=1 -fsyntax-only "$source" 2>&1)
case $output in
  *"GAOL cannot be compiled for ARM64EC"*"-A ARM64 rather than -A ARM64EC"*)
    echo "PASS: ARM64EC refused" ;;
  *)
    printf '%s\n' "$output"
    echo "FAIL: ARM64EC not refused, or without how to build for ARM64"
    status=1 ;;
esac

# A GAOL computing its doubles on the x87 unit, built for a 32-bit x86
# processor without SSE2 (GAOL_USING_X87_UNIT, GAOL v5), refuses the code that
# computes its doubles with SSE2, and Clang, as the test
# refused_x87_unit_with_sse2 of tests/CMakeLists.txt checks it: the macro is
# defined by hand, where the doubles of the code using GAOL are computed with
# SSE2 (__SSE2_MATH__), which they are not in the build for the x87 unit
case $($GAOL_CXX $GAOL_CXXFLAGS -dM -E -x c++ /dev/null 2>/dev/null) in
  *__SSE2_MATH__*)
    output=$($GAOL_CXX $GAOL_CXXFLAGS -DGAOL_USING_X87_UNIT=1 -fsyntax-only "$source" 2>&1)
    case $output in
      *"This GAOL computes its doubles on the x87 unit"*)
        echo "PASS: the code computing with SSE2 refused by a GAOL computing on the x87 unit" ;;
      *)
        printf '%s\n' "$output"
        echo "FAIL: the code computing with SSE2 not refused by a GAOL computing on the x87 unit"
        status=1 ;;
    esac ;;
  *)
    echo "SKIP: the x87 unit, the doubles of the code using GAOL are not computed with SSE2" ;;
esac

# mingw-w64 for ARM (GAOL v5), which gaol/gaol_config.h accepts for 64-bit ARM
# before version 12 and refuses for 32-bit ARM and for 64-bit ARM of version 12
# or later linked with msvcrt.dll, as the tests refused_mingw_arm32,
# refused_mingw_arm64_msvcrt, mingw_arm64_before_12_accepted and
# mingw_arm64_ucrt_accepted of tests/CMakeLists.txt check it: refused_mingw_arm.cpp,
# which includes that header alone, says on an x86 system what the headers of
# the toolchain say. Not on a system of Windows, nor on an ARM one, nor where
# GAOL computes its doubles on the x87 unit, which refuses mingw-w64 first
# (GAOL v5). The message of a refusal says what to build with instead.
mingw_source=$(dirname "$0")/refused_mingw_arm.cpp
mingw_message="GAOL cannot be compiled with this mingw-w64 for ARM"
mingw_arm_refused() # bits major instead
{
  output=$($GAOL_CXX $GAOL_CXXFLAGS -DGAOL_TEST_MINGW_ARM_BITS="$1" -DGAOL_TEST_MINGW_MAJOR="$2" -fsyntax-only "$mingw_source" 2>&1)
  case $output in
    *"$mingw_message"*"$3"*)
      echo "PASS: mingw-w64 $2 for $1-bit ARM refused" ;;
    *)
      printf '%s\n' "$output"
      echo "FAIL: mingw-w64 $2 for $1-bit ARM not refused, or without \"$3\""
      status=1 ;;
  esac
}
mingw_arm_accepted() # bits major [flag]
{
  if output=$($GAOL_CXX $GAOL_CXXFLAGS -DGAOL_TEST_MINGW_ARM_BITS="$1" -DGAOL_TEST_MINGW_MAJOR="$2" $3 -fsyntax-only "$mingw_source" 2>&1); then
    echo "PASS: mingw-w64 $2 for $1-bit ARM $3 accepted"
  else
    printf '%s\n' "$output"
    echo "FAIL: mingw-w64 $2 for $1-bit ARM $3 refused"
    status=1
  fi
}
case $(uname -s 2>/dev/null) in
  MINGW*|MSYS*|CYGWIN*|Windows*)
    echo "SKIP: mingw-w64 for ARM, on a system of Windows" ;;
  *)
    if printf '#if !defined(__x86_64__) && !defined(__i386__)\n#error not an x86 system\n#endif\n#if !defined(__SSE2_MATH__)\n#error the x87 unit\n#endif\n' \
         | $GAOL_CXX $GAOL_CXXFLAGS -x c++ -fsyntax-only - > /dev/null 2>&1; then
      mingw_arm_refused 32 11 "build GAOL for 64-bit ARM, with MSYS2 CLANGARM64"
      mingw_arm_refused 64 12 "Build GAOL with a mingw-w64 of version 12 or later that links the UCRT"
      mingw_arm_accepted 64 11
      mingw_arm_accepted 64 12 -DGAOL_TEST_MINGW_UCRT=1
    else
      echo "SKIP: mingw-w64 for ARM, not an x86 system, or GAOL computing on the x87 unit"
    fi ;;
esac

exit $status
