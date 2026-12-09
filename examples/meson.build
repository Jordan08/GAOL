# Meson build of GAOL: the examples of examples/ (see examples.md)
#
# Copyright (c) 2025 Raphaël Chenouard
# Copyright (c) 2026 ENSTA, France
#
# By: Raphaël Chenouard, Jordan NININ (created 2025-11-25)
#
# GAOL is a software distributed WITHOUT ANY WARRANTY. Read the associated
# COPYING.LIB file for information.
#
# Built where with-examples is true, as examples/CMakeLists.txt builds them
# with WITH_EXAMPLES; each checks what it prints, and is a test of the suite
# examples, which meson test --setup check (make check) runs and meson test
# (make test) leaves out. In C++17, with the threads of 13_rounding_environment.
threads_dep = dependency('threads')
gaol_examples = [
  '01_first_steps',
  '02_decimals_and_rump',
  '03_dependency_problem',
  '04_centered_form',
  '05_interval_newton',
  '06_global_optimization',
  '07_contractors',
  '08_sivia',
  '09_parameter_estimation',
  '10_krawczyk',
  '11_ode_enclosure',
  '12_affine_arithmetic',
  '13_rounding_environment',
  '14_generic_programming',
  '15_text_and_ieee1788',
  '16_Goldstein_Price',
]
foreach ex : gaol_examples
  # 13_rounding_environment computes doubles of its own in two rounding
  # directions: the flags that keep the compiler from rewriting them are those of
  # the program, as gaol_dep gives -frounding-math (/fp:strict) without
  # enable-preserve-rounding alone, and never -ffp-contract=off (GAOL v5; see
  # CMakeLists.txt)
  ex_args = []
  if ex == '13_rounding_environment'
    ex_args = msvc ? ['/fp:strict'] : cpp_comp.get_supported_arguments(['-frounding-math', '-ffp-contract=off'])
  endif
  exe = executable(ex, ex + '.cpp',
    dependencies: [gaol_dep, threads_dep],
    cpp_args: ex_args,
    override_options: ['cpp_std=c++17'])
  # 300 seconds, as the unit tests: the 30 s of meson are short for an example
  # in a Debug build with the sanitizers (06_global_optimization takes 12 s)
  test(ex, exe, suite: 'examples', timeout: 300)
  check_targets += [exe]
endforeach
