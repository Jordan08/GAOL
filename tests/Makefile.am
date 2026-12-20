# The unit tests of GAOL (GAOL v5), as tests/CMakeLists.txt builds them
#
# ./configure --with-tests builds them with GAOL (make), and make check and
# make test run them (see ../Makefile.am). They are compiled as any code using
# GAOL, without the flags of interval arithmetic that configure gives the library
# (GAOL_USER_CXXFLAGS, for CXXFLAGS, and GAOL_PC_CFLAGS, the flags of gaol.pc,
# -fno-fast-math, -frounding-math without --enable-preserve-rounding and those
# of 32-bit x86, after them; GAOL v5), but the four
# that call its sources and its headers
# that are not installed (GAOL_INTERVAL_CXXFLAGS, see CMakeLists.txt), in C++17
# for the hexadecimal floating literals of the tests (those of gaol_tests.h,
# which all but u128.cpp include, of the *_values.h, and of several of the
# programs; see CMakeLists.txt), with -Wno-psabi where the compiler takes it
# (GAOL_TESTS_CXXFLAGS, see CMakeLists.txt), and linked with the static
# libgaol just built (-static: a libtool library not installed, which makes it
# take the static library where one is built; with --disable-static it links
# the shared one). Exit status 77 is a test skipped (bad_snprintf where the
# functions it replaces are not called, refused_options.sh with a compiler that
# defines no __GNUC__).
#
# make perf measures GAOL v5 on the benchmark of doc/compare/performance.md
# (doc/compare/code/run_perf.sh).
#
# Copyright (c) 2026 ENSTA, France
#
# By: Jordan NININ (created 2026-09-27)
#
# GAOL is a software distributed WITHOUT ANY WARRANTY. Read the associated
# COPYING.LIB file for information.

AM_CPPFLAGS = -I$(top_builddir) -I$(top_srcdir)
AM_CXXFLAGS = -std=c++17 $(GAOL_TESTS_CXXFLAGS) @GAOL_PC_CFLAGS@
# Not the CXXFLAGS of configure, which hold the flags of interval arithmetic:
# they are there, and not in AM_CXXFLAGS, for the sources of GAOL (as in CFLAGS
# for those of CORE-MATH), because automake puts CXXFLAGS last, and a flag that
# the user gives (-ffast-math) has to come before those that cancel it. The
# flags of gaol.pc come after those of the user too, as gaol::gaol and gaol_dep
# put them (their -fno-fast-math turns off -ffast-math or -fno-honor-nans of
# the user), and in AM_CXXFLAGS too, should make be given CXXFLAGS. -Wno-gnu,
# for this Makefile: automake warns of a user variable that a Makefile.am
# defines (GAOL v5)
CXXFLAGS = @GAOL_USER_CXXFLAGS@ @GAOL_PC_CFLAGS@
AUTOMAKE_OPTIONS = -Wno-gnu
AM_LDFLAGS = -static
LDADD = $(top_builddir)/gaol/libgaol.la
AM_DEFAULT_SOURCE_EXT = .cpp

# The same list as tests/CMakeLists.txt
GAOL_TESTS = interval_ieee_basic arithmetic elementary rounding_direction numbers other_functions \
	ieee1788 reverse u128 core_math compoundm1 expressions extended_precision \
	static_initialization debugging fast_math_link test_ibex_codac u128_select \
	arithmetic_operators assignment constants constructor float_functions \
	generic_functions input_output interval_functions misc non_arithmetic \
	relations reverse_mappings trigonometric exceptions
# intervalf and interval2f: built and run only where a developer of GAOL
# defines GAOL_FLOAT_INTERVALS in gaol/gaol_config.h, interval2f where the build
# uses the SSE3 instructions (not in a universal build of macOS), and otherwise
# neither run nor reported skipped (GAOL v5; see CMakeLists.txt): configure
# reads the line of gaol_config.h
if GAOL_FLOAT_INTERVALS_TESTS
GAOL_TESTS += intervalf
endif
if GAOL_INTERVAL2F_TESTS
GAOL_TESTS += interval2f
endif
# u128_select: a program in C, as the sources of CORE-MATH are, which only
# includes gaol/math/gaol_u128.h and links nothing of GAOL (GAOL v5)
u128_select_SOURCES = u128_select.c
u128_select_LDADD =
# exceptions, the only test that starts threads, with the threads of the system,
# which the glibc before 2.34 needs -pthread for (GAOL v5; see CMakeLists.txt)
exceptions_CXXFLAGS = $(AM_CXXFLAGS) $(PTHREAD_FLAGS)
exceptions_LDFLAGS = $(AM_LDFLAGS) $(PTHREAD_FLAGS)
# The tests of the sources of the library, compiled with its flags (GAOL v5; see
# CMakeLists.txt)
compoundm1_CXXFLAGS = $(AM_CXXFLAGS) @GAOL_INTERVAL_CXXFLAGS@
core_math_CXXFLAGS = $(AM_CXXFLAGS) @GAOL_INTERVAL_CXXFLAGS@
extended_precision_CXXFLAGS = $(AM_CXXFLAGS) @GAOL_INTERVAL_CXXFLAGS@
misc_CXXFLAGS = $(AM_CXXFLAGS) @GAOL_INTERVAL_CXXFLAGS@
# The library has the fused multiply-add instructions, which rounding_direction,
# compiled without their flag, cannot tell by itself (GAOL v5)
if GAOL_LIBRARY_FMA
GAOL_LIBRARY_FMA_CPPFLAGS = -DGAOL_TESTS_LIBRARY_FMA=1
endif
rounding_direction_CPPFLAGS = $(AM_CPPFLAGS) $(GAOL_LIBRARY_FMA_CPPFLAGS)

