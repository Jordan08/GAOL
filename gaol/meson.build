# Meson build of GAOL: libgaol
#
# Copyright (c) 2025 Raphaël Chenouard
# Copyright (c) 2026 ENSTA, France
#
# By: Raphaël Chenouard, Jordan NININ (created 2025-11-25)
#
# GAOL is a software distributed WITHOUT ANY WARRANTY. Read the associated
# COPYING.LIB file for information.
#
# Installed in the directory of the headers of the build (includedir), as the
# other headers, rather than in include/gaol under the prefix
configure_file(
  input: 'gaol_configuration_meson.h.in',
  output: 'gaol_configuration.h',
  configuration: conf_data,
  install: true,
  install_dir: get_option('includedir') / 'gaol',
)

# The elementary functions of CORE-MATH (3rd/math-core), compiled into libgaol
# itself: nothing is linked along with GAOL. Each source is compiled with
# gaol/math/gaol_core_math_port.h included first, by the compiler rather than
# by the source, so that importing a newer CORE-MATH stays a plain copy.
core_math_functions = [
  'exp', 'log', 'pow', 'sin', 'cos', 'tan', 'asin', 'acos', 'atan', 'atan2',
  'sinh', 'cosh', 'tanh', 'asinh', 'acosh', 'atanh',
  # cbrt, which nth_root(x, 3) takes, and the exponentials and logarithms in
  # base 2 and 10, which IEEE 1788-2015 requires (Table 9.1) (GAOL v5)
  'cbrt', 'exp2', 'exp10', 'log2', 'log10',

  # The forward functions IEEE 1788-2015 recommends (Table 10.5) (GAOL v5)
  'expm1', 'exp2m1', 'exp10m1', 'sinpi', 'cospi', 'tanpi', 'acospi', 'atanpi',
  'log1p', 'log2p1', 'log10p1', 'hypot', 'rsqrt', 'asinpi', 'atan2pi',

  # The error function and its complement, which IEEE 1788-2015 does not name
  # (GAOL v5)
  'erf', 'erfc',
]
incdir = include_directories(['.', '..'])

core_math_root = meson.current_source_dir() + '/../3rd/math-core/src/binary64/'
core_math_sources = []
foreach f : core_math_functions
  core_math_sources += [core_math_root + f + '/' + f + '.c']
endforeach
core_math_port = meson.current_source_dir() + '/math/gaol_core_math_port.h'
if msvc
  core_math_args = ['/FI' + core_math_port]
  # What CORE-MATH writes on purpose, which /W4 of Visual C++ reports and
  # CMakeLists.txt turns off for these sources: its #pragma STDC FENV_ACCESS,
  # redundant with /fp:strict (C4068), the anonymous structures of its unions
  # (C4201), masks written as negative constants (C4245), the volatile
  # variables it computes for the flags they raise alone (C4189), and in erfc.c
  # the return of a void call in a void function (C4098)
  if c_comp.get_id() == 'msvc'
    core_math_args += ['/wd4068', '/wd4201', '/wd4245', '/wd4189', '/wd4098']
  endif
else
  core_math_args = ['-include', core_math_port]
  # CORE-MATH asks for its computations to be rounded to double precision
  # (FLT_EVAL_METHOD = 0, see 3rd/math-core/README.md); not on the x87 unit,
  # where GCC 9 computes expressions of constants with it at compile time,
  # rounded to nearest (GAOL v5, see CMakeLists.txt)
  if c_comp.has_argument('-fexcess-precision=standard') and not use_x87
    core_math_args += ['-fexcess-precision=standard']
  endif
endif

# The sources use the GNU extensions of C (the inline asm of atan2's tint.h),
# which the c99 of the project refuses: gnu99, as CMake and configure give it
# (GAOL v5: gnu11), but with Visual C++, which has no GNU C and compiles them
# as CMake does. And b_lto=false keeps the interprocedural
# optimization of -Db_lto=true away from them: reached by it, sin and cos took
# half as long again (see doc/three-builds.md). The options of enable-debug, or
# in a subproject those of release where meson gives it the build type of the
# project (gaol_build_options, see meson.build)
core_math_overrides = ['b_lto=false'] + gaol_build_options
if not msvc
  core_math_overrides += ['c_std=gnu99']
