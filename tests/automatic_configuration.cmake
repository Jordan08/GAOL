# ==================================================================
#  The configuration of GAOL decided by itself (GAOL v5)
# ==================================================================
#
# The options of the user are GAOL_PRESERVE_ROUNDING, GAOL_SIMD and
# GAOL_COVERAGE (with WITH_TESTS, WITH_EXAMPLES and the variables of CMake),
# and the rest of the configuration is decided by checks of the compiler and of
# the machine: the fused multiply-add instructions, the AVX-512 path, the
# 128-bit integer, the debugging. This script configures GAOL as the project
# built, with the settings that a user or a developer gives, and checks what
# gaol_configuration.h and the messages of CMake say of each:
#
#   - the defaults: no AVX-512 path, no debugging, exceptions, silent, and the
#     vector instructions of the processor (SSE2 on x86-64, NEON on 64-bit ARM);
#   - GAOL_SIMD=OFF: the FPU, whatever the processor, and so no AVX-512 path;
#     the old GAOL_ARM64=OFF no longer reads (and says so);
#   - the AVX-512 path follows GAOL_PRESERVE_ROUNDING at every configure, in
#     the same directory too (a default that a second cmake took for a request
#     left the path out), where the compiler has one;
#     -DGAOL_PREFER_AVX512=OFF refuses it under GAOL_PRESERVE_ROUNDING, =ON asks
#     for it without, and an error says so where no compiler could take it;
#   - the Debug build type is the build for debugging, GAOL_DEBUGGING follows it,
#     whatever the case of its name (debug too), and nothing but it and
#     -DGAOL_DEBUG=ON sets it: -DGAOL_DEBUGGING=ON is overwritten;
#   - -DGAOL_FMA=OFF leaves the fused multiply-add instructions out, and so does
#     a C compiler that refuses their flag; -DGAOL_U128_EMULATION=ON has the two
#     halves of the 128-bit integer; -DGAOL_FMA_SOFTWARE=ON has fma() computed
#     by gaol_fma() on any machine; the settings of the developers
#     GAOL_EXCEPTIONS_ENABLED=OFF and GAOL_VERBOSE_MODE=ON;
#   - a cross-compilation, where no program can be run to check the machine,
#     leaves the fused multiply-add instructions and the AVX-512 path out, and
#     takes them on the word of -DGAOL_MACHINE_RUNS_FMA=1 and
#     -DGAOL_MACHINE_RUNS_AVX512=1;
#   - a machine that does not run the fused multiply-add instructions (the check
#     that runs a program fails: -DGAOL_MACHINE_RUNS_FMA=0 makes it, on any
#     machine) leaves them out and says which flags it leaves out;
#   - -DGAOL_FMA=OFF with a compiler that gives the instructions without a flag
#     (here -mfma in CMAKE_CXX_FLAGS, as a default target of x86-64-v3 does)
#     warns that the library keeps them;
#   - with GCC, a flag of CMAKE_CXX_FLAGS that fails the checks of the flags of
#     interval arithmetic (-Wstrict-prototypes, which GCC says is for C only),
#     and one of CMAKE_C_FLAGS that fails that of -frounding-math
#     (-Wnon-virtual-dtor, for C++ only), stop the configuration with the
#     reason, rather than building GAOL without these flags (GAOL v5: it was
#     built so, with no word of it); with CMake 3.14, whose checks do not
#     count the warning, they pass, and the cache shows it;
#   - GAOL's sources and those of CORE-MATH are position-independent code as
#     CMAKE_POSITION_INDEPENDENT_CODE says, and always in a shared library;
#   - GAOL_COVERAGE without Python 3 stops the configuration and says why.
#
# What a platform may not give (an AVX-512 path on ARM, an FMA flag on 64-bit
# ARM) is not asked for: the script compares each configuration with what its
# own checks found, which the cache of CMake holds.
#
# ctest runs it (tests/CMakeLists.txt), and by hand:
#
#   cmake -DGAOL_SOURCE_DIR=<sources of GAOL> -DGAOL_WORK_DIR=<directory>/automatic_configuration \
#         -DGAOL_GENERATOR=<generator> [-DGAOL_MAKE_PROGRAM=<its program>] \
#         "-DGAOL_C_COMPILER=<cc and its arguments>" "-DGAOL_CXX_COMPILER=<c++ and its arguments>" \
#         [-DGAOL_CONFIGURE_ARGS=<arguments for every configuration, a list>] \
#         -P tests/automatic_configuration.cmake
#
# GAOL_CONFIGURE_ARGS gives an architecture that is not the machine's: on an
# ARM Mac, a configuration for x86-64 whose programs cannot run (no Rosetta)
# takes the AVX-512 path where the results of the checks that run them are
# given,
#
#   "-DGAOL_CONFIGURE_ARGS=-DCMAKE_OSX_ARCHITECTURES=x86_64;-DGAOL_MACHINE_RUNS_AVX512=1;-DGAOL_MACHINE_RUNS_FMA=1"
#
# The configurations are made in the same directory of build, which keeps the
# results of the checks of the compiler: the first one takes seconds, and the
# others a tenth of a second; the settings of the developers a configuration
# gives are removed from the cache by the next one (-U), and the cross
# compilations are made in a directory of their own. The sources are those of
# the tree, which a configuration does not write into, and the compilers and
# the generator those that built GAOL, as cpack_stale_configure.cmake gives
# them.
#
# Copyright (c) 2026 ENSTA, France
#
# By: Jordan NININ (created 2026-10-26)
#
# GAOL is a software distributed WITHOUT ANY WARRANTY. Read the associated
# COPYING.LIB file for information.

