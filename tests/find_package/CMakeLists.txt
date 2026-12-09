# ==================================================================
#  The tests of GAOL built with an installed GAOL (GAOL v5)
# ==================================================================
#
# Builds the tests of the parent directory with the GAOL that find_package()
# finds, as a project using GAOL would, which checks that gaol::gaol carries
# what they need (the include directories), and that it gives them no flag but
# -fno-fast-math, with GCC and Clang, -frounding-math (/fp:strict with Visual
# C++ and clang-cl) for a GAOL built without GAOL_PRESERVE_ROUNDING, and those
# of 32-bit x86:
#
#   cmake -S tests/find_package -B build-find-package -DCMAKE_PREFIX_PATH=<prefix of GAOL>
#   cmake --build build-find-package
#   (cd build-find-package && ctest)
#
# Copyright (c) 2026 ENSTA, France
#
# By: Jordan NININ (created 2026-09-20)
#
# GAOL is a software distributed WITHOUT ANY WARRANTY. Read the associated
# COPYING.LIB file for information.

cmake_minimum_required(VERSION 3.14)

project(gaol_tests_find_package CXX)

find_package(gaol REQUIRED)
message(STATUS "GAOL found in ${gaol_DIR}")

# What gaol::gaol gives the code using GAOL: its include directory and the
# library, -fno-fast-math with GCC and Clang, which it has to give (GAOL v5:
# after the options of the project, it turns off their fast-math options),
# -frounding-math or /fp:strict without GAOL_PRESERVE_ROUNDING (below), and
# no other flag of compilation, definition or option of link (GAOL v5), but on
# a 32-bit x86 processor, where doubles have to be computed with SSE2 and, on
# Windows, the memory of the SSE2 intervals to be aligned, or on the x87 unit,
# for a processor without SSE2 (GAOL v5). The coverage builds
# (GAOL_COVERAGE, a setting of the developers) give --coverage too
set(_gaol_given "")
foreach(_property INTERFACE_COMPILE_OPTIONS INTERFACE_COMPILE_DEFINITIONS INTERFACE_LINK_OPTIONS INTERFACE_COMPILE_FEATURES)
  get_target_property(_value gaol::gaol ${_property})
  if(_value)
    list(APPEND _gaol_given ${_value})
  endif()
endforeach()
# An option given to the link as a library
get_target_property(_value gaol::gaol INTERFACE_LINK_LIBRARIES)
if(_value)
  list(FILTER _value INCLUDE REGEX "(^|[:<,])-")
  list(APPEND _gaol_given ${_value})
endif()
list(REMOVE_ITEM _gaol_given "--coverage" "-fprofile-update=atomic")
# -frounding-math with GCC and Clang, /fp:strict with Visual C++ and clang-cl,
# which gaol::gaol gives without GAOL_PRESERVE_ROUNDING, and only then: GAOL
# leaves the doubles of the program rounded upward from its initialization on
# (GAOL v5)
set(_gaol_rounding_flag "")
if(MSVC)
  set(_gaol_rounding_flag /fp:strict)
