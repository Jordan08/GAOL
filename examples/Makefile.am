# Note: To be used with GNU Make
# If this file has the name "Makefile.in" then it is a template for a
# Makefile; to generate the actual Makefile, run "./configure" from the base
# directory of gaol.
#
# Copyright (c) 2001 Swiss Federal Institute of Technology, Switzerland
# Copyright (c) 2002 Institut de Recherche en Informatique de Nantes, France
# Copyright (c) 2026 ENSTA, France
#
# By: Frederic Goualard, Jordan NININ
#
# GAOL is a software distributed WITHOUT ANY WARRANTY. Read the associated
# COPYING.LIB file for information.

# The examples of GAOL v5 (see examples.md), as examples/CMakeLists.txt builds
# them: ./configure --with-examples builds them with GAOL (make), and make
# check runs them, each checking what it prints (see ../Makefile.am). In C++17,
# with the threads of 13_rounding_environment (PTHREAD_FLAGS) (GAOL v5).

# GAOL's own directories before those given in CPPFLAGS, which come first
# otherwise: a prefix given there may hold an installed GAOL too, whose headers
# were then included rather than those of the sources
AM_CPPFLAGS = -I$(top_builddir) -I$(top_srcdir)
AM_CXXFLAGS = -std=c++17 $(PTHREAD_FLAGS) @GAOL_PC_CFLAGS@
# Compiled as the code using GAOL: not the CXXFLAGS of configure, which hold the
# flags of interval arithmetic, those of the library (GAOL v5), but the flags of
# gaol.pc after those of the user (see ../tests/Makefile.am). -Wno-gnu: see
# ../tests/Makefile.am
CXXFLAGS = @GAOL_USER_CXXFLAGS@ @GAOL_PC_CFLAGS@
AUTOMAKE_OPTIONS = -Wno-gnu
AM_LDFLAGS = $(PTHREAD_FLAGS)
AM_DEFAULT_SOURCE_EXT = .cpp
# 13_rounding_environment computes doubles of its own in two rounding
# directions: the flags that keep the compiler from rewriting them are those of
# the program, as gaol.pc gives -frounding-math without
# --enable-preserve-rounding alone, and never -ffp-contract=off (GAOL v5; see
# CMakeLists.txt)
13_rounding_environment_CXXFLAGS = $(AM_CXXFLAGS) @GAOL_INTERVAL_CXXFLAGS@

# The library just built, by its libtool archive, rather than -lgaol with
# -L../gaol/.libs, which came after the -L given in LDFLAGS: a prefix given
# there may hold an installed GAOL too, which was then linked (GAOL v5)
LDADD = $(top_builddir)/gaol/libgaol.la

# The same list as examples/CMakeLists.txt
GAOL_EXAMPLES = 01_first_steps 02_decimals_and_rump 03_dependency_problem \
	04_centered_form 05_interval_newton 06_global_optimization 07_contractors \
	08_sivia 09_parameter_estimation 10_krawczyk 11_ode_enclosure \
	12_affine_arithmetic 13_rounding_environment 14_generic_programming \
	15_text_and_ieee1788 16_Goldstein_Price

# 300 seconds for each example, as meson gives them, where configure found
# timeout(1); make check GAOL_TEST_TIMEOUT=900 gives a slower build more time
# (GAOL v5)
GAOL_TEST_TIMEOUT = 300
if GAOL_HAVE_TIMEOUT
LOG_COMPILER = $(GAOL_TIMEOUT) $(GAOL_TEST_TIMEOUT)
endif

if WITH_EXAMPLES
noinst_PROGRAMS = $(GAOL_EXAMPLES)
TESTS = $(GAOL_EXAMPLES)
endif

# make distclean removes the files of the dependencies one by one and leaves
# their directories: removed here, so that it gives the sources back as git has
# them (GAOL v5)
distclean-local:
	-rm -rf ./$(DEPDIR)

# The archive of the sources, make dist (GAOL v5): automake takes the sources,
# the headers and the scripts it knows from the variables of the Makefile.am,
# and EXTRA_DIST names the other files of the repository, here the headers of the examples, their builds of CMake and meson, and their documents.
# make dist, package_source of CMake and meson dist hold the same files, those
# of the repository but the notes of the work on GAOL v5 of the branch dev: a
# file added to the repository is added to this list too, or the job Archives
# of the sources of the CI, which compares the three archives, fails
EXTRA_DIST = \
	CMakeLists.txt \
	affine.h \
	box.h \
	dual.h \
	examples.md \
	meson.build \
	tutorial.md
