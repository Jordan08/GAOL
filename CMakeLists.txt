# ==================================================================
#  CMake build of GAOL
# ==================================================================
#
# GAOL, the interval arithmetic library written by Frederic Goualard
# (https://github.com/goualard-f/GAOL, GNU LGPL v2), comes with an autotools
# and a meson build, which GAOL v5 keeps. GAOL v5, written by Jordan Ninin,
# continues GAOL from its version 4.2.2. This CMake build is an addition of
# GAOL v5, written for Codac (https://github.com/codac-team/codac) and IBEX
# (https://github.com/ibex-team/ibex-lib). See the section of README.md about
# GAOL v5.
#
# Origin
# ------
# It takes the list of sources of GAOL's meson build (gaol/meson.build), and
# what Visual C++ needs follows the fork of GAOL of Fabrice Le Bars
# (https://github.com/lebarsfa/GAOL).
#
# The configuration is decided by the preprocessor
# (cmake/gaol_configuration.h.in) and by compilation checks rather than from
# CMAKE_SYSTEM_NAME and CMAKE_SYSTEM_PROCESSOR, which works the same in a
# cross-compilation. It builds with Visual C++, and it compiles CORE-MATH, which
# GAOL computes its elementary functions with, into libgaol, from the sources
# of 3rd/math-core. It also builds as a part of another project, brought in
# with FetchContent.
#
# Copyright (c) 2026 ENSTA, France
#
# By: Jordan NININ (created 2026-09-20)
#
# GAOL is a software distributed WITHOUT ANY WARRANTY. Read the associated
# COPYING.LIB file for information.

cmake_minimum_required(VERSION 3.14...3.25)

# The version of GAOL is the line of the file VERSION.txt, which configure.ac
# and meson.build read too: project() gives it to PROJECT_VERSION, whence the
# macros GAOL_*VERSION, the shared library, gaol.pc, gaolConfigVersion.cmake
# and the names of the packages. Three numbers without leading zeros, which the
# macros write as C integers. The file is not named VERSION: the root of the
# sources is on the include path, and on file systems that ignore case (macOS,
# Windows) #include <version>, which libc++ includes from <vector> or <cmath>,
# would find it. The reading, which ignores a byte order mark and the line ends
# of Windows, is in cmake/gaol_version.cmake, where the test version_file
# checks it (GAOL v5)
include("${CMAKE_CURRENT_SOURCE_DIR}/cmake/gaol_version.cmake")
gaol_read_version("${CMAKE_CURRENT_SOURCE_DIR}/VERSION.txt" _gaol_version _gaol_version_error)
if(_gaol_version_error)
  message(FATAL_ERROR "${_gaol_version_error}")
endif()

# Whether the configurations of a generator of several were given, on the
# command line or in the environment, before project() sets their default
if(DEFINED CMAKE_CONFIGURATION_TYPES OR DEFINED ENV{CMAKE_CONFIGURATION_TYPES})
  set(_gaol_configuration_types_given ON)
else()
  set(_gaol_configuration_types_given OFF)
endif()

project(gaol VERSION ${_gaol_version} LANGUAGES C CXX)

# The generator of Xcode builds the architectures of Xcode ($(ARCHS_STANDARD):
# arm64 and x86_64) when CMAKE_OSX_ARCHITECTURES is not given, and the
# configuration of GAOL below is that of one architecture, as with the other
# generators, configure and meson: it gives Xcode the architecture of the
# machine (GAOL v5). A list of architectures, which the user gives, is kept: the
# build is universal then.
if(CMAKE_GENERATOR STREQUAL "Xcode" AND NOT CMAKE_OSX_ARCHITECTURES AND CMAKE_HOST_SYSTEM_PROCESSOR)
  set(CMAKE_OSX_ARCHITECTURES "${CMAKE_HOST_SYSTEM_PROCESSOR}")
  message(STATUS "The generator of Xcode builds for the architecture of the machine, ${CMAKE_OSX_ARCHITECTURES}: CMAKE_OSX_ARCHITECTURES=\"arm64;x86_64\" asks for a universal build")
endif()

# A change of VERSION.txt configures again
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/VERSION.txt")

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)
include(CheckCCompilerFlag)
include(CheckCSourceCompiles)
include(CheckCXXCompilerFlag)
include(CheckCXXSourceCompiles)
include(CheckCXXSourceRuns)
include(CheckIncludeFileCXX)
include(CheckSymbolExists)

set(GAOL_IS_TOP_LEVEL OFF)
if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
  set(GAOL_IS_TOP_LEVEL ON)
  if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
  endif()
  # With a generator of several configurations (Visual Studio, Xcode, Ninja
  # Multi-Config), Release first among them, unless they were given: Ninja
  # Multi-Config builds the first by default. cmake --build with Visual Studio
  # builds Debug all the same without --config (GAOL v5)
  get_property(_gaol_multi_config GLOBAL PROPERTY GENERATOR_IS_MULTI_CONFIG)
  if(_gaol_multi_config AND NOT _gaol_configuration_types_given AND "Release" IN_LIST CMAKE_CONFIGURATION_TYPES)
    set(_gaol_types ${CMAKE_CONFIGURATION_TYPES})
    list(REMOVE_ITEM _gaol_types Release)
    list(INSERT _gaol_types 0 Release)
    set(CMAKE_CONFIGURATION_TYPES "${_gaol_types}" CACHE STRING "The configurations of the generator" FORCE)
  endif()
endif()

# libgaol, a static library, is compiled as position-independent
# code, so that they can be linked into shared libraries (Python bindings,
# plugins), unless the project building GAOL, or the command line, sets
# CMAKE_POSITION_INDEPENDENT_CODE, which is then followed. Brought in by
# FetchContent by a project that did not set it, GAOL was compiled without
# -fPIC, and a shared library linking gaol::gaol failed to link ("relocation
# R_X86_64_PC32 against symbol ... can not be used when making a shared object;
# recompile with -fPIC"). On x86_64, where GCC compiles with -fPIE by default,
# -fPIC changed the times of doc/compare by -5 to +2.4 %, the noise of the
# measure. The variable is set in this directory, which tests/ and examples/
# inherit, and not in a project that brings GAOL in.
if(NOT DEFINED CMAKE_POSITION_INDEPENDENT_CODE)
  set(CMAKE_POSITION_INDEPENDENT_CODE ON)
endif()

# The options of the user, the same with the three builds (GAOL v5): these and
# the standard ones of CMake (CMAKE_BUILD_TYPE, BUILD_SHARED_LIBS,
# CMAKE_POSITION_INDEPENDENT_CODE, CMAKE_OSX_ARCHITECTURES) are all that a user
# of GAOL sets; configure has --enable-preserve-rounding, --enable-simd,
# --enable-coverage, --with-tests and --with-examples, and meson
# enable-preserve-rounding, enable-simd, enable-coverage, with-tests and
# with-examples. The rest of the configuration -- the fused multiply-add
# instructions, the AVX-512 path, the 128-bit integer, the debugging, the memory
# the intervals need -- is decided by checks of the compiler and of the machine
# (compiled, linked and run: GAOL assumes that the compiler, the architecture
# and the system that configure and compile it are those of the code using it),
# and is told in the messages of this configuration.
option(GAOL_PRESERVE_ROUNDING "Restore the rounding direction found after each operation, rather than leaving it upward" OFF)
# The unit tests of tests/ and the examples of examples/, built by the build
# and run by make test (the tests) and make check (the tests and the
# examples), as --with-tests and --with-examples of configure, with-tests and
# with-examples of meson (GAOL v5; GAOL_BUILD_TESTS before). Only where GAOL
# is the project built: a project bringing GAOL in (add_subdirectory,
# FetchContent) may have options of the same names, for its own tests.
option(WITH_TESTS "Build the unit tests of tests/, which make test (ctest) and make check run" OFF)
option(WITH_EXAMPLES "Build the examples of examples/, which make check runs" OFF)
# The target pdf, which builds the manual of GAOL v5 with pdflatex, bibtex and
# makeindex (see The manuals below), as the target pdf of configure (make -C manual pdf)
# and of meson (with-doc) (GAOL v5)
option(WITH_DOC "Add the target pdf, which builds the manual of GAOL v5 in manual/Manual_GAOLv5.pdf (pdflatex, bibtex and makeindex)" OFF)
# libgaol is a static library, or with BUILD_SHARED_LIBS=ON, the variable of
# CMake, a shared one, libgaol.so.<major>.<minor>.<micro> as with configure and
# meson (GAOL v5).
# Always static with Visual C++, whose declarations of GAOL carry no
# __declspec(dllexport).
# GAOL_SIMD (--enable-simd of configure, enable-simd of meson): the intervals
# are computed with the vector instructions of the processor, as soon as it has
# them: SSE2 on x86 processors, NEON on 64-bit ARM processors, with every
# compiler (GAOL v5: GAOL_ARM64 was an option of its own, independent of
# GAOL_SIMD). Off, or on any other processor (32-bit ARM, POWER, s390x,
# RISC-V...), they are computed with the FPU, as before.
option(GAOL_SIMD "Compute the intervals with the vector instructions of the processor, SSE2 on x86 and NEON on 64-bit ARM, rather than with the FPU" ON)
# GAOL_ARM64 is the same switch under its old name, for the code below: a -D
# that still asks for it OFF with GAOL_SIMD ON is no longer read
if(DEFINED CACHE{GAOL_ARM64})
  if(NOT "$CACHE{GAOL_ARM64}" AND GAOL_SIMD)
    message(WARNING "GAOL_ARM64=OFF is no longer an option: the NEON intervals of 64-bit ARM processors follow GAOL_SIMD (-DGAOL_SIMD=OFF computes the intervals with the FPU)")
  endif()
endif()
set(GAOL_ARM64 ${GAOL_SIMD})
# Coverage: the library and the tests compiled with the counters of gcov
# (--coverage), and the target "coverage", which runs the tests and writes the
# report in coverage/ (see coverage/README.md). GCC and Clang only; the build has
# to be a Debug or an unoptimized one for the counts to follow the source.
option(GAOL_COVERAGE "Compile GAOL and its tests with the counters of gcov, and add the target coverage, which runs the tests and writes the report in coverage/" OFF)
# No option for the intervals of floats, gaol::intervalf and gaol::interval2f,
# unfinished, which only a developer of GAOL compiles (see gaol/gaol_config.h)
# Interprocedural optimization (link-time optimization) is not offered
#
# No option of GAOL turns it on, and GAOL does not turn it off on its own
# sources (GAOL v5): CMAKE_INTERPROCEDURAL_OPTIMIZATION, given to this build or
# to a project taking GAOL by FetchContent, reaches the target gaol. It makes
# GAOL's basic operations faster where the code using GAOL is compiled with it
# too, and the elementary functions slower, whose sources, of CORE-MATH, are
# compiled apart without it (gaol_core_math below). On 20 September 2026, with
# GCC and the code of then, it broke the bounds: GAOL failed
# tests/rounding_direction.cpp, which checks that an operation gives the same
# result whatever the rounding direction the calling code left. With
# GAOL_PRESERVE_ROUNDING, textToInterval("sin(1)+exp(0.1)") gave an upper bound
# one double below the right one when the caller left the direction downward or
# toward zero: the compiler moved floating-point operations across the changes
# of rounding direction, which -frounding-math is meant to forbid. With GCC
# 15.2 and the code of 13 November 2026, the 63 tests pass with it, with and
# without GAOL_PRESERVE_ROUNDING, and with GCC 13.3 as well, which a job of
# linux.yml builds it with, the direction preserved. That job passed on the
# processors with AVX-512 only, where the arithmetic takes the AVX-512 path: on
# the SSE2 path (GAOL_PREFER_AVX512=OFF, or an AMD EPYC 7763), GCC 12.4, 13.3
# and 14.2 failed tests/arithmetic.cpp with it (5240 checks of 7 365 456 with
# 13.3, about 24 700 with the others; 15.2 passed) until operator+=(double),
# -=(double), *=(double), /=(double), %=(double), %=(const interval&) and
# divide_general(), the quotient by an interval with a zero, kept their result
# before the direction is given back, as the other operations do (GCC bug
# 34678, see gaol/gaol_fpu.h): GCC 12.4, 13.3 and 14.2 then pass (GCC 12.4
# failed [1]%[3] with literal operands until %=(const interval&) did; no test
# failed for *=(double), /=(double), %=(double) and divide_general() alone).
# A job of linux.yml builds it with the SSE2 path whatever the runner is (GCC
# 13.3, GAOL_PREFER_AVX512=OFF). The other compilers and versions were not tried
# with it, and it is not offered (see doc/three-builds.md). A -flto given by
# hand in CMAKE_C_FLAGS
# reaches the sources of CORE-MATH too, as one in CFLAGS does in the autotools
# build and one in c_args in meson's.

# The settings of the developers of GAOL (GAOL v5), which the checks decide by
# themselves and which a developer gives with -D to run a path the machine would
# not take: they are not options of the user, and no table of the documentation
# offers them but doc/building.md, in a section of their own. A setting that is
# not given is left to the checks; given, it is read where it applies below (it
# is not declared with option(), so that a build directory holds it only if it
# was asked for):
#   GAOL_FMA=OFF                    no fused multiply-add instructions
#   GAOL_PREFER_AVX512=ON|OFF       the AVX-512 path asked for, or refused
#   GAOL_U128_EMULATION=ON          the 128-bit integer of two 64-bit halves
#   GAOL_FMA_SOFTWARE=ON            fma() computed by gaol/math/gaol_fma.h
#   GAOL_DEBUG=ON                   GAOL and CORE-MATH built for debugging
#   GAOL_VERBOSE_MODE=ON            a line on the standard error at init/cleanup
#   GAOL_EXCEPTIONS_ENABLED=OFF     abort instead of raising exceptions
#   GAOL_SSE2_UNALIGNED_STORAGE=ON  the SSE2 intervals of 32-bit Windows
#   GAOL_SSE2=OFF                   the doubles of 32-bit x86 on the x87 unit
#   GAOL_MACHINE_RUNS_FMA=1, GAOL_MACHINE_RUNS_AVX512=1
#                                   what the run checks would have found, in a
#                                   cross-compilation or under an emulator
# The entries of the options this change removed (GAOL_ARM64, GAOL_FMA,
# GAOL_DEBUG, GAOL_VERBOSE_MODE, GAOL_U128_EMULATION and the record
# GAOL_PREFER_AVX512_DERIVED) that an older build directory holds are harmless
# but for GAOL_PREFER_AVX512, which the older CMake kept with the value it had
# derived, and whose record GAOL_PREFER_AVX512_DERIVED tells it.
#
# The older CMake told the default it had derived from a request by the help
# string of the entry, which the command line sets, and by the value, equal to
# the record: the entry goes where it is no request, and stays where it is one.
# A directory from before that CMake, which holds no record, keeps the OFF its
# option() cached, a refusal: -UGAOL_PREFER_AVX512 gives the default again.
if(DEFINED GAOL_PREFER_AVX512_DERIVED)
  get_property(_gaol_help CACHE GAOL_PREFER_AVX512 PROPERTY HELPSTRING)
  if(NOT DEFINED CACHE{GAOL_PREFER_AVX512}
     OR ("$CACHE{GAOL_PREFER_AVX512}" STREQUAL "${GAOL_PREFER_AVX512_DERIVED}"
         AND NOT "${_gaol_help}" STREQUAL "No help, variable specified on the command line."))
    unset(GAOL_PREFER_AVX512 CACHE)
    unset(GAOL_PREFER_AVX512)
  endif()
  unset(GAOL_PREFER_AVX512_DERIVED CACHE)
  unset(GAOL_PREFER_AVX512_DERIVED)
endif()

# As configure.ac and meson.build ask: -std=c++11; C99 for the sources of
# CORE-MATH, with the GNU extensions (CMake's default), which the inline
# assembly of atan2 needs (see 3rd/README.md)
set(CMAKE_CXX_STANDARD 11)
# The standard library of Visual C++ needs C++14 (GAOL v5): Clang with the
# driver of GCC for the target of Visual C++ (clang++ for x86_64-pc-windows-msvc
# or i686-pc-windows-msvc) simulates it, and the -std=c++11 that CMake 3.14 gives
# it does not compile the headers of that library (the more recent CMakes map 11
# to 14 there already). clang-cl simulates it too, and gets /std:c++14, which is
# its default
if(CMAKE_CXX_SIMULATE_ID STREQUAL "MSVC")
  set(CMAKE_CXX_STANDARD 14)
endif()
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_C_STANDARD 99)

# The unwind semantics of the C++ exceptions with Visual C++ (GAOL v5): CMake
# puts /EHsc in CMAKE_CXX_FLAGS on every architecture but 32-bit ARM
# (Modules/Platform/Windows-MSVC.cmake), where Visual C++ then warned C4530 and
# did not run the destructors of the automatic objects an exception passes
# through, among them the rounding_guard that sets the rounding direction back
# when a reading throws (gaol/core/gaol_interval_io.cpp, the lexer). GAOL, its
# tests and its examples get /EHsc there, as meson gives it with every
# architecture, unless CMAKE_CXX_FLAGS asks for another /EH model. The
# configuration "Visual Studio 2022 ARM (32-bit)" of windows.yml fails on a
# C4530.
if(MSVC AND NOT CMAKE_CXX_FLAGS MATCHES "(^| )[/-]EH")
  string(APPEND CMAKE_CXX_FLAGS " /EHsc")
endif()


################################################################################
# The compilation flags of interval arithmetic
################################################################################
#
# GAOL computes with the rounding direction set upward once for all, and needs
# every floating-point operation to be rounded in the direction in effect, as
# it is written: not evaluated at compile time in the default rounding, nor
# contracted into a fused multiply-add. These flags are given to GAOL and
# CORE-MATH, and to the code using GAOL only those its headers need, and the
# one the doubles of a program need where GAOL leaves the direction upward
# (GAOL_USER_FLAGS below): no inline function of GAOL's headers rounds (GAOL v5,
# which gave them all to the targets linking gaol::gaol).

