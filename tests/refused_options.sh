#!/bin/sh
# The options gaol/gaol_config.h refuses where GCC and Clang define a macro for
# them, or where Clang warns about them, in the autotools and meson builds
# (GAOL v5), as the tests
# refused_finite_math_only, refused_fast_math and refused_positive of
# tests/CMakeLists.txt check them in the CMake build: refused_options.cpp, a
# program using GAOL, is compiled with the compiler and the flags the build
# gives the code using GAOL ($GAOL_CXX and $GAOL_CXXFLAGS), followed by
# -ffinite-math-only, then by -ffast-math, and the compilation has to fail with
# the message of the refusal; with neither, it has to succeed. The same for
# -fno-signed-zeros, -fno-trapping-math, -funsafe-math-optimizations and
# -freciprocal-math, where the compiler shows them by a macro (below), and for
# -fno-honor-nans and -fno-honor-infinities, where Clang has the warning by
# which gaol/gaol_honor_check.h, included by gaol/gaol_config.h, refuses them
# (below). The option comes after the flags, as in a program that gives it. A
# compilation fails for many reasons, so its exit status only counts for the
# ones that have to succeed, and for the refusals of -fno-honor-nans and
# -fno-honor-infinities, whose message a warning shows too. Only the
# preprocessor, the parser and the semantic analysis run (-fsyntax-only): the
# refusal is an #error, or an error of the analysis. Not with Visual C++,
# which has neither option nor macro: neither build runs it there. As CMake runs its tests with GCC and Clang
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

# -fno-honor-nans and -fno-honor-infinities of Clang (GAOL v5), which no macro
# shows and gaol/gaol_honor_check.h, included by gaol/gaol_config.h, refuses
# through the warning -Wnan-infinity-disabled of Clang 18 and later, as the
# tests refused_no_honor_nans, refused_no_honor_infinities, their _system
# forms and refused_no_honor_nans_turned_off of tests/CMakeLists.txt check
# them: where the compiler has the warning, the compilation has to fail, with
# the message of the refusal, with the headers found through -I and through
# -isystem (the include directories of the flags given as system ones, as
# CMake gives those of gaol::gaol from find_package), and it has to succeed
# with -fno-fast-math after the option. The message is in the output for a
# plain warning too, in the source line Clang shows under it: the exit status
# tells the error.
if printf '#if !defined(__has_warning)\n#error no __has_warning\n#elif !__has_warning("-Wnan-infinity-disabled")\n#error no -Wnan-infinity-disabled\n#endif\n' \
     | $GAOL_CXX $GAOL_CXXFLAGS -x c++ -fsyntax-only - > /dev/null 2>&1; then
  system_flags=
  next_is_directory=
  for flag in $GAOL_CXXFLAGS; do
    if [ -n "$next_is_directory" ]; then
      system_flags="$system_flags -isystem $flag"
      next_is_directory=
      continue
    fi
    case $flag in
      -I) next_is_directory=1 ;;
      -I*) system_flags="$system_flags -isystem ${flag#-I}" ;;
      *) system_flags="$system_flags $flag" ;;
    esac
  done
  for option in -fno-honor-nans -fno-honor-infinities; do
    for form in user system; do
      if [ $form = user ]; then flags=$GAOL_CXXFLAGS; else flags=$system_flags; fi
      if output=$($GAOL_CXX $flags $option -fsyntax-only "$source" 2>&1); then
        printf '%s\n' "$output"
        echo "FAIL: $option not refused, the headers of GAOL $form headers"
        status=1
      else
        case $output in
          *"GAOL cannot be compiled with $option"*)
            echo "PASS: $option refused, the headers of GAOL $form headers" ;;
          *)
            printf '%s\n' "$output"
            echo "FAIL: $option not refused with its message, the headers of GAOL $form headers"
            status=1 ;;
        esac
      fi
    done
  done
  if output=$($GAOL_CXX $GAOL_CXXFLAGS -fno-honor-nans -fno-fast-math -fsyntax-only "$source" 2>&1); then
    echo "PASS: -fno-honor-nans accepted with -fno-fast-math after it"
  else
    printf '%s\n' "$output"
    echo "FAIL: -fno-honor-nans refused with -fno-fast-math after it"
    status=1
  fi
else
  echo "SKIP: -fno-honor-nans and -fno-honor-infinities, without -Wnan-infinity-disabled"
fi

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
# defined by hand
output=$($GAOL_CXX $GAOL_CXXFLAGS -D_M_ARM64EC=1 -fsyntax-only "$source" 2>&1)
case $output in
  *"GAOL cannot be compiled for ARM64EC"*)
    echo "PASS: ARM64EC refused" ;;
  *)
    printf '%s\n' "$output"
    echo "FAIL: ARM64EC not refused"
    status=1 ;;
esac

# mingw-w64 for ARM (GAOL v5), which gaol/gaol_config.h accepts for 64-bit ARM
# before version 12 and refuses for 32-bit ARM and for 64-bit ARM of version 12
# or later linked with msvcrt.dll, as the tests refused_mingw_arm32,
# refused_mingw_arm64_msvcrt, mingw_arm64_before_12_accepted and
# mingw_arm64_ucrt_accepted of tests/CMakeLists.txt check it: refused_mingw_arm.cpp,
# which includes that header alone, says on an x86 system what the headers of
# the toolchain say. Not on a system of Windows, nor on an ARM one.
mingw_source=$(dirname "$0")/refused_mingw_arm.cpp
mingw_message="GAOL cannot be compiled with this mingw-w64 for ARM"
mingw_arm_refused() # bits major [flag]
{
  output=$($GAOL_CXX $GAOL_CXXFLAGS -DGAOL_TEST_MINGW_ARM_BITS="$1" -DGAOL_TEST_MINGW_MAJOR="$2" $3 -fsyntax-only "$mingw_source" 2>&1)
  case $output in
    *"$mingw_message"*)
      echo "PASS: mingw-w64 $2 for $1-bit ARM $3 refused" ;;
    *)
      printf '%s\n' "$output"
      echo "FAIL: mingw-w64 $2 for $1-bit ARM $3 not refused"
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
    if printf '#if !defined(__x86_64__) && !defined(__i386__)\n#error not an x86 system\n#endif\n' \
         | $GAOL_CXX $GAOL_CXXFLAGS -x c++ -fsyntax-only - > /dev/null 2>&1; then
      mingw_arm_refused 32 11
      mingw_arm_refused 64 12
      mingw_arm_accepted 64 11
      mingw_arm_accepted 64 12 -DGAOL_TEST_MINGW_UCRT=1
    else
      echo "SKIP: mingw-w64 for ARM, not an x86 system"
    fi ;;
esac

exit $status