# The rounding direction after the automatic cleanup of GAOL, read by a
# function registered in a constructor of priority 101, which ELF runs before
# GAOL initializes itself; and the bounds written with a snprintf() that
# writes wrong digits, which the link of bad_snprintf gives, by -Wl,--wrap, to
# the calls of the static libgaol: the functions of the test replace
# snprintf() and __snprintf_chk(), which the fortified calls of the C library
# of GNU reach (GAOL v5). Both with a static libgaol only (as CMake and meson):
# a shared one initializes itself before that constructor runs, and is out of
# the reach of --wrap, so that configure --disable-static leaves them out
if HOST_LINUX
if GAOL_STATIC_LIBRARY
GAOL_TESTS += automatic_cleanup bad_snprintf
bad_snprintf_LDFLAGS = $(AM_LDFLAGS) -Wl,--wrap=snprintf -Wl,--wrap=__snprintf_chk
endif
endif

# fast_math_link: -ffast-math to its link only, its source being compiled as
# any code using GAOL (GAOL v5)
fast_math_link_LDFLAGS = $(AM_LDFLAGS) -ffast-math

# refused_options.sh: the options gaol/gaol_config.h refuses, which the
# compile tests refused_* of tests/CMakeLists.txt check in the CMake build
# (GAOL v5), compiled with the compiler and the flags of the tests
TEST_EXTENSIONS = .sh
AM_TESTS_ENVIRONMENT = GAOL_CXX='$(CXX)'; \
	GAOL_CXXFLAGS='$(DEFS) $(AM_CPPFLAGS) $(CPPFLAGS) $(AM_CXXFLAGS) $(CXXFLAGS)'; \
	export GAOL_CXX GAOL_CXXFLAGS;

# 300 seconds for each test, refused_options.sh included, as meson gives them
# (CMake: numbers, GAOL_NUMBERS_TIMEOUT), where configure found timeout(1): a
# test that hangs fails with the status 124 of timeout. make check
# GAOL_TEST_TIMEOUT=900 (on the command line: the environment does not reach
# it) gives a slower build more time (GAOL v5)
GAOL_TEST_TIMEOUT = 300
if GAOL_HAVE_TIMEOUT
LOG_COMPILER = $(GAOL_TIMEOUT) $(GAOL_TEST_TIMEOUT)
SH_LOG_COMPILER = $(GAOL_TIMEOUT) $(GAOL_TEST_TIMEOUT) $(SHELL)
else
SH_LOG_COMPILER = $(SHELL)
endif

# project_options_*: project_options.cpp compiled as the code of a project that
# gives -ffast-math, -ffinite-math-only, -fno-honor-nans or
# -fno-honor-infinities, before the flags of gaol.pc, whose -fno-fast-math
# turns it off (GAOL v5; see CMakeLists.txt): those the C++ compiler takes,
# which configure tells (GAOL_TAKES_FAST_MATH_OPTIONS, GAOL_TAKES_NO_HONOR_OPTIONS)
GAOL_PROJECT_OPTIONS_TESTS =
if GAOL_TAKES_FAST_MATH_OPTIONS
GAOL_PROJECT_OPTIONS_TESTS += project_options_fast_math project_options_finite_math_only
endif
if GAOL_TAKES_NO_HONOR_OPTIONS
GAOL_PROJECT_OPTIONS_TESTS += project_options_no_honor_nans project_options_no_honor_infinities
endif
project_options_fast_math_SOURCES = project_options.cpp
project_options_fast_math_CXXFLAGS = -ffast-math $(AM_CXXFLAGS)
project_options_finite_math_only_SOURCES = project_options.cpp
project_options_finite_math_only_CXXFLAGS = -ffinite-math-only $(AM_CXXFLAGS)
project_options_no_honor_nans_SOURCES = project_options.cpp
project_options_no_honor_nans_CXXFLAGS = -fno-honor-nans $(AM_CXXFLAGS)
project_options_no_honor_infinities_SOURCES = project_options.cpp
project_options_no_honor_infinities_CXXFLAGS = -fno-honor-infinities $(AM_CXXFLAGS)