cmake_minimum_required(VERSION 3.14)

foreach(_name GAOL_SOURCE_DIR GAOL_WORK_DIR GAOL_GENERATOR GAOL_C_COMPILER GAOL_CXX_COMPILER)
  if("${${_name}}" STREQUAL "")
    message(FATAL_ERROR "${_name} is not given (see the head of this file)")
  endif()
endforeach()
# The script removes the whole of this directory, when it starts, and when it
# passes (a failure leaves it to be looked at): it has to be the directory of
# this test
if(NOT GAOL_WORK_DIR MATCHES "/automatic_configuration$")
  message(FATAL_ERROR "GAOL_WORK_DIR, ${GAOL_WORK_DIR}, is not a directory of this test (automatic_configuration)")
endif()

file(REMOVE_RECURSE "${GAOL_WORK_DIR}")
file(MAKE_DIRECTORY "${GAOL_WORK_DIR}")

# The program of the generator, which CMake looks for in PATH otherwise: Ninja
# can be elsewhere
set(_make_program)
if(NOT "${GAOL_MAKE_PROGRAM}" STREQUAL "")
  set(_make_program "-DCMAKE_MAKE_PROGRAM=${GAOL_MAKE_PROGRAM}")
endif()

# The settings that a configuration gives and the next one must not keep
set(_unset
  -UGAOL_PRESERVE_ROUNDING -UGAOL_SIMD -UGAOL_ARM64 -UGAOL_FMA -UGAOL_PREFER_AVX512
  -UGAOL_PREFER_AVX512_DERIVED
  -UGAOL_U128_EMULATION -UGAOL_FMA_SOFTWARE -UGAOL_DEBUG -UGAOL_DEBUGGING -UGAOL_VERBOSE_MODE
  -UGAOL_EXCEPTIONS_ENABLED -UCMAKE_BUILD_TYPE)

# Configures GAOL in the directory of build <build> with the arguments given:
# <status> and <output> (all the messages of CMake) are set in the caller, and
# where it configured, GAOL_<NAME> for each macro of gaol_configuration.h that
# the checks decide, 1 or 0.
function(configure_gaol build)
  execute_process(
    COMMAND "${CMAKE_COMMAND}" -E env "CC=${GAOL_C_COMPILER}" "CXX=${GAOL_CXX_COMPILER}"
            "${CMAKE_COMMAND}" -S "${GAOL_SOURCE_DIR}" -B "${build}" -G "${GAOL_GENERATOR}" ${_make_program} ${GAOL_CONFIGURE_ARGS} ${ARGN}
    RESULT_VARIABLE _status OUTPUT_VARIABLE _out ERROR_VARIABLE _error)
  set(status "${_status}" PARENT_SCOPE)
  set(output "${_out}\n${_error}" PARENT_SCOPE)
  foreach(_macro DEBUGGING EXCEPTIONS_ENABLED PRESERVE_ROUNDING VERBOSE_MODE USING_SSE2_INSTRUCTIONS
                 USING_NEON_INSTRUCTIONS HAVE_AVX512_TARGET PREFER_AVX512 AVX512_ARITHMETIC)
    set(_value "")
    if(_status EQUAL 0)
      file(STRINGS "${build}/gaol/gaol_configuration.h" _lines REGEX "^#define GAOL_${_macro} ")
      if(_lines MATCHES "GAOL_${_macro} 1")
        set(_value 1)
      else()
        set(_value 0)
      endif()
    endif()
    set(${_macro} "${_value}" PARENT_SCOPE)
  endforeach()
endfunction()

# A value of the cache of a build: empty where a check failed, which the cache
# keeps as an empty string; a check that was not made has no entry, and
# <required> says whether it should have
function(cache_value build name result required)
  set(${result} "" PARENT_SCOPE)
  file(STRINGS "${build}/CMakeCache.txt" _lines REGEX "^${name}:")
  if(_lines MATCHES "^${name}:[A-Z]*=([^;]*)")
    set(${result} "${CMAKE_MATCH_1}" PARENT_SCOPE)
  elseif(required)
    message(FATAL_ERROR "The cache of ${build} has no ${name}: the configuration did not make the check")
  endif()
endfunction()

function(expect title condition)
  # The words of the condition as arguments of if(), not one argument
  string(REPLACE " " ";" _condition "${condition}")
  if(NOT (${_condition}))
    message(FATAL_ERROR "${title}: expected (${condition}) of the configuration:\n"
      "status ${status}, DEBUGGING ${DEBUGGING}, EXCEPTIONS_ENABLED ${EXCEPTIONS_ENABLED}, PRESERVE_ROUNDING ${PRESERVE_ROUNDING}, "
      "VERBOSE_MODE ${VERBOSE_MODE}, SSE2 ${USING_SSE2_INSTRUCTIONS}, NEON ${USING_NEON_INSTRUCTIONS}, "
      "HAVE_AVX512_TARGET ${HAVE_AVX512_TARGET}, PREFER_AVX512 ${PREFER_AVX512}, AVX512_ARITHMETIC ${AVX512_ARITHMETIC}\n${output}")
  endif()
endfunction()

# A configuration that has to succeed
function(configure_ok title build)
  configure_gaol("${build}" ${_unset} ${ARGN})
  if(NOT status EQUAL 0)
    message(FATAL_ERROR "${title}: CMake did not configure:\n${output}")
  endif()
  foreach(_name status output DEBUGGING EXCEPTIONS_ENABLED PRESERVE_ROUNDING VERBOSE_MODE USING_SSE2_INSTRUCTIONS
                USING_NEON_INSTRUCTIONS HAVE_AVX512_TARGET PREFER_AVX512 AVX512_ARITHMETIC)
    set(${_name} "${${_name}}" PARENT_SCOPE)
  endforeach()