elseif(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
  set(_gaol_rounding_flag -frounding-math)
endif()
# Whether GAOL was built so, in the gaol_configuration.h it installed
set(_gaol_preserve_rounding OFF)
set(_gaol_configuration "")
get_target_property(_gaol_include gaol::gaol INTERFACE_INCLUDE_DIRECTORIES)
foreach(_dir ${_gaol_include})
  if(EXISTS "${_dir}/gaol/gaol_configuration.h")
    set(_gaol_configuration "${_dir}/gaol/gaol_configuration.h")
  endif()
endforeach()
if(NOT _gaol_configuration)
  message(FATAL_ERROR "No gaol/gaol_configuration.h in the include directories of gaol::gaol: ${_gaol_include}")
endif()
file(STRINGS "${_gaol_configuration}" _line REGEX "^#define GAOL_PRESERVE_ROUNDING 1")
if(_line)
  set(_gaol_preserve_rounding ON)
endif()
message(STATUS "GAOL built with GAOL_PRESERVE_ROUNDING: ${_gaol_preserve_rounding}")
if(_gaol_rounding_flag)
  if(_gaol_preserve_rounding AND _gaol_rounding_flag IN_LIST _gaol_given)
    message(FATAL_ERROR "gaol::gaol gives ${_gaol_rounding_flag} to the code using GAOL, built with GAOL_PRESERVE_ROUNDING")
  elseif(NOT _gaol_preserve_rounding AND NOT _gaol_rounding_flag IN_LIST _gaol_given)
    message(FATAL_ERROR "gaol::gaol does not give ${_gaol_rounding_flag} to the code using GAOL, built without GAOL_PRESERVE_ROUNDING")
  endif()
  list(REMOVE_ITEM _gaol_given "${_gaol_rounding_flag}")
endif()
if(NOT MSVC AND CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
  if(NOT "-fno-fast-math" IN_LIST _gaol_given)
    message(FATAL_ERROR "gaol::gaol does not give -fno-fast-math to the code using GAOL")
  endif()
  list(REMOVE_ITEM _gaol_given "-fno-fast-math")
endif()
if(CMAKE_SIZEOF_VOID_P EQUAL 4)
  list(FILTER _gaol_given EXCLUDE REGEX "^(-msse2|-mfpmath=sse|.*-faligned-new=8.*|-mfpmath=387|-ffloat-store|-fexcess-precision=fast|/arch:IA32)$")
endif()
if(_gaol_given)
  message(FATAL_ERROR "gaol::gaol gives the code using GAOL more than its headers and its library: ${_gaol_given}")
endif()

# make test (the target test, RUN_TESTS with Visual Studio) without a test is a
# success: --no-tests=error makes it an error, with CMake 3.17 and later (GAOL
# v5)
set(CMAKE_CTEST_ARGUMENTS --no-tests=error)
enable_testing()

# -Wno-psabi where the compiler takes it, as tests/CMakeLists.txt gives it
# (GAOL v5)
include(CheckCXXCompilerFlag)
check_cxx_compiler_flag(-Wno-psabi GAOL_COMPILER_TAKES_WNO_PSABI)

foreach(test arithmetic elementary rounding_direction numbers other_functions reverse)
  add_executable(gaol_test_${test} ../${test}.cpp)
  target_link_libraries(gaol_test_${test} PRIVATE gaol::gaol)
  set_target_properties(gaol_test_${test} PROPERTIES CXX_STANDARD 17 CXX_STANDARD_REQUIRED ON)
  if(GAOL_COMPILER_TAKES_WNO_PSABI)
    target_compile_options(gaol_test_${test} PRIVATE -Wno-psabi)
  endif()
  if(NOT MSVC)
    # gaol/math/gaol_fma.h, a header of the sources of GAOL that is not
    # installed, which tests/gaol_tests.h includes where GAOL_SOFT_FMA says that
    # gaol_fma() computes fma() (a mingw-w64 whose fma() is wrong, without the
    # instructions: GAOL v5): searched after the installed headers, which must
    # win, so that no header of the sources replaces one that was installed
    target_compile_options(gaol_test_${test} PRIVATE -idirafter ${CMAKE_CURRENT_SOURCE_DIR}/../..)
  endif()
  if(MSVC)
    # getenv() and sscanf(), which the tests use as the C standard has them
    target_compile_definitions(gaol_test_${test} PRIVATE _CRT_SECURE_NO_WARNINGS)
  endif()
  add_test(NAME ${test} COMMAND gaol_test_${test})
endforeach()
# The time limit tests/CMakeLists.txt gives numbers, which none of these had
# (GAOL v5): should the reading under a locale writing a decimal comma hang
# again, the job would wait for its own limit
set(GAOL_NUMBERS_TIMEOUT 300 CACHE STRING "Time limit of the test numbers, in seconds")
set_tests_properties(numbers PROPERTIES TIMEOUT ${GAOL_NUMBERS_TIMEOUT})
