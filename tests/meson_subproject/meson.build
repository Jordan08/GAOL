# ==================================================================
#  The tests of GAOL built with a GAOL brought in as a meson subproject
# ==================================================================
#
# Builds six of the tests of the parent directory, those of tests/fetch_content,
# as a meson project bringing GAOL in as a subproject would (GAOL v5): GAOL is
# then targets of this project, built with it, and gaol_dep gives the code of
# this project none of the flags GAOL is compiled with but -fno-fast-math, with
# GCC and Clang, which the test flags checks (GAOL v5; it gave it the flags of
# interval arithmetic).
# In the default build type of meson, debug, which this project is to be
# configured in, GAOL is built in release all the same, which the test release
# checks. GAOL is to be in subprojects/gaol, a link to its sources, as the
# continuous integration makes it (.github/workflows/build-systems.yml):
#
#   mkdir tests/meson_subproject/subprojects
#   ln -s <sources of GAOL> tests/meson_subproject/subprojects/gaol
#   meson setup build-meson-subproject tests/meson_subproject
#   meson test -C build-meson-subproject
#   rm tests/meson_subproject/subprojects/gaol
#
# The link, which git ignores, is to be removed after: it leads back to the
# root of the sources, and a copy of them that follows links, as tar -h does,
# would never end.
#
# Copyright (c) 2026 ENSTA, France
#
# By: Jordan NININ (created 2026-10-06)
#
# GAOL is a software distributed WITHOUT ANY WARRANTY. Read the associated
# COPYING.LIB file for information.

project('gaol_tests_meson_subproject', 'cpp')

# A default test setup of this project's own, as a project may have: GAOL
# declared one too as a subproject, and meson stopped on it ("is_default can be
# set to true only once")
add_test_setup('meson_subproject', is_default: true)

gaol_dep = subproject('gaol').get_variable('gaol_dep')

# -Wno-psabi where the compiler takes it, as tests/CMakeLists.txt gives it
# (GAOL v5)
tests_args = []
if meson.get_compiler('cpp').has_argument('-Wno-psabi')
  tests_args += ['-Wno-psabi']
endif

foreach t : ['arithmetic', 'elementary', 'rounding_direction', 'numbers',
             'other_functions', 'reverse']
  exe = executable('gaol_test_' + t, '../' + t + '.cpp',
    dependencies: gaol_dep,
    cpp_args: tests_args,
    override_options: ['cpp_std=c++17'])
  test(t, exe, timeout: 300)
endforeach

# The arguments GAOL gives its own targets do not reach those of this project:
# the commands that compile and link the tests above have to hold none of the
# flags GAOL is compiled with but the flags of the gaol.pc the subproject wrote,
# -fno-fast-math, -frounding-math (/fp:strict with Visual C++ and clang-cl)
# without enable-preserve-rounding, and those of 32-bit x86, which gaol_dep
# gives them (GAOL v5)
test('flags', find_program('python3'),
  args: [files('check_flags.py'), meson.current_build_dir(),
         meson.current_source_dir()])

# The libraries of GAOL and CORE-MATH compiled as in release, -O3 and NDEBUG,
# and GAOL_DEBUGGING 0: before 1.8.4, meson gives a subproject the
# build type of the project (see meson.build)
test('release', find_program('python3'),
  args: [files('../release_flags.py'), meson.current_build_dir(),
         join_paths(meson.current_source_dir(), 'subprojects', 'gaol')])
