# Meson build of GAOL
#
# Copyright (c) 2025 Raphaël Chenouard
# Copyright (c) 2026 ENSTA, France
#
# By: Raphaël Chenouard, Jordan NININ (created 2025-11-25)
#
# GAOL is a software distributed WITHOUT ANY WARRANTY. Read the associated
# COPYING.LIB file for information.
#
project(
  # gaol, in lowercase, as the archive of meson dist takes its name,
  # gaol-<version>.tar.gz, the one of make dist and of package_source of CMake
  # (GAOL v5: GAOL, which named it GAOL-<version>)
  'gaol',
  'c',
  'cpp',
  # The version of GAOL is the line of the file VERSION.txt, which
  # CMakeLists.txt and configure.ac read too (not named VERSION: see
  # CMakeLists.txt); Python reads it, with meson 0.53 as later ones
  # (version: files() needs meson 0.57). The Python of the machine building,
  # even in a cross build (native), and the path as the last argument, which
  # the meson.exe of 0.53 gives to runpython after its own ones (GAOL v5).
  # python3 stays first: only when the first name ends with python3 does
  # meson fall back on its own Python (the meson.exe of the Windows installer)
  # if it finds none. Looking for python first would lose that fallback, and
  # would not avoid the Microsoft Store aliases that meson 0.53.0 and earlier
  # take where WindowsApps holds a python.exe as well as a python3.exe (not
  # checked on Windows): meson 0.53.1 and later leave that directory out
  # (doc/building.md). The encoding utf-8-sig skips the byte order mark that
  # some editors of Windows write at the start of a file, which the default
  # encoding (the code page of Windows, cp1252) reads as three characters of
  # the version. The blanks stripped are
  # the six of ASCII (string.whitespace), which CMake and configure strip, not
  # all those of Unicode, which strip() alone strips (a no-break space). What
  # is not the version is written as ASCII, with escapes (\u200b for a
  # zero-width space, \udcff for a byte that is not UTF-8, \x00 for a NUL
  # byte, \n), which show in the error message below, on one line, and which
  # the pipe to meson carries whatever the code page (GAOL v5)
  version: run_command(find_program('python3', 'python', native: true), '-c',
                       'import string, sys\nwith open(sys.argv[-1], encoding=\'utf-8-sig\', errors=\'surrogateescape\') as f: print(ascii(f.read().strip(string.whitespace))[1:-1])',
                       join_paths(meson.current_source_dir(), 'VERSION.txt'),
                       check: true).stdout().strip(),
  # Optimized by default, as configure builds GAOL (meson's own default, debug,
  # does not optimize), with NDEBUG as configure and the Release build of CMake
  # define it: meson setup --buildtype=debug builds it for debugging, as the
  # Debug build of CMake and configure --enable-debug (GAOL_DEBUGGING). The
  # static library, compiled as position-independent code, is the default of
  # the three builds, as BUILD_SHARED_LIBS=OFF and
  # CMAKE_POSITION_INDEPENDENT_CODE=ON of CMake (GAOL v5: both libraries)
  default_options: ['cpp_std=c++11', 'c_std=c99', 'buildtype=release', 'b_ndebug=if-release', 'default_library=static', 'b_staticpic=true'],
)
# Three numbers without leading zeros, which the macros write as C integers
gaol_version = meson.project_version().split('.')
gaol_version_ok = gaol_version.length() == 3
foreach n : gaol_version
  if n == '' or n.strip('0123456789') != '' or (n.startswith('0') and n != '0')
    gaol_version_ok = false
  endif
endforeach
if not gaol_version_ok
  # The first bytes of the file in hexadecimal, which show what the quoted text
  # does not (a zero-width space, a second byte order mark)
  gaol_version_bytes = run_command(find_program('python3', 'python', native: true), '-c',
                                   'import sys\nwith open(sys.argv[-1], \'rb\') as f: print(*[\'%02x\' % b for b in f.read(32)])',
                                   join_paths(meson.current_source_dir(), 'VERSION.txt'),
                                   check: false).stdout().strip()
  # A file of UTF-16 characters, which starts with its byte order mark (FF FE,
  # FE FF) or holds NUL bytes, is not read as UTF-16: the message says so, as
  # those of CMake and configure do
  gaol_version_utf16 = run_command(find_program('python3', 'python', native: true), '-c',
                                   'import sys\nwith open(sys.argv[-1], \'rb\') as f: b = f.read()\nprint(\'mark\' if b[:2] in (bytes([255, 254]), bytes([254, 255])) else \'nul\' if 0 in b else \'\')',
                                   join_paths(meson.current_source_dir(), 'VERSION.txt'),
                                   check: false).stdout().strip()
  gaol_version_hint = ''
  if gaol_version_utf16 == 'mark'
    gaol_version_hint = '; the file is UTF-16: save it as UTF-8 or ASCII'
  elif gaol_version_utf16 == 'nul'
    gaol_version_hint = '; the file holds a NUL byte as UTF-16 does: save it as UTF-8 or ASCII'
  endif
  error('VERSION.txt holds "' + meson.project_version() + '" (bytes in hexadecimal: ' + gaol_version_bytes + '), where it should hold the version of GAOL, three numbers without leading zeros such as 5.0.0' + gaol_version_hint)
endif
major_version = gaol_version[0].to_int()
minor_version = gaol_version[1].to_int()
micro_version = gaol_version[2].to_int()
# A change of VERSION.txt configures again: meson follows the files that
# configure_file() reads, not those of run_command()
configure_file(input: 'VERSION.txt', output: 'VERSION.txt', copy: true)
# Where to report bugs, and the page of GAOL v5, which configure --help gives
# too (AC_INIT of configure.ac) (GAOL v5)
gaol_bug_report = 'https://github.com/Jordan08/GAOL/issues'
gaol_url = 'https://github.com/Jordan08/GAOL'

## Main compiler and linker configs

cpp_comp = meson.get_compiler('cpp')
c_comp = meson.get_compiler('c')

# mingw-w64 whose fma() or round() is wrong (GAOL_MINGW_OWN_MATH of
# gaol/gaol_config.h: before version 12, or linked with msvcrt.dll; and Cygwin
# for fma()) is built with GAOL's own: gaol_round() for round(), and for fma()
# the instruction with -mfma, which the build takes where the processor runs
# it, and gaol_fma() without (see CMakeLists.txt); gaol/gaol_config.h refuses,
# when compiling, mingw-w64 for 32-bit ARM, and for 64-bit ARM from version 12
# on when linked with msvcrt.dll (tests/refused_mingw_arm.cpp, with simulated
# macros)

msvc = cpp_comp.get_argument_syntax() == 'msvc'
# The standard library of Visual C++ needs C++14 (GAOL v5): Clang with the
# driver of GCC for the target of Visual C++ (clang++ for x86_64-pc-windows-msvc
# or i686-pc-windows-msvc, not clang-cl) simulates it (_MSC_VER), and the
# -std=c++11 of cpp_std does not compile the headers of that library. The
# libraries of GAOL are given cpp_std=c++14 (gaol_lib_options, below); the tests
# and the examples ask for C++17 themselves (override_options)
clang_msvc = not msvc and cpp_comp.compiles('''
#ifndef _MSC_VER
#error neither Visual C++ nor a compiler that simulates it
#endif
int main() { return 0; }
''', name: 'the compiler simulates Visual C++ (_MSC_VER), so that it needs C++14')

# Options
simd = get_option('enable-simd')
# A universal build of macOS (GAOL v5, as CMAKE_OSX_ARCHITECTURES of CMake with
# several architectures): several -arch in the arguments of the C++ compiler,
# which compile each source once per architecture with one configuration, e.g.
#   meson setup build -Dc_args="-arch arm64 -arch x86_64" \
#     -Dcpp_args="-arch arm64 -arch x86_64" \
#     -Dc_link_args="-arch arm64 -arch x86_64" -Dcpp_link_args="-arch arm64 -arch x86_64"
# The intervals are chosen by the architecture being compiled, SSE2 for x86_64
# and NEON for arm64 where enable-simd allows them (GAOL_UNIVERSAL_SSE2 and
# GAOL_UNIVERSAL_NEON of gaol/gaol_configuration.h, which the header turns into
# GAOL_USING_SSE2_INSTRUCTIONS and GAOL_USING_NEON_INSTRUCTIONS according to
# __x86_64__ and __aarch64__); the checks made for one target fail for the
# other, so those of the processor are not made: the fused multiply-add
# instructions and the AVX-512 path stay off.
cpp_user_args = get_option('cpp_args')
universal_archs = []
# No range() or indexing loop: they need meson 0.58, and meson 0.53 is the
# oldest this build takes
previous_arg = ''
foreach arg : cpp_user_args
  if previous_arg == '-arch' and not universal_archs.contains(arg)
    universal_archs += [arg]
  endif
  previous_arg = arg