if WITH_TESTS
noinst_PROGRAMS = $(GAOL_TESTS) gaol_performance $(GAOL_PROJECT_OPTIONS_TESTS)
TESTS = $(GAOL_TESTS) $(GAOL_PROJECT_OPTIONS_TESTS) refused_options.sh
else
check-local:
	@echo "No unit tests: configure with --with-tests"
endif

gaol_performance_SOURCES = performance.cpp
gaol_performance_CXXFLAGS = -std=c++14 $(GAOL_TESTS_CXXFLAGS) @GAOL_PC_CFLAGS@

# The benchmark of doc/compare/performance.md, compiled as run_bench.sh
# compiles it (C++11, with the flags of interval arithmetic and the fused
# multiply-add instructions, which gaol.pc no longer gives: GAOL v5), but for
# the -msse3 that env.sh adds as the published measures had it, and linked
# with the static libgaol, as setup.sh builds GAOL v5 for it
gaol_bench$(EXEEXT): $(top_srcdir)/doc/compare/code/bench_gaol.cpp $(top_builddir)/gaol/libgaol.la
	$(LIBTOOL) --tag=CXX --mode=link $(CXX) $(DEFS) $(AM_CPPFLAGS) $(CPPFLAGS) \
	  -I$(top_srcdir)/doc/compare/code -DGAOL_BENCH_NAME='"gaol5"' $(GAOL_CXX_STD) @GAOL_PC_CFLAGS@ @GAOL_INTERVAL_CXXFLAGS@ $(CXXFLAGS) \
	  $(LDFLAGS) -static $(top_srcdir)/doc/compare/code/bench_gaol.cpp $(top_builddir)/gaol/libgaol.la -o $@
CLEANFILES = gaol_bench$(EXEEXT)

perf: gaol_bench$(EXEEXT)
	$(BASH) $(top_srcdir)/doc/compare/code/run_perf.sh ./gaol_bench$(EXEEXT) autotools "$(CXX)"

BASH = bash

.PHONY: perf

# make distclean removes the files of the dependencies one by one and leaves
# their directories: removed here, so that it gives the sources back as git has
# them (GAOL v5)
distclean-local:
	-rm -rf ./$(DEPDIR)

# The archive of the sources, make dist (GAOL v5): automake takes the sources,
# the headers and the scripts it knows from the variables of the Makefile.am,
# and EXTRA_DIST names the other files of the repository, here the headers of the tests, the programs that generate their values, the tests of CMake and meson, and the tools of tests/tools/.
# make dist, package_source of CMake and meson dist hold the same files, those
# of the repository but the notes of the work on GAOL v5 of the branch dev: a
# file added to the repository is added to this list too, or the job Archives
# of the sources of the CI, which compares the three archives, fails
EXTRA_DIST = \
	CMakeLists.txt \
	atan2_rel_values.h \
	atan2_rel_values.py \
	automatic_configuration.cmake \
	compile_error.cmake \
	compoundm1_values.h \
	compoundm1_values.py \
	cpack_stale_configure.cmake \
	elementary_values.h \
	elementary_values.py \
	extended_precision_values.h \
	extended_precision_values.py \
	fetch_content/CMakeLists.txt \
	fma_values.h \
	fma_values.py \
	find_package/CMakeLists.txt \
	fp_strict/CMakeLists.txt \
	gaol_tests.h \
	hull_values.py \
	meson.build \
	meson_subproject/check_flags.py \
	meson_subproject/meson.build \
	nodiscard.cpp \
	pow_rel_values.h \
	pow_rel_values.py \
	refused_aligned_new.cpp \
	refused_mingw_arm.cpp \
	refused_options.cpp \
	refused_options.sh \
	release_flags.py \
	reverse_values.h \
	reverse_values.py \
	tools/arith/README.md \
	tools/arith/diffarith.cpp \
	tools/arith/diffarith.py \
	tools/asm-order/README.md \
	tools/asm-order/check_inline.py \
	tools/asm-order/check_order.py \
	tools/cos/README.md \
	tools/cos/accurate_values.py \
	tools/cos/mutate.py \
	tools/ibex_codac/README.md \
	tools/ibex_codac/codac_cases.py \
	tools/ibex_codac/ibex_forward_cases.py \
	tools/ibex_codac/ibexb_cases.py \
	tools/pow/README.md \
	tools/pow/bench.cpp \
	tools/pow/beyond_values.py \
	tools/pow/build.py \
	tools/pow/checkrows.py \
	tools/pow/diffpow.cpp \
	tools/pow/diffpow.py \
	tools/pow/evalrows.cpp \
	tools/pow/gen_table.py \
	tools/pow/mutate.py \
	tools/pow/negative_power_rows.py \
	tools/pow/pown_bound.py \
	tools/pow/pownedge.cpp \
	tools/pow/pownhash.cpp \
	tools/x86-csr/README.md \
	tools/x86-csr/amalgamate.py \
	tools/x86-csr/mutants.py \
	unit_tests.h \
	version_file.cmake \
	version_file/nul_after_version.txt \
	version_file/utf16le_bom.txt
