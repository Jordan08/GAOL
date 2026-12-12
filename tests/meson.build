# Meson build of GAOL: the unit tests of tests/, as tests/CMakeLists.txt builds
# them (see there)
#
# Copyright (c) 2026 ENSTA, France
#
# By: Jordan NININ (created 2026-09-27)
#
# GAOL is a software distributed WITHOUT ANY WARRANTY. Read the associated
# COPYING.LIB file for information.
#
# Built where with-tests is true; each is a test of the suite unit, which meson
# test (make test) and meson test --setup check (make check) run. They are
# compiled as any code using GAOL, without the flags of interval arithmetic but
# -frounding-math (/fp:strict) that gaol_dep gives without
# enable-preserve-rounding, but
# the four that call the sources of the library and its headers that are not
# installed (GAOL v5; see CMakeLists.txt), in C++17 for the hexadecimal floating
# literals of the tests (those of gaol_tests.h, which all but u128.cpp include,
# of the *_values.h, and of several of the programs; see CMakeLists.txt), and
# linked with the static libgaol, as CMake links them. Exit status 77 is a test
# skipped (bad_snprintf where the functions it replaces are not called,
# refused_options with a compiler that defines no __GNUC__). check/, which built
# the unit tests of GAOL 4 with CppUnit, is gone: they are among these (GAOL
# v5).
gaol_tests = [
  # The arithmetic of gaol_ieee1788 on intervals of doubles written out, a test
  # to read first (GAOL v5)
  'interval_ieee_basic',
  'arithmetic', 'elementary', 'rounding_direction', 'numbers', 'other_functions',
  'ieee1788', 'reverse', 'u128', 'core_math', 'compoundm1', 'expressions', 'extended_precision',
  'static_initialization', 'debugging', 'fast_math_link',
  # The cases of the unit tests of IBEX and Codac on their intervals (GAOL v5)
  'test_ibex_codac',
  # The unit tests of GAOL 4 (unit_tests.h)
  'arithmetic_operators', 'assignment', 'constants', 'constructor', 'float_functions',
  'generic_functions', 'input_output', 'interval_functions', 'misc', 'non_arithmetic',
  'relations', 'reverse_mappings', 'trigonometric',
  # The exceptions of IEEE 1788-2015 and the InvalidOperand mode: the only test
  # that starts threads, linked with them (GAOL v5, see below)
  'exceptions',
]
# intervalf and interval2f: built and run only where a developer of GAOL
# defines GAOL_FLOAT_INTERVALS in gaol/gaol_config.h, interval2f where the build
# uses the SSE3 instructions (not in a universal build of macOS), and otherwise
# neither run nor reported skipped (GAOL v5; see CMakeLists.txt). The line of
# gaol_config.h is read, as CMake and configure read it, as bytes (latin-1),
# whatever the locale; a file that cannot be read stops the configuration. A
# change of the file configures again: meson follows the files that
# configure_file() reads, not those of run_command()
configure_file(input: '../gaol/gaol_config.h', output: 'gaol_config.h.read', copy: true)
gaol_float_intervals = run_command(find_program('python3', 'python', native: true), '-c',
  'import re, sys\nwith open(sys.argv[-1], encoding=\'latin-1\') as f: text = f.read()\nprint(\'yes\' if re.search(r\'^[ \\t]*#[ \\t]*define[ \\t]+GAOL_FLOAT_INTERVALS([ \\t]|$)\', text, re.M) else \'no\')',
  join_paths(meson.current_source_dir(), '..', 'gaol', 'gaol_config.h'),
  check: true).stdout().strip() == 'yes'
if gaol_float_intervals
  gaol_tests += ['intervalf']
  if conf_data.get('GAOL_USING_SSE3_INSTRUCTIONS', 0) == 1
    gaol_tests += ['interval2f']
  endif
endif
# The rounding direction after the automatic cleanup of GAOL, read by a
# function registered in a constructor of priority 101, which ELF runs before
# GAOL initializes itself: a static libgaol only, a shared one initializing
# itself before that constructor runs (as tests/CMakeLists.txt, BUILD_SHARED_LIBS;
# GAOL v5: the tests linked the static library whatever default_library)
# bad_snprintf: the bounds written with a snprintf() that writes wrong digits,
# which the link of the test gives, by -Wl,--wrap, to the calls of the static
# libgaol (GAOL v5; see below): on Linux, with a static libgaol, as CMake
if host_machine.system() == 'linux' and get_option('default_library') != 'shared'
  gaol_tests += ['automatic_cleanup', 'bad_snprintf']
endif
tests_args = []
if msvc
  # getenv() and sscanf(), which the tests use as the C standard has them
  tests_args += ['-D_CRT_SECURE_NO_WARNINGS']
endif
# -Wno-psabi where the compiler takes it, as tests/CMakeLists.txt gives it
# (GAOL v5)
if cpp_comp.has_argument('-Wno-psabi')
  tests_args += ['-Wno-psabi']