endfunction()

set(_build "${GAOL_WORK_DIR}/build")

# The target of the compiler that built GAOL, which a script of CMake does not
# know (CMAKE_HOST_SYSTEM_PROCESSOR is empty in -P mode, and the processor of the
# machine is not that of the compiler in a 32-bit container on a 64-bit kernel,
# armhf on aarch64): its predefined macros. Not asked of a configuration of
# another architecture (GAOL_CONFIGURE_ARGS).
set(_target "")
if("${GAOL_CONFIGURE_ARGS}" STREQUAL "")
  separate_arguments(_cxx UNIX_COMMAND "${GAOL_CXX_COMPILER}")
  execute_process(COMMAND ${_cxx} -dM -E -x c++ -
    INPUT_FILE /dev/null OUTPUT_VARIABLE _predefined ERROR_QUIET RESULT_VARIABLE _status)
  if(_status EQUAL 0)
    if(_predefined MATCHES "#define __x86_64__ 1" OR _predefined MATCHES "#define __i386__ 1")
      set(_target x86)
    elseif(_predefined MATCHES "#define __aarch64__ 1")
      set(_target aarch64)
    endif()
  endif()
endif()

# ---- The defaults ------------------------------------------------------------

configure_ok("the defaults" "${_build}")
expect("the defaults" "DEBUGGING EQUAL 0 AND EXCEPTIONS_ENABLED EQUAL 1 AND PRESERVE_ROUNDING EQUAL 0 AND VERBOSE_MODE EQUAL 0")
expect("the defaults: the AVX-512 path is for GAOL_PRESERVE_ROUNDING" "PREFER_AVX512 EQUAL 0 AND AVX512_ARITHMETIC EQUAL 0")
math(EXPR _vector_kinds "${USING_SSE2_INSTRUCTIONS} + ${USING_NEON_INSTRUCTIONS}")
expect("the defaults: one kind of vector intervals at most" "_vector_kinds LESS 2")
# The vector instructions of the processor, as soon as it has them
if(_target STREQUAL "x86")
  expect("the defaults on x86-64: SSE2" "USING_SSE2_INSTRUCTIONS EQUAL 1 AND USING_NEON_INSTRUCTIONS EQUAL 0")
elseif(_target STREQUAL "aarch64")
  expect("the defaults on 64-bit ARM: NEON" "USING_NEON_INSTRUCTIONS EQUAL 1 AND USING_SSE2_INSTRUCTIONS EQUAL 0")
endif()
set(_default_sse2 ${USING_SSE2_INSTRUCTIONS})
set(_default_neon ${USING_NEON_INSTRUCTIONS})
set(_has_avx512_target ${HAVE_AVX512_TARGET})
cache_value("${_build}" GAOL_MACHINE_RUNS_FMA _runs_fma OFF)
string(REGEX MATCH "Fused multiply-add flags: [^\n]*\n" _default_fma_line "${output}")
# The flags of the fused multiply-add instructions that the compiler takes: those
# of the line above where the machine runs the instructions, and, where it does
# not (an x86 processor older than Haswell and Piledriver, an Atom, an ARMv7
# without VFPv4), that line is empty and the message that leaves them out names
# them. A cross-compilation for a machine that runs them takes these flags,
# whatever the machine the test runs on
set(_compiler_fma_flags "")
if(_default_fma_line MATCHES "flags: [^\n]")
  string(REGEX REPLACE "^Fused multiply-add flags: ([^\n]*)\n$" "\\1" _compiler_fma_flags "${_default_fma_line}")
elseif(output MATCHES "left out: this machine does not run a program compiled with ([^\n]*)\n")
  set(_compiler_fma_flags "${CMAKE_MATCH_1}")
endif()
cache_value("${_build}" GAOL_COMPILER_HAS_U128 _has_u128 ON)
# The fused multiply-add flags, as the message says them: not empty where the
# machine runs the instructions the flag gives, on x86
if(_runs_fma AND NOT output MATCHES "Fused multiply-add flags: [^\n]")
  message(FATAL_ERROR "this machine runs a program compiled with the flag of the fused multiply-add instructions, and the default configuration takes none:\n${output}")
endif()
# The 128-bit integer: the two halves where the compiler has no type, and then
# only
if(_has_u128)
  if(output MATCHES "128-bit integer: the two halves")
    message(FATAL_ERROR "the compiler has a 128-bit integer type, and the default configuration takes the two halves:\n${output}")
  endif()
else()
  if(NOT output MATCHES "128-bit integer: the two halves")
    message(FATAL_ERROR "the compiler has no 128-bit integer type (GAOL_COMPILER_HAS_U128 is \"${_has_u128}\"), and the default configuration does not take the two halves:\n${output}")
  endif()
endif()
message(STATUS "The defaults: as expected")

# ---- GAOL_SIMD, and GAOL_ARM64 that is gone ---------------------------------

configure_ok("GAOL_SIMD=OFF" "${_build}" -DGAOL_SIMD=OFF)
expect("GAOL_SIMD=OFF: the FPU" "USING_SSE2_INSTRUCTIONS EQUAL 0 AND USING_NEON_INSTRUCTIONS EQUAL 0")
expect("GAOL_SIMD=OFF: no AVX-512 path, which is for the SSE2 intervals" "HAVE_AVX512_TARGET EQUAL 0 AND AVX512_ARITHMETIC EQUAL 0")
configure_ok("GAOL_SIMD=OFF with GAOL_PRESERVE_ROUNDING=ON" "${_build}" -DGAOL_SIMD=OFF -DGAOL_PRESERVE_ROUNDING=ON)
expect("GAOL_SIMD=OFF under GAOL_PRESERVE_ROUNDING: no AVX-512 path" "PREFER_AVX512 EQUAL 0 AND AVX512_ARITHMETIC EQUAL 0")