endforeach
universal = universal_archs.length() > 1
if universal
  message('Universal build of macOS (' + ' '.join(universal_archs) + '): the intervals are chosen by the architecture being compiled')
endif
# The NEON intervals of 64-bit ARM processors follow enable-simd (GAOL v5):
# enable-arm64 was an option of its own, independent of enable-simd, and is gone
arm64 = simd and not universal
preserve_rounding = get_option('enable-preserve-rounding')
# enable-prefer-avx512: auto (the default), true or false (see below)
prefer_avx512_option = get_option('enable-prefer-avx512')
prefer_avx512_requested = prefer_avx512_option == 'true'
exception = get_option('enable-exception')
# The Debug build, as CMAKE_BUILD_TYPE=Debug and configure --enable-debug:
# GAOL checks its assertions (GAOL_DEBUGGING). The build type gives it with the
# optimizations, and enable-optimize is gone (GAOL v5)
debug = get_option('buildtype') == 'debug'
release = get_option('buildtype') == 'release'
# The options of the libraries of GAOL and CORE-MATH (gaol/meson.build)
gaol_build_options = []
# enable-debug builds them for debugging whatever the build type, a subproject
# included, as GAOL_DEBUG of CMake: without optimization, without NDEBUG, and
# with GAOL_DEBUGGING (GAOL v5: it defined GAOL_DEBUGGING alone, and was gone)
#
# Brought in as a subproject, GAOL is built in release by default, as CMake and
# configure build it brought into another project (GAOL v5). meson 1.8.4 and
# later give a subproject its own default build type, release here; earlier
# ones give it the build type of the project, without optimization in meson's
# default, debug, and before 1.8 with GAOL_DEBUGGING too, while 1.8.0 to 1.8.3
# have get_option('buildtype') read the release of GAOL: the options
# optimization and debug tell the build type of the project there. A
# subproject cannot tell meson's default from a --buildtype=debug asked for:
# where they are those of debug, the libraries of GAOL and CORE-MATH are
# compiled as in release (override_options, gaol/meson.build), and in the
# release of the project with NDEBUG, which the b_ndebug=if-release of
# default_options gives where they apply. Not with Visual C++ before meson
# 0.57, whose build type debug gives /RTC1, which cl refuses with the /O2 of
# optimization=3, and whose C runtime follows the build type of the target.
if get_option('enable-debug')
  gaol_build_options = ['optimization=0', 'debug=true', 'b_ndebug=false']
  debug = true
elif meson.is_subproject() and meson.version().version_compare('<1.8.4') and not (msvc and meson.version().version_compare('<0.57'))
  debug = false
  release = get_option('optimization') == '3' and not get_option('debug')
  if get_option('optimization') == '0' and get_option('debug')
    gaol_build_options = ['optimization=3', 'debug=false', 'b_ndebug=true']
    release = true
  elif release
    gaol_build_options = ['b_ndebug=true']
  endif
endif
# The options of the libraries of GAOL, C++ ones too
gaol_lib_options = gaol_build_options
if clang_msvc
  gaol_lib_options += ['cpp_std=c++14']
endif
# The mathematical library
#
# GAOL bounds every one of its elementary functions with CORE-MATH
# (https://core-math.gitlabpages.inria.fr, MIT licence), whose sources are in
# 3rd/math-core and are compiled into libgaol itself (gaol/meson.build): there
# is no library to find, to build apart or to link along with GAOL.
message('Elementary functions: CORE-MATH, from 3rd/math-core (correctly rounded)')

doc = get_option('with-doc')
# The unit tests of tests/ and the examples of examples/, as WITH_TESTS and
# WITH_EXAMPLES of CMake, --with-tests and --with-examples of configure (GAOL
# v5; with-test before)
build_tests = get_option('with-tests')
build_examples = get_option('with-examples')

# No math library of the system (GAOL v5): GAOL and CORE-MATH still call its
# functions (those of <fenv.h>, sqrt, floor, round, fma where the processor has
# no such instruction...), which the C++ compiler links itself, as with CMake
# and configure
deps = []

os_win = host_machine.system() == 'windows'

message('CPU: ' + host_machine.cpu_family() + ' (' + host_machine.cpu() + ')')
message('OS: ' + host_machine.system())

# The processor and the system: gaol/gaol_config.h names them from the macros
# of the compiler, for the three builds alike, and every processor is accepted
# (meson.build refused every cpu() other than aarch64, x86 and x86_64, i686
# and armv7l included)

# gaol/gaol_configuration.h: the macros of the configuration of GAOL, the same
# as with CMake and configure (see doc/building.md). The checks of headers,
# functions, types and sizes nothing read are gone (GAOL v5).
conf_data = configuration_data()
conf_data.set('GAOL_MAJOR_VERSION', major_version)
conf_data.set('GAOL_MINOR_VERSION', minor_version)
conf_data.set('GAOL_MICRO_VERSION', micro_version)
conf_data.set_quoted('GAOL_VERSION', meson.project_version())

if exception
  conf_data.set('GAOL_EXCEPTIONS_ENABLED', 1)
endif
if debug
  conf_data.set('GAOL_DEBUGGING', 1)
endif
if preserve_rounding
  conf_data.set('GAOL_PRESERVE_ROUNDING', 1)
endif
# No option for the intervals of floats, gaol::intervalf and gaol::interval2f,
# unfinished, which only a developer of GAOL compiles (see gaol/gaol_config.h)
if get_option('enable-verbose-mode')
  conf_data.set('GAOL_VERBOSE_MODE', 1)
endif

# gaol/gaol_fpu.h: <fenv.h>
# Compiled, not preprocessed (has_header() runs the preprocessor, which refuses
# several -arch: a universal build of macOS would find no <fenv.h>; GAOL v5)
if cpp_comp.compiles('''
#include <fenv.h>
int main(void) { return 0; }
''', name: 'the compiler has <fenv.h>')
  conf_data.set('GAOL_HAVE_FENV_H', 1)
endif