endif
# The flags of interval arithmetic are given to the two libraries as their own
# arguments (interval_c_args and interval_cpp_args, see meson.build), which
# meson puts after those of the user: a flag of the user cannot undo them (GAOL
# v5).
#
# The sources of CORE-MATH are position-independent code as GAOL's own are: as
# b_staticpic says, as configure (libtool) and CMake compile them in the static
# library, and always for a shared libgaol, as meson and CMake compile GAOL's
# own sources there (GAOL v5: always, so that -Db_staticpic=false left them
# position-independent)
core_math_lib = static_library(
  'gaol_core_math',
  core_math_sources,
  c_args: core_math_args + interval_c_args + gaol_library_c_args + gaol_align_c_args,
  include_directories: incdir,
  override_options: core_math_overrides,
  pic: get_option('b_staticpic') or get_option('default_library') != 'static',
  install: false,
)

gaol_SOURCES = []
gaol_SOURCES += [
  'gaol_interval.cpp',
  'core/gaol_interval_core.cpp',
  'core/gaol_interval_pow.cpp',
  'core/gaol_interval_exp_log.cpp',
  'core/gaol_interval_trig.cpp',
  'core/gaol_interval_hyperbolic.cpp',
  'core/gaol_interval_relational.cpp',
  'core/gaol_interval_io.cpp',
  'gaol_ieee1788.cpp',
  'gaol_common.cpp',
  'parser/gaol_parser.cpp',
  # The lexer and the parser of the strings, generated by flex 2.6.4 and bison
  # 3.8.2 from parser/gaol_interval_lexer.lpp and parser/gaol_interval_parser.ypp,
  # and committed: meson compiles them, as CMake does, and needs neither flex
  # nor bison (GAOL v5). It required both, for generators whose output nothing
  # compiled, and which did not give the names the prefix gaol_.
  'parser/gaol_interval_lexer.cpp',
  'parser/gaol_interval_parser.cpp',
  'parser/gaol_expression.cpp',
  'gaol_port.cpp',
  'gaol_init_cleanup.cpp',
]

# The headers a program includes, gaol, and those they include: CMake and
# configure install the same ones (GAOL v5)
gaol_HEADERS = [
  'gaol',
  'gaol.h',
  'gaol_common.h',
  'gaol_config.h',
  'gaol_fpu.h',
  'gaol_fpu_fenv.h',
  'gaol_ieee1788.h',
  'gaol_interval.h',
  'gaol_mingw_own_math.h',
  'gaol_port.h',
  'gaol_version.h',
]

# The headers of the intervals, which gaol_interval.h includes: installed in
# gaol/core/ as in the sources (GAOL v5)
gaol_CORE_HEADERS = [
  'core/gaol_interval_core.h',
  'core/gaol_interval_detail.h',
  'core/gaol_interval_fpu.h',
  'core/gaol_interval_neon.h',
  'core/gaol_interval_sse.h',
]

# The header of the parser of the strings, which gaol_ieee1788.h includes:
# installed in gaol/parser/ as in the sources
gaol_PARSER_HEADERS = [
  'parser/gaol_parser.h',
]

EXTRA_DIST = [
  # Headers of the sources of GAOL, not installed (GAOL v5): the headers of the
  # expressions, which the parser of the strings builds,
  # parser/gaol_interval_parser.h, which did not compile when included, and
  # the parts of the library
  'math/gaol_core_math.h',
  'gaol_init_cleanup.h',
  'parser/gaol_expression.h',
  'parser/gaol_expr_eval.h',
  'parser/gaol_eval_stack.h',
  'parser/gaol_interval_parser.h',
  'math/gaol_u128.h',
  'math/gaol_ldexp.h',
  'math/gaol_roundeven.h',
  'math/gaol_round.h',
  'math/gaol_fma.h',
  'math/gaol_compoundm1.h',
  'parser/gaol_interval_lexer.lpp',
  'parser/gaol_interval_parser.ypp',
  'core/gaol_interval_internal.h',
  'core/gaol_interval_sse_kernels.h',
  'core/gaol_interval_neon_kernels.h',
  'core/gaol_interval_fpu_kernels.h',
  'core/gaol_interval_sse_impl.h',
  'core/gaol_interval_neon_impl.h',
  'core/gaol_interval_fpu_impl.h',
  'core/gaol_interval_avx512_impl.h',
  # Headers and sources of GAOL, not installed: the bounds at doubles, *_dn()
  # and *_up(), which are not part of its interface, and the intervals of
  # floats, which gaol_interval_core.cpp includes where a developer of GAOL
  # defines GAOL_FLOAT_INTERVALS (see gaol_config.h) (GAOL v5)
  'math/gaol_double_op.h',
  'float/gaol_intervalf.h',
  'float/gaol_intervalf_impl.h',
  'float/gaol_interval2f.h',
  'float/gaol_interval2f_impl.h',
]