# -DGAOL_ARM64=OFF with GAOL_SIMD on: the vector intervals all the same, and a
# warning that it no longer reads. The cache of the directory holds it: the next
# configuration (-UGAOL_ARM64) forgets it.
configure_ok("GAOL_ARM64=OFF" "${_build}" -DGAOL_ARM64=OFF)
expect("GAOL_ARM64=OFF: the vector intervals of the defaults" "USING_SSE2_INSTRUCTIONS EQUAL ${_default_sse2} AND USING_NEON_INSTRUCTIONS EQUAL ${_default_neon}")
if(NOT output MATCHES "GAOL_ARM64=OFF is no longer an option")
  message(FATAL_ERROR "-DGAOL_ARM64=OFF says nothing of being no longer read:\n${output}")
endif()
message(STATUS "GAOL_SIMD=OFF, and GAOL_ARM64=OFF that is read no more: as expected")

# ---- The AVX-512 path --------------------------------------------------------

# Where the compiler has the path: preferred under GAOL_PRESERVE_ROUNDING, taken
# if the machine runs it (the check of the cache). Where it has none (ARM), left
# out with a message, and the macros are the same as without
configure_ok("GAOL_PRESERVE_ROUNDING=ON" "${_build}" -DGAOL_PRESERVE_ROUNDING=ON)
expect("GAOL_PRESERVE_ROUNDING=ON" "PRESERVE_ROUNDING EQUAL 1 AND PREFER_AVX512 EQUAL ${_has_avx512_target}")
cache_value("${_build}" GAOL_MACHINE_RUNS_AVX512 _runs_avx512 OFF)
if(PREFER_AVX512 AND _runs_avx512)
  expect("GAOL_PRESERVE_ROUNDING=ON on a machine with AVX-512" "AVX512_ARITHMETIC EQUAL 1")
else()
  expect("GAOL_PRESERVE_ROUNDING=ON without AVX-512 here" "AVX512_ARITHMETIC EQUAL 0")
endif()
set(_with_preserve_prefer ${PREFER_AVX512})
set(_with_preserve_taken ${AVX512_ARITHMETIC})
if(NOT _has_avx512_target AND NOT output MATCHES "AVX-512: no path here")
  message(FATAL_ERROR "GAOL_PRESERVE_ROUNDING=ON, and no AVX-512 path with this compiler, with no message:\n${output}")
endif()

# The same directory, the same command line again, and without the option
# (-DGAOL_PRESERVE_ROUNDING stays in the cache): nothing of the first configure
# is kept as a request
configure_gaol("${_build}")
expect("a second cmake, with no command line" "status EQUAL 0 AND PREFER_AVX512 EQUAL ${_with_preserve_prefer} AND AVX512_ARITHMETIC EQUAL ${_with_preserve_taken}")
# GAOL_PRESERVE_ROUNDING off in the same directory: the path goes with it (the
# default that a second cmake took for a request), and comes back
configure_gaol("${_build}" -DGAOL_PRESERVE_ROUNDING=OFF)
expect("GAOL_PRESERVE_ROUNDING=OFF after =ON, in the same directory" "status EQUAL 0 AND PREFER_AVX512 EQUAL 0 AND AVX512_ARITHMETIC EQUAL 0")
configure_gaol("${_build}" -DGAOL_PRESERVE_ROUNDING=ON)
expect("GAOL_PRESERVE_ROUNDING=ON again" "status EQUAL 0 AND PREFER_AVX512 EQUAL ${_with_preserve_prefer} AND AVX512_ARITHMETIC EQUAL ${_with_preserve_taken}")
message(STATUS "The AVX-512 path follows GAOL_PRESERVE_ROUNDING at every configure: as expected")

# A request of OFF under GAOL_PRESERVE_ROUNDING: refused, and the next cmake
# keeps it; -U gives the default again
configure_ok("-DGAOL_PREFER_AVX512=OFF" "${_build}" -DGAOL_PRESERVE_ROUNDING=ON -DGAOL_PREFER_AVX512=OFF)
expect("-DGAOL_PREFER_AVX512=OFF under GAOL_PRESERVE_ROUNDING" "PREFER_AVX512 EQUAL 0 AND AVX512_ARITHMETIC EQUAL 0")
configure_gaol("${_build}")
expect("the cmake after -DGAOL_PREFER_AVX512=OFF" "status EQUAL 0 AND PREFER_AVX512 EQUAL 0")
configure_gaol("${_build}" -UGAOL_PREFER_AVX512)
expect("-UGAOL_PREFER_AVX512" "status EQUAL 0 AND PREFER_AVX512 EQUAL ${_with_preserve_prefer}")
message(STATUS "-DGAOL_PREFER_AVX512=OFF under GAOL_PRESERVE_ROUNDING: refused, as expected")

# A request of ON without GAOL_PRESERVE_ROUNDING: taken where the compiler has
# the path, an error where it has none
configure_gaol("${_build}" ${_unset} -DGAOL_PREFER_AVX512=ON)
if(_has_avx512_target)
  expect("-DGAOL_PREFER_AVX512=ON" "status EQUAL 0 AND PRESERVE_ROUNDING EQUAL 0 AND PREFER_AVX512 EQUAL 1")