# The targets of Windows that gaol/gaol_config.h refuses when compiling are
# refused when configuring too, with what to build instead (GAOL v5: the
# configuration went on, and the build stopped at the first source of GAOL):
#  - ARM64EC, the 64-bit ARM code of Windows that keeps the conventions of x64;
#  - Windows on 32-bit ARM with a compiler other than Visual C++: mingw-w64,
#    whose own fma() is not fused there, or Clang, which does not honour the
#    rounding direction there (Clang for 32-bit ARM is refused below on every
#    system, with the advice for Linux; here the advice is for Windows);
#  - mingw-w64 for 64-bit ARM of version 12 or later linked with msvcrt.dll,
#    whose fma() and round() are those of mingw-w64's own math library
#    (GAOL_MINGW_OWN_MATH of gaol/gaol_mingw_own_math.h, which the checks
#    include), and which no build has tested.
# The C compiler, which builds CORE-MATH, is checked as well as the C++ one.
# configure.ac and meson.build make the same checks with the same messages,
# but for the commands of their build. A refusal takes its check out of the
# cache, so that the next configuration of the directory makes it again.
# .github/scripts/refused-targets.sh configures the three builds with the
# macros of these targets defined by hand, and checks the messages.
# gaol_refuse_target(<name> <condition> <target> <reason> <instead>): the
# configuration stops where the condition holds for the C or the C++ compiler
function(gaol_refuse_target name condition target reason instead)
  set(CMAKE_REQUIRED_INCLUDES "${PROJECT_SOURCE_DIR}")
  set(_source "#include \"gaol/gaol_mingw_own_math.h\"
#if ${condition}
#error ${target}
#endif
int main(void) { return 0; }")
  foreach(_lang C CXX)
    if(_lang STREQUAL "C")
      check_c_source_compiles("${_source}" GAOL_C_NOT_${name})
      set(_lang_name "C")
    else()
      check_cxx_source_compiles("${_source}" GAOL_CXX_NOT_${name})
      set(_lang_name "C++")
    endif()
    if(NOT GAOL_${_lang}_NOT_${name})
      unset(GAOL_${_lang}_NOT_${name} CACHE)
      message(FATAL_ERROR
        "GAOL cannot be built with the ${_lang_name} compiler ${CMAKE_${_lang}_COMPILER} "
        "(${CMAKE_${_lang}_COMPILER_ID} ${CMAKE_${_lang}_COMPILER_VERSION}) for ${target}.\n"
        "${reason}\n${instead}")
    endif()
  endforeach()
endfunction()
string(CONCAT _gaol_reason
  "ARM64EC, the 64-bit ARM code of Windows that keeps the conventions of x64, is no target of GAOL: GAOL "
  "would take its paths for x64 there, which set the rounding direction through the MXCSR of the SSE "
  "instructions, not known to reach the FPCR that rounds the ARM64 instructions the code runs.")
string(CONCAT _gaol_instead
  "Build GAOL, and the code using it, for ARM64, where GAOL computes with the NEON instructions, in a new "
  "build directory: with the Visual Studio generators, -A ARM64 rather than -A ARM64EC; with another "
  "generator, in the environment of vcvarsall.bat arm64 (x64_arm64 on an x64 machine), without /arm64EC in "
  "CMAKE_C_FLAGS and CMAKE_CXX_FLAGS; with clang-cl, --target=aarch64-pc-windows-msvc rather than "
  "arm64ec-pc-windows-msvc.")
gaol_refuse_target(ARM64EC "defined(_M_ARM64EC)" "ARM64EC" "${_gaol_reason}" "${_gaol_instead}")
string(CONCAT _gaol_reason
  "On 32-bit ARM processors the fma() of mingw-w64's own math library, which a mingw-w64 before version 12, "
  "or linked with msvcrt.dll, gives GAOL, is not fused (fmacd, which is vmla.f64, a product and a sum each "
  "rounded), and Clang, the compiler of mingw-w64 there and clang-cl, does not honour the rounding direction: "
  "the intervals GAOL computes would not enclose the values they should.")
string(CONCAT _gaol_instead
  "Windows 11 runs on 64-bit ARM processors: build GAOL for 64-bit ARM, with MSYS2 CLANGARM64, llvm-mingw in "
  "its UCRT variant, or Visual Studio (-A ARM64), in a new build directory. On a processor that has 32-bit "
  "ARM only, build GAOL under Linux with GCC (armhf).")
gaol_refuse_target(WINDOWS_ARM32
  "defined(_WIN32) && (defined(__arm__) || defined(_M_ARM)) && !defined(__aarch64__) && (defined(__MINGW32__) || defined(__clang__))"
  "Windows on a 32-bit ARM processor" "${_gaol_reason}" "${_gaol_instead}")
string(CONCAT _gaol_reason
  "This mingw-w64, of version 12 or later and linked with msvcrt.dll rather than the UCRT, gives GAOL the "
  "fma() and round() of mingw-w64's own math library: on 64-bit ARM only mingw-w64 before version 12 is "
  "tested so (llvm-mingw 20230320), and no toolchain of version 12 or later linking msvcrt.dll is known to "
  "build GAOL there.")
string(CONCAT _gaol_instead
  "Build GAOL with a mingw-w64 of version 12 or later that links the UCRT (MSYS2 CLANGARM64, or llvm-mingw in "
  "its UCRT variant), with mingw-w64 11, or with Visual Studio (-A ARM64), in a new build directory.")
gaol_refuse_target(MINGW_ARM64_MSVCRT
  "GAOL_MINGW_OWN_MATH && defined(__aarch64__) && __MINGW64_VERSION_MAJOR >= 12"
  "this mingw-w64 for 64-bit ARM" "${_gaol_reason}" "${_gaol_instead}")
unset(_gaol_reason)
unset(_gaol_instead)

# Clang does not honour the rounding direction on 32-bit ARM processors: it
# does not support -frounding-math there ("overriding currently unsupported
# rounding mode on this target") and optimizes floating-point operations as if
# they were always rounded to nearest. Built by Clang 21 for 32-bit ARM, 4556 of
# 16000 random products, squares and cubes computed by GAOL did not enclose
# their exact value; built by GCC 15, none. GAOL is not built with it there.
check_cxx_source_compiles("
  #if !(defined(__arm__) || defined(_M_ARM)) || defined(__aarch64__)
  #error not a 32-bit ARM target
  #endif
  int main() { return 0; }"
  GAOL_TARGET_IS_ARM32)
if(GAOL_TARGET_IS_ARM32)
  set(_clang_compilers "")
  foreach(lang C CXX)
    if(CMAKE_${lang}_COMPILER_ID MATCHES "Clang")
      list(APPEND _clang_compilers "${CMAKE_${lang}_COMPILER} (${CMAKE_${lang}_COMPILER_ID} ${CMAKE_${lang}_COMPILER_VERSION})")
    endif()
  endforeach()
  if(_clang_compilers)
    string(REPLACE ";" "\n  " _clang_compilers "${_clang_compilers}")
    message(FATAL_ERROR
      "GAOL cannot be built with Clang for a 32-bit ARM processor, and this build uses\n"
      "  ${_clang_compilers}\n"
      "Clang does not honour the rounding direction on 32-bit ARM processors: it does not support "
      "-frounding-math there (\"overriding currently unsupported rounding mode on this target\") and "
      "optimizes floating-point operations as if they were always rounded to nearest. GAOL computes "
      "with the rounding direction set upward, so that the intervals it computes would not enclose the "
      "values they should (built by Clang 21, 4556 of 16000 random products, squares and cubes did not).\n"
      "Build GAOL with GCC, which honours the rounding direction on 32-bit ARM processors, for "
      "instance:\n"
      "  cmake -S . -B build -DCMAKE_C_COMPILER=gcc -DCMAKE_CXX_COMPILER=g++\n"
      "on a 32-bit ARM system (package g++ of Debian, Ubuntu or Raspberry Pi OS), or\n"
      "  cmake -S . -B build -DCMAKE_C_COMPILER=arm-linux-gnueabihf-gcc -DCMAKE_CXX_COMPILER=arm-linux-gnueabihf-g++\n"
      "to cross-compile (package g++-arm-linux-gnueabihf of Debian and Ubuntu), in a new build "
      "directory.")
  endif()
endif()

# mingw-w64 whose fma() or round() is wrong is built with GAOL's own (GAOL v5).
# On x86-64, before version 12 (the MinGW-w64 GCC 11 to 13 of Chocolatey) and
# linked with msvcrt.dll rather than the UCRT (MSYS2 MINGW64, the cross
# compilers of Debian and Ubuntu), the fma() and round() of the programs are
# those of mingw-w64's own math library, computed in doubles: that fma() is not
# correctly rounded, and CORE-MATH's functions compute with it where the
# compiler has no -mfma; that round() depends on the rounding direction. GAOL
# calls neither: gaol_round() of gaol/math/gaol_round.h, which reads the bits,
# takes the place of round() wherever GAOL_MINGW_OWN_MATH of gaol/gaol_config.h
# is 1, and fma() is the instruction, with -mfma, which GAOL_FMA gives GCC and
# Clang for Windows on a processor that has it (below: the build runs a program
# compiled with the flags, and leaves them out where the processor does not run
# it), and without it gaol/math/gaol_fma.h, which computes it with integers
# (gaol_fma_upward() in CORE-MATH and in the operations of GAOL, rounded upward,
# the direction they run in, and gaol_fma() for gaol::gaol_fma(), exact in the
# four directions; GAOL_SOFT_FMA of gaol/gaol_config.h is 1): GAOL_FMA=OFF, or a
# processor without the instructions. Cygwin, whose fma()
# is wrong too, is treated so. On 32-bit x86, where mingw-w64 computes them on
# the x87 unit, the same holds: the fma() of the mingw-w64 9 of WinLibs (GCC 11)
# rounded each of its partial sums to a double, and that of mingw-w64 11 (GCC 12
# and 13), in extended precision, was one double off in 125 results of 400,000.
# On 64-bit ARM, mingw-w64 before version 12 is accepted as well, GAOL calling
# gaol_round() and taking fma() as the instruction (llvm-mingw 20230320, built
# and tested, as MSYS2 CLANGARM64, which links the UCRT); gaol/gaol_config.h
# refuses mingw-w64 for 32-bit ARM, and for 64-bit ARM from version 12 on when
# linked with msvcrt.dll, a refusal that tests/refused_mingw_arm.cpp checks with
# the macros of such a toolchain defined by hand on x86, no real toolchain being
# built. From version 12 on, a toolchain linking the UCRT takes those of
# ucrtbase.dll, which pass the tests.
#
# Two reasons had GAOL refuse the MinGW-w64 of Chocolatey before version 15,
# and both are gone now that GAOL bounds its elementary functions with
# CORE-MATH (GAOL v5):
#
# - the math library of mingw-w64 before version 12 was not accurate enough for
#   the hyperbolic functions GAOL took from it (acosh() near 1 was up to 25
#   million floats away from the exact value, and asinh() of large negative
#   numbers NaN). GAOL takes no elementary function from the math library of
#   the system any more: CORE-MATH gives them all, correctly rounded, whatever
#   the system;
# - fesetround() of mingw-w64 12 runs the instruction cpuid at each call, which
#   takes microseconds in a virtual machine (3.5 against 130 nanoseconds with
#   mingw-w64 13), and GAOL changed the rounding direction four times for each
#   exp(), log(), sin() or cos() of an interval. It changes it no more: the
#   functions of CORE-MATH are correctly rounded in the direction in effect, so
#   GAOL calls them in the upward rounding it keeps
#   (gaol/math/gaol_double_op.h).
#
# The continuous integration builds GAOL with the MinGW-w64 GCC 11.2.0 to 15.2.0
# of Chocolatey on x86-64 and on 32-bit x86, and with MSYS2 UCRT64, CLANG64,
# CLANGARM64 and MINGW64 (GCC and Clang), runs the tests with them, and builds
# and tests without -mfma, with gaol/math/gaol_fma.h, GCC 13.2.0 on x86-64, GCC
# 11.2.0 and 13.2.0 on 32-bit x86, MSYS2 MINGW64 (GCC), MSYS2 MINGW32 and Cygwin
# (.github/workflows/windows.yml).

# GAOL_INTERVAL_FLAGS are the flags of GAOL's own sources and of CORE-MATH, and
# of the tests that compute in other rounding directions themselves
# (tests/CMakeLists.txt) and of gaol_bench, the benchmark of make perf, compiled
# as doc/compare/code/env.sh compiles it (below): the code using GAOL is given
# none of them but -fno-fast-math, and -frounding-math without
# GAOL_PRESERVE_ROUNDING, for its own doubles (GAOL v5;
# gaol::gaol and gaol.pc gave them all), as no inline function of the installed
# headers computes with the rounding direction (tests/tools/asm-order/
# check_inline.py) nor needs them. GAOL_USER_FLAGS are the flags that the code
# using GAOL does need: -fno-fast-math with GCC and Clang, after the flags of
# the project (GAOL v5: given again after #449, which had taken it out with the
# others), which turns off -ffast-math, -ffinite-math-only, and the options no
# macro shows, -fno-honor-nans and -fno-honor-infinities alone with Clang,
# whose results of the inline functions of the headers are wrong (with Clang 21
# and -fno-honor-infinities, interval(x) of one double was empty for every x;
# see doc/three-builds.md); without GAOL_PRESERVE_ROUNDING, -frounding-math
# with GCC and Clang, after -fno-fast-math, and /fp:strict with Visual C++ and
# clang-cl, for the doubles of the program, which GAOL leaves rounded upward
# from its initialization on (GAOL v5: given again after #449; GCC counted
# when compiling, to nearest, the 501 turns of for(t = 0; t < 5; t += 1e-2),
# and run upward, the last turn had t = 5.0000000000001155, outside its
# condition; with GAOL_PRESERVE_ROUNDING, the program computes in its own
# direction, and is given neither); and, on a 32-bit x86 processor, doubles
# computed with SSE2, and on Windows the aligned memory of the SSE2 intervals,
# whose two bounds are the two lanes of a register (GAOL_ALIGNED_NEW_FLAGS
# below, for its C++).
# On a 32-bit x86 processor without SSE2 (GAOL v5), the doubles are computed
# on the x87 unit (GAOL_USING_X87_UNIT of gaol/gaol_configuration.h, which
# gaol/gaol_config.h reads): with GCC and -ffloat-store, which stores each
# double variable in memory and so rounds it to a double, as -mfpmath=387
# leaves the values of the registers with 64-bit significands; with Visual C++
# and /arch:IA32. Rounded upward twice, a result is rounded upward once, and the
# bounds enclose the exact results; rounded to nearest twice, it can be the
# other neighbour of the exact value (one result of CORE-MATH in about 5000),
# so that nothing ensures that every interval is the tightest one, which a
# warning says. Without -ffloat-store, 30 to 40 % of the results of CORE-MATH
# rounded upward were wrong, and no bound was certified. Chosen when the
# machine building does not run a program compiled for SSE2, or when
# -DGAOL_SSE2=OFF asks for it (a setting of the developers, for a library
# running on any 32-bit x86 processor, or to run that path on a newer one;
# -DGAOL_SSE2=ON keeps SSE2 on a machine without it). When cross-compiling, no
# program can be run, and SSE2 stays. Clang, which ignores -ffloat-store, and
# MinGW-w64 and Cygwin, which no job runs on the x87 unit, are refused there.
set(GAOL_USING_X87_UNIT OFF)
function(gaol_doubles_on_x87 sse2_flags result)
  set(_x87 OFF)
  if(DEFINED GAOL_SSE2 AND NOT GAOL_SSE2)
    set(_x87 ON)
    message(STATUS "Doubles computed on the x87 unit: GAOL_SSE2=OFF")
  elseif(NOT DEFINED GAOL_SSE2 AND NOT CMAKE_CROSSCOMPILING)
    # An SSE2 addition, which a processor without SSE2 stops on, after a
    # program without it: where no program runs (a runtime library missing),
    # SSE2 stays, as when cross-compiling
    check_cxx_source_runs("int main() { volatile double a = 1.0; return a == 1.0 ? 0 : 1; }"
      GAOL_MACHINE_RUNS_A_PROGRAM)
    set(CMAKE_REQUIRED_FLAGS "${sse2_flags}")
    check_cxx_source_runs("
      #include <emmintrin.h>
      int main() {
        volatile double a = 1.0, b = 0.5;
        return _mm_cvtsd_f64(_mm_add_sd(_mm_set_sd(a), _mm_set_sd(b))) == 1.5 ? 0 : 1;
      }"
      GAOL_MACHINE_RUNS_SSE2)
    unset(CMAKE_REQUIRED_FLAGS)
    if(GAOL_MACHINE_RUNS_A_PROGRAM AND NOT GAOL_MACHINE_RUNS_SSE2)
      set(_x87 ON)
      message(STATUS "Doubles computed on the x87 unit: this machine does not run a program compiled with ${sse2_flags}")
    endif()
  endif()
  set(${result} ${_x87} PARENT_SCOPE)
endfunction()
set(_gaol_x87_msvc_warning
  "With Visual C++ (/arch:IA32), which has no -ffloat-store, the x87 unit keeps the intermediate values of an "
  "expression with its 15-bit exponent: at the edges of the range of the doubles (subnormal numbers, results "
  "beyond DBL_MAX, integer powers beyond 2^64), some functions give wrong values, whose bounds may not enclose the "
  "exact results (cancel_minus() and cancel_plus() next to DBL_MAX, the floors of the division of a subnormal by "
  "pi, pown() beyond the long longs, atan2_rel()). Build GAOL with GCC, or for a processor with SSE2, where they "
  "are right.")
set(_gaol_x87_warning
  "GAOL computes its doubles on the x87 unit, for a 32-bit x86 processor without SSE2: on this kind of "
  "processor, nothing ensures that every interval GAOL computes is the tightest one (results rounded to nearest "
  "are rounded twice, in the registers of the x87 unit and then to a double). Built for a processor with SSE2, "
  "GAOL computes with SSE2.")

set(GAOL_INTERVAL_FLAGS "")
set(GAOL_USER_FLAGS "")
if(MSVC)
  list(APPEND GAOL_INTERVAL_FLAGS /fp:strict)
  # The doubles of the code using GAOL, computed upward from GAOL's
  # initialization on without GAOL_PRESERVE_ROUNDING (see GAOL_USER_FLAGS
  # above, GAOL v5)
  if(NOT GAOL_PRESERVE_ROUNDING)
    list(APPEND GAOL_USER_FLAGS /fp:strict)
  endif()
  # clang-cl for 32-bit x86 computes doubles on the x87 unit, even with
  # /arch:SSE2 (_M_IX86_FP 1, clang-cl 18), which gaol/gaol_config.h refuses:
  # -msse2 has it compute them in SSE2 (_M_IX86_FP 2, FLT_EVAL_METHOD 0), as
  # Visual C++ does by default. Given to the code using GAOL too (gaol::gaol),
  # which includes the headers the check is in.
  if(CMAKE_CXX_COMPILER_ID STREQUAL "Clang" AND CMAKE_SIZEOF_VOID_P EQUAL 4
     AND CMAKE_CXX_COMPILER_ARCHITECTURE_ID MATCHES "^[Xx]86$")
    if(DEFINED GAOL_SSE2 AND NOT GAOL_SSE2)
      message(FATAL_ERROR "GAOL_SSE2=OFF: clang-cl does not compute GAOL's doubles on the x87 unit, which Visual C++ (cl) and GCC do (/arch:IA32 with cl)")
    endif()
    list(APPEND GAOL_INTERVAL_FLAGS -msse2)
    list(APPEND GAOL_USER_FLAGS -msse2)
  endif()
  # Visual C++ (cl) for 32-bit x86 computes with SSE2 by default (/arch:SSE2),
  # and on the x87 unit with /arch:IA32, which it is given for a processor
  # without SSE2 (see GAOL_USING_X87_UNIT above). Given to the code using GAOL
  # too, which gaol/gaol_config.h requires to compute there as well
  if(CMAKE_CXX_COMPILER_ID STREQUAL "MSVC" AND CMAKE_SIZEOF_VOID_P EQUAL 4
     AND CMAKE_CXX_COMPILER_ARCHITECTURE_ID MATCHES "^[Xx]86$")
    gaol_doubles_on_x87("/arch:SSE2" GAOL_USING_X87_UNIT)
    if(GAOL_USING_X87_UNIT)
      list(APPEND GAOL_INTERVAL_FLAGS /arch:IA32)
      list(APPEND GAOL_USER_FLAGS /arch:IA32)
      message(WARNING ${_gaol_x87_warning})
      # Visual C++ has no -ffloat-store, and keeps the intermediate values of an
      # expression in the x87 registers, with their 15-bit exponent: at the
      # edges of the range of the doubles, 22 checks of the tests failed, with
      # bounds that did not enclose the exact values (GAOL v5; no job of the
      # continuous integration builds this configuration, on the maintainer's
      # decision of 9 December 2026)
      message(WARNING ${_gaol_x87_msvc_warning})
    endif()
  endif()
else()
  # Each flag where the compiler takes it. GCC and Clang take all three: a
  # check that fails with them was made to fail by the flags given to the
  # compiler, CMAKE_CXX_FLAGS or CXXFLAGS (a warning such as
  # "command-line option '-Wstrict-prototypes' is valid for C/ObjC but not for
  # C++" fails the check of every flag), and GAOL would be built without them,
  # its bounds no longer enclosing the values they should: GAOL is not built
  # then (GAOL v5: it was built so, with no word of it, and 15 of its 56 unit
  # tests failed). The same holds of the C compiler and -frounding-math below.
  # The checks of CMake 3.14 do not count that warning (their pattern reads
  # "command line option", which GCC no longer writes): they pass, and GAOL
  # has the flags there.
  # The results of the failed checks are taken out of the cache, so that
  # configuring again after the flags are changed checks them again
  set(_gaol_refused_flags "")
  foreach(flag -frounding-math -fno-fast-math -ffp-contract=off)
    string(MAKE_C_IDENTIFIER "${flag}" _flag_id)
    string(TOUPPER "GAOL_COMPILER_SUPPORTS${_flag_id}" _flag_var)
    check_cxx_compiler_flag("${flag}" ${_flag_var})
    if(${_flag_var})
      list(APPEND GAOL_INTERVAL_FLAGS ${flag})
      if(flag STREQUAL "-fno-fast-math")
        list(APPEND GAOL_USER_FLAGS ${flag})
      endif()
    elseif(CMAKE_CXX_COMPILER_ID MATCHES "^(GNU|Clang|AppleClang)$")
      list(APPEND _gaol_refused_flags ${flag})
      unset(${_flag_var} CACHE)
    endif()
  endforeach()
  if(_gaol_refused_flags)
    string(REPLACE ";" " " _gaol_refused_flags "${_gaol_refused_flags}")
    message(FATAL_ERROR
      "The checks of the C++ compiler ${CMAKE_CXX_COMPILER} (${CMAKE_CXX_COMPILER_ID} ${CMAKE_CXX_COMPILER_VERSION}) "
      "found that it does not take ${_gaol_refused_flags}, which every GCC and Clang take: a flag it is given, "
      "in CMAKE_CXX_FLAGS (\"${CMAKE_CXX_FLAGS}\") or CXXFLAGS, makes the checks fail, as one it warns of "
      "(\"command-line option ... is valid for C/ObjC but not for C++\"; the output of the checks is in CMakeFiles/CMakeConfigureLog.yaml, CMakeError.log before CMake 3.26). "
      "Built without these flags, GAOL would compute intervals that do not enclose the values they should.\n"
      "Take the flag out of CMAKE_CXX_FLAGS (or CXXFLAGS) and configure again.")
  endif()
  # -frounding-math for the doubles of the code using GAOL, computed upward
  # from GAOL's initialization on without GAOL_PRESERVE_ROUNDING (see
  # GAOL_USER_FLAGS above), after -fno-fast-math: Clang's -ffast-math turns
  # -frounding-math off, which -fno-fast-math does not turn on again (GAOL v5)
  if(NOT GAOL_PRESERVE_ROUNDING AND GAOL_COMPILER_SUPPORTS_FROUNDING_MATH)
    list(APPEND GAOL_USER_FLAGS -frounding-math)
  endif()

  # On a 32-bit x86 processor, doubles are computed in SSE2 rather than on the
  # x87. CORE-MATH assumes every operation on doubles rounded to a double
  # (FLT_EVAL_METHOD 0, see 3rd/math-core/README.md). Computed on the x87, in
  # extended precision, its results rounded to nearest are rounded twice and
  # 175 arguments gave the other neighbour of f(x) (Debian 12 i386, GCC 12);
  # GCC 9 rounded to nearest at compile time the constants CORE-MATH rounds in
  # the direction in effect, and GAOL's bounds of exp2(-1075), expm1(-800) or
  # atan2() of a tiny and a huge number did not enclose the exact values
  # (tests/extended_precision.cpp). Visual C++ computes in SSE2 already. Not
  # on a processor without SSE2 (GAOL_USING_X87_UNIT above, GAOL v5).
  check_cxx_source_compiles("
    #if !defined(__i386__)
    #error not a 32-bit x86 target
    #endif
    int main() { return 0; }"
    GAOL_TARGET_IS_X86_32)
  # On a processor without SSE2, the x87 unit with GCC and -ffloat-store (see
  # GAOL_USING_X87_UNIT above): -mfpmath=387, given to the code using GAOL too,
  # whose doubles have to be computed there as well (gaol/gaol_config.h), and
  # -ffloat-store below
  if(GAOL_TARGET_IS_X86_32)
    check_cxx_compiler_flag("-msse2 -mfpmath=sse" GAOL_COMPILER_SUPPORTS_MSSE2_MFPMATH_SSE)
    if(GAOL_COMPILER_SUPPORTS_MSSE2_MFPMATH_SSE)
      gaol_doubles_on_x87("-msse2 -mfpmath=sse" GAOL_USING_X87_UNIT)
    endif()
    if(GAOL_USING_X87_UNIT)
      if(NOT CMAKE_CXX_COMPILER_ID STREQUAL "GNU" OR NOT CMAKE_C_COMPILER_ID STREQUAL "GNU")
        message(FATAL_ERROR
          "GAOL computes its doubles on the x87 unit of a 32-bit x86 processor without SSE2 with GCC only, and this "
          "build uses ${CMAKE_CXX_COMPILER_ID} ${CMAKE_CXX_COMPILER_VERSION} (C++) and ${CMAKE_C_COMPILER_ID} (C): "
          "Clang ignores -ffloat-store, which rounds each double variable to a double there. Build GAOL with GCC, "
          "or for a processor with SSE2.")
      endif()
      check_cxx_source_compiles("
        #if defined(_WIN32) || defined(__CYGWIN__)
        #error Windows or Cygwin
        #endif
        int main() { return 0; }"
        GAOL_TARGET_IS_NOT_WINDOWS)
      if(NOT GAOL_TARGET_IS_NOT_WINDOWS)
        message(FATAL_ERROR
          "GAOL does not compute its doubles on the x87 unit with MinGW-w64 or Cygwin, which no job of its continuous "
          "integration runs there: build GAOL for a processor with SSE2, or with Visual C++ (/arch:IA32).")
      endif()
      list(APPEND GAOL_INTERVAL_FLAGS -mfpmath=387)
      list(APPEND GAOL_USER_FLAGS -mfpmath=387)
      # -fexcess-precision=fast: from GCC 13 on, the strict modes of C++
      # (-std=c++11, which the three builds give) take the standard excess
      # precision, where -ffloat-store no longer stores the temporaries of an
      # expression, kept in long double: a lower bound computed upward and
      # negated, -(y - x), was rounded upward after the negation (g++ 15, the
      # lower bound of 1 - 2^-60 was 1). GCC 12 and before keep the fast one
      check_cxx_compiler_flag(-fexcess-precision=fast GAOL_COMPILER_SUPPORTS_FEXCESS_PRECISION_FAST)
      if(GAOL_COMPILER_SUPPORTS_FEXCESS_PRECISION_FAST)
        list(APPEND GAOL_INTERVAL_FLAGS -fexcess-precision=fast)
      endif()
      message(WARNING ${_gaol_x87_warning})
    elseif(GAOL_COMPILER_SUPPORTS_MSSE2_MFPMATH_SSE)
      list(APPEND GAOL_INTERVAL_FLAGS -msse2 -mfpmath=sse)
      list(APPEND GAOL_USER_FLAGS -msse2 -mfpmath=sse)
    endif()
  endif()
  # GCC 12 for a 64-bit ARM target (Debian 12, 12.2.0): with -frounding-math,
  # GCC does not fold the conversion of the long double __DBL_DENORM_MIN__ to a
  # double, and writes the long double itself, 16 bytes, in a constant
  # initializer that holds std::numeric_limits<double>::denorm_min() (GCC 12.1
  # to 12.3 and 13.1 to 13.2, see doc/using.md; the aarch64 long double has 16
  # bytes, and a list of doubles is written wrongly there). The constants
  # after it in the anchor of the section, which -fsection-anchors makes GCC
  # turn on from -O1, are then read 8 bytes too early: in decimal_output() of
  # tests/numbers.cpp, the precisions {1, 2, 4, 6, 15, 16, 17, 20} were read
  # as {0, 1074790400, 1, 2, 4, 6, 15, 16}, and the test never ended (a
  # snprintf with 10^9 digits). The shift depends on the layout of the
  # constants of a file, so that any change of it showed the error or hid it.
  # -fno-section-anchors keeps the offsets right, which -O1, -fno-dse,
  # -fno-store-merging and -fstack-reuse=none do not; the initializer is still
  # wrong, and a program writes the double as a literal. Not given to the code
  # using GAOL, even where it is given -frounding-math (without
  # GAOL_PRESERVE_ROUNDING), on the maintainer's decision of 9 December 2026
  # (GAOL v5)
  check_cxx_source_compiles("
    #if defined(__clang__) || !defined(__GNUC__) || __GNUC__ != 12 || !defined(__aarch64__)
    #error not GCC 12 for a 64-bit ARM target
    #endif
    int main() { return 0; }"
    GAOL_COMPILER_IS_GCC_12_AARCH64)
  if(GAOL_COMPILER_IS_GCC_12_AARCH64)
    check_cxx_compiler_flag("-fno-section-anchors" GAOL_COMPILER_SUPPORTS_FNO_SECTION_ANCHORS)
    if(GAOL_COMPILER_SUPPORTS_FNO_SECTION_ANCHORS)
      list(APPEND GAOL_INTERVAL_FLAGS -fno-section-anchors)
    endif()
  endif()
  # GAOL refuses -ffast-math, -ffinite-math-only and doubles computed on the
  # x87 unit at compile time (gaol/gaol_config.h): the flags above keep them
  # away, but on the x87 unit of a processor without SSE2, which they ask for.

  # -ffloat-store only where doubles are still computed on the x87 unit
  # (FLT_EVAL_METHOD not 0: a 32-bit x86 target without SSE2), whose 80-bit
  # registers keep more digits than a double. Computed in double precision
  # (SSE2, ARM, and the other processors), doubles gain nothing from it, and
  # GCC stored every double variable in memory rather than in a register.
  string(REPLACE ";" " " CMAKE_REQUIRED_FLAGS "${GAOL_INTERVAL_FLAGS}")
  check_cxx_source_compiles("
    #include <cfloat>
    #if defined(FLT_EVAL_METHOD) && FLT_EVAL_METHOD == 0
    #error doubles are computed in double precision
    #endif
    int main() { return 0; }"
    GAOL_DOUBLES_IN_EXTENDED_PRECISION)
  unset(CMAKE_REQUIRED_FLAGS)
  if(GAOL_DOUBLES_IN_EXTENDED_PRECISION)
    check_cxx_compiler_flag(-ffloat-store GAOL_COMPILER_SUPPORTS_FFLOAT_STORE)
    if(GAOL_COMPILER_SUPPORTS_FFLOAT_STORE)
      list(APPEND GAOL_INTERVAL_FLAGS -ffloat-store)
      # The code using a GAOL computing on the x87 unit too, so that it
      # computes its doubles as GAOL does, with -fexcess-precision=fast (above)
      # (GAOL v5)
      if(GAOL_USING_X87_UNIT)
        list(APPEND GAOL_USER_FLAGS -ffloat-store)
        if(GAOL_COMPILER_SUPPORTS_FEXCESS_PRECISION_FAST)
          list(APPEND GAOL_USER_FLAGS -fexcess-precision=fast)
        endif()
      endif()
    endif()
  endif()

  # A compiler may take -frounding-math and still not honour the rounding
  # direction on the target, and say so ("overriding currently unsupported
  # rounding mode on this target"), as Clang 14 does for 64-bit ARM processors:
  # built by it, GAOL gave bounds of pow() and nth_root() that did not enclose
  # the exact values (tests/elementary.cpp and tests/arithmetic.cpp), which
  # Clang 18 did not. GAOL is not built with such a compiler, as with Clang for
  # 32-bit ARM processors above. The C compiler is checked as well as the C++
  # one: it builds CORE-MATH (GAOL v5).
  set(_gaol_rounding_math_hint
    "This compiler does not honour the rounding direction on this target, and says so of -frounding-math "
    "(\"overriding currently unsupported rounding mode on this target\"). GAOL computes with the rounding "
    "direction set upward, so that the intervals it computes would not enclose the values they should "
    "(built by Clang 14 for 64-bit ARM processors, bounds of pow() and nth_root() did not). The C compiler "
    "builds CORE-MATH and the C++ compiler the rest of GAOL: neither may be such a compiler.\n"
    "Build GAOL with a compiler that honours the rounding direction on this target, such as GCC or a later "
    "version of Clang (Clang 18 does on 64-bit ARM processors), in a new build directory, for instance:\n"
    "  cmake -S . -B build -DCMAKE_C_COMPILER=clang-18 -DCMAKE_CXX_COMPILER=clang++-18\n"
    "(the clang-18 of Ubuntu 24.04, or any later version), or, where no such Clang is installed,\n"
    "  cmake -S . -B build -DCMAKE_C_COMPILER=gcc -DCMAKE_CXX_COMPILER=g++")
  if(GAOL_COMPILER_SUPPORTS_FROUNDING_MATH)
    set(CMAKE_REQUIRED_FLAGS "-frounding-math")
    check_cxx_source_compiles("int main() { return 0; }" GAOL_COMPILER_HONOURS_ROUNDING_MATH
                              FAIL_REGEX "unsupported rounding mode")
    unset(CMAKE_REQUIRED_FLAGS)
    if(NOT GAOL_COMPILER_HONOURS_ROUNDING_MATH)
      message(FATAL_ERROR
        "GAOL cannot be built with the C++ compiler ${CMAKE_CXX_COMPILER} (${CMAKE_CXX_COMPILER_ID} ${CMAKE_CXX_COMPILER_VERSION}) "
        "for this target.\n" ${_gaol_rounding_math_hint})
    endif()
  endif()
  check_c_compiler_flag(-frounding-math GAOL_C_COMPILER_SUPPORTS_FROUNDING_MATH)
  if(NOT GAOL_C_COMPILER_SUPPORTS_FROUNDING_MATH AND CMAKE_C_COMPILER_ID MATCHES "^(GNU|Clang|AppleClang)$")
    unset(GAOL_C_COMPILER_SUPPORTS_FROUNDING_MATH CACHE)
    message(FATAL_ERROR
      "The checks of the C compiler ${CMAKE_C_COMPILER} (${CMAKE_C_COMPILER_ID} ${CMAKE_C_COMPILER_VERSION}) "
      "found that it does not take -frounding-math, which every GCC and Clang take: a flag it is given, "
      "in CMAKE_C_FLAGS (\"${CMAKE_C_FLAGS}\") or CFLAGS, makes the check fail, as one it warns of "
      "(\"command-line option ... is valid for C++/ObjC++ but not for C\"; the output of the checks is in CMakeFiles/CMakeConfigureLog.yaml, CMakeError.log before CMake 3.26). "
      "The C compiler builds CORE-MATH, whose bounds would not enclose the values they should.\n"
      "Take the flag out of CMAKE_C_FLAGS (or CFLAGS) and configure again.")
  endif()
  if(GAOL_C_COMPILER_SUPPORTS_FROUNDING_MATH)
    set(CMAKE_REQUIRED_FLAGS "-frounding-math")
    check_c_source_compiles("int main(void) { return 0; }" GAOL_C_COMPILER_HONOURS_ROUNDING_MATH
                            FAIL_REGEX "unsupported rounding mode")
    unset(CMAKE_REQUIRED_FLAGS)
    if(NOT GAOL_C_COMPILER_HONOURS_ROUNDING_MATH)
      message(FATAL_ERROR
        "GAOL cannot be built with the C compiler ${CMAKE_C_COMPILER} (${CMAKE_C_COMPILER_ID} ${CMAKE_C_COMPILER_VERSION}) "
        "for this target.\n" ${_gaol_rounding_math_hint})
    endif()
  endif()
endif()
string(REPLACE ";" " " GAOL_INTERVAL_FLAGS_STRING "${GAOL_INTERVAL_FLAGS}")

# The fused multiply-add instructions of the processor (GAOL v5), with
# the flag that gives them to the compiler where it has one, as Codac takes
# them: GAOL's exact products (fma_once() of gaol/core/gaol_interval_internal.h, for the
# integer powers and the reduction of sin and cos) and CORE-MATH's functions
# then compute fma() with one instruction, rather than with a call to the
# fma() of the math library. The flags are given to GAOL and CORE-MATH alone
# (GAOL v5: gaol::gaol and gaol.pc gave them to the code using GAOL too): that
# code runs only where GAOL's library runs, on a processor with these
# instructions, but no inline function of the headers computes with them.
# -ffp-contract=off stays: no multiplication and addition written apart are
# contracted into a fused one, which would round them as one operation.
#  - x86 and x86_64, GCC and Clang: -mfma, where it defines __FMA__ (Clang
#    takes -mfma for a target without these instructions, and ignores it).
#  - Visual C++ for x64: /arch:AVX2, which implies them. Not for 32-bit x86:
#    there, Visual C++ with /arch:AVX2 reused a product rounded upward after
#    the rounding direction had changed, in spite of /fp:strict (in Codac,
#    with Visual Studio 2022 and 2026). Nor for 64-bit ARM, which has them
#    without a flag: clang-cl takes /arch:AVX2 there and ignores it, with a
#    warning (argument unused during compilation) that
#    check_cxx_compiler_flag() does not count (GAOL v5: the flags of the
#    library held it there).
#  - GCC for Windows (MinGW-w64, MSYS2, Cygwin) for x86-64 and 32-bit x86: -mfma
#    -mprefer-vector-width=128 (GAOL v5). -mfma turns AVX
#    on, and GCC then vectorizes with the 256-bit registers (ymm), which it may
#    spill to a stack it takes to be aligned on 32 bytes, where the Windows x64
#    ABI aligns it on 16 (GCC bug 54412: an aligned vmovaps to such a slot
#    faults; crashes in Codac's MinGW builds). -mprefer-vector-width=128 keeps
#    the vectorizer to the 128-bit registers: objdump found no %ymm in the
#    objects of GAOL, CORE-MATH and the tests built so by GCC 16.2 (MSYS2
#    UCRT64), against 30598 lines with -mfma alone: the objects hold no 256-bit
#    register for the defect to act on, which windows.yml checks on the objects
#    it builds. Without these flags CORE-MATH called a software fma()
#    and the integer powers had no FMA kernel: pow(x, 3) took 52.3 ns rather
#    than 8.7, log 106.4 rather than 33.6, cos 260.5 rather than 55.4 (medians
#    of 3 rounds alternated in one job, GitHub runner, MSYS2 UCRT64 GCC 16.2).
#    The option is from GCC 8, and a GCC without it gets no flag. For 32-bit
#    x86 too (GAOL v5; MinGW-w64 15.2 and 14.2 for i686 on the runners of
#    GitHub, the 38 tests passing in each variant): pow(x, 3) took 70.5 ns
#    rather than 12.2, log 265.7 rather than 81.2 and cos 489.6 rather than
#    138.2 (15.2). The objects held 4709 lines with %ymm with -mfma alone (600
#    with 14.2) and none with the two options, at the same speed (GCC 13.2:
#    9 lines in two test objects, with both); that bug
#    54412 acts on x86 too was not shown (GCC realigns the stack itself for
#    the 256-bit spills it makes for 32-bit Linux), and the two options are
#    given together there so that the objects hold no 256-bit register.
#    -mstackrealign, for the 4-byte stack of Windows threads (GCC bug 40838),
#    changed no time with 15.2, and a program that runs pow, exp, log, sin
#    and cos on the stack of a Win32 thread and of a std::thread gave main's
#    results with and without -mfma. Code using GAOL that writes 256-bit
#    intrinsics itself stays exposed to the defect on x64, as with -mavx.
#  - 32-bit ARM: -mfpu=neon-vfpv4 -mfloat-abi=hard where FMA is not on
#    already (__ARM_FEATURE_FMA), and the libraries of the system take the
#    hard-float ABI.
#  - 64-bit ARM, POWER, s390x, RISC-V: none; fma() is an instruction of the
#    base architecture.
# A library so compiled needs a processor with these instructions (on x86,
# Intel Haswell and AMD Piledriver, 2012-2013, and later ones). There is no
# option: they are taken whenever the machine building runs a program compiled
# with them, which a program compiled and run by the configuration tells (GAOL
# v5: GAOL_FMA was an option, on by default; -DGAOL_FMA=OFF is a setting of the
# developers, for a library running on any processor of the architecture, or to
# run the path without them; it leaves the flags out, not the instructions that
# the compiler gives by default, as the GCC of the runner ubuntu-26.04 of GitHub
# does, which targets x86-64-v3: a warning says so, and -march=x86-64 in
# CMAKE_CXX_FLAGS and CMAKE_C_FLAGS leaves them out). A compiler takes the flag
# whatever the processor, and under Rosetta on macOS 14 (no longer in the CI),
# which had no AVX, the x86_64 programs of the tests stopped on an illegal
# instruction: where the program cannot be run, when cross-compiling, they are
# left out too, unless -DGAOL_MACHINE_RUNS_FMA=1 says that the machine running
# GAOL has them (GAOL v5: they were taken on the word of the compiler).
set(GAOL_FMA_FLAGS "")
set(_gaol_fma_wanted ON)
set(_gaol_fma_left_out OFF)
if(DEFINED GAOL_FMA AND NOT GAOL_FMA)
  set(_gaol_fma_wanted OFF)
  message(STATUS "Fused multiply-add instructions left out: GAOL_FMA=OFF")
  set(CMAKE_REQUIRED_FLAGS "${GAOL_INTERVAL_FLAGS_STRING}")
  check_cxx_source_compiles("
    #if !defined(__FMA__)
    #error the compiler does not give the fused multiply-add instructions by default
    #endif
    int main() { return 0; }"
    GAOL_COMPILER_GIVES_FMA_BY_DEFAULT)
  unset(CMAKE_REQUIRED_FLAGS)
  if(GAOL_COMPILER_GIVES_FMA_BY_DEFAULT)
    message(WARNING
      "GAOL_FMA=OFF, but the compiler gives the fused multiply-add instructions without a flag (__FMA__: its "
      "default target, or a flag of CMAKE_CXX_FLAGS, has them, as x86-64-v3 does): the library keeps them, and "
      "runs only on the processors that have them. For a library that runs on any processor of the "
      "architecture, give the base architecture as well, -march=x86-64 in CMAKE_CXX_FLAGS and CMAKE_C_FLAGS, in a "
      "new build directory.")
  endif()
elseif(GAOL_USING_X87_UNIT)
  # The fused multiply-add instructions of x86 compute in the SSE registers,
  # which a processor without SSE2 has not (GAOL v5): fma() is the one of the C
  # library there
  set(_gaol_fma_wanted OFF)
  message(STATUS "Fused multiply-add instructions left out: the doubles are computed on the x87 unit")
endif()
if(_gaol_fma_wanted)
  if(MSVC)
    check_cxx_source_compiles("
      #if !defined(_M_X64) || defined(_M_ARM64EC)
      #error /arch:AVX2 for x64 alone: it breaks the rounding direction with Visual C++ for 32-bit x86, and clang-cl ignores it for 64-bit ARM
      #endif
      int main() { return 0; }"
      GAOL_MSVC_TARGET_IS_X64)
    if(GAOL_MSVC_TARGET_IS_X64)
      check_cxx_compiler_flag(/arch:AVX2 GAOL_COMPILER_SUPPORTS_ARCH_AVX2)
      if(GAOL_COMPILER_SUPPORTS_ARCH_AVX2)
        list(APPEND GAOL_FMA_FLAGS /arch:AVX2)
      endif()
    endif()
  elseif((WIN32 OR CYGWIN) AND CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    check_cxx_source_compiles("
      #if !defined(__x86_64__) && !defined(__i386__)
      #error not an x86 target
      #endif
      int main() { return 0; }"
      GAOL_GCC_WINDOWS_TARGET_IS_X86)
    if(GAOL_GCC_WINDOWS_TARGET_IS_X86)
      # Both options, or none: -mfma alone lets GCC spill 256-bit registers
      # to a stack it does not align on Windows (see above)
      set(CMAKE_REQUIRED_FLAGS "${GAOL_INTERVAL_FLAGS_STRING} -mfma -mprefer-vector-width=128")
      check_cxx_source_compiles("
        #if !defined(__FMA__)
        #error -mfma does not give the fused multiply-add instructions on this target
        #endif
        int main() { return 0; }"
        GAOL_GCC_WINDOWS_TAKES_MFMA_VECTOR_WIDTH_128)
      unset(CMAKE_REQUIRED_FLAGS)
      if(GAOL_GCC_WINDOWS_TAKES_MFMA_VECTOR_WIDTH_128)
        list(APPEND GAOL_FMA_FLAGS -mfma -mprefer-vector-width=128)
      else()
        message(STATUS "Fused multiply-add instructions left out: this GCC for Windows takes no -mfma -mprefer-vector-width=128 (the option is from GCC 8), and -mfma alone leaves its 256-bit registers on a stack it does not align")
      endif()
    else()
      message(STATUS "Fused multiply-add instructions left out: GCC for Windows takes them for x86 only")
    endif()
  else()
    set(CMAKE_REQUIRED_FLAGS "${GAOL_INTERVAL_FLAGS_STRING} -mfma")
    check_cxx_source_compiles("
      #if !defined(__FMA__)
      #error -mfma does not give the fused multiply-add instructions on this target
      #endif
      int main() { return 0; }"
      GAOL_COMPILER_SUPPORTS_MFMA)
    unset(CMAKE_REQUIRED_FLAGS)
    if(GAOL_COMPILER_SUPPORTS_MFMA)
      list(APPEND GAOL_FMA_FLAGS -mfma)
    else()
      check_cxx_source_compiles("
        #if !defined(__arm__) || defined(__ARM_FEATURE_FMA)
        #error not a 32-bit ARM target without FMA
        #endif
        int main() { return 0; }"
        GAOL_TARGET_IS_ARM32_WITHOUT_FMA)
      if(GAOL_TARGET_IS_ARM32_WITHOUT_FMA)
        set(CMAKE_REQUIRED_FLAGS "${GAOL_INTERVAL_FLAGS_STRING} -mfpu=neon-vfpv4 -mfloat-abi=hard")
        check_cxx_source_compiles("
          #if !defined(__ARM_FEATURE_FMA)
          #error -mfpu=neon-vfpv4 does not give the fused multiply-add instructions
          #endif
          int main() { return 0; }"
          GAOL_COMPILER_SUPPORTS_MFPU_NEON_VFPV4)
        unset(CMAKE_REQUIRED_FLAGS)
        if(GAOL_COMPILER_SUPPORTS_MFPU_NEON_VFPV4)
          list(APPEND GAOL_FMA_FLAGS -mfpu=neon-vfpv4 -mfloat-abi=hard)
        endif()
      endif()
    endif()
  endif()
  # The C compiler too: CORE-MATH, in C, is compiled with the same flags, and
  # configure and meson check both languages (GAOL v5; CMake checked the C++
  # compiler alone)
  if(GAOL_FMA_FLAGS)
    string(REPLACE ";" " " _gaol_fma_flags "${GAOL_FMA_FLAGS}")
    if(MSVC)
      check_c_compiler_flag(/arch:AVX2 GAOL_C_COMPILER_SUPPORTS_ARCH_AVX2)
      set(_gaol_c_takes_fma_flags ${GAOL_C_COMPILER_SUPPORTS_ARCH_AVX2})
    else()
      # The result is cached under the name of the flags, which differ with the
      # target (GCC for Windows, 32-bit ARM)
      string(MAKE_C_IDENTIFIER "GAOL_C_COMPILER_TAKES_FMA_FLAGS${_gaol_fma_flags}" _gaol_fma_c_variable)
      set(CMAKE_REQUIRED_FLAGS "${_gaol_fma_flags}")
      check_c_source_compiles("
        #if !defined(__FMA__) && !defined(__ARM_FEATURE_FMA)
        #error these flags do not give the fused multiply-add instructions
        #endif
        int main(void) { return 0; }"
        ${_gaol_fma_c_variable})
      unset(CMAKE_REQUIRED_FLAGS)
      set(_gaol_c_takes_fma_flags ${${_gaol_fma_c_variable}})
    endif()
    if(NOT _gaol_c_takes_fma_flags)
      message(STATUS "Fused multiply-add instructions left out: the C compiler does not take ${_gaol_fma_flags}")
      set(GAOL_FMA_FLAGS "")
      set(_gaol_fma_left_out ON)
    endif()
  endif()
  if(GAOL_FMA_FLAGS AND CMAKE_CROSSCOMPILING AND NOT GAOL_MACHINE_RUNS_FMA)
    string(REPLACE ";" " " _gaol_fma_flags "${GAOL_FMA_FLAGS}")
    message(STATUS "Fused multiply-add instructions left out: cross-compiling, a program compiled with ${_gaol_fma_flags} cannot be run here (-DGAOL_MACHINE_RUNS_FMA=1 says that the machine running GAOL has them)")
    set(GAOL_FMA_FLAGS "")
    set(_gaol_fma_left_out ON)
  elseif(GAOL_FMA_FLAGS AND NOT CMAKE_CROSSCOMPILING)
    # fma(a, b, -1) is -2^-60 exactly, which a product rounded first gives as 0.
    # __builtin_fma, not std::fma: the test is built without optimization, and
    # std::fma is then a call of the fma() of the library, which is not the
    # instruction to run (and that of Cygwin gives 0: GAOL v5). Visual C++ and
    # clang-cl for x64 have no __builtin_fma: they run the intrinsic of the
    # instruction, which a processor with AVX and no AVX2 or FMA3 (Sandy Bridge,
    # Ivy Bridge) stops on, where the call of std::fma() ran on any processor
    # and let /arch:AVX2 pass the test (GAOL v5)
    string(REPLACE ";" " " _gaol_fma_flags "${GAOL_FMA_FLAGS}")
    set(CMAKE_REQUIRED_FLAGS "${GAOL_INTERVAL_FLAGS_STRING} ${_gaol_fma_flags}")
    check_cxx_source_runs("
      #include <cmath>
      #if defined(__GNUC__)
      #  define GAOL_TEST_FMA(a, b, c) __builtin_fma(a, b, c)
      #elif defined(_MSC_VER) && defined(_M_X64)
      #  include <immintrin.h>
      #  define GAOL_TEST_FMA(a, b, c) _mm_cvtsd_f64(_mm_fmadd_sd(_mm_set_sd(a), _mm_set_sd(b), _mm_set_sd(c)))
      #else
      #  define GAOL_TEST_FMA(a, b, c) std::fma(a, b, c)
      #endif
      int main() {
        volatile double a = 1.0 + 1.0 / 1073741824.0, b = 1.0 - 1.0 / 1073741824.0, c = -1.0;
        return GAOL_TEST_FMA(a, b, c) == -1.0 / 1152921504606846976.0 ? 0 : 1;
      }"
      GAOL_MACHINE_RUNS_FMA)
    unset(CMAKE_REQUIRED_FLAGS)
    if(NOT GAOL_MACHINE_RUNS_FMA)
      message(STATUS "Fused multiply-add instructions left out: this machine does not run a program compiled with ${_gaol_fma_flags}")
      set(GAOL_FMA_FLAGS "")
      set(_gaol_fma_left_out ON)
    endif()
  endif()
endif()
string(REPLACE ";" " " GAOL_FMA_FLAGS_STRING "${GAOL_FMA_FLAGS}")
message(STATUS "Fused multiply-add flags: ${GAOL_FMA_FLAGS_STRING}")
# GAOL_FMA, now what the checks found: off where the fused multiply-add
# instructions were left out, on purpose or because the machine does not run
# them (the messages above say which)
if(_gaol_fma_wanted AND NOT _gaol_fma_left_out)
  set(GAOL_FMA ON)
else()
  set(GAOL_FMA OFF)
endif()
# GAOL_USING_FMA_INSTRUCTIONS of gaol/gaol_configuration.h: the library compiled
# for x86 with the instructions, -mfma or /arch:AVX2, runs only on a processor
# that has them, and gaol_fma() of gaol/core/gaol_interval_core.h is then the
# instruction in an asm statement of the code using GAOL (GAOL v5). Not where
# the compiler gives them by itself, GAOL_FMA=OFF being asked: gaol_fma() is a
# call there, which is right too. Checked with the flags of the library, as
# gaol/core/gaol_interval_core.cpp checks it: a flag a compiler takes may still
# give it no instruction, as /arch:AVX2 did not to clang-cl for 64-bit ARM,
# which no longer gets it (see above)
set(GAOL_USING_FMA_INSTRUCTIONS OFF)
if("-mfma" IN_LIST GAOL_FMA_FLAGS OR "/arch:AVX2" IN_LIST GAOL_FMA_FLAGS)
  string(MAKE_C_IDENTIFIER "GAOL_LIBRARY_HAS_X86_FMA ${GAOL_FMA_FLAGS_STRING}" _gaol_x86_fma_variable)
  set(CMAKE_REQUIRED_FLAGS "${GAOL_INTERVAL_FLAGS_STRING} ${GAOL_FMA_FLAGS_STRING}")
  check_cxx_source_compiles("
    #if !(defined(__x86_64__) || defined(__i386__) || defined(_M_X64) || defined(_M_IX86)) || !(defined(__FMA__) || defined(__AVX2__))
    #error the library is not compiled for x86 with the fused multiply-add instructions
    #endif
    int main() { return 0; }"
    ${_gaol_x86_fma_variable})
  unset(CMAKE_REQUIRED_FLAGS)
  if(${_gaol_x86_fma_variable})
    set(GAOL_USING_FMA_INSTRUCTIONS ON)
  endif()
endif()


################################################################################
# CORE-MATH
################################################################################
#
# GAOL bounds every one of its elementary functions with CORE-MATH
# (https://core-math.gitlabpages.inria.fr, MIT licence), whose sources are in
# 3rd/math-core and are compiled into libgaol itself: there is no library to
# find, to build apart or to install, and nothing to link along with GAOL.
#
# CORE-MATH is correctly rounded in the rounding direction in effect, so GAOL
# takes its values as bounds without moving them outward and without switching
# the rounding direction (see gaol/math/gaol_double_op.h), and the bounds are
# the same on every architecture and with every compiler.
#
# Each source is compiled with gaol/math/gaol_core_math_port.h included first,
# by the compiler rather than by the source (-include, /FI), so that importing a
# newer CORE-MATH stays a plain copy: that header gives them the names GAOL
# uses, the 128-bit integer of gaol/math/gaol_u128.h where the compiler has none
# (Visual C++, and GCC for a 32-bit target), and what Visual C++ has not of GCC.

set(GAOL_CORE_MATH_FUNCTIONS
  exp log pow sin cos tan asin acos atan atan2
  sinh cosh tanh asinh acosh atanh
  # cbrt, which nth_root(x, 3) takes, and the exponentials and logarithms in
  # base 2 and 10, which IEEE 1788-2015 requires (Table 9.1) (GAOL v5)
  cbrt exp2 exp10 log2 log10
  # The forward functions IEEE 1788-2015 recommends (Table 10.5), which
  # avoid the loss of accuracy of pi being irrational for the *Pi family
  # and of cancellation for the m1/p1 family (GAOL v5)
  expm1 exp2m1 exp10m1 sinpi cospi tanpi acospi atanpi
  log1p log2p1 log10p1 hypot rsqrt asinpi atan2pi
  # The error function and its complement, which IEEE 1788-2015 does not
  # name (GAOL v5)
  erf erfc)

set(GAOL_CORE_MATH_SOURCES "")
foreach(_f IN LISTS GAOL_CORE_MATH_FUNCTIONS)
  set(_src "${CMAKE_CURRENT_SOURCE_DIR}/3rd/math-core/src/binary64/${_f}/${_f}.c")
  if(NOT EXISTS "${_src}")
    message(FATAL_ERROR "The source of CORE-MATH's ${_f} is missing: ${_src}")
  endif()
  list(APPEND GAOL_CORE_MATH_SOURCES "${_src}")
endforeach()

if(MSVC)
  set(GAOL_CORE_MATH_FLAGS "/FI${CMAKE_CURRENT_SOURCE_DIR}/gaol/math/gaol_core_math_port.h")
else()
  set(GAOL_CORE_MATH_FLAGS "-include;${CMAKE_CURRENT_SOURCE_DIR}/gaol/math/gaol_core_math_port.h")
  # CORE-MATH asks for its computations to be rounded to double precision
  # (FLT_EVAL_METHOD = 0, see 3rd/math-core/README.md). GAOL gets that on x86
  # by computing with SSE2. On the x87 unit (GAOL_USING_X87_UNIT),
  # FLT_EVAL_METHOD stays 2: -ffloat-store rounds each variable to a double,
  # which keeps the results rounded upward right, but not all those rounded to
  # nearest. The -fexcess-precision=standard that this README suggests is not
  # given (GAOL v5). Where FLT_EVAL_METHOD is 0, it changed no result: the same
  # objects of CORE-MATH with and without it on x86-64 (GCC 15, Clang 18 and
  # 21), aarch64 and armhf (GCC 12.2); on x86 with SSE2, other code for 11 or 12
  # functions of 38 (GCC 12.2 to 16.2, with and without -mfma), in the
  # conversions of integers to doubles only, which GCC still makes there with
  # the x87 unit (fild, fstp), and the same results (400 000 arguments in each
  # of the four rounding directions). On the x87 unit, it rounds to a double at
  # each assignment and cast but leaves an expression of constants in extended
  # precision: GCC 9.4 computed 0x1p-1074 * 0.5 at compile time, rounded to
  # nearest, and exp2(-2000) rounded upward was 0 (23 812 of 2.4 million results
  # of CORE-MATH rounded upward were wrong; with GCC 12.2, none); -ffloat-store
  # gave none with either.
endif()

message(STATUS "Elementary functions: CORE-MATH, from 3rd/math-core (correctly rounded)")


################################################################################
# What the compiler provides
################################################################################

# GAOL sets the rounding direction with <fenv.h> (gaol/gaol_fpu.h)
check_include_file_cxx(fenv.h GAOL_HAVE_FENV_H)
if(NOT GAOL_HAVE_FENV_H)
  message(FATAL_ERROR "GAOL needs <fenv.h>, which this compiler does not provide")
endif()

# GAOL raises exceptions to signal errors. -DGAOL_EXCEPTIONS_ENABLED=OFF, as
# --disable-exceptions of configure and -Denable-exception=false of meson, has
# it abort instead: a setting of the developers, for the tests of that path
# (GAOL v5: no setting took it with CMake, and a -D of this name was
# overwritten)
if(DEFINED GAOL_EXCEPTIONS_ENABLED AND NOT GAOL_EXCEPTIONS_ENABLED)
  set(GAOL_EXCEPTIONS_ENABLED OFF)
  message(STATUS "Exceptions: off, GAOL aborts to signal an error (GAOL_EXCEPTIONS_ENABLED=OFF)")
else()
  set(GAOL_EXCEPTIONS_ENABLED ON)
endif()

# A line on the standard error when GAOL initializes and cleans up: off, a
# setting of the developers when on (-DGAOL_VERBOSE_MODE=ON)
if(GAOL_VERBOSE_MODE)
  set(GAOL_VERBOSE_MODE ON)
  message(STATUS "Verbose mode: on, GAOL writes a line when it initializes and cleans up (GAOL_VERBOSE_MODE=ON)")
else()
  set(GAOL_VERBOSE_MODE OFF)
endif()

# The Debug build type is the build for debugging (GAOL v5): GAOL and CORE-MATH
# without optimization nor NDEBUG and with debugging information (GAOL_DEBUG),
# and GAOL checks its assertions (assert; GAOL_DEBUGGING), as --enable-debug of
# configure and --buildtype=debug of meson. -DGAOL_DEBUG=ON builds them so
# whatever the build type or the configuration, a project bringing GAOL in
# included: a setting of the developers (GAOL v5: it was an option). Both
# follow the build type, and nothing else sets GAOL_DEBUGGING: a -D of that
# name is overwritten. With a generator of several configurations (Visual
# Studio, Xcode), whose configurations share gaol/gaol_configuration.h,
# GAOL_DEBUGGING is given to the sources of GAOL in the Debug configuration
# below. The name of the build type is compared in capitals, as CMake reads it
# to choose CMAKE_<LANG>_FLAGS_<CONFIG> and $<CONFIG:...> does (GAOL v5:
# -DCMAKE_BUILD_TYPE=debug compiled GAOL with -g and without NDEBUG, as Debug,
# but without GAOL_DEBUGGING, and had the target perf of the builds that do
# not debug).
string(TOUPPER "${CMAKE_BUILD_TYPE}" _gaol_build_type)
if(_gaol_build_type STREQUAL "DEBUG" OR GAOL_DEBUG)
  set(GAOL_DEBUG ON)
  set(GAOL_DEBUGGING ON)
else()
  set(GAOL_DEBUG OFF)
  set(GAOL_DEBUGGING OFF)
endif()

# On x86 processors, with GAOL_SIMD (--enable-simd of configure), the intervals
# of GAOL are computed with SSE2 instructions (gaol/core/gaol_interval_sse.h), and
# -msse3 is given where the compiler takes it, as configure and meson do (the
# compiler decides, not the processor). Visual C++ and clang-cl take them on x64 (GAOL v5),
# where SSE2 is the baseline of the processor and no flag is to be given
# (cl does not know -msse2): gaol/core/gaol_interval_sse_impl.h is written for the
# __m128d of Visual C++, a structure and not a vector, and needs no asm
# statement there (clang-cl keeps the ones of Clang).
#
# On 32-bit Windows (GAOL v5), the C runtime aligns the memory of malloc() and
# new on 8 bytes, and an SSE2 interval, a __m128d, needs 16: GCC takes the
# memory of new to be aligned on 16 bytes (__STDCPP_DEFAULT_NEW_ALIGNMENT__),
# so that a std::vector of SSE2 intervals crashed on its first movaps
# (MinGW-w64 14.2 and 15.2 for x86, rounding_direction). The compiler has to
# know what the runtime gives, so that it asks for aligned memory (the
# operator new of C++17 taking an alignment) for the types that need it, the
# intervals and everything that holds one, in the code of GAOL and in the code
# using it, which allocates them. GCC and Clang (MinGW-w64, MSYS2) take
# -faligned-new=8, which sets __STDCPP_DEFAULT_NEW_ALIGNMENT__ to 8 and turns
# the aligned new on in every standard: GAOL_ALIGNED_NEW_FLAGS, given to both
# (gaol::gaol, gaol.pc), and checked by gaol/gaol_config.h. Visual C++ and
# clang-cl have no such flag, as Clang for a target of Visual C++ (_MSC_VER):
# their /Zc:alignedNew does nothing in C++14 (cl) or breaks the STL (clang-cl,
# align_val_t not being an enumeration there), and only C++17 turns the aligned
# new on, which would make every code using GAOL compile in C++17. They take the
# SSE2 intervals all the same (GAOL v5): the intervals keep their two bounds as
# two doubles, which need 8 bytes of alignment, and load them with movupd
# (GAOL_SSE2_UNALIGNED_STORAGE of gaol/gaol_config.h, which derives it from the
# target). A compiler of another kind that does not take the flag keeps the FPU
# intervals. On 64-bit Windows the memory is aligned on 16 bytes, and the tests
# pass without it (MinGW-w64, MSYS2 with GCC and Clang).
set(GAOL_USING_SSE2_INSTRUCTIONS OFF)
set(GAOL_USING_SSE3_INSTRUCTIONS OFF)
set(GAOL_USING_NEON_INSTRUCTIONS OFF)
set(GAOL_ALIGNED_NEW_FLAGS "")  # for GCC and Clang, C++ only
set(GAOL_ALIGNED_NEW_FLAGS_STRING "")
# A universal build of macOS (several architectures in CMAKE_OSX_ARCHITECTURES)
# compiles each source once per architecture with one gaol_configuration.h, and
# the tests below, made for one target, fail for the other: the intervals are
# chosen by the architecture being compiled instead, SSE2 for x86_64 and NEON
# for arm64, where GAOL_SIMD allows them
# (GAOL_UNIVERSAL_SSE2 and GAOL_UNIVERSAL_NEON, which the configuration header
# turns into GAOL_USING_SSE2_INSTRUCTIONS and GAOL_USING_NEON_INSTRUCTIONS
# according to __x86_64__ and __aarch64__; GAOL v5). No flag: SSE2 and SSE3 are
# the baseline of the x86_64 of macOS, and NEON of its arm64. The other
# probes of the compiler (the fused multiply-add, the AVX-512 path) fail
# for one architecture or the other, and stay off.
set(GAOL_UNIVERSAL_SSE2 OFF)
set(GAOL_UNIVERSAL_NEON OFF)
set(GAOL_UNIVERSAL_MACOS OFF)
if(APPLE)
  list(LENGTH CMAKE_OSX_ARCHITECTURES _gaol_architectures_count)
  if(_gaol_architectures_count GREATER 1)
    set(GAOL_UNIVERSAL_MACOS ON)
    if(GAOL_SIMD AND "x86_64" IN_LIST CMAKE_OSX_ARCHITECTURES)
      set(GAOL_UNIVERSAL_SSE2 ON)
    endif()
    if(GAOL_ARM64 AND "arm64" IN_LIST CMAKE_OSX_ARCHITECTURES)
      set(GAOL_UNIVERSAL_NEON ON)
    endif()
    message(STATUS "Universal build of macOS (${CMAKE_OSX_ARCHITECTURES}): SSE2 intervals for x86_64: ${GAOL_UNIVERSAL_SSE2}, NEON intervals for arm64: ${GAOL_UNIVERSAL_NEON}")
  endif()
endif()
if(GAOL_SIMD AND NOT GAOL_UNIVERSAL_MACOS AND NOT GAOL_USING_X87_UNIT)
  set(CMAKE_REQUIRED_FLAGS "${GAOL_INTERVAL_FLAGS_STRING}")
  check_cxx_source_compiles("
    #if !(defined(__x86_64__) || defined(__i386__) || defined(_M_X64) || defined(_M_IX86))
    #error GAOL computes its intervals with SSE2 on x86 processors only
    #endif
    #include <emmintrin.h>
    int main() { return _mm_movemask_pd(_mm_set1_pd(-1.0)); }"
    GAOL_X86_TARGET_TAKES_SSE2)
  unset(CMAKE_REQUIRED_FLAGS)
  set(_gaol_sse2_intervals ${GAOL_X86_TARGET_TAKES_SSE2})
  if(_gaol_sse2_intervals)
    check_cxx_source_compiles("
      #if !(defined(_WIN32) && !defined(_WIN64))
      #error not 32-bit Windows
      #endif
      int main() { return 0; }"
      GAOL_TARGET_IS_WIN32)
    if(GAOL_TARGET_IS_WIN32)
      # Visual C++, clang-cl, and Clang with its driver for a target of Visual
      # C++ (MSVC is false for it): the macro tells, as it tells the STL
      check_cxx_source_compiles("
        #ifndef _MSC_VER
        #error neither Visual C++ nor a compiler that simulates it
        #endif
        int main() { return 0; }"
        GAOL_COMPILER_SIMULATES_MSVC)
      if(GAOL_COMPILER_SIMULATES_MSVC)
        message(STATUS "SSE2 intervals on 32-bit Windows with Visual C++ and the compilers that simulate it (clang-cl...): the bounds are two doubles, loaded unaligned, and need no aligned memory")
      else()
        set(CMAKE_REQUIRED_FLAGS "${GAOL_INTERVAL_FLAGS_STRING}")
        check_cxx_compiler_flag(-faligned-new=8 GAOL_COMPILER_SUPPORTS_FALIGNED_NEW)
        unset(CMAKE_REQUIRED_FLAGS)
        if(GAOL_COMPILER_SUPPORTS_FALIGNED_NEW)
          set(GAOL_ALIGNED_NEW_FLAGS -faligned-new=8)
          set(GAOL_ALIGNED_NEW_FLAGS_STRING "-faligned-new=8")
        else()
          message(STATUS "SSE2 intervals left out on 32-bit Windows: the compiler cannot be told to ask for the aligned memory they need (-faligned-new=8)")
          set(_gaol_sse2_intervals OFF)
        endif()
      endif()
    endif()
  endif()
  if(_gaol_sse2_intervals AND MSVC)
    set(GAOL_USING_SSE2_INSTRUCTIONS ON)
  elseif(_gaol_sse2_intervals)
    check_cxx_compiler_flag(-msse2 GAOL_COMPILER_SUPPORTS_MSSE2)
    if(GAOL_COMPILER_SUPPORTS_MSSE2)
      set(GAOL_USING_SSE2_INSTRUCTIONS ON)
      list(APPEND GAOL_INTERVAL_FLAGS -msse2)
      check_cxx_compiler_flag(-msse3 GAOL_COMPILER_SUPPORTS_MSSE3)
      if(GAOL_COMPILER_SUPPORTS_MSSE3)
        set(GAOL_USING_SSE3_INSTRUCTIONS ON)
        list(APPEND GAOL_INTERVAL_FLAGS -msse3)
      endif()
    endif()
  endif()
endif()
# Only the SSE2 intervals need the aligned memory
if(NOT GAOL_USING_SSE2_INSTRUCTIONS)
  set(GAOL_ALIGNED_NEW_FLAGS "")
  set(GAOL_ALIGNED_NEW_FLAGS_STRING "")
endif()
string(REPLACE ";" " " GAOL_INTERVAL_FLAGS_STRING "${GAOL_INTERVAL_FLAGS}")
message(STATUS "Interval arithmetic flags: ${GAOL_INTERVAL_FLAGS_STRING}")
if(DEFINED GAOL_SSE2 AND NOT GAOL_SSE2 AND NOT GAOL_USING_X87_UNIT)
  message(WARNING "GAOL_SSE2=OFF is read on a 32-bit x86 target only (GCC, Visual C++), and this one is not: it changes nothing")
endif()
message(STATUS "Doubles computed on the x87 unit: ${GAOL_USING_X87_UNIT}")
string(REPLACE ";" " " GAOL_USER_FLAGS_STRING "${GAOL_USER_FLAGS};${GAOL_ALIGNED_NEW_FLAGS}")
string(STRIP "${GAOL_USER_FLAGS_STRING}" GAOL_USER_FLAGS_STRING)
message(STATUS "Flags of the code using GAOL: ${GAOL_USER_FLAGS_STRING}")
if(GAOL_UNIVERSAL_MACOS)
  message(STATUS "SSE2 intervals: by architecture, ${GAOL_UNIVERSAL_SSE2} for x86_64")
else()
  message(STATUS "SSE2 intervals: ${GAOL_USING_SSE2_INSTRUCTIONS}, SSE3: ${GAOL_USING_SSE3_INSTRUCTIONS}")
endif()
if(GAOL_ALIGNED_NEW_FLAGS_STRING)
  message(STATUS "Aligned memory for the SSE2 intervals on 32-bit Windows: ${GAOL_ALIGNED_NEW_FLAGS_STRING}")
endif()
if(GAOL_SSE2_UNALIGNED_STORAGE)
  message(STATUS "SSE2 intervals with their two bounds as two doubles (GAOL_SSE2_UNALIGNED_STORAGE, a switch of a developer)")
endif()

# On 64-bit ARM processors, with GAOL_SIMD (--enable-simd of configure,
# enable-simd of meson), the intervals are computed with NEON instructions
# (gaol/core/gaol_interval_neon.h; GAOL v5: GAOL_ARM64, --enable-arm64 and
# enable-arm64 were options of their own, independent of GAOL_SIMD, and are
# gone). Where the test below compiles: GCC,
# Clang and AppleClang for AArch64 under Linux and macOS, with the
# intrinsics of <arm_neon.h> and the registers of the rounding mode, which
# the code of gaol/gaol_fpu.h already writes. NEON needs no flag. The test is
# the same with the three builds. With Visual C++ (cl) for 64-bit ARM the
# registers of the rounding mode are those of _ReadStatusReg() and
# _WriteStatusReg() (GAOL v5), and the test is its own. Every other compiler
# of 64-bit ARM takes the first test, clang-cl (it is MSVC to CMake, its
# compiler id being Clang) and the Clang of MinGW-w64 and MSYS2 included (GAOL
# v5). Not for 32-bit ARM nor x86, where the intervals are computed with the
# FPU (SSE2 on x86, above). The refusals above (Clang 14, Clang on
# 32-bit ARM) come first. A universal build of macOS skips the tests: see above.
if(GAOL_ARM64 AND NOT GAOL_UNIVERSAL_MACOS AND CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
  set(CMAKE_REQUIRED_FLAGS "${GAOL_INTERVAL_FLAGS_STRING}")
  check_cxx_source_compiles([=[
    #if !defined(_M_ARM64) || defined(__clang__)
    #error GAOL computes its intervals with NEON on 64-bit ARM processors only
    #endif
    #include <arm_neon.h>
    #include <intrin.h>
    int main()
    {
      const unsigned long long fpcr = static_cast<unsigned long long>(_ReadStatusReg(ARM64_FPCR));
      _WriteStatusReg(ARM64_FPCR, static_cast<__int64>(fpcr));
      const float64x2_t x = vaddq_f64(vdupq_n_f64(1.0), vdupq_n_f64(2.0));
      return static_cast<int>(vgetq_lane_f64(x, 0)) - 3;
    }]=]
    GAOL_NEON_INTERVALS_MSVC)
  unset(CMAKE_REQUIRED_FLAGS)
  if(GAOL_NEON_INTERVALS_MSVC)
    set(GAOL_USING_NEON_INSTRUCTIONS ON)
  endif()
elseif(GAOL_ARM64 AND NOT GAOL_UNIVERSAL_MACOS)
  set(CMAKE_REQUIRED_FLAGS "${GAOL_INTERVAL_FLAGS_STRING}")
  check_cxx_source_compiles([=[
    #if !defined(__aarch64__)
    #error GAOL computes its intervals with NEON on 64-bit ARM processors only
    #endif
    #include <arm_neon.h>
    int main()
    {
      unsigned long long fpcr;
      __asm__ __volatile__ ("mrs %0, fpcr" : "=r" (fpcr));
      __asm__ __volatile__ ("msr fpcr, %0" : : "r" (fpcr) : "memory");
      const float64x2_t x = vaddq_f64(vdupq_n_f64(1.0), vdupq_n_f64(2.0));
      return static_cast<int>(vgetq_lane_f64(x, 0)) - 3;
    }]=]
    GAOL_NEON_INTERVALS)
  unset(CMAKE_REQUIRED_FLAGS)
  if(GAOL_NEON_INTERVALS)
    set(GAOL_USING_NEON_INSTRUCTIONS ON)
  endif()
endif()
if(GAOL_UNIVERSAL_MACOS)
  message(STATUS "NEON intervals: by architecture, ${GAOL_UNIVERSAL_NEON} for arm64")
else()
  message(STATUS "NEON intervals: ${GAOL_USING_NEON_INSTRUCTIONS}")
endif()

# GAOL_HAVE_AVX512_TARGET: the compiler accepts the AVX-512 instructions in
# the functions that carry __attribute__((target("avx512f"))), and
# __builtin_cpu_supports("avx512f"), with GCC and Clang on x86-64, but
# GCC for Windows (MinGW-w64 and Cygwin), which does not align the stack
# beyond 16 bytes, the 64 of a zmm register it spills there (GCC bug 54412,
# fixed for GCC 17 only, by commit 8aaa5f6e6207 of 25 September 2026 on the
# development branch, which no release has yet; GAOL_FMA gives GCC for Windows
# -mfma with -mprefer-vector-width=128, which keeps it out of the 32 bytes of
# the ymm registers of AVX). The code of the path compiled by MinGW-w64 GCC 13 makes no
# aligned access of a zmm register to the stack, but nothing keeps the
# compiler from doing it (GAOL v5). Visual C++ and
# clang-cl for x64 take it too (GAOL v5): Visual C++ needs no attribute, it
# takes the intrinsics of any instruction set in any function, clang-cl has
# the attribute, and both tell the processor by cpuid and xgetbv, Visual C++
# having no __builtin_cpu_supports() and the one of clang-cl needing the
# runtime library of LLVM at the link (cpu_runs_avx512f() of
# gaol/gaol_common.cpp). The result is
# cached under a name of its own, GAOL_COMPILER_TAKES_AVX512_PATH, so that a
# build directory configured before that check checks again. Only the
# functions of the AVX-512 path of +, -, *, /, sqr, sqrt and, with FMA, the
# integer powers beyond 1 and -1 (gaol/core/gaol_interval_avx512_impl.h) carry the
# attribute, and the rest of the library is compiled as without it; the path
# is compiled in where GAOL_AVX512_ARITHMETIC below is (GAOL v5).
# The program that finds out whether Visual C++ and clang-cl for x64 run the
# AVX-512 instructions, which the checks below compile and run: the same
# cpuid and xgetbv as cpu_runs_avx512f() of gaol/gaol_common.cpp, and an
# addition by the embedded rounding, in a function that carries the target
# where the compiler has the attribute (clang-cl)
set(GAOL_AVX512_MSVC_PROBE [=[
    #include <immintrin.h>
    #include <intrin.h>
    #if defined(__clang__)
    #  define GAOL_TARGET __attribute__((target("avx512f")))
    #else
    #  define GAOL_TARGET
    #endif
    GAOL_TARGET double er_add(double a, double b)
    {
      const __m512d x = _mm512_set1_pd(a);
      const __m512d y = _mm512_set1_pd(b);
      return _mm_cvtsd_f64(_mm512_castpd512_pd128(_mm512_add_round_pd(x, y, _MM_FROUND_TO_POS_INF | _MM_FROUND_NO_EXC)));
    }
    bool cpu_runs_avx512f()
    {
      int regs[4];
      __cpuid(regs, 0);
      if (regs[0] < 7) {
        return false;
      }
      __cpuid(regs, 1);
      if ((regs[2] & (1 << 27)) == 0 || (_xgetbv(0) & 0xe6) != 0xe6) {
        return false;
      }
      __cpuidex(regs, 7, 0);
      return (regs[1] & (1 << 16)) != 0;
    }
]=])
set(GAOL_HAVE_AVX512_TARGET OFF)
if(GAOL_USING_SSE2_INSTRUCTIONS AND MSVC AND CMAKE_SIZEOF_VOID_P EQUAL 8)
  check_cxx_source_compiles("${GAOL_AVX512_MSVC_PROBE}
    int main() { return cpu_runs_avx512f() ? 0 : 1; }"
    GAOL_COMPILER_TAKES_AVX512_PATH)
  if(GAOL_COMPILER_TAKES_AVX512_PATH)
    set(GAOL_HAVE_AVX512_TARGET ON)
  endif()
elseif(GAOL_USING_SSE2_INSTRUCTIONS AND CMAKE_SIZEOF_VOID_P EQUAL 8)
  # The source in a bracket argument: verbatim, no quote to escape
  check_cxx_source_compiles([=[
    #if (defined(_WIN32) || defined(__CYGWIN__)) && defined(__GNUC__) && !defined(__clang__)
    #error GCC for Windows does not align the stack for AVX-512
    #endif
    #include <immintrin.h>
    __attribute__((target("avx512f"))) double er_add(double a, double b)
    {
      const __m512d x = _mm512_set1_pd(a);
      const __m512d y = _mm512_set1_pd(b);
      return _mm_cvtsd_f64(_mm512_castpd512_pd128(_mm512_add_round_pd(x, y, _MM_FROUND_TO_POS_INF | _MM_FROUND_NO_EXC)));
    }
    int main() { return __builtin_cpu_supports("avx512f") != 0 ? 0 : 1; }]=]
    GAOL_COMPILER_TAKES_AVX512_PATH)
  if(GAOL_COMPILER_TAKES_AVX512_PATH)
    set(GAOL_HAVE_AVX512_TARGET ON)
  endif()
endif()
# GAOL_PREFER_AVX512, whether +, -, *, /, sqr, sqrt and, with FMA, the integer
# powers beyond 1 and -1 within the range of their kernel (doc/using.md) take
# the AVX-512 path, where the compiler takes it and the machine building runs
# it (GAOL_AVX512_ARITHMETIC below). It is no option (GAOL v5): the build
# decides, and the rule is that of the measures of doc/simd.md, four builds of
# one source: the path spares the store of the rounding direction every
# operation pays with GAOL_PRESERVE_ROUNDING, where every operation gains (2.9
# times at the median of + - * / sqr sqrt and pown, 1.9 to 4.6 times on the
# long lines), and costs where the direction is left upward and written only
# when it is not, as by default (20 % longer at the median, 72 % longer on the
# long lines, `sqrt` alone gaining). So it follows GAOL_PRESERVE_ROUNDING.
# -DGAOL_PREFER_AVX512=ON asks for it without, and =OFF refuses it with:
# settings of the developers, and of the users who build a package for any
# processor (-DGAOL_PREFER_AVX512=OFF where the rounding direction is
# preserved); the value is read at every configure, and a value that no
# compiler can take is an error (GAOL v5: the entry held the default derived at
# the last configure, and a record told it from a request).
set(GAOL_PREFER_AVX512_ASKED OFF)
if(DEFINED GAOL_PREFER_AVX512)
  set(GAOL_PREFER_AVX512_ASKED ON)
  if(GAOL_PREFER_AVX512)
    set(GAOL_PREFER_AVX512 ON)
  else()
    set(GAOL_PREFER_AVX512 OFF)
  endif()
elseif(GAOL_PRESERVE_ROUNDING)
  set(GAOL_PREFER_AVX512 ON)
else()
  set(GAOL_PREFER_AVX512 OFF)
endif()
if(GAOL_PREFER_AVX512 AND NOT GAOL_HAVE_AVX512_TARGET)
  if(GAOL_PREFER_AVX512_ASKED)
    message(FATAL_ERROR "GAOL_PREFER_AVX512 takes the SSE2 intervals of x86-64, with Clang, Visual C++, or GCC except on Windows (MinGW-w64, Cygwin)")
  endif()
  # GAOL_PRESERVE_ROUNDING, and the compiler or the architecture takes no
  # path: the operations keep setting the direction upward and giving it back,
  # as a build with GAOL_PRESERVE_ROUNDING always did (GAOL v5)
  message(STATUS "AVX-512: no path here, the operations keep setting the direction upward")
  set(GAOL_PREFER_AVX512 OFF)
endif()
# GAOL_AVX512_ARITHMETIC: +, -, *, /, sqr, sqrt and, with FMA, the integer
# powers beyond 1 and -1 within the range of their kernel (doc/using.md) take
# the AVX-512 path, which is decided here: GAOL_PREFER_AVX512 asks for it, the
# compiler takes the path, and the machine building runs it, as GAOL_FMA checks
# it for the fused multiply-add (never when cross-compiling). The operations
# then are that path alone, and the SSE2 one otherwise, with no flag to test as
# they run.
# gaol::init() chose the path, and every operation tested the flag it set,
# in the default build too, though only GAOL_PREFER_AVX512 could make it
# true: without the test, the line (a + b) * (a - b) / p of the benchmark of
# doc/compare takes 25.9 ns rather than 26.3 in the default build, Shekel 5
# 259 ns rather than 263 (Clang 18, Intel Xeon E3-1220 v6, the library and
# the program built with -mbranches-within-32B-boundaries; GAOL v5). A library
# so built needs a processor with the AVX-512
# instructions, as one built with GAOL_FMA needs FMA: -DGAOL_PREFER_AVX512=OFF
# builds it for any processor of the architecture.
set(GAOL_AVX512_ARITHMETIC OFF)
if(GAOL_PREFER_AVX512 AND GAOL_HAVE_AVX512_TARGET)
  if(CMAKE_CROSSCOMPILING AND NOT GAOL_MACHINE_RUNS_AVX512)
    message(STATUS "AVX-512: cross-compiling, a program using the AVX-512 instructions cannot be run here, the path is left out (-DGAOL_MACHINE_RUNS_AVX512=1 says that the machine running GAOL has them)")
  else()
    if(CMAKE_CROSSCOMPILING)
      # The machine running GAOL is said to run them
    elseif(MSVC)
      check_cxx_source_runs("${GAOL_AVX512_MSVC_PROBE}
        int main()
        {
          volatile double one = 1.0, tiny = 8.67361737988403547205962240695953369140625e-19;
          return cpu_runs_avx512f() && er_add(one, tiny) > 1.0 ? 0 : 1;
        }"
        GAOL_MACHINE_RUNS_AVX512)
    else()
      check_cxx_source_runs([=[
        #include <immintrin.h>
        __attribute__((target("avx512f"))) double er_add(double a, double b)
        {
          const __m512d x = _mm512_set1_pd(a);
          const __m512d y = _mm512_set1_pd(b);
          return _mm_cvtsd_f64(_mm512_castpd512_pd128(_mm512_add_round_pd(x, y, _MM_FROUND_TO_POS_INF | _MM_FROUND_NO_EXC)));
        }
        int main()
        {
          volatile double one = 1.0, tiny = 8.67361737988403547205962240695953369140625e-19;
          return __builtin_cpu_supports("avx512f") != 0 && er_add(one, tiny) > 1.0 ? 0 : 1;
        }]=]
        GAOL_MACHINE_RUNS_AVX512)
    endif()
    if(GAOL_MACHINE_RUNS_AVX512)
      set(GAOL_AVX512_ARITHMETIC ON)
    else()
      message(STATUS "AVX-512: this machine does not run the AVX-512 instructions, the path left out")
    endif()
  endif()
endif()
message(STATUS "AVX-512 interval arithmetic: the compiler takes it: ${GAOL_HAVE_AVX512_TARGET}, preferred: ${GAOL_PREFER_AVX512}, taken: ${GAOL_AVX512_ARITHMETIC}")

# The library compiled with hidden visibility, as configure builds it, and with
# the warnings of configure; GAOL's public declarations carry
# __attribute__ ((visibility("default"))) (GAOL_HAVE_VISIBILITY_OPTIONS)
set(GAOL_LIBRARY_FLAGS "")
if(NOT MSVC)
  check_cxx_compiler_flag("-fvisibility-inlines-hidden -fvisibility=hidden" GAOL_HAVE_VISIBILITY_OPTIONS)
  if(GAOL_HAVE_VISIBILITY_OPTIONS)
    list(APPEND GAOL_LIBRARY_FLAGS "$<$<COMPILE_LANGUAGE:CXX>:-fvisibility-inlines-hidden>" -fvisibility=hidden)
  endif()
  foreach(flag -Wall -Wconversion)
    string(MAKE_C_IDENTIFIER "${flag}" _flag_id)
    string(TOUPPER "GAOL_COMPILER_SUPPORTS${_flag_id}" _flag_var)
    check_cxx_compiler_flag("${flag}" ${_flag_var})
    if(${_flag_var})
      list(APPEND GAOL_LIBRARY_FLAGS ${flag})
    endif()
  endforeach()
  # The optimizations configure adds to -O3, in the Release configuration
  # (not with GAOL_DEBUG). -falign-functions=64 puts the entry of each function
  # of the library on a line of the cache of the instructions: the fast path of
  # add_bounds() is 40 bytes, and when a build put its first instructions at
  # the end of a line, a line of 15 additions took 23.3 ns instead of 14.2
  # with Clang 21, the code being the same bytes at another address (GAOL v5,
  # #230 and #232); GCC 15.2 gained 16.2 against 17.0 ns and 15.8 against 19.9
  # for a line of 15 additions and subtractions. For the library alone, here
  # and with configure and meson
  set(GAOL_RELEASE_FLAGS "")
  foreach(flag -funroll-loops -fomit-frame-pointer -fexpensive-optimizations -falign-functions=64)
    string(MAKE_C_IDENTIFIER "${flag}" _flag_id)
    string(TOUPPER "GAOL_COMPILER_SUPPORTS${_flag_id}" _flag_var)
    check_cxx_compiler_flag("${flag}" ${_flag_var})
    if(${_flag_var} AND NOT GAOL_DEBUG)
      list(APPEND GAOL_LIBRARY_FLAGS "$<$<CONFIG:Release>:${flag}>")
      list(APPEND GAOL_RELEASE_FLAGS ${flag})
    endif()
  endforeach()
endif()

# GAOL_FMA_SOFTWARE (see below), which gaol/gaol_configuration.h holds
set(GAOL_FMA_FORCE_SOFTWARE ${GAOL_FMA_SOFTWARE})
configure_file(cmake/gaol_configuration.h.in "${CMAKE_CURRENT_BINARY_DIR}/gaol/gaol_configuration.h")


################################################################################
# libgaol
################################################################################
#
# The sources listed in gaol/meson.build, those of the intervals in gaol/core/
# (GAOL v5). gaol_interval_core.cpp includes gaol_interval_neon_impl.h,
# gaol_interval_sse_impl.h or gaol_interval_fpu_impl.h itself, according to
# GAOL_USING_NEON_INSTRUCTIONS and GAOL_USING_SSE2_INSTRUCTIONS, and
# gaol/float/gaol_intervalf_impl.h and gaol/float/gaol_interval2f_impl.h where a
# developer of GAOL defines GAOL_FLOAT_INTERVALS (see gaol/gaol_config.h).
#
# A static library, or a shared one with BUILD_SHARED_LIBS=ON: for Visual
# C++, always a static one, GAOL's declarations being compiled without
# __declspec(dllexport) or dllimport (GAOL_PUBLIC, gaol/gaol_config.h).

set(GAOL_SOURCES
  gaol_interval.cpp core/gaol_interval_core.cpp core/gaol_interval_pow.cpp
  core/gaol_interval_exp_log.cpp core/gaol_interval_trig.cpp
  core/gaol_interval_hyperbolic.cpp core/gaol_interval_relational.cpp
  core/gaol_interval_io.cpp gaol_ieee1788.cpp gaol_common.cpp
  parser/gaol_parser.cpp parser/gaol_expression.cpp gaol_port.cpp gaol_init_cleanup.cpp
  parser/gaol_interval_lexer.cpp
  parser/gaol_interval_parser.cpp
)
list(TRANSFORM GAOL_SOURCES PREPEND "gaol/")

# The sources of CORE-MATH, compiled apart and put into libgaol: apart so that
# the interprocedural optimization of CMAKE_INTERPROCEDURAL_OPTIMIZATION, which
# reaches the target gaol when it is given, does not reach them: it made sin
# and cos half as fast again while it made the basic operations twice as fast
# (GAOL v5, see doc/three-builds.md). A -flto given in CMAKE_C_FLAGS reaches
# them all the same. They are position-independent code as GAOL's own sources
# are: as CMAKE_POSITION_INDEPENDENT_CODE says, as configure (libtool) and meson
# compile them in the static library, and always in a shared libgaol (below),
# as CMake and meson compile GAOL's own sources there (GAOL v5: always, so that
# CMAKE_POSITION_INDEPENDENT_CODE=OFF left them position-independent)
add_library(gaol_core_math OBJECT ${GAOL_CORE_MATH_SOURCES})
set_target_properties(gaol_core_math PROPERTIES
  INTERPROCEDURAL_OPTIMIZATION OFF)
# gaol/math/gaol_core_math_port.h included first in each of them, by the
# compiler
target_compile_options(gaol_core_math PRIVATE ${GAOL_CORE_MATH_FLAGS} ${GAOL_INTERVAL_FLAGS} ${GAOL_FMA_FLAGS} ${GAOL_LIBRARY_FLAGS})
target_include_directories(gaol_core_math PRIVATE
  "${CMAKE_CURRENT_BINARY_DIR}" "${CMAKE_CURRENT_SOURCE_DIR}")
# /W4 of Visual C++ (the job warnings of windows.yml) on what CORE-MATH writes
# on purpose (GAOL v5): its #pragma STDC FENV_ACCESS, which /fp:strict makes
# redundant (C4068), the anonymous structures of its unions (C4201), masks
# written as negative constants (C4245), and the volatile variables it
# computes for the flags they raise alone (C4189); and in erfc.c the call of a
# void function returned from cr_erf_accurate(), void too, which C does not
# allow but which calls the function and returns all the same (C4098; erf.c
# calls it without return)
if(CMAKE_C_COMPILER_ID STREQUAL "MSVC")
  target_compile_options(gaol_core_math PRIVATE /wd4068 /wd4201 /wd4245 /wd4189 /wd4098)
endif()

# A static library with Visual C++ and the compilers that simulate it: they
# declare GAOL's classes and functions without __declspec(dllexport), so that a
# DLL would export nothing (gaol/gaol_config.h; meson builds the static library
# alone then too)
if(MSVC OR CMAKE_CXX_SIMULATE_ID STREQUAL "MSVC")
  add_library(gaol STATIC ${GAOL_SOURCES} $<TARGET_OBJECTS:gaol_core_math>)
else()
  add_library(gaol ${GAOL_SOURCES} $<TARGET_OBJECTS:gaol_core_math>)
endif()
# The shared library libgaol.so.<major>.<minor>.<micro>, whose soname is
# libgaol.so.<major>, and the link libgaol.so, as configure (libtool) and meson
# name it (GAOL v5)
set_target_properties(gaol PROPERTIES VERSION ${PROJECT_VERSION} SOVERSION ${PROJECT_VERSION_MAJOR})
get_target_property(_gaol_library_type gaol TYPE)
if(_gaol_library_type STREQUAL "SHARED_LIBRARY")
  # The shared library, and the sources of CORE-MATH it holds,
  # position-independent whatever CMAKE_POSITION_INDEPENDENT_CODE says, as meson
  # builds it: CMake 3.14 to 3.18 (3.14.7, 3.16.9 and 3.18.6 tried, and the jobs
  # of CMake 3.14 and of Debian 11) take CMAKE_POSITION_INDEPENDENT_CODE=OFF for
  # a shared library too, where CMake 3.19.8 to 4.2.3 keep it
  # position-independent (GAOL v5)
  set_target_properties(gaol gaol_core_math PROPERTIES POSITION_INDEPENDENT_CODE ON)
  # On Windows, where the shared library is that of MinGW-w64 and MSYS2 (GCC
  # and Clang; Visual C++ and clang-cl build the static one), the DLL
  # libgaol-5.dll, as meson names it and as libtool names a DLL, and its import
  # library libgaol.dll.a (GAOL v5: libgaol.dll). CMake puts the SOVERSION into
  # the name of a DLL only where DLL_NAME_WITH_SOVERSION, of CMake 3.27, asks
  # for it: off here, which an older CMake does not read, so that a
  # CMAKE_DLL_NAME_WITH_SOVERSION of the user does not make it libgaol-5-5.dll
  if(WIN32)
    set_target_properties(gaol PROPERTIES RUNTIME_OUTPUT_NAME "gaol-${PROJECT_VERSION_MAJOR}"
      DLL_NAME_WITH_SOVERSION OFF)
  endif()
endif()
if(CMAKE_CONFIGURATION_TYPES)
  target_compile_definitions(gaol PRIVATE $<$<CONFIG:Debug>:GAOL_DEBUGGING=1>)
endif()


# The 128-bit integer of the accurate phases of CORE-MATH and of GAOL's exact
# products (gaol/math/gaol_u128.h): the type of the compiler where it has one
# (`unsigned __int128` of GCC and Clang on the 64-bit targets, `_BitInt(128)` of
# Clang 14 and later and of GCC 14 and later where the ABI defines it, but 32-bit
# x86, where GCC 14.2 and later compile it wrongly: tests/u128_select.c), else two
# 64-bit halves, which is what Visual C++ and the 32-bit targets of GCC take.
# GAOL_U128_EMULATION is no option (GAOL v5): it is on where the header finds no
# type, the header being the one that decides, compiled by a program that asks
# it; -DGAOL_U128_EMULATION=ON asks for the halves where the compiler has a type
# (a setting of the developers: the code of Visual C++ and of the 32-bit targets
# run on an ordinary machine, which tests/u128.cpp compares with the other
# one).
set(CMAKE_REQUIRED_INCLUDES "${CMAKE_CURRENT_SOURCE_DIR}")
check_cxx_source_compiles("
  #include \"gaol/math/gaol_u128.h\"
  #if !GAOL_U128_NATIVE
  #error the compiler has no 128-bit integer type
  #endif
  int main() { return 0; }"
  GAOL_COMPILER_HAS_U128)
unset(CMAKE_REQUIRED_INCLUDES)
set(_gaol_u128_asked OFF)
if(GAOL_U128_EMULATION)
  set(_gaol_u128_asked ON)
endif()
if(NOT GAOL_COMPILER_HAS_U128 OR _gaol_u128_asked)
  set(GAOL_U128_EMULATION ON)
else()
  set(GAOL_U128_EMULATION OFF)
endif()
if(GAOL_U128_EMULATION)
  message(STATUS "128-bit integer: the two halves of gaol/math/gaol_u128.h, as with Visual C++ and on a 32-bit target")
endif()
# Where the compiler has the type, the halves are asked for with the macro
# GAOL_U128_FORCE_EMULATION; where it has none, math/gaol_u128.h takes the
# halves by itself, as configure and meson leave it to. No definition reaches
# the code using GAOL, whose headers do not include that one (GAOL v5)
if(_gaol_u128_asked AND GAOL_COMPILER_HAS_U128)
  target_compile_definitions(gaol PRIVATE GAOL_U128_FORCE_EMULATION=1)
  # The sources of CORE-MATH, which are the ones computing with the 128-bit
  # integer, are compiled in gaol_core_math, which the definitions of gaol do
  # not reach: without this line they took the native type, and the option
  # only changed tests/u128.cpp (GAOL v5)
  target_compile_definitions(gaol_core_math PRIVATE GAOL_U128_FORCE_EMULATION=1)
endif()
# GAOL_FMA_SOFTWARE=ON (a setting of the developers, as GAOL_U128_EMULATION) has
# fma() computed by gaol/math/gaol_fma.h, with integers (gaol_fma_upward() in
# CORE-MATH and in the operations of GAOL, gaol_fma() for gaol::gaol_fma()),
# wherever the build is (but with Visual C++, whose cl has no __builtin_fma()),
# as it is with the mingw-w64 whose fma() is wrong and the build has no -mfma
# (GAOL_SOFT_FMA of gaol/gaol_config.h): the macro GAOL_FMA_FORCE_SOFTWARE is
# in gaol/gaol_configuration.h, for GAOL and the code using it, and given to the
# sources of CORE-MATH, which are in gaol_core_math and do not include that
# header (GAOL v5; gaol::gaol gave it to the code using GAOL). With
# -DGAOL_FMA=OFF, the instruction is no longer around either
if(GAOL_FMA_SOFTWARE)
  message(STATUS "fma(): gaol_fma_upward() and gaol_fma() of gaol/math/gaol_fma.h, computed with integers, as with the mingw-w64 whose fma() is wrong and no fused multiply-add instruction")
  target_compile_definitions(gaol_core_math PRIVATE GAOL_FMA_FORCE_SOFTWARE=1)
endif()
add_library(gaol::gaol ALIAS gaol)

# The generated headers, then GAOL's own: its sources include "gaol/..."
target_include_directories(gaol PUBLIC
  "$<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}>"
  "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>"
  "$<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>"
)
# The flags of GAOL, for its own sources, and those the code using it needs:
# -fno-fast-math, -frounding-math or /fp:strict without
# GAOL_PRESERVE_ROUNDING, and the SSE2 doubles on 32-bit x86 (GAOL v5:
# gaol::gaol gave all the first to the code using GAOL)
target_compile_options(gaol PRIVATE ${GAOL_INTERVAL_FLAGS} ${GAOL_FMA_FLAGS})
target_compile_options(gaol INTERFACE ${GAOL_USER_FLAGS})
# The aligned memory the SSE2 intervals need on 32-bit Windows, for the code of
# C++ only (-faligned-new=8 is not an option of C), and for the library as for
# the code using it (GAOL v5)
if(GAOL_ALIGNED_NEW_FLAGS)
  target_compile_options(gaol PUBLIC "$<$<COMPILE_LANGUAGE:CXX>:${GAOL_ALIGNED_NEW_FLAGS}>")
endif()
target_compile_options(gaol PRIVATE ${GAOL_LIBRARY_FLAGS})
# The parser that bison writes has unreachable code in a Debug build with
# Visual C++ (C4702), which /WX turns into an error: the warning is off for
# that file (GAOL v5).
if(MSVC)
  set_source_files_properties(gaol/parser/gaol_interval_parser.cpp PROPERTIES COMPILE_OPTIONS "/wd4702")
endif()
# Without a build type, CMake gives no optimization flag at all. GAOL sets
# Release when it is the top-level project, but brought in by a project that
# sets none (add_subdirectory, FetchContent), GAOL and CORE-MATH were compiled
# without optimization: they are compiled then as in Release, with -O3 (/O2
# with Visual C++), NDEBUG and the optimizations configure adds, as configure
# and meson build GAOL brought into another project (GAOL v5: GAOL alone had
# -O3, and CORE-MATH, compiled apart, no optimization)
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES AND NOT GAOL_DEBUG)
  foreach(target gaol gaol_core_math)
    if(MSVC)
      target_compile_options(${target} PRIVATE /O2)
    else()
      target_compile_options(${target} PRIVATE -O3 ${GAOL_RELEASE_FLAGS})
    endif()
    target_compile_definitions(${target} PRIVATE NDEBUG)
  endforeach()
endif()
# Clang with the driver of GCC for the target of Visual C++ simulates it
# (CMAKE_CXX_SIMULATE_ID), and has the C runtime and the library of that target
# (GAOL v5)
if(MSVC OR CMAKE_CXX_SIMULATE_ID STREQUAL "MSVC")
  # The lexer includes <unistd.h>, which Visual C++ does not have
  target_include_directories(gaol PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/cmake/msvc")
  # Visual C++ only: clang-cl does not know the option, and warned of it for
  # each source (GAOL v5)
  if(CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
    target_compile_options(gaol PRIVATE /Zc:strictStrings-)
  endif()
  target_compile_definitions(gaol PRIVATE _CRT_SECURE_NO_WARNINGS _CRT_NONSTDC_NO_WARNINGS)
  # No __GAOL_PUBLIC__= for GAOL and the code using it any longer:
  # gaol/gaol_config.h declares GAOL's classes and functions without
  # __declspec(dllimport) for Visual C++, where GAOL_PUBLIC is empty (GAOL v5)
endif()


################################################################################
# Installation
################################################################################
#
# find_package(gaol) then provides gaol::gaol, which carries the include
# directory and the library, -fno-fast-math with GCC and Clang, -frounding-math
# (/fp:strict with Visual C++ and clang-cl) without GAOL_PRESERVE_ROUNDING, and
# on 32-bit x86 the flags that the headers need (GAOL v5; it carried the flags
# of interval arithmetic). CORE-MATH is compiled into libgaol, so there is no
# other target and nothing else to install.

# The .pkg of macOS (productbuild, Packages (CPack) below) is made of component
# packages. With the files in the component that install() gives them,
# Unspecified, and no list of components, CPack built a .pkg of 14 936 bytes
# with no package in it, which installer refuses (CMake 4.4.3). So on macOS,
# where GAOL is the project built, the files go in the component Development,
# the one CPACK_COMPONENTS_ALL lists below, which names the package
# fr.ensta.gaol.Development (GAOL v5). The other generators, and the projects
# that bring GAOL in, keep Unspecified.
if(APPLE AND CMAKE_SOURCE_DIR STREQUAL PROJECT_SOURCE_DIR)
  set(CMAKE_INSTALL_DEFAULT_COMPONENT_NAME "Development")
endif()

install(TARGETS gaol EXPORT gaolTargets
  ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
  LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
  RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

# The headers a program includes, gaol/gaol, and those they include:
# gaol/Makefile.am and gaol/meson.build install the same ones. Not the headers
# of the sources of GAOL only (GAOL v5): the headers of the expressions, which
# the parser of the strings builds (gaol/parser/gaol_expression.h,
# gaol/parser/gaol_expr_eval.h, gaol/parser/gaol_eval_stack.h), and
# gaol/parser/gaol_interval_parser.h, which did not
# compile when included, the parts of the library (gaol_init_cleanup.h,
# math/gaol_core_math.h, math/gaol_u128.h, math/gaol_compoundm1.h, the header
# that the sources of core/ share, core/gaol_interval_internal.h, and the
# operations of each kind of intervals, core/*_impl.h, which
# core/gaol_interval_core.cpp includes, and their kernels that the other
# sources take inline, core/*_kernels.h), what
# CORE-MATH's sources need to compile within GAOL (math/gaol_core_math_port.h,
# math/gaol_ldexp.h, math/gaol_roundeven.h, math/gaol_round.h, math/gaol_fma.h), the bounds
# at doubles, *_dn() and *_up(), which are not part of GAOL's interface
# (math/gaol_double_op.h), and the intervals of floats, which only a developer
# of GAOL compiles (see gaol/gaol_config.h)
set(GAOL_HEADERS
  gaol/gaol.h gaol/gaol_common.h
  gaol/gaol_config.h
  gaol/gaol_fpu.h gaol/gaol_fpu_fenv.h
  gaol/gaol_ieee1788.h gaol/gaol_interval.h
  gaol/gaol_mingw_own_math.h
  gaol/gaol_port.h
  gaol/gaol_version.h)
# The headers of the intervals, which gaol/gaol_interval.h includes: installed
# in gaol/core/ as in the sources (GAOL v5)
set(GAOL_CORE_HEADERS
  gaol/core/gaol_interval_core.h gaol/core/gaol_interval_detail.h
  gaol/core/gaol_interval_fpu.h gaol/core/gaol_interval_neon.h
  gaol/core/gaol_interval_sse.h)
# The header of the parser of the strings, which gaol/gaol_ieee1788.h includes:
# installed in gaol/parser/ as in the sources
set(GAOL_PARSER_HEADERS
  gaol/parser/gaol_parser.h)
install(FILES
  gaol/gaol
  ${GAOL_HEADERS}
  "${CMAKE_CURRENT_BINARY_DIR}/gaol/gaol_configuration.h"
  DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/gaol
)
install(FILES
  ${GAOL_CORE_HEADERS}
  DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/gaol/core
)
install(FILES
  ${GAOL_PARSER_HEADERS}
  DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/gaol/parser
)

set(GAOL_INSTALL_CMAKEDIR ${CMAKE_INSTALL_LIBDIR}/cmake/gaol)
install(EXPORT gaolTargets NAMESPACE gaol:: DESTINATION ${GAOL_INSTALL_CMAKEDIR})
configure_package_config_file(cmake/gaolConfig.cmake.in "${CMAKE_CURRENT_BINARY_DIR}/gaolConfig.cmake"
  INSTALL_DESTINATION ${GAOL_INSTALL_CMAKEDIR})
write_basic_package_version_file("${CMAKE_CURRENT_BINARY_DIR}/gaolConfigVersion.cmake"
  VERSION ${PROJECT_VERSION} COMPATIBILITY SameMajorVersion)
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/gaolConfig.cmake" "${CMAKE_CURRENT_BINARY_DIR}/gaolConfigVersion.cmake"
  DESTINATION ${GAOL_INSTALL_CMAKEDIR})

# The pkg-config file, for the builds that are not CMake (pkg-config --cflags
# --libs gaol): the include directory, -fno-fast-math with GCC and Clang,
# -frounding-math without GAOL_PRESERVE_ROUNDING, and on 32-bit x86 the flags
# that the headers need, as gaol::gaol carries them, and
# libgaol, into which the functions of CORE-MATH are compiled. Not with Visual
# C++, whose libraries pkg-config does not name.
if(NOT MSVC)
  # Relocatable: the prefix from the directory of gaol.pc, ${pcfiledir}, so
  # that the file is right wherever the files are put (cmake --install
  # --prefix, the archive and the .deb of CPack below), unless the directories
  # given are absolute (GAOL v5)
  if(IS_ABSOLUTE "${CMAKE_INSTALL_LIBDIR}" OR IS_ABSOLUTE "${CMAKE_INSTALL_INCLUDEDIR}")
    set(GAOL_PC_PREFIX "${CMAKE_INSTALL_PREFIX}")
    set(GAOL_PC_LIBDIR "${CMAKE_INSTALL_FULL_LIBDIR}")
    set(GAOL_PC_INCLUDEDIR "${CMAKE_INSTALL_FULL_INCLUDEDIR}")
  else()
    file(RELATIVE_PATH _gaol_pc_to_prefix "/prefix/${CMAKE_INSTALL_LIBDIR}/pkgconfig" "/prefix")
    string(REGEX REPLACE "/$" "" _gaol_pc_to_prefix "${_gaol_pc_to_prefix}")
    set(GAOL_PC_PREFIX "\${pcfiledir}/${_gaol_pc_to_prefix}")
    set(GAOL_PC_LIBDIR "\${prefix}/${CMAKE_INSTALL_LIBDIR}")
    set(GAOL_PC_INCLUDEDIR "\${prefix}/${CMAKE_INSTALL_INCLUDEDIR}")
  endif()
  configure_file(cmake/gaol.pc.in "${CMAKE_CURRENT_BINARY_DIR}/gaol.pc" @ONLY)
  install(FILES "${CMAKE_CURRENT_BINARY_DIR}/gaol.pc" DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig)
endif()

# The licences: libgaol holds GAOL, under the GNU LGPL v2 (COPYING.LIB), and
# the functions of CORE-MATH compiled into it, under the MIT licence, whose
# notice goes with every copy (3rd/math-core/LICENSE), in share/doc/gaol, as
# make install and meson install put them (GAOL v5: no build installed them,
# nor did the packages of the Release hold them)
install(FILES COPYING.LIB DESTINATION ${CMAKE_INSTALL_DATAROOTDIR}/doc/gaol)
install(FILES 3rd/math-core/LICENSE DESTINATION ${CMAKE_INSTALL_DATAROOTDIR}/doc/gaol
  RENAME LICENSE.CORE-MATH)


################################################################################
# Packages (CPack)
################################################################################
#
# The archive of the sources, which make dist of the autotools build made
# before (GAOL v5), and the packages of the library built:
#
#   cmake --build <build> --target package_source
#       gaol-<version>.tar.gz: the sources, in gaol-<version>/
#   cmake --build <build> --target package
#       gaol-<version>-<system>.tar.gz: what cmake --install installs, in
#       gaol-<version>-<system>/, and on Linux libgaol-dev_<version>_<arch>.deb,
#       the same files in /usr
#
# CPack takes the source tree as it is: the archive of the sources is made
# from a clean checkout, its untracked files and those of the builds left
# out below. The packages hold libgaol as the build compiled it: with GAOL_FMA
# ON, the default, only processors with the fused multiply-add instructions
# run it, and with GAOL_AVX512_ARITHMETIC only those with the AVX-512 ones,
# so a package for other machines is built with -DGAOL_FMA=OFF and
# -DGAOL_PREFER_AVX512=OFF, and with -march=x86-64 where the compiler targets
# more by default (the GCC of the runner ubuntu-26.04 targets x86-64-v3; see
# doc/building.md). Only where GAOL is the
# project built, not brought in by another (add_subdirectory, FetchContent),
# whose packages are its own.
if(CMAKE_SOURCE_DIR STREQUAL PROJECT_SOURCE_DIR)
  set(CPACK_PACKAGE_NAME "gaol")
  set(CPACK_PACKAGE_VENDOR "ENSTA")
  set(CPACK_PACKAGE_CONTACT "Jordan Ninin <jordan.ninin@ensta.fr>")
  set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "GAOL, Not Just Another Interval Library: interval arithmetic in C++")
  set(CPACK_PACKAGE_DESCRIPTION "GAOL v5 computes tight enclosures of the arithmetic operations and of the elementary functions (the tightest for the basic operations and most elementary functions, see doc/accuracy.md), with the correctly rounded functions of CORE-MATH, compiled into the library. The package holds the library libgaol, its headers, the files find_package(gaol) reads and, but with Visual C++, the gaol.pc of pkg-config, and the licences of GAOL and of CORE-MATH.")
  set(CPACK_PACKAGE_HOMEPAGE_URL "https://github.com/Jordan08/GAOL")
  # The license and the readme that the installers of macOS (productbuild,
  # .pkg) and of Windows (NSIS, .exe) show, which the workflow Release makes
  # (.github/workflows/release.yml): COPYING.LIB followed by the licence of
  # CORE-MATH, and a copy of README.md, named .txt, the installer of macOS
  # reading a resource by its extension (.txt, .rtf, .html); the .deb and the
  # archives do not read them, and hold both licences in share/doc/gaol
  # (GAOL v5)
  file(READ "${PROJECT_SOURCE_DIR}/COPYING.LIB" _gaol_licence_text)
  file(READ "${PROJECT_SOURCE_DIR}/3rd/math-core/LICENSE" _gaol_core_math_licence_text)
  file(WRITE "${PROJECT_BINARY_DIR}/cpack/License.txt"
    "${_gaol_licence_text}\n\n"
    "The functions of CORE-MATH that libgaol holds are distributed under the following licence "
    "(3rd/math-core/LICENSE, installed as share/doc/gaol/LICENSE.CORE-MATH):\n\n"
    "${_gaol_core_math_licence_text}")
  configure_file("${PROJECT_SOURCE_DIR}/README.md" "${PROJECT_BINARY_DIR}/cpack/ReadMe.txt" COPYONLY)
  set(CPACK_RESOURCE_FILE_LICENSE "${PROJECT_BINARY_DIR}/cpack/License.txt")
  set(CPACK_RESOURCE_FILE_README "${PROJECT_BINARY_DIR}/cpack/ReadMe.txt")
  # The .pkg of macOS: its identifier; the .exe of Windows: installed in
  # C:\Program Files\gaol, which find_package(gaol) searches (gaol*), with an
  # uninstaller
  set(CPACK_PRODUCTBUILD_IDENTIFIER "fr.ensta.gaol")
  set(CPACK_PACKAGE_INSTALL_DIRECTORY "gaol")
  set(CPACK_NSIS_PACKAGE_NAME "GAOL ${PROJECT_VERSION}")
  set(CPACK_NSIS_DISPLAY_NAME "GAOL ${PROJECT_VERSION}")
  set(CPACK_NSIS_URL_INFO_ABOUT "https://github.com/Jordan08/GAOL")
  # The .pkg: one component package, Development. CPACK_COMPONENTS_ALL names it,
  # CPack not listing the only component of a project by itself (CMake 4.4.3),
  # and productbuild then making a product that holds no package. The choice
  # of the installer is titled by the display name, and cannot be unchecked
  # (GAOL v5)
  if(APPLE)
    set(CPACK_COMPONENTS_ALL "Development")
    set(CPACK_COMPONENT_DEVELOPMENT_DISPLAY_NAME "GAOL: libgaol and its headers")
    set(CPACK_COMPONENT_DEVELOPMENT_REQUIRED ON)
  endif()
  if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    set(CPACK_GENERATOR "TGZ;DEB")
  else()
    set(CPACK_GENERATOR "TGZ")
  endif()

  # The .deb: a static library and its headers, hence the name and the
  # section of Debian's development packages; nothing to depend on at run time
  set(CPACK_DEBIAN_PACKAGE_NAME "libgaol-dev")
  set(CPACK_DEBIAN_FILE_NAME DEB-DEFAULT)
  set(CPACK_DEBIAN_PACKAGE_SECTION "libdevel")

  # The archive of the sources: the files of the repository, without what git
  # ignores (.gitignore), the builds within the sources, the packages, and the
  # notes of the work on GAOL v5 that the development branch dev holds (master
  # no longer holds them since GAOL 5.1.0: TODO.md, TODO_AFTER.md,
  # TODO_DONE.md, STEP.md, process.md, and .gitattributes, which marks them
  # export-ignore for meson dist), which serve its maintainers, not the users
  # of a version: the EXTRA_DIST of make dist do not list them, so that the
  # three archives hold the same files, on dev as on master (GAOL v5).
  # CPack writes the CPACK_* variables into CPackConfig.cmake
  # and CPackSourceConfig.cmake, which it reads when it runs:
  # CPACK_VERBATIM_VARIABLES has it escape them, so that the backslashes of
  # these regular expressions reach it as they are, where CMake 3 warned of an
  # invalid escape sequence, \. (CMP0010, GAOL v5)
  set(CPACK_VERBATIM_VARIABLES ON)
  set(CPACK_SOURCE_GENERATOR "TGZ")
  set(CPACK_SOURCE_PACKAGE_FILE_NAME "gaol-${PROJECT_VERSION}")
  string(REGEX REPLACE "([][+.*()^$?|\\])" "\\\\\\1" _gaol_source_regex "${PROJECT_SOURCE_DIR}")
  # The expressions follow the .gitignore files of the repository (the one at
  # the top, 3rd/math-core/ and doc/compare/*/): CPack archives the files of the
  # tree, git's or not, and a file that git ignores went into the archive where
  # no expression matched it, as the 14 files that a build of the manual leaves
  # in manual/v5/build/, the lock files of gcore (.github/corelocks/), the
  # *.loTAGS of libtool, a manual_gaolv5.dvi, a file x/y/build (*/*/build,
  # which git ignores as it does a directory) and a directory x/y.libs/
  # (*/*.libs/) (GAOL v5). A pattern without a slash, but at its end, holds
  # at any depth below its .gitignore for git, and so does its expression
  # (GAOL v5: those of perf.data in 3rd/math-core/ and of work/ and work*/ in
  # doc/compare/*/ held at the top of their directory alone, and a
  # 3rd/math-core/src/binary64/perf.data went into the archive). The job
  # Archives of the sources of the continuous integration makes in the tree a
  # file for each pattern of these .gitignore files, and one in a directory
  # below for a pattern that holds at any depth, before the archive of CPack,
  # and checks that the archive holds the files of git archive alone
  # (.github/actions/buildsystems-dist). The
  # expression of the directories *.libs/ starts at the sources, whose path
  # could match it too (a directory my.libs/ above them would leave every file
  # out). The cache of clangd, .cache/, and the compile_commands.json that an
  # editor reads, often a link to the one of a build, at the top of the
  # sources, are left out too
  set(CPACK_SOURCE_IGNORE_FILES
    "/\\.git/" "/\\.git$" "/\\.claude/" "/\\.vscode/" "/\\.idea/" "/\\.cache/" "/\\.continue/"
    "/compile_commands\\.json$"
    "\\.swp$" "~$" "/#" "/\\.#" "/__pycache__/"
    "/autom4te\\.cache/" "/doc/compare/code/(.*/)?work[^/]*/" "/doc/compare/itf1788/(.*/)?work/"
    "/doc/compare/tang2021/(.*/)?work[^/]*/" "/tests/meson_subproject/subprojects/"
    "/coverage/[^/]*\\.(css|js)$" "/coverage/coverage\\.json$"
    "\\.o$" "\\.lo$" "\\.a$" "\\.so$" "\\.la$" "^${_gaol_source_regex}/.*\\.libs/" "/\\.deps/" "\\.dirstamp$"
    "\\.loTAGS(\\.tmp)?$"
    "/check/performances_result\\.txt$"
    "/3rd/math-core/(.*/)?perf\\.data$" "/3rd/math-core/src/[^/]+/[^/]+/(check_exhaustive|check_worst|check_special|check_internal|perf)$"
    "^${_gaol_source_regex}/build[^/]*/" "^${_gaol_source_regex}/[^/]+/[^/]+/build(/|$)" "/_CPack_Packages/"
    # Every manual_gaolv5.* but manual_gaolv5.tex, as .gitignore says with a
    # negation, which an expression of CMake has not: the names that differ
    # from tex
    "^${_gaol_source_regex}/manual/v5/manual_gaolv5\\.($|[^t]|t$|t[^e]|te$|te[^x]|tex.)"
    "^${_gaol_source_regex}/manual/v5/Manual_GAOLv5\\." "^${_gaol_source_regex}/manual/v5/pdflatex-[^/]*\\.log$"
    "^${_gaol_source_regex}/manual/v5/gaol_version\\.tex$" "^${_gaol_source_regex}/\\.github/corelocks/"
    "^${_gaol_source_regex}/gaol-[^/]*\\.tar\\.gz$" "^${_gaol_source_regex}/libgaol-dev_[^/]*\\.deb$"
    "^${_gaol_source_regex}/TODO\\.md$" "^${_gaol_source_regex}/TODO_AFTER\\.md$" "^${_gaol_source_regex}/TODO_DONE\\.md$"
    "^${_gaol_source_regex}/STEP\\.md$" "^${_gaol_source_regex}/process\\.md$"
    "^${_gaol_source_regex}/\\.gitattributes$"
  )

  # The archive holds configure as it is committed, and configure says the
  # version autoconf read from VERSION.txt when it generated it (the line
  # PACKAGE_VERSION= of the script; configure --version and --help give it).
  # After a change of VERSION.txt without a new generation of configure, the
  # archive of the new version holds a configure that says the old one, and
  # warns when it runs: only the continuous integration reported it. CMake can
  # warn while it configures only, so it does here, whether or not the archive
  # is made. A tree without configure, or with a configure that has no such
  # line, has nothing to compare (tests/cpack_stale_configure.cmake checks it,
  # GAOL v5). As the archive takes its name from the version CMake read when it
  # configured, CPack includes cmake/gaol_package_source.cmake, which configures
  # the build directory again first when VERSION.txt holds another version:
  # Ninja does before package_source, the Makefile generators did not.
  set(CPACK_PROJECT_CONFIG_FILE "${PROJECT_SOURCE_DIR}/cmake/gaol_package_source.cmake")
  set(CPACK_GAOL_VERSION "${PROJECT_VERSION}")
  set(CPACK_GAOL_CMAKE_COMMAND "${CMAKE_COMMAND}")
  set(CPACK_GAOL_SOURCE_DIR "${PROJECT_SOURCE_DIR}")
  set(CPACK_GAOL_BINARY_DIR "${PROJECT_BINARY_DIR}")
  if(EXISTS "${PROJECT_SOURCE_DIR}/configure")
    file(STRINGS "${PROJECT_SOURCE_DIR}/configure" _gaol_configure_version REGEX "^PACKAGE_VERSION='" LIMIT_COUNT 1)
    if(_gaol_configure_version MATCHES "^PACKAGE_VERSION='([^']*)'")
      set(_gaol_configure_version "${CMAKE_MATCH_1}")
      if(NOT _gaol_configure_version STREQUAL PROJECT_VERSION)
        message(WARNING
          "configure was generated for GAOL ${_gaol_configure_version}, and VERSION.txt holds ${PROJECT_VERSION}: "
          "the archive of the sources (package_source) would hold configure as it is, which says "
          "${_gaol_configure_version} for --version and --help. Generate configure again before "
          "VERSION.txt is committed, as doc/building.md says.")
      endif()
    endif()
  endif()

  include(CPack)

  # dist, as make dist of the autotools build and meson dist give the archive:
  # the one of package_source, gaol-<version>.tar.gz, in the build directory
  # (make dist with the Makefile generators, ninja dist, cmake --build <build>
  # --target dist; GAOL v5). The three archives hold the same files
  # (export-ignore, CPACK_SOURCE_IGNORE_FILES, EXTRA_DIST of the Makefile.am)
  add_custom_target(dist
    COMMAND "${CMAKE_CPACK_COMMAND}" --config "${PROJECT_BINARY_DIR}/CPackSourceConfig.cmake"
    WORKING_DIRECTORY "${PROJECT_BINARY_DIR}"
    COMMENT "The archive of the sources, gaol-${PROJECT_VERSION}.tar.gz"
    VERBATIM)
endif()


################################################################################
# Tests and examples
################################################################################
#
# WITH_TESTS builds the unit tests of tests/ and WITH_EXAMPLES the examples of
# examples/, which check what they print. ctest runs both; make test (the test
# target of CMake: RUN_TESTS with Visual Studio and Xcode) runs the unit tests
# only, and make check (the target check) builds and runs the tests and the
# examples, as with configure and meson (GAOL v5):
#
#   cmake -S . -B build -DWITH_TESTS=ON -DWITH_EXAMPLES=ON
#   cmake --build build
#   cmake --build build --target test     # make test: the unit tests
#   cmake --build build --target check    # make check: the tests and the examples
#
# The examples carry the label example, which make test leaves out
# (CMAKE_CTEST_ARGUMENTS, CMake 3.17 and later: an earlier CMake runs them too),
# and make test without a test is an error, not a success (--no-tests=error,
# GAOL v5).

if(GAOL_IS_TOP_LEVEL AND (WITH_TESTS OR WITH_EXAMPLES))
  set(CMAKE_CTEST_ARGUMENTS --label-exclude example --no-tests=error)
  enable_testing()
  set(GAOL_CHECK_TARGETS "")
  if(WITH_TESTS)
    add_subdirectory(tests)
  endif()
  if(WITH_EXAMPLES)
    add_subdirectory(examples)
  endif()
  add_custom_target(check
    COMMAND "${CMAKE_CTEST_COMMAND}" --output-on-failure -C $<CONFIG>
    DEPENDS ${GAOL_CHECK_TARGETS}
    WORKING_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}"
    COMMENT "Running the unit tests and the examples"
    USES_TERMINAL)
endif()


################################################################################
# The manuals
################################################################################
#
# WITH_DOC adds the target pdf, which builds the manual of GAOL v5 with pdflatex,
# bibtex and makeindex (manual/build-pdf.sh, which make -C manual pdf of
# configure and the target pdf of meson, with -Dwith-doc=true, run too) (GAOL
# v5). The PDF is written in manual/ of the source tree, Manual_GAOLv5.pdf, and
# not in the build directory, which keeps the files of LaTeX only:
#
#   cmake -S . -B build -DWITH_DOC=ON
#   cmake --build build --target pdf
#
# The manual of GAOL 4 is not built: its PDF, manual/v4/Manual_GAOLv4.pdf, was
# built once (see manual/build-pdf.sh). The edition and the date of the manual
# of GAOL v5 are its own, those of configure.ac (GAOL_V5_EDITION,
# GAOL_V5_UPDATED) and of manual/meson.build, and the edition that
# manual/v5/manual_gaolv5.tex gives a manual compiled by hand: change the four
# together. Its gaol_version.tex is made from manual/v5/gaol_version.tex.in, and
# the version is the one of the project. The target is not part of all: no build
# runs LaTeX unless asked to.

if(GAOL_IS_TOP_LEVEL AND WITH_DOC)
  find_program(GAOL_PDFLATEX pdflatex)
  find_program(GAOL_BIBTEX bibtex)
  find_program(GAOL_MAKEINDEX makeindex)
  find_program(GAOL_SH sh)
  mark_as_advanced(GAOL_PDFLATEX GAOL_BIBTEX GAOL_MAKEINDEX GAOL_SH)
  if(GAOL_PDFLATEX AND GAOL_BIBTEX AND GAOL_MAKEINDEX AND GAOL_SH)
    set(GAOL_V5_EDITION "5.1")
    set(GAOL_V5_UPDATED "6 December 2026")
    set(GAOL_VERSION "${PROJECT_VERSION}")
    set(_manual_src "${CMAKE_CURRENT_SOURCE_DIR}/manual")
    set(_manual_bin "${CMAKE_CURRENT_BINARY_DIR}/manual")
    configure_file("${_manual_src}/v5/gaol_version.tex.in" "${_manual_bin}/v5/gaol_version.tex" @ONLY)
    add_custom_target(pdf
      COMMAND "${CMAKE_COMMAND}" -E env "PDFLATEX=${GAOL_PDFLATEX}" "BIBTEX=${GAOL_BIBTEX}"
              "MAKEINDEX=${GAOL_MAKEINDEX}"
              "${GAOL_SH}" "${_manual_src}/build-pdf.sh"
              "${_manual_src}/v5" "${_manual_bin}/v5" "${_manual_src}/Manual_GAOLv5.pdf"
      WORKING_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}"
      COMMENT "Building the manual of GAOL v5: manual/Manual_GAOLv5.pdf"
      USES_TERMINAL
      VERBATIM)
  else()
    message(WARNING "WITH_DOC: pdflatex, bibtex, makeindex or sh was not found, the target pdf is not made")
  endif()
endif()


################################################################################
# The lexer and the parser of the strings
################################################################################
#
# gaol/parser/gaol_interval_lexer.cpp, gaol/parser/gaol_interval_parser.cpp and
# gaol/parser/gaol_interval_parser.h are generated from
# gaol/parser/gaol_interval_lexer.lpp (flex) and
# gaol/parser/gaol_interval_parser.ypp (bison) and committed, so that no
# build needs flex or bison. After a change of the .lpp or of the .ypp, the
# target parser regenerates them in the sources, with the flex and the bison of
# the system, where both are found (GAOL v5):
#
#   cmake --build build --target parser
#
# gaol/parser/regenerate_parser.sh runs the same commands without CMake. The
# committed files were generated by flex 2.6.4 and bison 3.8.2, which give them
# again byte for byte; the programs write lex.gaol_.c and y.tab.c, the names of
# the #line directives of the committed files, in a directory of the build.
# Only where GAOL is the project built, as the targets check and perf.

if(GAOL_IS_TOP_LEVEL)
  find_program(GAOL_FLEX NAMES flex win_flex)
  find_program(GAOL_BISON NAMES bison win_bison)
  mark_as_advanced(GAOL_FLEX GAOL_BISON)
endif()
if(GAOL_IS_TOP_LEVEL AND GAOL_FLEX AND GAOL_BISON)
  set(_parser_dir "${CMAKE_CURRENT_BINARY_DIR}/parser")
  set(_gaol_parser_dir "${CMAKE_CURRENT_SOURCE_DIR}/gaol/parser")
  # The directory the commands run in, which has to exist before they run
  file(MAKE_DIRECTORY "${_parser_dir}")
  add_custom_target(parser
    COMMAND "${CMAKE_COMMAND}" -E copy "${_gaol_parser_dir}/gaol_interval_lexer.lpp" "${_gaol_parser_dir}/gaol_interval_parser.ypp" "${_parser_dir}"
    COMMAND "${GAOL_FLEX}" -Pgaol_ gaol_interval_lexer.lpp
    COMMAND "${GAOL_BISON}" -y -Wno-yacc -Wno-deprecated -Wno-other -d -p gaol_ gaol_interval_parser.ypp
    COMMAND "${CMAKE_COMMAND}" -E copy lex.gaol_.c "${_gaol_parser_dir}/gaol_interval_lexer.cpp"
    COMMAND "${CMAKE_COMMAND}" -E copy y.tab.c "${_gaol_parser_dir}/gaol_interval_parser.cpp"
    COMMAND "${CMAKE_COMMAND}" -E copy y.tab.h "${_gaol_parser_dir}/gaol_interval_parser.h"
    WORKING_DIRECTORY "${_parser_dir}"
    COMMENT "Regenerating gaol/parser/gaol_interval_lexer.cpp, gaol/parser/gaol_interval_parser.cpp and gaol/parser/gaol_interval_parser.h with ${GAOL_FLEX} and ${GAOL_BISON}"
    VERBATIM)
endif()


################################################################################
# Performance
################################################################################
#
# make perf (the target perf) measures GAOL v5 alone on the benchmark of
# doc/compare/performance.md, compiled with the flags of this build, and
# writes the new times of GAOL v5 into its tables, those of the operations and
# those of the ten long lines of + - * / of doc/compare/code/run_lines.sh; the
# columns of the other libraries keep the times measured with them, which
# doc/compare/code/results.csv and results_lines.csv hold (see
# doc/compare/code/run_perf.sh). It needs bash and Python 3 with numpy, which
# draws the intervals, and runs on Linux and macOS. GAOL 4.2.3, filib++,
# libieeep1788 and PROFIL/BIAS are not run: doc/compare/code/run_all.sh
# measures them all again. Not with GAOL_DEBUG, which would measure GAOL built
# for debugging (GAOL v5).
#
# The program of the benchmark, gaol_bench, is a target of its own, not built
# by default, on every system: .github/scripts/performance-ab.sh builds it
# in two trees of GAOL, the base of a pull request and its head, to run the
# long lines on the same intervals (.github/workflows/performance.yml).

if(GAOL_IS_TOP_LEVEL AND NOT GAOL_DEBUG)
  set(_bench_dir "${CMAKE_CURRENT_SOURCE_DIR}/doc/compare/code")
  add_executable(gaol_bench EXCLUDE_FROM_ALL "${_bench_dir}/bench_gaol.cpp")
  target_link_libraries(gaol_bench PRIVATE gaol::gaol)
  target_include_directories(gaol_bench PRIVATE "${_bench_dir}")
  target_compile_definitions(gaol_bench PRIVATE GAOL_BENCH_NAME="gaol5")
  # The flags of interval arithmetic and the fused multiply-add instructions of
  # this build, which gaol::gaol no longer gives but -frounding-math (GAOL v5),
  # as doc/compare/code/env.sh gives them to the programs of the benchmark: the
  # line "C++ flags" of doc/compare/performance.md, which run_perf.sh keeps,
  # says them
  target_compile_options(gaol_bench PRIVATE ${GAOL_INTERVAL_FLAGS} ${GAOL_FMA_FLAGS})
  if(CMAKE_SYSTEM_NAME STREQUAL "Linux" OR CMAKE_SYSTEM_NAME STREQUAL "Darwin")
    find_program(GAOL_BASH bash)
    mark_as_advanced(GAOL_BASH)
    if(GAOL_BASH)
      add_custom_target(perf
        COMMAND "${GAOL_BASH}" "${_bench_dir}/run_perf.sh" "$<TARGET_FILE:gaol_bench>"
                "CMake ${CMAKE_BUILD_TYPE}" "${CMAKE_CXX_COMPILER}"
        DEPENDS gaol_bench
        WORKING_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}"
        COMMENT "Measuring GAOL v5 on the benchmark of doc/compare/performance.md"
        USES_TERMINAL
        VERBATIM)
    endif()
  endif()