# The static library libgaol.a, or with -Ddefault_library=shared the shared one,
# libgaol.so.<major>.<minor>.<micro>, whose soname is libgaol.so.<major>, and
# with -Ddefault_library=both the two, as CMake (BUILD_SHARED_LIBS) and
# configure (--enable-shared) name them (GAOL v5: both libraries by default; the
# static one, compiled as position-independent code, b_staticpic being true, is
# the default of the three builds). With Visual C++, the static library alone,
# as with CMake: GAOL's declarations carry no __declspec(dllexport) nor
# dllimport there (GAOL_PUBLIC is empty, gaol/gaol_config.h), and gaol_dep and
# gaol.pc no longer give the code using GAOL __GAOL_PUBLIC__ defined empty (GAOL
# v5). gaollib_static is the library that the tests and the benchmark link: the
# static one, or the shared one where there is no other.
gaol_default_library = get_option('default_library')
if msvc or clang_msvc
  # The lexer includes <unistd.h>, which Visual C++ does not have
  # (cmake/msvc/unistd.h), and the warnings CMake turns off too; the same with
  # Clang and the driver of GCC for its target (clang_msvc, in meson.build)
  gaol_msvc_args = ['-D_CRT_SECURE_NO_WARNINGS', '-D_CRT_NONSTDC_NO_WARNINGS']
  # Visual C++ only: clang-cl does not know the option, and warns of it
  if cpp_comp.get_id() == 'msvc'
    gaol_msvc_args += ['/Zc:strictStrings-']
  endif
  gaollib = static_library(
    'gaol',
    sources: gaol_SOURCES,
    dependencies: deps,
    link_whole: core_math_lib,
    install: true,
    extra_files: EXTRA_DIST,
    include_directories: [incdir, include_directories('../cmake/msvc')],
    c_args: gaol_msvc_args + interval_c_args,
    cpp_args: gaol_msvc_args + interval_cpp_args + gaol_library_cpp_args + gaol_align_cpp_args,
    override_options: gaol_lib_options,
  )
  gaollib_static = gaollib
elif gaol_default_library == 'static'
  gaollib = static_library(
    'gaol',
    sources: gaol_SOURCES,
    dependencies: deps,
    link_whole: core_math_lib,
    install: true,
    extra_files: EXTRA_DIST,
    include_directories: incdir,
    cpp_args: interval_cpp_args + gaol_library_cpp_args + gaol_align_cpp_args,
    override_options: gaol_lib_options,
  )
  gaollib_static = gaollib
elif gaol_default_library == 'shared'
  gaollib = shared_library(
    'gaol',
    sources: gaol_SOURCES,
    dependencies: deps,
    link_whole: core_math_lib,
    install: true,
    extra_files: EXTRA_DIST,
    include_directories: incdir,
    version: meson.project_version(),
    soversion: major_version.to_string(),
    cpp_args: interval_cpp_args + gaol_library_cpp_args + gaol_align_cpp_args,
    override_options: gaol_lib_options,
  )
  gaollib_static = gaollib
else
  gaollib = both_libraries(
    'gaol',
    sources: gaol_SOURCES,
    dependencies: deps,
    link_whole: core_math_lib,
    install: true,
    extra_files: EXTRA_DIST,
    include_directories: incdir,
    version: meson.project_version(),
    soversion: major_version.to_string(),
    cpp_args: interval_cpp_args + gaol_library_cpp_args + gaol_align_cpp_args,
    override_options: gaol_lib_options,
  )
  gaollib_static = gaollib.get_static_lib()
endif

# GAOL, for the examples of this build, and for a meson project bringing GAOL
# in as a subproject: the include directory, the library, and the flags gaol.pc
# gives: -fno-fast-math with GCC and Clang, -frounding-math (/fp:strict with
# Visual C++ and clang-cl) without enable-preserve-rounding, and those of a
# 32-bit x86 processor (GAOL v5; those of interval arithmetic, and a link
# option)
gaol_dep = declare_dependency(
  link_with: gaollib,
  include_directories: include_directories('..'),
  compile_args: pc_cflags,
  dependencies: deps,
)

install_headers(gaol_HEADERS, subdir: 'gaol')
install_headers(gaol_CORE_HEADERS, subdir: 'gaol/core')
install_headers(gaol_PARSER_HEADERS, subdir: 'gaol/parser')