# The compilers CMakeLists.txt and configure refuse, for the same reasons (see
# CMakeLists.txt): Clang for 32-bit ARM processors, which does not honour the
# rounding direction, and a compiler that takes -frounding-math and says it
# does not honour the rounding direction on the target ("overriding currently
# unsupported rounding mode on this target"), as Clang 14 for 64-bit ARM. Both
# the C++ compiler and the C compiler are checked: the C compiler builds
# CORE-MATH, whose bounds the C++ compiler's refusal in gaol/gaol_config.h does
# not reach (GAOL v5).
# Before them, the targets of Windows that gaol/gaol_config.h refuses when
# compiling, with what to build instead, as CMakeLists.txt refuses them (see
# there; GAOL v5): ARM64EC, Windows on 32-bit ARM with a compiler other than
# Visual C++, and mingw-w64 for 64-bit ARM of version 12 or later linked with
# msvcrt.dll (GAOL_MINGW_OWN_MATH of gaol/gaol_mingw_own_math.h, which the
# checks include). Each row: the condition, the target, the end of the name of
# the check, why, and what to build instead
refused_targets = [
    ['defined(_M_ARM64EC)',
     'ARM64EC',
     'does not target ARM64EC',
     'ARM64EC, the 64-bit ARM code of Windows that keeps the conventions of x64, is no target of GAOL: GAOL would take its paths for x64 there, which set the rounding direction through the MXCSR of the SSE instructions, not known to reach the FPCR that rounds the ARM64 instructions the code runs.',
     'Build GAOL, and the code using it, for ARM64, where GAOL computes with the NEON instructions: in the environment of vcvarsall.bat arm64 (x64_arm64 on an x64 machine), without /arm64EC in c_args and cpp_args (or CFLAGS and CXXFLAGS); with clang-cl, --target=aarch64-pc-windows-msvc rather than arm64ec-pc-windows-msvc.'],
    ['defined(_WIN32) && (defined(__arm__) || defined(_M_ARM)) && !defined(__aarch64__) && (defined(__MINGW32__) || defined(__clang__))',
     'Windows on a 32-bit ARM processor',
     'does not target Windows on a 32-bit ARM processor, or is Visual C++',
     'On 32-bit ARM processors the fma() of mingw-w64\'s own math library, which a mingw-w64 before version 12, or linked with msvcrt.dll, gives GAOL, is not fused (fmacd, which is vmla.f64, a product and a sum each rounded), and Clang, the compiler of mingw-w64 there and clang-cl, does not honour the rounding direction: the intervals GAOL computes would not enclose the values they should.',
     'Windows 11 runs on 64-bit ARM processors: build GAOL for 64-bit ARM, with MSYS2 CLANGARM64, llvm-mingw in its UCRT variant, or Visual Studio (with CMake, -A ARM64). On a processor that has 32-bit ARM only, build GAOL under Linux with GCC (armhf).'],
    ['GAOL_MINGW_OWN_MATH && defined(__aarch64__) && __MINGW64_VERSION_MAJOR >= 12',
     'this mingw-w64 for 64-bit ARM',
     'is no mingw-w64 for 64-bit ARM of version 12 or later linked with msvcrt.dll',
     'This mingw-w64, of version 12 or later and linked with msvcrt.dll rather than the UCRT, gives GAOL the fma() and round() of mingw-w64\'s own math library: on 64-bit ARM only mingw-w64 before version 12 is tested so (llvm-mingw 20230320), and no toolchain of version 12 or later linking msvcrt.dll is known to build GAOL there.',
     'Build GAOL with a mingw-w64 of version 12 or later that links the UCRT (MSYS2 CLANGARM64, or llvm-mingw in its UCRT variant), with mingw-w64 11, or with Visual Studio (with CMake, -A ARM64).']
]
foreach lang_compiler : [['C++', cpp_comp], ['C', c_comp]]
  lang_name = lang_compiler[0]
  lang_comp = lang_compiler[1]
  lang_comp_name = lang_comp.get_id() + ' ' + lang_comp.version()
  foreach refused : refused_targets
    if not lang_comp.compiles('#include "gaol/gaol_mingw_own_math.h"\n#if ' + refused[0] + '\n#error ' + refused[1]
                              + '\n#endif\nint main(void) { return 0; }\n',
                              include_directories: include_directories('.'),
                              name: 'the ' + lang_name + ' compiler ' + refused[2])
      error('GAOL cannot be built with the ' + lang_name + ' compiler ' + lang_comp_name + ' for ' + refused[1] + '.\n'
        + refused[3] + '\n' + refused[4])
    endif
  endforeach
  if not lang_comp.compiles('''
#if defined(__arm__) && !defined(__aarch64__) && defined(__clang__)
#error Clang for a 32-bit ARM processor
#endif
int main(void) { return 0; }
''', name: 'the ' + lang_name + ' compiler is not Clang for a 32-bit ARM processor')
    error('GAOL cannot be built with the ' + lang_name + ' compiler ' + lang_comp_name + ', Clang for a 32-bit ARM processor.\n'
      + 'Clang does not honour the rounding direction on 32-bit ARM processors: it does not support -frounding-math there (overriding currently unsupported rounding mode on this target) and optimizes floating-point operations as if they were always rounded to nearest. GAOL computes with the rounding direction set upward, so that the intervals it computes would not enclose the values they should (built by Clang 21, 4556 of 16000 random products, squares and cubes did not). The C compiler builds CORE-MATH and the C++ compiler the rest of GAOL: neither may be Clang there.\n'
      + 'Build GAOL with GCC, which honours the rounding direction on 32-bit ARM processors: CXX=g++ CC=gcc meson setup ...')
  endif
  if lang_comp.has_argument('-frounding-math')
    # The warning of the compiler alone made an error, as CMake and configure
    # look for its message ("unsupported rounding mode"), which compiles()
    # cannot read: Clang gives it in the group -Wunsupported-floating-point-opt
    # (Clang 11 to 15 for 64-bit ARM processors, 11 to 21 for 32-bit ones),
    # which a compiler that does not give it, as GCC, does not know. The group
    # is asked for as a warning, not as an error: the flags of the user, which
    # every check of meson compiles with, may hold -frounding-math, and the
    # warning would then have made the error refuse the group, and let the
    # compiler pass. -Werror made any warning an error, and a warning the flags
    # of the user give (-fprofile-use with GCC 15, "profile count data file not
    # found") refused the compiler with this message (GAOL v5)
    honours_args = ['-frounding-math']
    if lang_comp.has_argument('-Wunsupported-floating-point-opt')
      honours_args += ['-Werror=unsupported-floating-point-opt']
    endif
    if not lang_comp.compiles('int main(void) { return 0; }', args: honours_args,
                              name: 'the ' + lang_name + ' compiler honours the rounding direction on this target')
      error('GAOL cannot be built with the ' + lang_name + ' compiler ' + lang_comp_name + ' for this target.\n'
        + 'This compiler does not honour the rounding direction on this target, and says so of -frounding-math (overriding currently unsupported rounding mode on this target). GAOL computes with the rounding direction set upward, so that the intervals it computes would not enclose the values they should (built by Clang 14 for 64-bit ARM processors, bounds of pow() and nth_root() did not). The C compiler builds CORE-MATH and the C++ compiler the rest of GAOL: neither may be such a compiler.\n'
        + 'Build GAOL with a compiler that honours the rounding direction on this target, such as GCC or a later version of Clang (Clang 18 does on 64-bit ARM processors), for instance: CC=clang-18 CXX=clang++-18 meson setup <directory> (the clang-18 of Ubuntu 24.04, or any later version), or, where no such Clang is installed, CC=gcc CXX=g++ meson setup <directory>.')
    endif
  endif
endforeach


# The flags of interval arithmetic, each where the compiler accepts it, as
# CMakeLists.txt and configure give them: -frounding-math; -ffp-contract=off
# (without it, compilers contract a multiplication and an addition into a fused
# one as if rounding to nearest: on 64-bit ARM, -(.5*l - .5*r) and -.5*l + .5*r
# both became fnma(.5, l, .5*r), and mid() a single double); -fno-fast-math.
# interval_cpp_args and interval_c_args are those of GAOL and CORE-MATH, given to
# the libraries as their own arguments (gaol/meson.build), which meson
# puts after cpp_args, c_args, CXXFLAGS and CFLAGS, as CMake and configure put
# the flags of GAOL after those of the user: a flag of the user cannot undo
# them there (-ffp-contract=fast, -fno-rounding-math). pc_cflags is what gaol.pc
# and gaol_dep give the code using GAOL: -fno-fast-math with GCC and Clang,
# which after the flags of the project turns off -ffast-math,
# -ffinite-math-only, and -fno-honor-nans and -fno-honor-infinities of Clang,
# which no macro shows and which break the inline functions of GAOL; without
# enable-preserve-rounding, -frounding-math after it with GCC and Clang, and
# /fp:strict with Visual C++ and clang-cl, for the doubles of the program, which
# GAOL leaves rounded upward from its initialization on, and which GCC would
# otherwise compute in part when compiling, to nearest (as CMakeLists.txt gives
# them, where the reason is); and the flags of a 32-bit x86 processor below
# (GAOL v5; it was all these flags, which the project's arguments gave the tests
# and the examples too, then none but those of 32-bit x86 after #449): the tests
# and the examples are compiled with pc_cflags, without -ffp-contract=off, but
# the tests of the sources (tests/meson.build) and gaol_bench, the benchmark of
# make perf.
pc_cflags = []
interval_cpp_args = []
interval_c_args = []
foreach flag : ['-frounding-math', '-ffp-contract=off', '-fno-fast-math']
  if cpp_comp.has_argument(flag)
    interval_cpp_args += [flag]
  endif
  if c_comp.has_argument(flag)
    interval_c_args += [flag]
  endif
