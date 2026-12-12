# ==================================================================
#  The unit tests of GAOL (GAOL v5)
# ==================================================================
#
# Each test program of GAOL v5 compares the bounds GAOL computes with the
# exact results (see gaol_tests.h); the unit tests of GAOL 4, which were in
# check/ and ran with CppUnit, check the results of the operations on chosen
# intervals (see unit_tests.h); test_ibex_codac runs the cases of the unit tests
# of IBEX and of Codac on their intervals, against the exact results. They are
# compiled as any code using GAOL, which gaol::gaol gives no flag but
# -fno-fast-math, -frounding-math (/fp:strict) without GAOL_PRESERVE_ROUNDING
# and those of 32-bit x86 (GAOL v5: with the flags of interval arithmetic,
# which it carried), and in
# C++17 for the hexadecimal floating literals of the tests, such as 0x1p-1060:
# those of gaol_tests.h, which all but u128.cpp and interval_ieee_basic.cpp
# include, of the *_values.h, and of several of the programs. Four of them,
# which call the sources of the library and its headers that are not installed,
# are compiled as the library is (GAOL_TESTS_OF_THE_SOURCES below).
# WITH_TESTS builds them (CMakeLists.txt); make test and make check run them,
# with the label unit.
#
# They are compiled with -Wno-psabi where the compiler takes it (GAOL v5).
# GCC notes each argument whose passing changed in an older GCC: on 32-bit
# ARM, the iterators of std::vector that the tests and the members of
# std::vector pass by value (GCC 7.1), and the std::initializer_list that
# functions of the tests and the constructors of std::vector take (GCC 7.1);
# on 32-bit and 64-bit ARM and on POWER, std::pair<double, double> in C++17
# (GCC 10.1). That made about 110 notes in a build of the tests on armhf with
# GCC 14, about 300 with GCC 12, and 1 or 2 on arm64 and ppc64le, though the
# tests link with no code those older GCC compiled. The library itself shows
# none. configure.ac, tests/meson.build, tests/find_package,
# tests/fetch_content, tests/meson_subproject and .github/scripts/tests.sh
# give the same option to the tests they compile.
#
# Copyright (c) 2026 ENSTA, France
#
# By: Jordan NININ (created 2026-09-20)
#
# GAOL is a software distributed WITHOUT ANY WARRANTY. Read the associated
# COPYING.LIB file for information.

set(GAOL_TESTS
  # The arithmetic of gaol_ieee1788 on intervals of doubles written out, one
  # line CHECK(...) for each result: a test to read first (GAOL v5)
  interval_ieee_basic
  arithmetic
  elementary
  rounding_direction
  numbers
  other_functions
  # gaol_ieee1788 under using namespace gaol_ieee1788 alone, as a program
  # opens it: pow, pown, the names of the standard and intervalToExact()
  # (GAOL v5)
  ieee1788
  reverse
  # The 128-bit integer GAOL computes the accurate phases of CORE-MATH with
  # where the compiler has none, and the bounds CORE-MATH gives (GAOL v5)
  u128
  core_math
  # compoundm1, which CORE-MATH has not: its 128-bit balls, its bounds against
  # mpmath and its boxes (GAOL v5)
  compoundm1
  expressions
  # The results that doubles computed in extended precision, on the x87 unit,
  # round wrongly (GAOL v5)
  extended_precision
  # The operations computed in the initialization of static objects, before
  # the files of the static library GAOL are initialized, except with
  # MinGW-w64 (GAOL v5)
  static_initialization
  # GAOL's headers with GAOL_DEBUGGING, which the Debug builds define (GAOL v5)
  debugging
  # A program linked with -ffast-math, which links crtfastmath.o and the modes
  # flushing the subnormals to zero that it sets (GAOL v5): see below
  fast_math_link
  # The cases of the unit tests that IBEX and Codac run on their intervals,
  # checked against the exact results (GAOL v5)
  test_ibex_codac
  # The unit tests of GAOL 4 (check/), with the checks of unit_tests.h rather
  # than CppUnit (GAOL v5); arithmetic is arithmetic_operators, the name
  # arithmetic being taken
  arithmetic_operators
  assignment
  constants
  constructor
  float_functions
  generic_functions
  input_output
  interval_functions
  misc
  non_arithmetic
  relations
  reverse_mappings
  trigonometric
  # The exceptions of IEEE 1788-2015 and the InvalidOperand mode, each thread
  # having its own handler and mode: the only test that starts threads (GAOL
  # v5, see below)
  exceptions
)
# intervalf and interval2f: the intervals of floats, which only a developer of
# GAOL compiles, defining GAOL_FLOAT_INTERVALS in gaol/gaol_config.h. Their
# tests are built and run only then, interval2f where the build uses the SSE3
# instructions, as gaol/core/gaol_interval_core.cpp compiles it (not in a
# universal build of macOS, whose arm64 part, run here, would skip it);
# otherwise ctest neither runs them nor reports them skipped (GAOL v5: they were
# built everywhere, and skipped, exit status 77). configure and meson read the
# same line of gaol_config.h, and a change of the file configures again
file(STRINGS "${PROJECT_SOURCE_DIR}/gaol/gaol_config.h" _gaol_float_intervals
  REGEX "^[ \t]*#[ \t]*define[ \t]+GAOL_FLOAT_INTERVALS([ \t]|$)")
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS
  "${PROJECT_SOURCE_DIR}/gaol/gaol_config.h")