else()
  string(REGEX REPLACE "[ \t\r\n]+" " " _text "${output}")
  if(status EQUAL 0 OR NOT _text MATCHES "GAOL_PREFER_AVX512 takes the SSE2 intervals of x86-64")
    message(FATAL_ERROR "-DGAOL_PREFER_AVX512=ON, where the compiler has no AVX-512 path, should be an error:\n${output}")
  endif()
endif()
message(STATUS "-DGAOL_PREFER_AVX512=ON without GAOL_PRESERVE_ROUNDING: as expected")

# A build directory of the older CMake, which kept GAOL_PREFER_AVX512 with the
# record GAOL_PREFER_AVX512_DERIVED: an entry that differs from the record, or
# that the command line gave, is a request and is kept; the record goes
if(_has_avx512_target)
  configure_gaol("${_build}" ${_unset} -DGAOL_PREFER_AVX512_DERIVED=OFF -DGAOL_PREFER_AVX512=ON)
  expect("a request of ON next to the record of an older CMake" "status EQUAL 0 AND PREFER_AVX512 EQUAL 1")
  file(STRINGS "${_build}/CMakeCache.txt" _records REGEX "^GAOL_PREFER_AVX512_DERIVED")
  if(_records)
    message(FATAL_ERROR "the record GAOL_PREFER_AVX512_DERIVED of an older CMake is kept:\n${_records}")
  endif()
  message(STATUS "The record of an older CMake: as expected")
endif()

# ---- Debugging ----------------------------------------------------------------

configure_ok("Debug" "${_build}" -DCMAKE_BUILD_TYPE=Debug)
expect("CMAKE_BUILD_TYPE=Debug" "DEBUGGING EQUAL 1")
configure_ok("Release after Debug" "${_build}" -DCMAKE_BUILD_TYPE=Release)
expect("CMAKE_BUILD_TYPE=Release after Debug" "DEBUGGING EQUAL 0")
# The name of the build type in any case, as CMake reads it to choose the flags
# of the build type (GAOL v5: debug had the flags of Debug, without
# GAOL_DEBUGGING)
configure_ok("debug" "${_build}" -DCMAKE_BUILD_TYPE=debug)
expect("CMAKE_BUILD_TYPE=debug" "DEBUGGING EQUAL 1")
# Nothing but the build type and -DGAOL_DEBUG=ON sets GAOL_DEBUGGING
configure_ok("-DGAOL_DEBUGGING=ON" "${_build}" -DGAOL_DEBUGGING=ON)
expect("-DGAOL_DEBUGGING=ON is overwritten" "DEBUGGING EQUAL 0")
configure_ok("-DGAOL_DEBUG=ON" "${_build}" -DGAOL_DEBUG=ON)
expect("-DGAOL_DEBUG=ON" "DEBUGGING EQUAL 1")
message(STATUS "GAOL_DEBUGGING follows the Debug build type: as expected")

# ---- The fused multiply-add instructions and the 128-bit integer -------------

configure_ok("-DGAOL_FMA=OFF" "${_build}" -DGAOL_FMA=OFF)
if(NOT output MATCHES "Fused multiply-add flags: \n")
  message(FATAL_ERROR "-DGAOL_FMA=OFF, and the configuration takes a flag of the fused multiply-add instructions:\n${output}")
endif()
configure_ok("-DGAOL_U128_EMULATION=ON" "${_build}" -DGAOL_U128_EMULATION=ON)
if(NOT output MATCHES "128-bit integer: the two halves")
  message(FATAL_ERROR "-DGAOL_U128_EMULATION=ON, and the configuration does not take the two halves:\n${output}")
endif()
message(STATUS "-DGAOL_FMA=OFF and -DGAOL_U128_EMULATION=ON: as expected")
# fma() computed by gaol_fma(): said by the configuration where it is asked for,
# with or without the instructions, and by no other (GAOL v5)
configure_ok("-DGAOL_FMA_SOFTWARE=ON" "${_build}" -DGAOL_FMA_SOFTWARE=ON)
if(NOT output MATCHES "fma\\(\\): gaol_fma_upward\\(\\) and gaol_fma\\(\\) of gaol/math/gaol_fma.h")
  message(FATAL_ERROR "-DGAOL_FMA_SOFTWARE=ON, and the configuration does not say that gaol_fma() computes fma():\n${output}")
endif()
configure_ok("-DGAOL_FMA=OFF -DGAOL_FMA_SOFTWARE=ON" "${_build}" -DGAOL_FMA=OFF -DGAOL_FMA_SOFTWARE=ON)
if(NOT output MATCHES "Fused multiply-add flags: \n")
  message(FATAL_ERROR "-DGAOL_FMA=OFF -DGAOL_FMA_SOFTWARE=ON, and the configuration takes a flag of the fused multiply-add instructions:\n${output}")
endif()
configure_ok("without -DGAOL_FMA_SOFTWARE" "${_build}")
if(output MATCHES "gaol_fma\\(\\) of gaol/math/gaol_fma.h, computed with integers")
  message(FATAL_ERROR "No -DGAOL_FMA_SOFTWARE, and the configuration says that gaol_fma() computes fma():\n${output}")
endif()
message(STATUS "-DGAOL_FMA_SOFTWARE=ON: as expected")

# ---- The settings of the developers -------------------------------------------