endforeach
if cpp_comp.get_argument_syntax() == 'gcc' and cpp_comp.has_argument('-fno-fast-math')
  pc_cflags += ['-fno-fast-math']
endif
if not preserve_rounding
  if msvc
    pc_cflags += ['/fp:strict']
  elif cpp_comp.has_argument('-frounding-math')
    pc_cflags += ['-frounding-math']
  endif
endif
# GCC and Clang take the three flags: a check that fails with them was made to
# fail by the flags given to the compiler, cpp_args, c_args, CXXFLAGS or CFLAGS
# (a warning such as "command-line option '-Wstrict-prototypes' is valid for
# C/ObjC but not for C++" fails the check of every flag), and GAOL would be
# built without them, its bounds no longer enclosing the values they should:
# GAOL is not built then, as CMake does not build it (GAOL v5: it was built so,
# with no word of it)
foreach lang_compiler : [['C++', cpp_comp, 'cpp_args or CXXFLAGS'], ['C', c_comp, 'c_args or CFLAGS']]
  lang_comp = lang_compiler[1]
  if lang_comp.get_argument_syntax() == 'gcc' and lang_comp.get_id() in ['gcc', 'clang']
    refused_flags = []
    foreach flag : ['-frounding-math', '-ffp-contract=off', '-fno-fast-math']
      if not lang_comp.has_argument(flag)
        refused_flags += [flag]
      endif
    endforeach
    if refused_flags.length() > 0
      error('The checks of the ' + lang_compiler[0] + ' compiler ' + lang_comp.get_id() + ' ' + lang_comp.version()
        + ' found that it does not take ' + ' '.join(refused_flags) + ', which every GCC and Clang take: a flag it is given, in '
        + lang_compiler[2] + ', makes the checks fail, as one it warns of ("command-line option ... is valid for ... but not for ..."; '
        + 'the output of the checks is in meson-logs/meson-log.txt). Built without these flags, GAOL would compute intervals '
        + 'that do not enclose the values they should.\n'
        + 'Take the flag out of ' + lang_compiler[2] + ' and configure again.')
    endif
  endif
endforeach
# -fno-section-anchors with GCC 12 for a 64-bit ARM target (Debian 12), as
# CMakeLists.txt gives it, where the reason is: with -frounding-math, GCC
# writes std::numeric_limits<double>::denorm_min() in a constant initializer
# as a 16-byte long double, and the constants after it in the anchor of the
# section (-fsection-anchors) are read 8 bytes too early: a constant array of
# tests/numbers.cpp was read wrongly, and the test never ended (GAOL v5)
if cpp_comp.compiles('''
#if defined(__clang__) || !defined(__GNUC__) || __GNUC__ != 12 || !defined(__aarch64__)
#error not GCC 12 for a 64-bit ARM target
#endif
int main(void) { return 0; }
''', name: 'the C++ compiler is GCC 12 for a 64-bit ARM target')
  if cpp_comp.has_argument('-fno-section-anchors')
    interval_cpp_args += ['-fno-section-anchors']
  endif
  if c_comp.has_argument('-fno-section-anchors')
    interval_c_args += ['-fno-section-anchors']
  endif
endif
# Visual C++: /fp:strict, as CMakeLists.txt gives it to GAOL and to CORE-MATH,
# without which gaol/math/gaol_double_op.h and gaol/math/gaol_core_math_port.h,
# headers of their sources, refuse to compile
if msvc
  interval_c_args += ['/fp:strict']
  interval_cpp_args += ['/fp:strict']
  # clang-cl for 32-bit x86 computes doubles on the x87 unit, even with
  # /arch:SSE2, which gaol/gaol_config.h refuses: -msse2 has it compute them
  # in SSE2, as CMakeLists.txt gives it
  if cpp_comp.get_id() == 'clang-cl' and host_machine.cpu_family() == 'x86'
    interval_c_args += ['-msse2']
    interval_cpp_args += ['-msse2']
    pc_cflags += ['-msse2']
  endif
endif

# The flags of the library alone, as CMake (GAOL_LIBRARY_FLAGS) and configure
# (GAOL_LIBRARY_CXXFLAGS) give them, not those of the tests, the examples and
# the benchmarks, which are compiled as the code using GAOL: given to the
# targets of gaol/meson.build (the static library of CORE-MATH and libgaol)
gaol_library_cpp_args = []
gaol_library_c_args = []
# The library compiled with hidden visibility, as configure builds it: GAOL's
# public declarations carry __attribute__ ((visibility("default")))
if cpp_comp.has_multi_arguments('-fvisibility-inlines-hidden', '-fvisibility=hidden')
  conf_data.set('GAOL_HAVE_VISIBILITY_OPTIONS', 1)
  gaol_library_cpp_args += ['-fvisibility-inlines-hidden', '-fvisibility=hidden']
endif
# The C sources (CORE-MATH) hidden too, as CMake builds them: the symbols of the
# shared library are the same with the three builds (GAOL v5)
if c_comp.has_argument('-fvisibility=hidden')
  gaol_library_c_args += ['-fvisibility=hidden']
endif
if cpp_comp.has_argument('-Wconversion')
  gaol_library_cpp_args += ['-Wconversion']
endif
if c_comp.has_argument('-Wconversion')
  gaol_library_c_args += ['-Wconversion']
endif
# The optimizations configure and the Release build of CMake add to -O3, in the
# release build type, where the compiler takes them, and not where enable-debug
# builds GAOL for debugging, as GAOL_DEBUG of CMake and --enable-debug of
# configure leave them out (GAOL v5: enable-debug kept them)
if release and not get_option('enable-debug')
  foreach flag : ['-funroll-loops', '-fomit-frame-pointer', '-fexpensive-optimizations']
    if cpp_comp.has_argument(flag)
      gaol_library_cpp_args += [flag]
    endif
    if c_comp.has_argument(flag)
      gaol_library_c_args += [flag]
    endif
  endforeach
endif
# -falign-functions=64, explained in CMakeLists.txt, for the library alone too,
# where the compiler takes it (gaol/meson.build)
gaol_align_cpp_args = []
gaol_align_c_args = []
if release and not get_option('enable-debug')
  if cpp_comp.has_argument('-falign-functions=64')
    gaol_align_cpp_args = ['-falign-functions=64']
  endif
  if c_comp.has_argument('-falign-functions=64')
    gaol_align_c_args = ['-falign-functions=64']
  endif
endif

# On x86 processors (the target of the compiler, as CMakeLists.txt and
# configure): the intervals are computed with SSE2 instructions
# (gaol_interval_sse_impl.h), -msse3 is given where the compiler takes it, and on
# 32-bit x86 the doubles are computed with SSE2
# (-mfpmath=sse) rather than on the x87 unit, where CORE-MATH rounds some
# results twice and some bounds are wrong (see CMakeLists.txt), but for a
# processor without SSE2 (above, GAOL v5). Visual C++
# and clang-cl take the SSE2 intervals on x64, where no flag is to be given
# (cl does not know -msse2; GAOL v5). On 32-bit Windows, where the memory of
# new is aligned on 8 bytes and an SSE2 interval needs 16, the SSE2 intervals
# need the compiler to ask for aligned memory, in GAOL and in the code using it:
# -faligned-new=8 with GCC and Clang, as CMakeLists.txt gives it (GAOL v5).
# Visual C++ and clang-cl have no such flag: their intervals keep their bounds
# as two doubles, which need 8 bytes only (GAOL_SSE2_UNALIGNED_STORAGE of
# gaol/gaol_config.h). A compiler of another kind that does not take the flag
# keeps the FPU intervals.
use_sse2 = false
aligned_new_args = []
x86_args = []
target_x86 = false
target_x86_32 = false
if universal
  # The SSE2 and NEON intervals of a universal build (see above)
  if simd and universal_archs.contains('x86_64')
    conf_data.set('GAOL_UNIVERSAL_SSE2', 1)
  endif
  if simd and universal_archs.contains('arm64')
    conf_data.set('GAOL_UNIVERSAL_NEON', 1)
  endif