if(_gaol_float_intervals)
  list(APPEND GAOL_TESTS intervalf)
  if(GAOL_USING_SSE3_INSTRUCTIONS)
    list(APPEND GAOL_TESTS interval2f)
  endif()
endif()
# The rounding direction after the automatic cleanup of GAOL, read after the
# end of main() by a function registered in a constructor of priority 101,
# which ELF runs before GAOL initializes itself (GAOL v5): a static libgaol
# only, a shared one initializing itself before that constructor runs
# (BUILD_SHARED_LIBS)
# bad_snprintf: the bounds written with a snprintf() that writes wrong digits,
# which the link of the test gives, by -Wl,--wrap, to the calls of the static
# libgaol (GAOL v5): a shared libgaol is out of the reach of the linker, so
# that the test is built with a static one only, on Linux (see below)
get_target_property(_gaol_type gaol TYPE)
if(CMAKE_SYSTEM_NAME STREQUAL "Linux" AND _gaol_type STREQUAL "STATIC_LIBRARY")
  list(APPEND GAOL_TESTS automatic_cleanup bad_snprintf)
endif()

# -Wno-psabi (see above)
check_cxx_compiler_flag(-Wno-psabi GAOL_COMPILER_TAKES_WNO_PSABI)
set(GAOL_TESTS_OPTIONS)
if(GAOL_COMPILER_TAKES_WNO_PSABI)
  list(APPEND GAOL_TESTS_OPTIONS -Wno-psabi)
endif()

foreach(test ${GAOL_TESTS})
  add_executable(gaol_test_${test} ${test}.cpp gaol_tests.h)
  target_link_libraries(gaol_test_${test} PRIVATE gaol::gaol)
  set_target_properties(gaol_test_${test} PROPERTIES CXX_STANDARD 17 CXX_STANDARD_REQUIRED ON)
  target_compile_options(gaol_test_${test} PRIVATE ${GAOL_TESTS_OPTIONS})
  if(MSVC)
    # getenv() and sscanf(), which the tests use as the C standard has them
    target_compile_definitions(gaol_test_${test} PRIVATE _CRT_SECURE_NO_WARNINGS)
  endif()
  add_test(NAME ${test} COMMAND gaol_test_${test})
  set_tests_properties(${test} PROPERTIES LABELS unit SKIP_RETURN_CODE 77)
  list(APPEND GAOL_CHECK_TARGETS gaol_test_${test})