configure_ok("-DGAOL_EXCEPTIONS_ENABLED=OFF" "${_build}" -DGAOL_EXCEPTIONS_ENABLED=OFF -DGAOL_VERBOSE_MODE=ON)
expect("-DGAOL_EXCEPTIONS_ENABLED=OFF, -DGAOL_VERBOSE_MODE=ON" "EXCEPTIONS_ENABLED EQUAL 0 AND VERBOSE_MODE EQUAL 1")
configure_ok("the defaults again" "${_build}")
expect("the settings of the developers, taken out of the cache" "EXCEPTIONS_ENABLED EQUAL 1 AND VERBOSE_MODE EQUAL 0 AND DEBUGGING EQUAL 0")
message(STATUS "GAOL_EXCEPTIONS_ENABLED=OFF and GAOL_VERBOSE_MODE=ON: as expected")

# ---- The C compiler takes the flags too ----------------------------------------

# CORE-MATH, in C, is compiled with the flags of the fused multiply-add
# instructions: a C compiler that refuses the first of them (-mfma on x86,
# -mfpu=neon-vfpv4 on 32-bit ARM), with a C++ compiler that takes them, leaves
# them out (CMake checked the C++ compiler alone, where configure and meson
# check both). Where the compiler has flags, whether the machine runs the
# instructions or not, and a script of sh can be the C compiler
if(UNIX AND _compiler_fma_flags)
  set(_fma_flags "${_compiler_fma_flags}")
  string(REGEX MATCH "^[^ ]+" _first_flag "${_fma_flags}")
  set(_c_compiler "${GAOL_C_COMPILER}")
  set(_wrapper "${GAOL_WORK_DIR}/cc-without-fma-flag")
  file(WRITE "${_wrapper}"
    "#!/bin/sh\n"
    "# A C compiler that does not know ${_first_flag}\n"
    "for argument in \"$@\"; do\n"
    "  case \"$argument\" in ${_first_flag}*) echo \"cc: error: unrecognized command-line option '$argument'\" >&2; exit 1 ;; esac\n"
    "done\n"
    "exec ${_c_compiler} \"$@\"\n")
  execute_process(COMMAND chmod +x "${_wrapper}" RESULT_VARIABLE _chmod)
  if(NOT _chmod EQUAL 0)
    message(FATAL_ERROR "chmod +x ${_wrapper} failed (${_chmod})")
  endif()
  set(GAOL_C_COMPILER "${_wrapper}")
  configure_ok("a C compiler that refuses ${_first_flag}" "${GAOL_WORK_DIR}/c-without-fma-flag")
  set(GAOL_C_COMPILER "${_c_compiler}")
  string(FIND "${output}" "Fused multiply-add instructions left out: the C compiler does not take ${_fma_flags}" _left_out)
  if(_left_out EQUAL -1 OR NOT output MATCHES "Fused multiply-add flags: \n")
    message(FATAL_ERROR "the C compiler refuses ${_first_flag}, and the configuration takes the flags of the fused multiply-add instructions:\n${output}")
  endif()
  message(STATUS "A C compiler that refuses ${_first_flag}: as expected")
else()
  message(STATUS "A C compiler that refuses the flag of the fused multiply-add instructions: not made, the compiler has none")
endif()

# ---- A cross-compilation --------------------------------------------------------

# CMAKE_SYSTEM_NAME given makes CMake cross-compile, here for the machine's own
# system, so that the program that checks the machine cannot be run
set(_cross "${GAOL_WORK_DIR}/cross")
set(_cross_args -DCMAKE_SYSTEM_NAME=${CMAKE_HOST_SYSTEM_NAME} -DGAOL_PRESERVE_ROUNDING=ON)
configure_ok("a cross-compilation" "${_cross}" ${_cross_args})
if(NOT output MATCHES "Fused multiply-add flags: \n")
  message(FATAL_ERROR "a cross-compilation takes the fused multiply-add instructions on the word of the compiler:\n${output}")
endif()
expect("a cross-compilation leaves the AVX-512 path out" "AVX512_ARITHMETIC EQUAL 0")
set(_cross_prefer ${PREFER_AVX512})
# ... unless the machine running GAOL is said to run it
file(REMOVE_RECURSE "${_cross}")
configure_ok("a cross-compilation for a machine that runs them" "${_cross}" ${_cross_args}
  -DGAOL_MACHINE_RUNS_FMA=1 -DGAOL_MACHINE_RUNS_AVX512=1)
expect("-DGAOL_MACHINE_RUNS_AVX512=1 in a cross-compilation" "PREFER_AVX512 EQUAL ${_cross_prefer} AND AVX512_ARITHMETIC EQUAL ${_cross_prefer}")
# ... and -DGAOL_MACHINE_RUNS_FMA=1 has it take the flags the compiler takes, which
# a native configuration took where the machine runs them
string(FIND "${output}" "Fused multiply-add flags: ${_compiler_fma_flags}\n" _fma_found)
if(_fma_found EQUAL -1)
  message(FATAL_ERROR "-DGAOL_MACHINE_RUNS_FMA=1 in a cross-compilation does not give the flags of the compiler, \"${_compiler_fma_flags}\":\n${output}")
endif()
message(STATUS "A cross-compilation: as expected")

# ---- A machine that does not run the fused multiply-add instructions ----------

# The check that runs a program compiled with the flags says it fails, as on a
# processor older than Haswell and Piledriver: the configuration leaves the
# instructions out and says the flags it leaves out, which the cross-compilation
# above takes. Made on any machine, not only on one that lacks the instructions
if(_compiler_fma_flags)
  configure_ok("a machine that does not run the fused multiply-add instructions" "${GAOL_WORK_DIR}/no-fma"
    -DGAOL_MACHINE_RUNS_FMA=0)
  string(FIND "${output}" "Fused multiply-add instructions left out: this machine does not run a program compiled with ${_compiler_fma_flags}\n" _left_out)
  if(_left_out EQUAL -1 OR NOT output MATCHES "Fused multiply-add flags: \n")
    message(FATAL_ERROR "a machine that does not run a program compiled with ${_compiler_fma_flags}, and the configuration takes the flags of the fused multiply-add instructions, or does not say which it leaves out:\n${output}")
  endif()
  message(STATUS "A machine that does not run the fused multiply-add instructions: as expected")