else
  target_x86 = cpp_comp.compiles('''
#if !(defined(__i386__) || defined(__x86_64__) || defined(_M_IX86) || defined(_M_X64))
#error not an x86 processor
#endif
int main() { return 0; }
''', name: 'the target is an x86 processor')
  target_x86_32 = cpp_comp.compiles('''
#if !(defined(__i386__) || defined(_M_IX86))
#error not a 32-bit x86 processor
#endif
int main() { return 0; }
''', name: 'the target is a 32-bit x86 processor')
endif
# On a 32-bit x86 processor without SSE2 (GAOL v5), the doubles are computed on
# the x87 unit, with GCC and -ffloat-store (below) or with Visual C++ and
# /arch:IA32 (GAOL_USING_X87_UNIT, see CMakeLists.txt): when the machine
# building does not run a program compiled for SSE2, or on enable-sse2=false, a
# setting of the developers (GAOL_SSE2=OFF of CMake; true keeps SSE2 on a
# machine without it). In a cross build, SSE2 stays.
use_x87 = false
sse2_setting = get_option('enable-sse2')
if target_x86_32
  if sse2_setting == 'false'
    use_x87 = true
    message('Doubles computed on the x87 unit: enable-sse2=false')
  elif sse2_setting == 'auto' and not meson.is_cross_build()
    sse2_run_args = msvc ? ['/arch:SSE2'] : ['-msse2', '-mfpmath=sse']
    # After a program without SSE2: where none runs (a runtime library missing),
    # SSE2 stays, as in a cross build (see CMakeLists.txt). Not for clang-cl,
    # which CMake does not check either
    plain_run = cpp_comp.run('int main() { volatile double a = 1.0; return a == 1.0 ? 0 : 1; }',
                             name: 'this machine runs a program')
    if (plain_run.compiled() and plain_run.returncode() == 0) and (cpp_comp.get_id() == 'msvc' or (not msvc and cpp_comp.has_multi_arguments(sse2_run_args)))
      sse2_run = cpp_comp.run('''
#include <emmintrin.h>
int main() {
  volatile double a = 1.0, b = 0.5;
  return _mm_cvtsd_f64(_mm_add_sd(_mm_set_sd(a), _mm_set_sd(b))) == 1.5 ? 0 : 1;
}
''', args: sse2_run_args, name: 'this machine runs a program compiled for SSE2')
      if not (sse2_run.compiled() and sse2_run.returncode() == 0)
        use_x87 = true
        message('Doubles computed on the x87 unit: this machine does not run a program compiled with ' + ' '.join(sse2_run_args))
      endif
    endif
  endif
elif sse2_setting == 'false'
  warning('enable-sse2=false is read on a 32-bit x86 target only, and this one is not: it changes nothing')
endif
if use_x87
  if msvc and cpp_comp.get_id() != 'msvc'
    error('enable-sse2=false: clang-cl does not compute GAOL\'s doubles on the x87 unit, which Visual C++ (cl) and GCC do (/arch:IA32 with cl)')
  elif not msvc and (cpp_comp.get_id() != 'gcc' or c_comp.get_id() != 'gcc' or os_win or host_machine.system() == 'cygwin')
    error('GAOL computes its doubles on the x87 unit of a 32-bit x86 processor without SSE2 with GCC only, and not with MinGW-w64 or Cygwin: Clang ignores -ffloat-store, which rounds each double variable to a double there, and no job of the continuous integration runs MinGW-w64 or Cygwin there. Build GAOL with GCC, or for a processor with SSE2.')
  endif
  x86_args = msvc ? ['/arch:IA32'] : ['-mfpmath=387']
  interval_c_args += x86_args
  interval_cpp_args += x86_args
  # And -ffloat-store for the code using GAOL with GCC, so that it computes its
  # doubles as GAOL does (-ffloat-store of GAOL's sources is given below);
  # -fexcess-precision=fast, without which GCC 13 and later keep the temporaries
  # in long double in the strict modes of C++ (see CMakeLists.txt)
  pc_cflags += msvc ? x86_args : x86_args + ['-ffloat-store']
  if not msvc
    if cpp_comp.has_argument('-fexcess-precision=fast')
      interval_cpp_args += ['-fexcess-precision=fast']
      pc_cflags += ['-fexcess-precision=fast']
    endif
    if c_comp.has_argument('-fexcess-precision=fast')
      interval_c_args += ['-fexcess-precision=fast']
    endif
  endif
  conf_data.set('GAOL_USING_X87_UNIT', 1)
  if msvc
    # Visual C++ has no -ffloat-store (see CMakeLists.txt)
    warning('With Visual C++ (/arch:IA32), which has no -ffloat-store, the x87 unit keeps the intermediate values of an expression with its 15-bit exponent: at the edges of the range of the doubles (subnormal numbers, results beyond DBL_MAX, integer powers beyond 2^64), some functions give wrong values, whose bounds may not enclose the exact results (cancel_minus() and cancel_plus() next to DBL_MAX, the floors of the division of a subnormal by pi, pown() beyond the long longs, atan2_rel()). Build GAOL with GCC, or for a processor with SSE2, where they are right.')
  endif
  warning('GAOL computes its doubles on the x87 unit, for a 32-bit x86 processor without SSE2: on this kind of processor, nothing ensures that every interval GAOL computes is the tightest one (results rounded to nearest are rounded twice, in the registers of the x87 unit and then to a double). Built for a processor with SSE2, GAOL computes with SSE2.')
endif
if target_x86
  if target_x86_32 and not use_x87 and cpp_comp.has_multi_arguments('-msse2', '-mfpmath=sse')
    x86_args = ['-msse2', '-mfpmath=sse']
    interval_c_args += x86_args
    interval_cpp_args += x86_args
    pc_cflags += x86_args
  endif
  sse2_possible = simd and not use_x87
  if simd and target_x86_32 and os_win
    # Visual C++, clang-cl, and Clang with its driver for a target of Visual C++
    # (msvc is false for it): the macro tells, as it tells the STL
    simulates_msvc = msvc or clang_msvc
    if simulates_msvc
      message('SSE2 intervals on 32-bit Windows with Visual C++ and the compilers that simulate it (clang-cl...): the bounds are two doubles, loaded unaligned, and need no aligned memory')
    elif cpp_comp.has_argument('-faligned-new=8')
      aligned_new_args = ['-faligned-new=8']
    else
      sse2_possible = false
      message('SSE2 intervals left out on 32-bit Windows: the compiler cannot be told to ask for the aligned memory they need (-faligned-new=8)')
    endif
  endif
  if sse2_possible
    if msvc
      use_sse2 = true
      conf_data.set('GAOL_USING_SSE2_INSTRUCTIONS', 1)
    elif cpp_comp.has_argument('-msse2')
      use_sse2 = true
      conf_data.set('GAOL_USING_SSE2_INSTRUCTIONS', 1)
      interval_cpp_args += ['-msse2']
      # And the C sources, those of CORE-MATH, as CMake gives them (GAOL v5)
      if c_comp.has_argument('-msse2')
        interval_c_args += ['-msse2']
      endif
      if cpp_comp.has_argument('-msse3')
        conf_data.set('GAOL_USING_SSE3_INSTRUCTIONS', 1)
        interval_cpp_args += ['-msse3']
        if c_comp.has_argument('-msse3')
          interval_c_args += ['-msse3']
        endif
      endif
    endif
  endif
  # The aligned memory, for the code of C++ only, GAOL's and the code using it
  # (gaol_dep, gaol.pc)
  if use_sse2 and aligned_new_args.length() > 0
    interval_cpp_args += aligned_new_args
    pc_cflags += aligned_new_args
  endif
endif

