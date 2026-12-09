# ==================================================================
#  The tests of GAOL built with a GAOL brought in by FetchContent
# ==================================================================
#
# Builds the tests of the parent directory as a project building GAOL for
# itself with FetchContent would: GAOL, holding the sources of CORE-MATH, is then
# targets of this project, built with it, and installed with it by
# cmake --install, CMake package included:
#
#   cmake -S tests/fetch_content -B build-fetch-content -DFETCHCONTENT_SOURCE_DIR_GAOL=<sources of GAOL> -DCMAKE_INSTALL_PREFIX=<prefix>
#   cmake --build build-fetch-content
#   (cd build-fetch-content && ctest)
#   cmake --install build-fetch-content
#
# tests/find_package then builds the tests with the GAOL installed so. Without
# FETCHCONTENT_SOURCE_DIR_GAOL, GAOL is cloned from the master branch of the
# fork, as a project using it would do.
#
# Copyright (c) 2026 ENSTA, France
#
# By: Jordan NININ (created 2026-09-20)
#
# GAOL is a software distributed WITHOUT ANY WARRANTY. Read the associated
# COPYING.LIB file for information.

cmake_minimum_required(VERSION 3.14)

project(gaol_tests_fetch_content CXX)

include(FetchContent)
FetchContent_Declare(gaol
  GIT_REPOSITORY https://github.com/Jordan08/GAOL.git
  GIT_TAG master
  GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(gaol)

foreach(target gaol::gaol)
  if(NOT TARGET ${target})
    message(FATAL_ERROR "FetchContent did not provide ${target}")
  endif()
endforeach()

# What gaol::gaol gives the code using GAOL: its include directory and the
# library, -fno-fast-math with GCC and Clang, which it has to give (GAOL v5:
# after the options of the project, it turns off their fast-math options),
# -frounding-math or /fp:strict without GAOL_PRESERVE_ROUNDING (below), and
# no other flag of compilation, definition or option of link (GAOL v5), but on
# a 32-bit x86 processor, where doubles have to be computed with SSE2 and, on
# Windows, the memory of the SSE2 intervals to be aligned. The coverage builds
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
# Whether GAOL is built so: the option of the GAOL brought in
set(_gaol_preserve_rounding OFF)
if(GAOL_PRESERVE_ROUNDING)
  set(_gaol_preserve_rounding ON)
endif()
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
  list(FILTER _gaol_given EXCLUDE REGEX "^(-msse2|-mfpmath=sse|.*-faligned-new=8.*)$")
endif()
if(_gaol_given)
  message(FATAL_ERROR "gaol::gaol gives the code using GAOL more than its headers and its library: ${_gaol_given}")
endif()

# A shared library linking GAOL, as Python bindings do: this project does not
# set CMAKE_POSITION_INDEPENDENT_CODE, and GAOL, a static library holding the
# sources of CORE-MATH, has to be position-independent code for it to link
file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/gaol_shared.cpp" [=[
#include <gaol/gaol.h>
#if defined(_WIN32)
__declspec(dllexport)
#endif
double gaol_shared_sin_upper(double x)
{
  return gaol::sin(gaol::interval(x)).right();
}
]=])
add_library(gaol_test_shared SHARED "${CMAKE_CURRENT_BINARY_DIR}/gaol_shared.cpp")
target_link_libraries(gaol_test_shared PRIVATE gaol::gaol)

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