else()
  message(STATUS "A machine that does not run the fused multiply-add instructions: not made, the compiler has no flag for them")
endif()

# ---- -DGAOL_FMA=OFF and a compiler that gives the instructions by default ------

# -mfma in CMAKE_CXX_FLAGS stands for a default target that has them
# (x86-64-v3, the GCC of the runner ubuntu-26.04 of GitHub): the flags are left
# out, the instructions are not, and a warning says so. Where the compiler
# takes -mfma (x86), in a directory of its own, which keeps CMAKE_CXX_FLAGS
if(_compiler_fma_flags MATCHES "-mfma")
  configure_ok("-DGAOL_FMA=OFF, -mfma in CMAKE_CXX_FLAGS" "${GAOL_WORK_DIR}/fma-by-default"
    -DGAOL_FMA=OFF "-DCMAKE_CXX_FLAGS=-mfma")
  if(NOT output MATCHES "the compiler gives the fused multiply-add instructions")
    message(FATAL_ERROR "-DGAOL_FMA=OFF, with a compiler that gives the fused multiply-add instructions without a flag, and no warning says that the library keeps them:\n${output}")
  endif()
  # Without the flag, the warning follows what the compiler gives by default,
  # which its preprocessor says (__FMA__): the GCC of the runner ubuntu-26.04
  # does, the compilers of the other runners do not
  separate_arguments(_cxx_command UNIX_COMMAND "${GAOL_CXX_COMPILER}")
  execute_process(COMMAND ${_cxx_command} -dM -E -x c++ /dev/null
    OUTPUT_VARIABLE _cxx_macros ERROR_QUIET)
  set(_fma_by_default OFF)
  if(_cxx_macros MATCHES "#define __FMA__ 1")
    set(_fma_by_default ON)
  endif()
  configure_ok("-DGAOL_FMA=OFF without -mfma" "${GAOL_WORK_DIR}/fma-off" -DGAOL_FMA=OFF)
  set(_warned OFF)
  if(output MATCHES "the compiler gives the fused multiply-add instructions")
    set(_warned ON)
  endif()
  if(NOT _warned STREQUAL _fma_by_default)
    message(FATAL_ERROR "-DGAOL_FMA=OFF without -mfma: the warning that the library keeps the fused multiply-add instructions (${_warned}) does not follow __FMA__, which the compiler defines without a flag (${_fma_by_default}):\n${output}")
  endif()
  message(STATUS "-DGAOL_FMA=OFF and the instructions of the default target: as expected")
else()
  message(STATUS "-DGAOL_FMA=OFF and the instructions of the default target: not made, the compiler has no -mfma")
endif()

# ---- The flags of the user that fail the checks of interval arithmetic --------

# With GCC, which warns of an option for another language ("command-line
# option ... is valid for C/ObjC but not for C++"), a warning the checks of
# CMake count as a refusal of the flag checked: the configuration stops and
# says why, in a directory of its own each. The checks of CMake 3.14 do not
# count it (their pattern reads "command line option", which GCC no longer
# writes) and pass: GAOL is built with every flag then, which the cache shows
# (the checks named after <expected>). Clang takes these options in both
# languages, and is not checked
function(configure_refused title build flags_variable flag expected)
  configure_gaol("${build}" "-D${flags_variable}=${flag}")
  set(output "${output}" PARENT_SCOPE)
  set(kept OFF PARENT_SCOPE)
  if(NOT output MATCHES "The C(XX)? compiler identification is GNU")
    set(gnu OFF PARENT_SCOPE)
    return()
  endif()
  set(gnu ON PARENT_SCOPE)
  if(status EQUAL 0)
    foreach(_check ${ARGN})
      cache_value("${build}" ${_check} _value ON)
      if(NOT _value STREQUAL "1")
        message(FATAL_ERROR "${title}: CMake configured GAOL without the flag that ${_check} checks, rather than stop and say that a flag of ${flags_variable} fails the checks:\n${output}")
      endif()
    endforeach()
    set(kept ON PARENT_SCOPE)
    return()
  endif()
  # CMake breaks the lines of the message where it likes
  string(REGEX REPLACE "[ \t\r\n]+" " " _flat "${output}")
  if(NOT _flat MATCHES "${expected}")
    message(FATAL_ERROR "${title}: expected the configuration to stop and say that a flag of ${flags_variable} fails the checks (status ${status}):\n${output}")
  endif()
endfunction()
configure_refused("-Wstrict-prototypes in CMAKE_CXX_FLAGS" "${GAOL_WORK_DIR}/refused-cxx-flags"
  CMAKE_CXX_FLAGS -Wstrict-prototypes "C\\+\\+ compiler .*which every GCC and Clang take"
  GAOL_COMPILER_SUPPORTS_FROUNDING_MATH GAOL_COMPILER_SUPPORTS_FNO_FAST_MATH GAOL_COMPILER_SUPPORTS_FFP_CONTRACT_OFF)