# On 64-bit ARM processors, with enable-simd (GAOL v5), the intervals are
# computed with NEON instructions (gaol_interval_neon.h), as CMakeLists.txt and
# configure do (see CMakeLists.txt). Where the test below
# compiles, whatever the processor of the machine building: every compiler of
# AArch64, GCC, Clang and AppleClang, clang-cl and the Clang of MinGW-w64 and
# MSYS2 included (GAOL v5), with the intrinsics of <arm_neon.h> and the
# registers of the rounding mode. NEON needs no flag. Visual C++ (cl) has
# _ReadStatusReg() and _WriteStatusReg() for the registers, and a test of its
# own. Not for 32-bit ARM or x86, where the intervals are computed with the FPU
# or, on x86, with SSE2. The refusals above (Clang 14, Clang on 32-bit ARM)
# come first. The program is the same as that of CMakeLists.txt (and configure,
# for GCC and Clang: it does not build with Visual C++); the flags of interval
# arithmetic are given to it.
use_neon = false
if arm64 and cpp_comp.get_id() == 'msvc'
  use_neon = cpp_comp.compiles('''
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
}
''', args: interval_cpp_args, name: 'Visual C++ takes the NEON intrinsics and the registers of the rounding mode for a 64-bit ARM target')
elif arm64
  use_neon = cpp_comp.compiles('''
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
}
''', args: interval_cpp_args, name: 'the compiler takes the NEON intrinsics and the registers of the rounding mode for a 64-bit ARM target')
endif
if use_neon
  conf_data.set('GAOL_USING_NEON_INSTRUCTIONS', 1)
endif

# enable-prefer-avx512: the AVX-512 path of +, -, *, /, sqr, sqrt and, with
# FMA, the integer powers beyond 1 and -1 within the range of their kernel
# (doc/using.md), as CMakeLists.txt and configure take it (see CMakeLists.txt).
# The compiler has to accept its instructions in a function with
# __attribute__((target("avx512f"))) and __builtin_cpu_supports(), which GCC
# and Clang on x86-64 do, but GCC for Windows, which does not align the stack
# for AVX-512 (see CMakeLists.txt): no flag, the attribute is per function.
# Visual C++ and clang-cl for x64 take it too (GAOL v5), with cpuid and xgetbv
# for __builtin_cpu_supports() and no attribute for Visual C++ (see
# CMakeLists.txt). The path is taken where the machine building runs it
# (GAOL_AVX512_ARITHMETIC below).
avx512_msvc_probe = '''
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
      return _mm_cvtsd_f64(_mm512_castpd512_pd128(
          _mm512_add_round_pd(x, y, _MM_FROUND_TO_POS_INF | _MM_FROUND_NO_EXC)));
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
'''
have_avx512_target = false
if use_sse2 and host_machine.cpu_family() == 'x86_64'
  if msvc
    avx512_target_source = avx512_msvc_probe + '''
    int main() { return cpu_runs_avx512f() ? 0 : 1; }'''
  else
    # Not x32 (__ILP32__, 32-bit pointers), which cpu_family() calls x86_64 too,
    # as CMake (CMAKE_SIZEOF_VOID_P) and configure (GAOL v5: x32 took the path)
    avx512_target_source = '''
    #if defined(__ILP32__)
    #error not the 64-bit ABI of x86-64
    #endif
    #if (defined(_WIN32) || defined(__CYGWIN__)) && defined(__GNUC__) && !defined(__clang__)
    #error GCC for Windows does not align the stack for AVX-512
    #endif
    #include <immintrin.h>
    __attribute__((target("avx512f"))) double er_add(double a, double b)
    {
      const __m512d x = _mm512_set1_pd(a);
      const __m512d y = _mm512_set1_pd(b);
      return _mm_cvtsd_f64(_mm512_castpd512_pd128(
          _mm512_add_round_pd(x, y, _MM_FROUND_TO_POS_INF | _MM_FROUND_NO_EXC)));
    }
    int main() { return __builtin_cpu_supports("avx512f") != 0 ? 0 : 1; }'''
  endif
  # Linked, not only compiled: __builtin_cpu_supports() needs __cpu_model,
  # which the link finds in the library of the compiler (GAOL v5; CMake links
  # it too)
  if cpp_comp.links(avx512_target_source, name: 'the compiler takes the AVX-512 path (linked)')
    have_avx512_target = true
    conf_data.set('GAOL_HAVE_AVX512_TARGET', 1)
  endif
endif
# The path is asked for when enable-prefer-avx512 is true, or when it is
# auto, its default, and enable-preserve-rounding is true, which the path
# relieves of the store of the rounding direction every operation pays, and
# the compiler takes the path; false refuses it, as -DGAOL_PREFER_AVX512=OFF
# and --disable-prefer-avx512 do. It is no option of the user (GAOL v5; the
# build decides, as CMakeLists.txt says, from the measures of doc/simd.md): with
# enable-preserve-rounding every operation gains, and without it they cost, so
# it follows enable-preserve-rounding; true and false are settings of the
# developers, and of the users who build a package for any processor. The
# option was a boolean, whose false could not be told from the default: under
# enable-preserve-rounding, meson kept the path where CMake and configure let it
# go, which, chosen when GAOL is configured, makes on a machine with the AVX-512
# instructions a library that needs them (GAOL v5)
if prefer_avx512_requested and not have_avx512_target
  error('GAOL_PREFER_AVX512 takes the SSE2 intervals of x86-64, with Clang, Visual C++, or GCC except on Windows (MinGW-w64, Cygwin)')
endif
prefer_avx512 = prefer_avx512_requested or (prefer_avx512_option == 'auto' and preserve_rounding and have_avx512_target)
if prefer_avx512
  conf_data.set('GAOL_PREFER_AVX512', 1)
endif
# GAOL_AVX512_ARITHMETIC: +, -, *, /, sqr, sqrt and, with FMA, the integer
# powers beyond 1 and -1 within the range of their kernel (doc/using.md) take
# the AVX-512 path, as CMakeLists.txt decides it: enable-prefer-avx512, a
# compiler that takes the path, and a machine building that runs it, never in a
# cross build. The library then needs a processor with the AVX-512 instructions,
# and the operations test nothing as they run (GAOL v5)
avx512_taken = false
if prefer_avx512
  if meson.is_cross_build() or get_option('machine-runs-avx512')
    # No program can be run: the path is left out, unless machine-runs-avx512
    # says that the machine running GAOL runs it (GAOL_MACHINE_RUNS_AVX512 of
    # CMake). Given in a native build too, it is taken without running the
    # check, as by CMake and configure, for a machine under an emulator such as
    # Intel SDE (GAOL v5: it was read in a cross build only)
    avx512_taken = get_option('machine-runs-avx512')
  else
    if msvc
      avx512_run_source = avx512_msvc_probe + '''
    int main()
    {
      volatile double one = 1.0, tiny = 8.67361737988403547205962240695953369140625e-19;
      return cpu_runs_avx512f() && er_add(one, tiny) > 1.0 ? 0 : 1;
    }'''
    else
      avx512_run_source = '''
    #include <immintrin.h>
    __attribute__((target("avx512f"))) double er_add(double a, double b)
    {
      const __m512d x = _mm512_set1_pd(a);
      const __m512d y = _mm512_set1_pd(b);
      return _mm_cvtsd_f64(_mm512_castpd512_pd128(
          _mm512_add_round_pd(x, y, _MM_FROUND_TO_POS_INF | _MM_FROUND_NO_EXC)));
    }
    int main()
    {
      volatile double one = 1.0, tiny = 8.67361737988403547205962240695953369140625e-19;
      return __builtin_cpu_supports("avx512f") != 0 && er_add(one, tiny) > 1.0 ? 0 : 1;
    }'''
    endif
    avx512_run = cpp_comp.run(avx512_run_source, name: 'this machine runs the AVX-512 instructions')
    avx512_taken = avx512_run.compiled() and avx512_run.returncode() == 0
  endif
  if avx512_taken
    conf_data.set('GAOL_AVX512_ARITHMETIC', 1)
  else
    message('The AVX-512 path left out: this machine does not run the AVX-512 instructions, or GAOL is cross-compiled')
  endif