endforeach()
# u128_select, a program in C, as the sources of CORE-MATH are: the choice
# between two 128-bit integers, which the GCC 14.2, 15.3 and 16.2 for 32-bit
# x86 compile wrongly with the `_BitInt(128)` that gaol_u128.h gave it (GAOL v5). Not
# linked with GAOL: it only includes gaol/math/gaol_u128.h
add_executable(gaol_test_u128_select u128_select.c)
target_include_directories(gaol_test_u128_select PRIVATE "${PROJECT_SOURCE_DIR}")
add_test(NAME u128_select COMMAND gaol_test_u128_select)
set_tests_properties(u128_select PROPERTIES LABELS unit)
list(APPEND GAOL_CHECK_TARGETS gaol_test_u128_select)
# project_options: project_options.cpp compiled as the code of a project that
# gives -ffast-math, -ffinite-math-only, -fno-honor-nans or
# -fno-honor-infinities, each where the compiler takes it (the last two with
# Clang), as its own option, which CMake puts before the options of gaol::gaol:
# the -fno-fast-math of gaol::gaol turns it off (GAOL v5). Without it, the first
# two are refused by gaol/gaol_config.h and the last two give wrong results (see
# project_options.cpp). Not with Visual C++, which has none of these options
if(NOT MSVC AND CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
  foreach(option -ffast-math -ffinite-math-only -fno-honor-nans -fno-honor-infinities)
    string(REGEX REPLACE "^-f" "" name "${option}")
    string(MAKE_C_IDENTIFIER "${name}" name)
    string(TOUPPER "GAOL_COMPILER_TAKES_${name}" takes)
    check_cxx_compiler_flag(${option} ${takes})
    if(${takes})
      add_executable(gaol_test_project_options_${name} project_options.cpp gaol_tests.h)
      target_link_libraries(gaol_test_project_options_${name} PRIVATE gaol::gaol)
      set_target_properties(gaol_test_project_options_${name} PROPERTIES
        CXX_STANDARD 17 CXX_STANDARD_REQUIRED ON)
      target_compile_options(gaol_test_project_options_${name} PRIVATE
        ${GAOL_TESTS_OPTIONS} ${option})
      add_test(NAME project_options_${name} COMMAND gaol_test_project_options_${name})
      set_tests_properties(project_options_${name} PROPERTIES LABELS unit)
      list(APPEND GAOL_CHECK_TARGETS gaol_test_project_options_${name})
    endif()
  endforeach()
endif()
set(GAOL_CHECK_TARGETS ${GAOL_CHECK_TARGETS} PARENT_SCOPE)
# bad_snprintf: the calls to snprintf() and to __snprintf_chk(), which the
# fortified calls of the C library of GNU reach, go to the functions of the
# test, which write the digits after the 17th as zeros (see bad_snprintf.cpp)
if(TARGET gaol_test_bad_snprintf)
  target_link_options(gaol_test_bad_snprintf PRIVATE -Wl,--wrap=snprintf -Wl,--wrap=__snprintf_chk)
endif()
# fast_math_link: -ffast-math to its link only, with GCC and Clang, its source
# being compiled as any code using GAOL
if(NOT MSVC AND CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
  target_link_options(gaol_test_fast_math_link PRIVATE -ffast-math)
endif()
# The tests of the sources of the library: compoundm1, core_math and
# extended_precision, which compute with gaol/math/gaol_compoundm1.h and
# CORE-MATH themselves, in the four rounding directions, and misc, which reads
# the macros that the flags of the library decide (GAOL_RND_MXCSR_ONLY), are
# compiled with those flags, as the sources of gaol/ are. gaol::gaol gives the
# others -fno-fast-math, and -frounding-math (/fp:strict) without
# GAOL_PRESERVE_ROUNDING, alone (GAOL v5)
set(GAOL_TESTS_OF_THE_SOURCES compoundm1 core_math extended_precision misc)
foreach(test ${GAOL_TESTS_OF_THE_SOURCES})
  target_compile_options(gaol_test_${test} PRIVATE ${GAOL_INTERVAL_FLAGS} ${GAOL_FMA_FLAGS})
  if(GAOL_U128_EMULATION)
    # The two halves of gaol/math/gaol_u128.h, as in the library
    target_compile_definitions(gaol_test_${test} PRIVATE GAOL_U128_FORCE_EMULATION=1)
  endif()
endforeach()
# The library has the fused multiply-add instructions, which rounding_direction,
# compiled without their flag, cannot tell by itself (GAOL v5)
if(GAOL_FMA_FLAGS)
  target_compile_definitions(gaol_test_rounding_direction PRIVATE GAOL_TESTS_LIBRARY_FMA=1)
endif()

# Under a locale writing a decimal comma, the reading of a number never
# returned (GAOL v5): numbers, which reads numbers under such a locale, fails
# after 5 minutes should it hang again, ctest giving a test no time limit of
# its own (the project does not include CTest). A slower build can give it
# more: numbers took 235 s of its 300 with GCC, ASan and UBSan in Debug on
# macOS x86_64, whose job gives it 900, and 600 with LLVM Clang on macOS arm64
# (.github/workflows/macos.yml)
set(GAOL_NUMBERS_TIMEOUT 300 CACHE STRING "Time limit of the test numbers, in seconds")
set_tests_properties(numbers PROPERTIES TIMEOUT ${GAOL_NUMBERS_TIMEOUT})

# The reading of VERSION.txt by CMakeLists.txt, in cmake/gaol_version.cmake,
# which has to ignore a UTF-8 byte order mark and the line ends of Windows
# (GAOL v5). A script of CMake, run by CMake: neither configure nor meson, which
# have their own reading, has this test; .github/scripts/version-file.sh checks
# theirs
add_test(NAME version_file
  COMMAND "${CMAKE_COMMAND}" "-DGAOL_SOURCE_DIR=${PROJECT_SOURCE_DIR}"
          "-DWORK_DIR=${CMAKE_CURRENT_BINARY_DIR}/version_file"
          -P "${CMAKE_CURRENT_SOURCE_DIR}/version_file.cmake")
set_tests_properties(version_file PROPERTIES LABELS unit)
# A compile test (GAOL v5): the object of the target gaol_<name>, compiled from
# source, left out of the build of GAOL and made by the test (cmake --build),
# so that it gets the compiler and the flags of the platform as the files of
# GAOL do. Without a message, the compilation has to succeed. With one, it has
# to fail, and the test passes if the output of the build holds the message: a
# build fails for many reasons, so its exit status is not looked at. The target
# then compiles a copy of source in the build tree, which compile_error.cmake
# copies again and touches before the build: an object whose compilation
# succeeded once stayed up to date, and failed the test, once the header or
# the source was restored with its former modification time (cp -p). The
# definitions and the include directories gaol::gaol carries are written out
# (those of the project GAOL, should another include it): gaol::gaol is not
# linked, so that the test does not wait for the library, which it would build
# first; the caller adds the flags.
function(gaol_compile_test name source message)
  if(message)
    configure_file(${source} ${name}.cpp COPYONLY)
    add_library(gaol_${name} OBJECT "${CMAKE_CURRENT_BINARY_DIR}/${name}.cpp")
    add_test(NAME ${name}
      COMMAND "${CMAKE_COMMAND}" "-DORIGINAL=${CMAKE_CURRENT_SOURCE_DIR}/${source}"
              "-DSOURCE=${CMAKE_CURRENT_BINARY_DIR}/${name}.cpp"
              "-DBUILD_DIR=${CMAKE_BINARY_DIR}" "-DCONFIG=$<CONFIG>" "-DTARGET=gaol_${name}"
              -P "${CMAKE_CURRENT_SOURCE_DIR}/compile_error.cmake")
    set_tests_properties(${name} PROPERTIES PASS_REGULAR_EXPRESSION "${message}")
  else()
    add_library(gaol_${name} OBJECT ${source})
    add_test(NAME ${name}
      COMMAND "${CMAKE_COMMAND}" --build "${CMAKE_BINARY_DIR}" --config $<CONFIG> --target gaol_${name})
  endif()
  set_target_properties(gaol_${name} PROPERTIES EXCLUDE_FROM_ALL TRUE)
  target_include_directories(gaol_${name} PRIVATE "${PROJECT_BINARY_DIR}" "${PROJECT_SOURCE_DIR}")
  target_compile_definitions(gaol_${name} PRIVATE $<TARGET_PROPERTY:gaol,INTERFACE_COMPILE_DEFINITIONS>)
  # One build at a time in the build directory, whatever ctest -j says: the
  # lock of every compile test
  set_tests_properties(${name} PROPERTIES LABELS unit RESOURCE_LOCK gaol_compile_tests)
endfunction()
# The options gaol/gaol_config.h refuses where GCC and Clang define a macro for
# them (GAOL v5): the tests refused_finite_math_only and refused_fast_math
# compile refused_options.cpp, a program using GAOL, with -ffinite-math-only
# and with -ffast-math, and the compilation has to fail with the message of the
# refusal; refused_positive compiles it with neither, and the compilation has
# to succeed. Each is a compile test (gaol_compile_test() above).
#
# Compiled with what the code using GAOL is given, GAOL_USER_FLAGS, and the
# option after them, whose -fno-fast-math would otherwise turn it off (GAOL v5:
# after all the flags of interval arithmetic).
# Not with Visual C++, which has neither option nor
# macro (see doc/three-builds.md). The autotools and meson builds run the same
# checks with tests/refused_options.sh.
function(gaol_refused_test name flag text)
  gaol_compile_test(${name} refused_options.cpp "${text}")
  target_compile_options(gaol_${name} PRIVATE ${GAOL_USER_FLAGS} ${GAOL_ALIGNED_NEW_FLAGS} ${flag})
endfunction()
if(NOT MSVC AND CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
  gaol_refused_test(refused_finite_math_only -ffinite-math-only
                    "GAOL cannot be compiled with -ffinite-math-only")
  gaol_refused_test(refused_fast_math -ffast-math
                    "GAOL cannot be compiled with -ffast-math")
  gaol_refused_test(refused_positive "" "")
endif()
# -fno-signed-zeros, -fno-trapping-math, -funsafe-math-optimizations and
# -freciprocal-math, which GCC shows by __NO_SIGNED_ZEROS__,
# __NO_TRAPPING_MATH__, __ASSOCIATIVE_MATH__ and __RECIPROCAL_MATH__ from GCC 12
# on, and GCC 9.4 and 11.4 and Clang by no macro (GAOL v5): a test for each
# option the compiler shows, which the configuration tells by compiling, with
# the option, a source that needs the macro
function(gaol_refused_shown_test name flag macro text)
  set(CMAKE_REQUIRED_FLAGS "${flag}")
  set(CMAKE_REQUIRED_QUIET ON)
  check_cxx_source_compiles("#ifndef ${macro}
#error the option is shown by no macro
#endif
int main() { return 0; }" GAOL_COMPILER_SHOWS_${macro})
  if(GAOL_COMPILER_SHOWS_${macro})
    gaol_refused_test(refused_${name} ${flag} "${text}")
  endif()
endfunction()
if(NOT MSVC AND CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
  gaol_refused_shown_test(no_signed_zeros -fno-signed-zeros __NO_SIGNED_ZEROS__
                          "GAOL cannot be compiled with -fno-signed-zeros")
  gaol_refused_shown_test(no_trapping_math -fno-trapping-math __NO_TRAPPING_MATH__
                          "GAOL cannot be compiled with -fno-trapping-math")
  gaol_refused_shown_test(unsafe_math -funsafe-math-optimizations __ASSOCIATIVE_MATH__
                          "GAOL cannot be compiled with -fassociative-math or -freciprocal-math")
  gaol_refused_shown_test(reciprocal_math -freciprocal-math __RECIPROCAL_MATH__
                          "GAOL cannot be compiled with -fassociative-math or -freciprocal-math")
endif()

# The SSE2 intervals on 32-bit Windows, which gaol/gaol_config.h refuses where
# the compiler is not told to ask for aligned memory (GAOL v5): the tests
# refused_aligned_new and refused_aligned_new_cxx17 compile
# refused_aligned_new.cpp, which includes that header alone, with -D_WIN32
# -U_WIN64 for the target and without -faligned-new=8 that the flags of
# gaol::gaol carry there, in C++11 and in C++17, and the compilation has to fail
# with the message of the refusal; refused_aligned_new_positive compiles it with
# the option, and the compilation has to succeed. Each is a compile test
# (gaol_compile_test() above). Where the intervals are the SSE2 ones and the
# system is not Windows, whose headers would not take -U_WIN64, with GCC or
# Clang; on 32-bit Windows itself the whole suite is the test, the SSE2
# intervals crashing without the option. The autotools and meson builds run the
# same checks with tests/refused_options.sh.
# Not where the build gives the SSE2 intervals the form of Visual C++ and clang-cl
# (-DGAOL_SSE2_UNALIGNED_STORAGE=ON), whose bounds need no aligned memory.
if(GAOL_USING_SSE2_INSTRUCTIONS AND NOT GAOL_SSE2_UNALIGNED_STORAGE AND NOT WIN32 AND NOT MSVC AND CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
  function(gaol_aligned_new_test name standard flag text)
    gaol_compile_test(${name} refused_aligned_new.cpp "${text}")
    set_target_properties(gaol_${name} PROPERTIES CXX_STANDARD ${standard} CXX_STANDARD_REQUIRED ON)
    target_compile_options(gaol_${name} PRIVATE ${GAOL_USER_FLAGS} -D_WIN32 -U_WIN64 ${flag})
  endfunction()
  gaol_aligned_new_test(refused_aligned_new 11 "" "need the compiler to ask for aligned memory")
  gaol_aligned_new_test(refused_aligned_new_cxx17 17 "" "need the compiler to ask for aligned memory")
  gaol_aligned_new_test(refused_aligned_new_positive 11 -faligned-new=8 "")
endif()

# ARM64EC, which gaol/gaol_config.h refuses and no build targets (GAOL v5): the
# test refused_arm64ec compiles refused_options.cpp with _M_ARM64EC defined by
# hand, and the compilation has to fail with the message of the refusal, and
# say how to build for ARM64 instead. With GCC or Clang only: Visual C++ and
# clang-cl would define _M_X64 and the rest of the target, which a definition
# alone does not give. tests/refused_options.sh makes the same check in the
# autotools and meson builds.
if(NOT MSVC AND CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
  gaol_refused_test(refused_arm64ec -D_M_ARM64EC=1
    "GAOL cannot be compiled for ARM64EC.*-A ARM64 rather than -A ARM64EC")
endif()

# A GAOL that computes its doubles on the x87 unit, built for a 32-bit x86
# processor without SSE2 (GAOL_USING_X87_UNIT, GAOL v5), refuses the code that
# computes its doubles with SSE2, whose inline functions would round in a
# direction GAOL does not set, and Clang: the test refused_x87_unit_with_sse2
# compiles refused_options.cpp with GAOL_USING_X87_UNIT defined by hand, on an
# x86 target whose doubles are computed with SSE2 (every build there but the
# one for the x87 unit), and the compilation has to fail with the message of
# the refusal. tests/refused_options.sh makes the same check in the autotools
# and meson builds.
if(NOT MSVC AND CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang" AND NOT GAOL_USING_X87_UNIT
   AND CMAKE_SYSTEM_PROCESSOR MATCHES "^(x86_64|AMD64|amd64|i[3-6]86|x86)$")
  gaol_refused_test(refused_x87_unit_with_sse2 -DGAOL_USING_X87_UNIT=1
                    "This GAOL computes its doubles on the x87 unit")
endif()

# mingw-w64 for ARM, which gaol/gaol_config.h accepts for 64-bit ARM before
# version 12 (llvm-mingw, whose fma() is the instruction fmadd) and refuses for
# 32-bit ARM and for 64-bit ARM of version 12 or later linked with msvcrt.dll,
# which no job builds (GAOL v5): refused_mingw_arm.cpp, which includes that
# header alone, says on an x86 system of GCC or Clang what the headers of the
# toolchain say (tests/refused_mingw_arm.cpp), and the compilation has to fail
# with the message of the refusal, which says what to build with instead, for
# the first two tests, and to succeed for the last two. Not on Windows, whose
# headers already say mingw-w64, nor on an ARM system, which would not be told
# apart from the target, nor where GAOL computes its doubles on the x87 unit,
# which refuses mingw-w64 first (GAOL v5). The autotools and meson builds run
# the same checks with tests/refused_options.sh.
if(NOT WIN32 AND NOT CYGWIN AND NOT MSVC AND CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang" AND NOT GAOL_USING_X87_UNIT
   AND CMAKE_SYSTEM_PROCESSOR MATCHES "^(x86_64|AMD64|amd64|i[3-6]86|x86)$")
  function(gaol_mingw_arm_test name message bits major)
    gaol_compile_test(${name} refused_mingw_arm.cpp "${message}")
    target_compile_options(gaol_${name} PRIVATE ${GAOL_USER_FLAGS})
    target_compile_definitions(gaol_${name} PRIVATE GAOL_TEST_MINGW_ARM_BITS=${bits}
                               GAOL_TEST_MINGW_MAJOR=${major} ${ARGN})
  endfunction()
  set(_refused "GAOL cannot be compiled with this mingw-w64 for ARM")
  gaol_mingw_arm_test(refused_mingw_arm32
    "${_refused}.*build GAOL for 64-bit ARM, with MSYS2 CLANGARM64" 32 11)
  gaol_mingw_arm_test(refused_mingw_arm64_msvcrt
    "${_refused}.*a mingw-w64 of version 12 or later that links the UCRT" 64 12)
  gaol_mingw_arm_test(mingw_arm64_before_12_accepted "" 64 11)
  gaol_mingw_arm_test(mingw_arm64_ucrt_accepted "" 64 12 GAOL_TEST_MINGW_UCRT=1)
endif()

# The compilers that built GAOL, for the tests below that configure it again,
# on a system that builds for itself. They are passed with their arguments,
# which CMake keeps apart: with CC="ccache gcc", CMAKE_C_COMPILER is ccache and
# CMAKE_C_COMPILER_ARG1 gcc.
if(CMAKE_HOST_UNIX AND NOT CMAKE_CROSSCOMPILING)
  foreach(_lang C CXX)
    string(STRIP "${CMAKE_${_lang}_COMPILER_ARG1}" _gaol_arguments)
    string(STRIP "${CMAKE_${_lang}_COMPILER} ${_gaol_arguments}" _gaol_${_lang}_compiler)
  endforeach()
endif()

# The warning of the CPack block of CMakeLists.txt, when the configure that the
# archive of the sources holds was generated for another version than VERSION.txt
# holds (GAOL v5): not a program, a script that configures copies of the tree
# with the compilers that built GAOL, and makes the archive after a change of
# VERSION.txt (cpack_stale_configure.cmake). Only the CMake build makes the
# archive; the copies are made of symbolic links, so the script runs on the
# machine that builds, and it asks the configure of the tree its version, so
# there has to be one. Without sh, or on a system that makes no symbolic
# link, the script says it is skipped, which CTest reads from CMake 3.16 (the
# test passes before). The time limit is that of a few configurations, on a
# slow machine.
if(CMAKE_HOST_UNIX AND NOT CMAKE_CROSSCOMPILING AND EXISTS "${PROJECT_SOURCE_DIR}/configure")
  add_test(NAME cpack_stale_configure
    COMMAND "${CMAKE_COMMAND}"
      "-DGAOL_SOURCE_DIR=${PROJECT_SOURCE_DIR}"
      "-DGAOL_WORK_DIR=${CMAKE_CURRENT_BINARY_DIR}/cpack_stale_configure"
      "-DGAOL_GENERATOR=${CMAKE_GENERATOR}"
      "-DGAOL_MAKE_PROGRAM=${CMAKE_MAKE_PROGRAM}"
      "-DGAOL_C_COMPILER=${_gaol_C_compiler}"
      "-DGAOL_CXX_COMPILER=${_gaol_CXX_compiler}"
      -P "${CMAKE_CURRENT_SOURCE_DIR}/cpack_stale_configure.cmake")
  set_tests_properties(cpack_stale_configure PROPERTIES LABELS unit TIMEOUT 600
    SKIP_REGULAR_EXPRESSION "cpack_stale_configure: skipped")
endif()

# The configuration GAOL decides by itself (GAOL v5): the fused multiply-add
# instructions, the AVX-512 path, the 128-bit integer, the debugging, the vector
# intervals of the processor. A script that configures GAOL as the project
# built, several times, with the settings of a user and of a developer, with the
# generator and the compilers that built it, and holds the header and the
# messages of each to what the checks found (automatic_configuration.cmake). It
# keeps what the second cmake of a directory had lost, the AVX-512 path under
# GAOL_PRESERVE_ROUNDING. It runs where the system builds
# for itself and is Unix (the generator and the compilers are passed as for
# cpack_stale_configure; not on Windows, not in a cross-compilation), on every
# architecture: it asks of a platform what its own checks found. It configures
# directories of its own and builds nothing, so it needs not the lock of the
# compile tests, which build in the directory of this build. Its time limit,
# 1100 s, covers a slow runner of macOS with the generator Xcode: there it took
# 198 to 583 s in 84 runs from 1 to 8 December 2026, and once more than 600 s,
# the former limit, on a runner about 1.7 times slower than usual, at which
# speed the slowest of those runs would take about 1020 s.
if(CMAKE_HOST_UNIX AND NOT CMAKE_CROSSCOMPILING)
  add_test(NAME automatic_configuration
    COMMAND "${CMAKE_COMMAND}"
      "-DGAOL_SOURCE_DIR=${PROJECT_SOURCE_DIR}"
      "-DGAOL_WORK_DIR=${CMAKE_CURRENT_BINARY_DIR}/automatic_configuration"
      "-DGAOL_GENERATOR=${CMAKE_GENERATOR}"
      "-DGAOL_MAKE_PROGRAM=${CMAKE_MAKE_PROGRAM}"
      "-DGAOL_C_COMPILER=${_gaol_C_compiler}"
      "-DGAOL_CXX_COMPILER=${_gaol_CXX_compiler}"
      -P "${CMAKE_CURRENT_SOURCE_DIR}/automatic_configuration.cmake")
  set_tests_properties(automatic_configuration PROPERTIES LABELS unit TIMEOUT 1100)
endif()

# exceptions starts two threads at once (std::thread), to check that the handler
# of the exceptions and the InvalidOperand mode of a thread are its own: the
# only test linked with the threads of the system, which the glibc before 2.34
# needs -pthread for (GAOL v5). configure (PTHREAD_FLAGS) and meson
# (dependency('threads')) give it the same
find_package(Threads REQUIRED)
target_link_libraries(gaol_test_exceptions PRIVATE Threads::Threads)

# Commented out: the other tests run no thread (GAOL v5)
# # ieee1788 calls intervalToExact() in a thread of its own (std::thread), and
# # expressions reads strings in four threads at once, which needs -pthread with
# # the glibc before 2.34
# find_package(Threads REQUIRED)
# target_link_libraries(gaol_test_ieee1788 PRIVATE Threads::Threads)
# target_link_libraries(gaol_test_expressions PRIVATE Threads::Threads)

# The time per operation of GAOL and of the same operation on doubles, which
# the continuous integration prints: not a test ctest runs
add_executable(gaol_performance performance.cpp)
target_link_libraries(gaol_performance PRIVATE gaol::gaol)
set_target_properties(gaol_performance PROPERTIES CXX_STANDARD 14 CXX_STANDARD_REQUIRED ON)
target_compile_options(gaol_performance PRIVATE ${GAOL_TESTS_OPTIONS})

# The warning for a result thrown away, in each language standard (GAOL v5):
# [[nodiscard]] is C++17, and gaol::gaol sets no standard, so that a project
# with GCC 9 compiles in C++14 (GAOL_NODISCARD, gaol/gaol_config.h, then takes
# [[nodiscard]] where the compiler has it before C++17, and the attribute of
# the compiler otherwise). For each of C++11, C++14 and C++17 (C++14 for C++11
# with Visual C++), nodiscard.cpp is compiled with the warning for a result
# thrown away made an error (-Werror=unused-result, /we4834 of Visual C++), in
# two tests: nodiscard_discard_cxx<N> has it throw away sqrt(x), and passes if
# the build fails with the message of the compiler; nodiscard_used_cxx<N> has
# it use the result, and passes if the build succeeds, GAOL's headers throwing
# no result away. -Werror=attributes (/we5030 and /we5051 of Visual C++, an
# attribute it does not know or ignores before C++17) makes an attribute the
# compiler ignores fail them too, as [[nodiscard]] written after the
# declarator, int f() [[nodiscard]];, of which GCC 13 only warns. Each is a
# compile test (gaol_compile_test() above), which reads GAOL's headers only.
# The tests run in the C locale, the message of GCC and Clang being translated
# otherwise; that of Visual C++ is looked for by its number. Not with Visual C++
# before 2019 16.4, whose _Check_return_ before C++17 only /analyze reports, nor
# with clang-cl. The autotools and meson builds have no such test: the
# header it checks is the same.
function(gaol_nodiscard_test standard flags message)
  foreach(kind discard used)
    set(name nodiscard_${kind}_cxx${standard})
    if(kind STREQUAL "discard")
      gaol_compile_test(${name} nodiscard.cpp "${message}")
      target_compile_definitions(gaol_${name} PRIVATE GAOL_DISCARD)
    else()
      gaol_compile_test(${name} nodiscard.cpp "")
    endif()
    set_target_properties(gaol_${name} PROPERTIES CXX_STANDARD ${standard} CXX_STANDARD_REQUIRED ON)
    target_compile_options(gaol_${name} PRIVATE ${GAOL_USER_FLAGS} ${GAOL_ALIGNED_NEW_FLAGS} ${flags})
    set_tests_properties(${name} PROPERTIES ENVIRONMENT "LC_ALL=C;LANGUAGE=C")
  endforeach()
endfunction()
if(CMAKE_CXX_COMPILER_ID STREQUAL "MSVC" AND NOT MSVC_VERSION LESS 1924)
  foreach(_standard 11 14 17)
    gaol_nodiscard_test(${_standard} "/we4834;/we5030;/we5051" "C4834")
  endforeach()
elseif(NOT MSVC AND CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
  foreach(_standard 11 14 17)
    gaol_nodiscard_test(${_standard} "-Werror=unused-result;-Werror=attributes"
                        "ignoring return value of")
  endforeach()
endif()