endif
# Compiled with the flags gaol.pc gives, -fno-fast-math, -frounding-math
# (/fp:strict) without enable-preserve-rounding and those of 32-bit x86,
# which a dependency gives after cpp_args and CXXFLAGS: a flag of the user
# cannot undo them, as with CMake and configure (GAOL v5)
tests_dep = declare_dependency(
  link_with: gaollib_static,
  include_directories: include_directories('..'),
  compile_args: pc_cflags + tests_args,
  dependencies: deps,
)
# The tests of the sources of the library, compiled with its flags (GAOL v5; see
# tests/CMakeLists.txt)
tests_of_the_sources = ['compoundm1', 'core_math', 'extended_precision', 'misc']
foreach t : gaol_tests
  test_cpp_args = tests_of_the_sources.contains(t) ? interval_cpp_args : []
  test_link_args = []
  # The library has the fused multiply-add instructions, which
  # rounding_direction, compiled without their flag, cannot tell by itself
  # (GAOL v5)
  if t == 'rounding_direction' and fma_args.length() > 0
    test_cpp_args += ['-DGAOL_TESTS_LIBRARY_FMA=1']
  endif
  # bad_snprintf: snprintf() and __snprintf_chk(), which the fortified calls of
  # the C library of GNU reach, go to the functions of the test (see
  # bad_snprintf.cpp)
  if t == 'bad_snprintf'
    test_link_args += ['-Wl,--wrap=snprintf', '-Wl,--wrap=__snprintf_chk']
  endif
  # fast_math_link: -ffast-math to its link only, its source being compiled as
  # any code using GAOL (GAOL v5)
  if t == 'fast_math_link'
    if not msvc
      test_link_args += ['-ffast-math']
    endif
  endif
  # exceptions starts two threads at once: the threads of the system, which the
  # glibc before 2.34 needs -pthread for (GAOL v5; see tests/CMakeLists.txt)
  test_deps = [tests_dep]
  if t == 'exceptions'
    test_deps += [dependency('threads')]
  endif
  exe = executable('gaol_test_' + t, t + '.cpp',
    dependencies: test_deps,
    cpp_args: test_cpp_args,
    link_args: test_link_args,
    override_options: ['cpp_std=c++17'])
  test(t, exe, suite: 'unit', timeout: 300)
  check_targets += [exe]
endforeach

# project_options: project_options.cpp compiled as the code of a project that
# gives -ffast-math, -ffinite-math-only, -fno-honor-nans or
# -fno-honor-infinities, each where the compiler takes it (the last two with
# Clang), before pc_cflags, the arguments gaol_dep and gaol.pc give: their
# -fno-fast-math turns it off (GAOL v5). Meson puts the arguments of
# add_project_arguments(), of the option cpp_args and of CXXFLAGS before those
# of the dependencies, and the cpp_args of a target after them: the option is
# given here first in the compile_args of a dependency like tests_dep, followed
# by pc_cflags. Without -fno-fast-math, the first two are refused by
# gaol/gaol_config.h and the last two give wrong results (see
# project_options.cpp). Not with Visual C++ nor clang-cl, which take none of
# these options
if cpp_comp.get_argument_syntax() == 'gcc'
  foreach option_name : [['-ffast-math', 'fast_math'],
                          ['-ffinite-math-only', 'finite_math_only'],
                          ['-fno-honor-nans', 'no_honor_nans'],
                          ['-fno-honor-infinities', 'no_honor_infinities']]
    option = option_name[0]
    name = option_name[1]
    if cpp_comp.has_argument(option)
      exe = executable('gaol_test_project_options_' + name, 'project_options.cpp',
        dependencies: declare_dependency(
          link_with: gaollib_static,
          include_directories: include_directories('..'),
          compile_args: [option] + pc_cflags + tests_args,
          dependencies: deps),
        override_options: ['cpp_std=c++17'])
      test('project_options_' + name, exe, suite: 'unit', timeout: 300)
      check_targets += [exe]
    endif
  endforeach
endif

# u128_select: a program in C, as the sources of CORE-MATH are, which only
# includes gaol/math/gaol_u128.h and links nothing of GAOL (GAOL v5)
u128_select = executable('gaol_test_u128_select', 'u128_select.c',
  include_directories: include_directories('..'))
test('u128_select', u128_select, suite: 'unit', timeout: 300)
check_targets += [u128_select]

# The options gaol/gaol_config.h refuses, which the compile tests refused_* of
# tests/CMakeLists.txt check in the CMake build (GAOL v5): refused_options.sh
# compiles refused_options.cpp with the compiler, the cpp_args and the language
# standard of the build, and the flags gaol.pc gives the code using GAOL. Not
# with Visual C++, which has neither option nor macro, nor clang-cl, which
# ignores the options (gaol_config.h refuses the /fp:fast of both).
if not msvc
  refused_args = get_option('cpp_args')
  if get_option('cpp_std') != 'none'
    refused_args += ['-std=' + get_option('cpp_std')]
  endif
  refused_args += pc_cflags + [
    '-I' + join_paths(meson.current_build_dir(), '..'),
    '-I' + join_paths(meson.current_source_dir(), '..')]
  test('refused_options', find_program('sh'),
    args: [files('refused_options.sh')],
    env: {
      'GAOL_CXX': ' '.join(cpp_comp.cmd_array()),
      'GAOL_CXXFLAGS': ' '.join(refused_args),
    },
    suite: 'unit', timeout: 300)
endif

# The time per operation of GAOL and of the same operation on doubles, which
# the continuous integration prints: not a test
executable('gaol_performance', 'performance.cpp',
  dependencies: tests_dep,
  override_options: ['cpp_std=c++14'])