endif
# enable-fma: the fused multiply-add instructions of the processor, as
# CMakeLists.txt and configure take them (see CMakeLists.txt): /arch:AVX2 with
# Visual C++ for x64 alone, not for 32-bit x86, where it breaks the rounding
# direction, nor for 64-bit ARM, where clang-cl takes it and ignores it; -mfma
# on x86, where it defines __FMA__, but with GCC for Windows (MinGW, Cygwin),
# which does not align the stack for the 256-bit registers of the AVX that
# -mfma turns on (GCC bug 54412): -mfma -mprefer-vector-width=128 there, for
# x86-64 and 32-bit x86, which keeps the vectorizer to the 128-bit registers;
# -mfpu=neon-vfpv4 -mfloat-abi=hard on 32-bit ARM, where FMA is not
# on already. Given to the C and C++ sources (GAOL, CORE-MATH), and no longer to
# the code using GAOL (GAOL v5). -ffp-contract=off
# stays. Left out where the machine building does not run a program compiled
# with them, but when cross-compiling (see CMakeLists.txt: macOS 14 under
# Rosetta).
#
# There is no option of the user (GAOL v5; enable-fma was one, true by default):
# the instructions are taken whenever the machine building runs a program
# compiled with them, which a program compiled and run tells. enable-fma=false,
# a setting of the developers, leaves them out, for a library for any processor
# of the architecture. In a cross build no program can be run, and they are left
# out, unless machine-runs-fma=true says that the machine running GAOL has them
# (GAOL_MACHINE_RUNS_FMA of CMake).
fma_args = []
if get_option('enable-fma') and universal
  message('Fused multiply-add instructions left out: universal build of macOS, -mfma fails for its arm64 part, which has them without a flag')
elif get_option('enable-fma') and use_x87
  # They compute in the SSE registers, which a processor without SSE2 has not
  # (GAOL v5, see CMakeLists.txt)
  message('Fused multiply-add instructions left out: the doubles are computed on the x87 unit')
elif get_option('enable-fma')
  if msvc
    msvc_x64 = cpp_comp.compiles('''
    #if !defined(_M_X64) || defined(_M_ARM64EC)
    #error not x64
    #endif
    int main() { return 0; }
    ''', name: 'the target is x64 (Visual C++)')
    if msvc_x64 and cpp_comp.has_argument('/arch:AVX2') and c_comp.has_argument('/arch:AVX2')
      fma_args = ['/arch:AVX2']
    endif
  else
    mingw_gcc = cpp_comp.compiles('''
    #if !((defined(_WIN32) || defined(__CYGWIN__)) && defined(__GNUC__) && !defined(__clang__))
    #error not GCC for Windows
    #endif
    int main() { return 0; }
    ''', name: 'GCC for Windows')
    fma_check = '''
    #if !defined(@0@)
    #error no fused multiply-add instructions
    #endif
    int main() { return 0; }
    '''
    if mingw_gcc
      mingw_x86 = cpp_comp.compiles('''
      #if !defined(__x86_64__) && !defined(__i386__)
      #error not an x86 target
      #endif
      int main() { return 0; }
      ''', name: 'the target is x86')
      # Both options, or none: -mfma alone lets GCC spill 256-bit registers to
      # a stack it does not align on Windows (see CMakeLists.txt)
      mingw_args = ['-mfma', '-mprefer-vector-width=128']
      if not mingw_x86
        message('Fused multiply-add instructions left out: GCC for Windows takes them for x86 only')
      elif cpp_comp.links(fma_check.format('__FMA__'), args: mingw_args, name: '-mfma -mprefer-vector-width=128 gives the fused multiply-add instructions (C++)') and c_comp.links(fma_check.format('__FMA__'), args: mingw_args, name: '-mfma -mprefer-vector-width=128 gives the fused multiply-add instructions (C)')
        fma_args = mingw_args
      else
        message('Fused multiply-add instructions left out: this GCC for Windows takes no -mfma -mprefer-vector-width=128 (the option is from GCC 8), and -mfma alone leaves its 256-bit registers on a stack it does not align')
      endif
    elif cpp_comp.links(fma_check.format('__FMA__'), args: ['-mfma'], name: '-mfma gives the fused multiply-add instructions (C++)') and c_comp.links(fma_check.format('__FMA__'), args: ['-mfma'], name: '-mfma gives the fused multiply-add instructions (C)')
      fma_args = ['-mfma']
    else
      arm32_without_fma = cpp_comp.compiles('''
      #if !defined(__arm__) || defined(__ARM_FEATURE_FMA)
      #error not a 32-bit ARM target without FMA
      #endif
      int main() { return 0; }
      ''', name: 'a 32-bit ARM target without FMA')
      arm_args = ['-mfpu=neon-vfpv4', '-mfloat-abi=hard']
      if arm32_without_fma and cpp_comp.links(fma_check.format('__ARM_FEATURE_FMA'), args: arm_args, name: '-mfpu=neon-vfpv4 gives the fused multiply-add instructions (C++)') and c_comp.links(fma_check.format('__ARM_FEATURE_FMA'), args: arm_args, name: '-mfpu=neon-vfpv4 gives the fused multiply-add instructions (C)')
        fma_args = arm_args
      endif
    endif
  endif
  if fma_args.length() > 0 and meson.is_cross_build() and not get_option('machine-runs-fma')
    message('Fused multiply-add instructions left out: cross-compiling, a program compiled with ' + ' '.join(fma_args) + ' cannot be run here (-Dmachine-runs-fma=true says that the machine running GAOL has them)')
    fma_args = []
  elif fma_args.length() > 0 and not meson.is_cross_build() and not get_option('machine-runs-fma')
    # machine-runs-fma=true in a native build takes the instructions without
    # running the check, as CMake and configure do (GAOL v5)
    # fma(a, b, -1) is -2^-60 exactly, which a product rounded first gives as 0.
    # __builtin_fma, not std::fma: the test is built without optimization, and
    # std::fma is then a call of the fma() of the library, which is not the
    # instruction to run (and that of Cygwin gives 0: GAOL v5). Visual C++ and
    # clang-cl for x64 run the intrinsic of the instruction (see CMakeLists.txt)
    fma_run = cpp_comp.run('''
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
    }
    ''', args: fma_args, name: 'this machine runs a program compiled with ' + ' '.join(fma_args))
    if not (fma_run.compiled() and fma_run.returncode() == 0)
      message('Fused multiply-add instructions left out: this machine does not run a program compiled with ' + ' '.join(fma_args))
      fma_args = []
    endif
  endif
  if fma_args.length() > 0
    interval_c_args += fma_args
    interval_cpp_args += fma_args
  endif
endif
message('Fused multiply-add flags: ' + ' '.join(fma_args))
# GAOL_USING_FMA_INSTRUCTIONS: the library compiled for x86 with -mfma or
# /arch:AVX2 runs only on a processor that has the instructions, and gaol_fma()
# of gaol/core/gaol_interval_core.h is then the instruction in an asm statement
# of the code using GAOL (GAOL v5; see CMakeLists.txt, which checks it the same
# way: a flag a compiler takes may still give it no instruction, as
# /arch:AVX2 did not to clang-cl for 64-bit ARM, which no longer gets it)
if (fma_args.contains('-mfma') or fma_args.contains('/arch:AVX2')) and cpp_comp.compiles('''
    #if !(defined(__x86_64__) || defined(__i386__) || defined(_M_X64) || defined(_M_IX86)) || !(defined(__FMA__) || defined(__AVX2__))
    #error the library is not compiled for x86 with the fused multiply-add instructions
    #endif
    int main() { return 0; }
    ''', args: interval_c_args + fma_args, name: 'the library is compiled for x86 with the fused multiply-add instructions')
  conf_data.set('GAOL_USING_FMA_INSTRUCTIONS', 1)
endif

# -ffloat-store only where doubles are still computed on the x87 unit
# (FLT_EVAL_METHOD not 0), whose 80-bit registers keep more digits than a
# double (as CMakeLists.txt): checked with the flags of 32-bit x86 above
float_store_needed = cpp_comp.compiles('''
  #include <cfloat>
  #if defined(FLT_EVAL_METHOD) && FLT_EVAL_METHOD == 0
  #error doubles are computed in double precision
  #endif
  int main() { return 0; }
''', args: x86_args, name: 'doubles computed in extended precision')
if float_store_needed and cpp_comp.has_argument('-ffloat-store')
  interval_c_args += ['-ffloat-store']
  interval_cpp_args += ['-ffloat-store']
endif