set(_kept_cxx ${kept})
if(gnu)
  configure_refused("-Wnon-virtual-dtor in CMAKE_C_FLAGS" "${GAOL_WORK_DIR}/refused-c-flags"
    CMAKE_C_FLAGS -Wnon-virtual-dtor "C compiler .*which every GCC and Clang take"
    GAOL_C_COMPILER_SUPPORTS_FROUNDING_MATH)
  if(_kept_cxx OR kept)
    message(STATUS "The flags of the user that fail the checks of interval arithmetic: as expected (the checks of this CMake do not count the warning, and GAOL keeps the flags)")
  else()
    message(STATUS "The flags of the user that fail the checks of interval arithmetic: as expected")
  endif()
else()
  message(STATUS "The flags of the user that fail the checks of interval arithmetic: not made, the compiler is not GCC")
endif()

# ---- Position-independent code ------------------------------------------------

# GAOL's sources and those of CORE-MATH are position-independent code as
# CMAKE_POSITION_INDEPENDENT_CODE says (ON where it is not given), and always
# in a shared library (GAOL v5: CORE-MATH was position-independent whatever the
# setting). Read in compile_commands.json, which the generators of Makefiles
# and of Ninja write, from the flag CMake gives (-fPIC with GCC and Clang):
# where the default gives none to the library (Cygwin), or with another
# generator, not made. In the directory of the configurations above, whose
# checks it reuses, each configuration giving both settings
# pic_flags(build): has_pic_gaol and has_pic_core_math set in the caller, ON or
# OFF, from the commands of gaol/gaol_interval.cpp and of the sin.c of CORE-MATH
function(pic_flags build)
  file(STRINGS "${build}/compile_commands.json" _gaol REGEX "\"command\":.*/gaol/gaol_interval\\.cpp\"")
  file(STRINGS "${build}/compile_commands.json" _core_math REGEX "\"command\":.*/binary64/sin/sin\\.c\"")
  if(_gaol STREQUAL "" OR _core_math STREQUAL "")
    message(FATAL_ERROR "${build}/compile_commands.json has no command for gaol/gaol_interval.cpp or for the sin.c of CORE-MATH")
  endif()
  foreach(_name gaol core_math)
    if(_${_name} MATCHES " -fPIC ")
      set(has_pic_${_name} ON PARENT_SCOPE)
    else()
      set(has_pic_${_name} OFF PARENT_SCOPE)
    endif()
  endforeach()
endfunction()
set(_pic_build "${_build}")
configure_ok("the default of the position-independent code" "${_pic_build}"
  -DCMAKE_EXPORT_COMPILE_COMMANDS=ON -UCMAKE_POSITION_INDEPENDENT_CODE -DBUILD_SHARED_LIBS=OFF)
if(NOT EXISTS "${_pic_build}/compile_commands.json")
  message(STATUS "Position-independent code: not made, the generator ${GAOL_GENERATOR} writes no compile_commands.json")
else()
  pic_flags("${_pic_build}")
  if(NOT has_pic_gaol)
    message(STATUS "Position-independent code: not made, CMake gives no -fPIC to the library here")
  else()
    if(NOT has_pic_core_math)
      message(FATAL_ERROR "the default: GAOL is position-independent code, and the sources of CORE-MATH are not")
    endif()
    configure_ok("CMAKE_POSITION_INDEPENDENT_CODE=OFF" "${_pic_build}"
      -DCMAKE_POSITION_INDEPENDENT_CODE=OFF -DBUILD_SHARED_LIBS=OFF)
    pic_flags("${_pic_build}")
    if(has_pic_gaol OR has_pic_core_math)
      message(FATAL_ERROR "CMAKE_POSITION_INDEPENDENT_CODE=OFF: GAOL (${has_pic_gaol}) or the sources of CORE-MATH (${has_pic_core_math}) still compiled with -fPIC")
    endif()
    configure_ok("CMAKE_POSITION_INDEPENDENT_CODE=OFF, BUILD_SHARED_LIBS=ON" "${_pic_build}"
      -DCMAKE_POSITION_INDEPENDENT_CODE=OFF -DBUILD_SHARED_LIBS=ON)
    pic_flags("${_pic_build}")
    if(NOT has_pic_gaol OR NOT has_pic_core_math)
      message(FATAL_ERROR "CMAKE_POSITION_INDEPENDENT_CODE=OFF and a shared library: GAOL (${has_pic_gaol}) or the sources of CORE-MATH (${has_pic_core_math}) compiled without -fPIC, which the shared library needs")
    endif()
    message(STATUS "Position-independent code: as expected")
  endif()
endif()

# ---- The target coverage without Python 3 --------------------------------------

# GAOL_COVERAGE stops the configuration where Python 3, which writes the page of
# conclusions of coverage/ at the end of the target, is missing, as configure
# does (GAOL v5: the target failed at its end), here where
# CMAKE_DISABLE_FIND_PACKAGE_Python3 has find_package() find none (a
# Python3_EXECUTABLE that does not exist would not do: CMake before 3.16 then
# takes the python3 of the PATH). In the directory of the configurations above;
# with GCC and Clang, which GAOL_COVERAGE needs
configure_gaol("${_build}" -DGAOL_COVERAGE=ON -DCMAKE_DISABLE_FIND_PACKAGE_Python3=ON)
if(output MATCHES "GAOL_COVERAGE needs GCC or Clang")
  message(STATUS "The target coverage without Python 3: not made, the compiler is not GCC nor Clang")
elseif(status EQUAL 0 OR NOT output MATCHES "GAOL_COVERAGE is ON but Python 3 was not found")
  message(FATAL_ERROR "GAOL_COVERAGE=ON without Python 3: expected the configuration to stop and say that Python 3 was not found (status ${status}):\n${output}")
else()
  message(STATUS "The target coverage without Python 3: as expected")
endif()

file(REMOVE_RECURSE "${GAOL_WORK_DIR}")