endif()


################################################################################
# Coverage
################################################################################
#
# cmake -S . -B build-coverage -DCMAKE_BUILD_TYPE=Debug -DWITH_TESTS=ON \
#       -DGAOL_COVERAGE=ON && cmake --build build-coverage --target coverage
#
# The counters of gcov are compiled into GAOL and its tests (--coverage), the
# tests are run, and gcovr writes into coverage/ of the source tree:
#
# - coverage.html, the report line by line, one page holding its own style;
# - README.md, the page of conclusions, which says what is covered and what is
#   not, and whether the 80 % the fork aims at is reached.
#
# The raw data of gcovr (coverage.json) is written in the build directory, not
# in coverage/, which holds only those two files.
#
# GAOL's own sources (gaol/) are counted apart from those of CORE-MATH
# (3rd/math-core), whose accurate phases are reached by a handful of arguments
# in a million: counting them together would say nothing of either.

if(GAOL_COVERAGE)
  if(NOT (CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang"))
    message(FATAL_ERROR "GAOL_COVERAGE needs GCC or Clang, and this build uses ${CMAKE_CXX_COMPILER_ID}.")
  endif()
  # In capitals, as for the Debug build type above (GAOL v5: release had no
  # warning)
  if(_gaol_build_type STREQUAL "RELEASE")
    message(WARNING
      "GAOL_COVERAGE with CMAKE_BUILD_TYPE=${CMAKE_BUILD_TYPE}: the optimizations move the code around, and the counts "
      "no longer follow the source. Configure with -DCMAKE_BUILD_TYPE=Debug.")
  endif()
  message(STATUS "Coverage: ON, target coverage (report in ${CMAKE_CURRENT_SOURCE_DIR}/coverage)")
  target_compile_options(gaol PUBLIC --coverage -fprofile-update=atomic)
  target_link_options(gaol PUBLIC --coverage)
  # The sources of CORE-MATH are an object library apart from gaol, which the
  # options of gaol do not reach: configure and meson count them too, and the
  # report has its part of them (GAOL v5)
  target_compile_options(gaol_core_math PRIVATE --coverage -fprofile-update=atomic)

  # Python 3, which writes coverage/README.md from the data of gcovr at the end
  # of the target, as configure checks it (GAOL v5: not checked, the target
  # failed at its end without it)
  find_package(Python3 COMPONENTS Interpreter QUIET)
  if(NOT Python3_Interpreter_FOUND)
    message(FATAL_ERROR "GAOL_COVERAGE is ON but Python 3 was not found: the target coverage writes coverage/README.md with it.")
  endif()
  find_program(GAOL_GCOVR gcovr)
  if(NOT GAOL_GCOVR)
    message(FATAL_ERROR "GAOL_COVERAGE is ON but gcovr was not found: pip install gcovr, or apt install gcovr.")
  endif()
  set(_coverage_dir "${CMAKE_CURRENT_SOURCE_DIR}/coverage")
  add_custom_target(coverage
    COMMAND "${CMAKE_COMMAND}" -E make_directory "${_coverage_dir}"
    # the tests, which ctest runs but does not build
    COMMAND "${CMAKE_COMMAND}" --build "${CMAKE_CURRENT_BINARY_DIR}"
    # the counters of a previous run, which gcov would add to these
    COMMAND find . -name "*.gcda" -delete
    COMMAND "${CMAKE_CTEST_COMMAND}" --output-on-failure
    # --gcov-ignore-errors: gcov cannot infer the working directory of the
    # sources of CORE-MATH, which are compiled from outside the build directory
    # --merge-mode-functions: gaol_u128_mul64() of gaol/math/gaol_u128.h is
    # compiled with the 128-bit type in libgaol and with its two halves in
    # tests/u128.cpp, two definitions of one name on two lines, which gcovr 8
    # refuses to merge unless it is told which line to keep
    COMMAND "${GAOL_GCOVR}" --root "${CMAKE_CURRENT_SOURCE_DIR}"
            --gcov-ignore-errors=no_working_dir_found
            --merge-mode-functions=merge-use-line-min
            --filter "${CMAKE_CURRENT_SOURCE_DIR}/gaol/"
            --filter "${CMAKE_CURRENT_SOURCE_DIR}/3rd/math-core/"
            # one page, holding its own style: coverage/ keeps no raw file
            --html --html-self-contained --html-title "Coverage of GAOL"
            --output "${_coverage_dir}/coverage.html"
            --json "${CMAKE_CURRENT_BINARY_DIR}/coverage.json"
            --print-summary .
    COMMAND ${Python3_EXECUTABLE} "${CMAKE_CURRENT_SOURCE_DIR}/coverage/coverage_summary.py"
            "${CMAKE_CURRENT_BINARY_DIR}/coverage.json" "${_coverage_dir}/README.md"
    WORKING_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}"
    COMMENT "Running the tests and writing the coverage report in coverage/"
    VERBATIM)
endif()

# GAOL_DEBUG: the targets of this directory, libgaol and the sources of
# CORE-MATH, compiled without optimization nor NDEBUG and with debugging
# information in every configuration (GAOL v5). Each configuration keeps its
# own flags but those of optimization and NDEBUG (the C runtime of Visual C++,
# sanitizers, macros of the project...), so that GAOL still links with the
# code of that configuration; where no build type is given, the flags are
# added to those of the project. The flags of a configuration are those of the
# directory of the target at its end: the tests and the examples, whose
# directories were added before, keep theirs, as does a project bringing GAOL
# in. With Visual C++, the debugging information is the property
# MSVC_DEBUG_INFORMATION_FORMAT where CMP0141 is NEW (CMake 3.25 and later), and
# /Zi otherwise.
if(GAOL_DEBUG)
  if(MSVC)
    set(_gaol_debug_flags /Od /Ob0)
    set(_gaol_cmp0141 OLD)
    if(POLICY CMP0141)
      cmake_policy(GET CMP0141 _gaol_cmp0141)
    endif()
    if(_gaol_cmp0141 STREQUAL "NEW")
      set_property(TARGET gaol gaol_core_math PROPERTY MSVC_DEBUG_INFORMATION_FORMAT ProgramDatabase)
    else()
      list(APPEND _gaol_debug_flags /Zi)
    endif()
  else()
    set(_gaol_debug_flags -O0 -g)
  endif()
  string(REPLACE ";" " " _gaol_debug_string "${_gaol_debug_flags}")
  foreach(lang C CXX)
    if(CMAKE_CONFIGURATION_TYPES OR CMAKE_BUILD_TYPE)
      foreach(config IN LISTS CMAKE_CONFIGURATION_TYPES CMAKE_BUILD_TYPE)
        string(TOUPPER "${config}" config)
        separate_arguments(_gaol_flags UNIX_COMMAND "${CMAKE_${lang}_FLAGS_${config}}")
        list(FILTER _gaol_flags EXCLUDE REGEX "^[-/](O[0-9sgdxz]?|Ofast|Ob[0-3]|DNDEBUG(=.*)?)$")
        list(APPEND _gaol_flags ${_gaol_debug_flags})
        string(REPLACE ";" " " _gaol_flags "${_gaol_flags}")
        set(CMAKE_${lang}_FLAGS_${config} "${_gaol_flags}")
      endforeach()
    else()
      set(CMAKE_${lang}_FLAGS "${CMAKE_${lang}_FLAGS} ${_gaol_debug_string}")
    endif()
  endforeach()
endif()