# The 128-bit integer of the accurate phases of CORE-MATH and of GAOL's exact
# products (gaol/math/gaol_u128.h): the type of the compiler where it has one,
# else two 64-bit halves, which gaol_u128.h takes by itself (Visual C++ and the
# 32-bit targets of GCC). The check asks that header, as CMakeLists.txt does,
# and says which; -Dc_args=-DGAOL_U128_FORCE_EMULATION=1 and -Dcpp_args=...
# have the halves where the compiler has a type, a setting of the developers
# (GAOL v5).
has_u128 = cpp_comp.compiles('''
#include "gaol/math/gaol_u128.h"
#if !GAOL_U128_NATIVE
#error the compiler has no 128-bit integer type
#endif
int main() { return 0; }
''', include_directories: include_directories('.'), name: 'the compiler has a 128-bit integer type')
if not has_u128
  message('128-bit integer: the two halves of gaol/math/gaol_u128.h, as with Visual C++ and on a 32-bit target')
endif

# enable-coverage: GAOL and its tests compiled with the counters of gcov
# (--coverage), and the target gaol-coverage, which runs the tests and writes the
# report in coverage/ with gcovr, as the target coverage of CMake and configure
# (GAOL v5; meson keeps the name coverage for its own report of b_coverage). GCC and Clang only; the build should be the Debug one
# for the counts to follow the source.
coverage = get_option('enable-coverage')
if coverage
  if not (cpp_comp.get_id() in ['gcc', 'clang'])
    error('enable-coverage needs GCC or Clang, and this build uses ' + cpp_comp.get_id())
  endif
  if not debug
    warning('enable-coverage without --buildtype=debug: the optimizations move the code around, and the counts no longer follow the source')
  endif
  add_project_arguments(['--coverage', '-fprofile-update=atomic'], language: ['c', 'cpp'])
  add_project_link_arguments(['--coverage'], language: ['c', 'cpp'])
endif

subdir('gaol')

# make test and make check, as with CMake and configure (GAOL v5): the unit
# tests are in the suite unit, the examples in the suite examples.
#   meson test -C <build>            the unit tests (make test; ninja test)
#   meson test -C <build> --setup check, or ninja -C <build> check
#                                    the tests and the examples (make check)
check_targets = []
if build_tests
  subdir('tests')
endif
if build_examples
  subdir('examples')
endif
# Not in a subproject, whose default test setup would be the project's, which
# may have one of its own, and would leave out its tests of a suite examples;
# nor its target check, which names the build directory of the project (GAOL v5)
if meson.is_subproject()
elif meson.version().version_compare('>=0.57')
  add_test_setup('unit', exclude_suites: ['examples'], is_default: true)
  add_test_setup('check')
else
  message('meson ' + meson.version() + ': meson test and ninja test run the examples too (meson test --suite unit runs the unit tests only)')
endif
if (build_tests or build_examples) and not meson.is_subproject()
  run_target('check',
    command: [find_program('meson'), 'test', '-C', meson.current_build_dir(), '--no-rebuild', '--print-errorlogs']
             + (meson.version().version_compare('>=0.57') ? ['--setup', 'check'] : []),
    depends: check_targets)
endif

# The target gaol-coverage (enable-coverage; meson keeps the name coverage for
# its own report of b_coverage): the tests run and gcovr writes
# coverage/coverage.html and the page of conclusions coverage/README.md. GAOL's
# own sources (gaol/) are counted apart from those of CORE-MATH (3rd/math-core),
# whose accurate phases are reached by a handful of arguments in a million; the
# raw data of gcovr (coverage.json) is written in the build directory. The tests
# are those of the suite check (all of them, the examples too) where meson has
# test setups (0.57 and later)
if coverage and not meson.is_subproject()
  gcovr = find_program('gcovr')
  python3 = find_program('python3')
  coverage_setup = meson.version().version_compare('>=0.57') ? ['--setup', 'check'] : []
  run_target('gaol-coverage',
    command: [find_program('sh'), '-c',
      'cd "$2" && find . -name "*.gcda" -delete && "$1" test -C "$2" --no-rebuild --print-errorlogs ' + ' '.join(coverage_setup)
      + ' && mkdir -p "$3/coverage" && "$4" --root "$3" --gcov-ignore-errors=no_working_dir_found --merge-mode-functions=merge-use-line-min'
      + ' --filter "$3/gaol/" --filter "$3/3rd/math-core/" --html --html-self-contained'
      + ' --html-title "Coverage of GAOL" --output "$3/coverage/coverage.html" --json coverage.json --print-summary .'
      + ' && "$5" "$3/coverage/coverage_summary.py" coverage.json "$3/coverage/README.md"',
      'sh', find_program('meson'), meson.current_build_dir(), meson.current_source_dir(), gcovr, python3],
    depends: check_targets)
endif

# make perf, as with CMake and configure: GAOL v5 measured on the benchmark of
# doc/compare/performance.md, whose tables, the operations and the ten long
# lines of doc/compare/code/run_lines.sh, get its new times (see
# doc/compare/code/run_perf.sh). Linux and macOS, with bash, and not with
# enable-debug, which would measure GAOL built for debugging (GAOL v5). The
# program, gaol_bench, is a target of its own, not built by default, on every
# system, as with CMake and configure, where .github/scripts/performance-ab.sh
# builds it, with the flags of interval arithmetic and the fused multiply-add
# instructions, which gaol_dep no longer gives but -fno-fast-math and
# -frounding-math (GAOL v5), as
# doc/compare/code/env.sh gives them to the programs of the benchmark.
bash = find_program('bash', required: false)
if not get_option('enable-debug')
  bench_dir = meson.current_source_dir() + '/doc/compare/code'
  gaol_bench = executable('gaol_bench', bench_dir + '/bench_gaol.cpp',
    include_directories: include_directories('.', 'doc/compare/code'),
    cpp_args: pc_cflags + interval_cpp_args + ['-DGAOL_BENCH_NAME="gaol5"'],
    link_with: gaollib_static,
    dependencies: deps,
    build_by_default: false)
  if host_machine.system() in ['linux', 'darwin'] and bash.found()
    run_target('perf',
      command: [bash, bench_dir + '/run_perf.sh', gaol_bench.full_path(),
                'meson ' + get_option('buildtype'), ' '.join(cpp_comp.cmd_array())],
      depends: gaol_bench)
  endif
endif

# make parser, as with CMake and configure: the lexer and the parser
# regenerated in the sources with the flex and the bison of the system (see
# gaol/parser/regenerate_parser.sh) (GAOL v5)
run_target('parser', command: [find_program('sh'), files('gaol/parser/regenerate_parser.sh')])

if doc
  subdir('manual')
endif

# The licences, in share/doc/gaol, as CMake and make install put them: GAOL,
# under the GNU LGPL v2 (COPYING.LIB), and the functions of CORE-MATH compiled
# into libgaol, under the MIT licence, whose notice goes with every copy
# (GAOL v5)
install_data('COPYING.LIB', install_dir: get_option('datadir') / 'doc' / 'gaol')
install_data('3rd/math-core/LICENSE', install_dir: get_option('datadir') / 'doc' / 'gaol',
  rename: ['LICENSE.CORE-MATH'])

## The pkg-config file (pkg-config --cflags --libs gaol): the include directory and
## the library, -fno-fast-math with GCC and Clang, -frounding-math (/fp:strict
## with Visual C++ and clang-cl) without enable-preserve-rounding, and on 32-bit
## x86 the flags that the headers need (GAOL v5; it gave the flags of interval
## arithmetic).
## In a meson project: gaol_dep = dependency('gaol')
pkg = import('pkgconfig')
pkg.generate(
  libraries: [gaollib],
  name: 'gaol',
  description: 'GAOL, Not Just Another Interval Library',
  url: gaol_url,
  extra_cflags: pc_cflags,
)

summary({
  'Version': meson.project_version(),
  'Bug reports': gaol_bug_report,
  'Home page': gaol_url,
  'Debug (GAOL_DEBUGGING)': debug,
  'Coverage': coverage,
  'Universal build of macOS': universal ? ' '.join(universal_archs) : 'no',
  'Preserve rounding': preserve_rounding,
  'AVX-512 path taken': avx512_taken,
  'SSE2 intervals': use_sse2,
  'NEON intervals': use_neon,
  'Fused multiply-add': ' '.join(fma_args),
  '128-bit integer type': has_u128,
  'Unit tests': build_tests,
  'Examples': build_examples,
})
