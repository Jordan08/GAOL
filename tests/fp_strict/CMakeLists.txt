# ==================================================================
#  The floating-point models of Visual C++ and clang-cl (GAOL v5)
# ==================================================================
#
# Compiles a file including the headers of an installed GAOL with Visual C++,
# or with clang-cl from Clang 16, which defines the same macros of the
# floating-point model: it has to compile with /fp:strict, with /fp:precise and
# without any /fp option, the default of both, as the code using GAOL is given
# none with GAOL_PRESERVE_ROUNDING (gaol::gaol gives /fp:strict without it, for
# the doubles of the program), and gaol/gaol_config.h has to refuse it with
# /fp:fast. A file including
# gaol/math/gaol_double_op.h, a header of the sources of GAOL, has to compile with
# /fp:strict, and to be refused with the three others: GAOL itself is compiled
# with /fp:strict (GAOL v5: gaol/gaol_config.h refused the code using GAOL
# without it).
# Configuring is the check, which fails otherwise:
#
#   cmake -S tests/fp_strict -B build-fp-strict -DCMAKE_PREFIX_PATH=<prefix of GAOL>
#
# Copyright (c) 2026 ENSTA, France
#
# By: Jordan NININ (created 2026-09-20)
#
# GAOL is a software distributed WITHOUT ANY WARRANTY. Read the associated
# COPYING.LIB file for information.

cmake_minimum_required(VERSION 3.14)
project(gaol_fp_strict CXX)

# MSVC is true for clang-cl too, whose model gaol/gaol_config.h checks from
# Clang 16, the first to define _M_FP_STRICT (GAOL v5)
set(_clang_cl FALSE)
if(MSVC AND CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
  set(_clang_cl TRUE)
endif()
if(NOT (CMAKE_CXX_COMPILER_ID STREQUAL "MSVC"
        OR (_clang_cl AND CMAKE_CXX_COMPILER_VERSION VERSION_GREATER_EQUAL 16)))
  message(STATUS "Neither Visual C++ nor clang-cl from Clang 16: nothing to check")
  return()
endif()

find_package(gaol REQUIRED)
get_target_property(_gaol_include gaol::gaol INTERFACE_INCLUDE_DIRECTORIES)

set(_source_headers "${CMAKE_CURRENT_BINARY_DIR}/uses_gaol.cpp")
file(WRITE "${_source_headers}" "#include <gaol/gaol>\nint main() { gaol::interval x(0.1); return x.is_empty() ? 1 : 0; }\n")
# A header of the sources, found after the installed ones
set(_source_library "${CMAKE_CURRENT_BINARY_DIR}/is_gaol.cpp")
file(WRITE "${_source_library}" "#include \"gaol/math/gaol_double_op.h\"\nint main() { return 0; }\n")
set(_include_headers "${_gaol_include}")
set(_include_library "${_gaol_include};${CMAKE_CURRENT_SOURCE_DIR}/../..")

# Compiled, not linked. try_compile() takes the flags from CMAKE_CXX_FLAGS of
# this project, not from a CMAKE_CXX_FLAGS given in CMAKE_FLAGS.
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)
set(_cxx_flags "${CMAKE_CXX_FLAGS}")
# clang-cl for 32-bit x86 computes doubles in SSE2 with -msse2 only, which
# gaol::gaol gives it: without it, gaol/gaol_config.h refuses the x87 unit
set(_arch "")
if(_clang_cl AND CMAKE_SIZEOF_VOID_P EQUAL 4 AND CMAKE_CXX_COMPILER_ARCHITECTURE_ID MATCHES "^[Xx]86$")
  set(_arch "-msse2")
endif()
# A GAOL built for a 32-bit x86 processor without SSE2 computes its doubles on
# the x87 unit, and gaol::gaol gives /arch:IA32 (GAOL v5): without it,
# gaol/gaol_config.h refuses the code that computes with SSE2
get_target_property(_gaol_options gaol::gaol INTERFACE_COMPILE_OPTIONS)
if(_gaol_options AND "/arch:IA32" IN_LIST _gaol_options)
  set(_arch "/arch:IA32")
endif()
foreach(kind headers library)
  foreach(model strict precise default fast)
    if(model STREQUAL "default")
      set(_fp "")
    else()
      set(_fp "/fp:${model}")
    endif()
    set(CMAKE_CXX_FLAGS "${_cxx_flags} ${_arch} ${_fp}")
    try_compile(_compiled_${kind}_${model} "${CMAKE_CURRENT_BINARY_DIR}/${kind}_${model}" SOURCES "${_source_${kind}}"
      CMAKE_FLAGS "-DINCLUDE_DIRECTORIES=${_include_${kind}}"
      OUTPUT_VARIABLE _output_${kind}_${model})
  endforeach()
endforeach()
set(CMAKE_CXX_FLAGS "${_cxx_flags}")

foreach(model strict precise default)
  if(NOT _compiled_headers_${model})
    message(FATAL_ERROR "GAOL's headers do not compile with the ${model} floating-point model:\n${_output_headers_${model}}")
  endif()
endforeach()
if(NOT _compiled_library_strict)
  message(FATAL_ERROR "A header of GAOL's sources does not compile with /fp:strict:\n${_output_library_strict}")
endif()
# Refused, and for the reason given: /fp:fast by the headers, what is not
# /fp:strict by the sources
foreach(refusal "headers;fast;with /fp:fast" "library;fast;with /fp:fast"
        "library;precise;without /fp:strict" "library;default;without /fp:strict")
  list(GET refusal 0 kind)
  list(GET refusal 1 model)
  list(GET refusal 2 text)
  if(_compiled_${kind}_${model})
    message(FATAL_ERROR "The ${kind} of GAOL compile with the ${model} floating-point model, which is refused")
  endif()
  if(NOT _output_${kind}_${model} MATCHES "${text}")
    message(FATAL_ERROR "The ${kind} of GAOL do not compile with the ${model} floating-point model, but not for the reason they give:\n${_output_${kind}_${model}}")
  endif()
endforeach()
message(STATUS "GAOL's headers compile with /fp:strict, /fp:precise and without /fp option, /fp:fast is refused, and a header of GAOL's sources compiles with /fp:strict alone")
