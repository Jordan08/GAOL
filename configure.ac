#                                               -*- Autoconf -*-
# Process this file with autoconf to produce a configure script.
#
# This file is an input file used by the GNU "autoconf" program to
# generate the file "configure", which is run during gaol installation
# to configure the system for the local environment.
#
# Copyright (c) 2001 Swiss Federal Institute of Technology, Switzerland
# Copyright (c) 2002-2016 Laboratoire d'Informatique de
#                         Nantes-Atlantique, France
# Copyright (c) 2017-2020 Laboratoire des Sciences du Numérique de Nantes,
#                         France
# Copyright (c) 2026 ENSTA, France
#
# By: Frederic Goualard, Jordan NININ
#
# GAOL is a software distributed WITHOUT ANY WARRANTY. Read the associated
# COPYING.LIB file for information.

# autoconf 2.64 for m4_esyscmd_s, which reads VERSION.txt (GAOL v5)
AC_PREREQ(2.64)

# The version of GAOL is the line of the file VERSION.txt, which CMakeLists.txt
# and meson.build read too (not named VERSION: see CMakeLists.txt). configure
# reads it when it runs (below), whence the macros GAOL_*VERSION, the shared
# library, gaol.pc and the manuals: a new version needs VERSION.txt alone.
# autoconf reads it as well, for AC_INIT, whose version configure --version,
# configure --help, config.status --version and config.log give: they keep the
# one of the last generation of configure, which is to be generated again
# before VERSION.txt is committed (see doc/building.md); configure warns
# meanwhile. The m4 macro is not named gaol_version, which m4 replaced in
# manual/v5/gaol_version.tex, giving config.status "manual/v5/5.0.0.tex"
# (GAOL v5). autoconf reads it with the commands of configure below: a UTF-8
# byte order mark at the start of VERSION.txt, which some editors of Windows
# write, is removed, and so are the blanks around the version, not those
# within it. The lines left are joined by a blank, which refuses a second
# line: a regular expression of m4 matches at the end of any line. m4 reads
# the text again, where a comma or a parenthesis would end an argument, a
# bracket open a quotation, and a word such as dnl be a macro: the characters
# other than digits, dots and blanks are written ?, which refuses them as the
# other builds do (autoconf took "5.0.0)" for 5.0.0), the bytes in
# hexadecimal of the message showing them. The bytes of the mark, EF BB BF,
# are made by printf: sed has no escape for them that every sed knows, and
# the C locale makes it read bytes. gaol_m4_version_utf16 is empty, or says
# why a file of UTF-16 characters is refused (without a comma, for the same
# reason).
m4_define([gaol_m4_version], m4_esyscmd_s([LC_ALL=C tr -d '\000' < VERSION.txt | LC_ALL=C sed -e "1s/^`printf '\357\273\277'`//" -e 's/^[[:space:]]*//' -e 's/[[:space:]]*$//' -e '/^$/d' | tr '\n' ' ' | sed -e 's/ $//' | LC_ALL=C tr -c '0-9. \n' '?']))
m4_define([gaol_m4_version_utf16], m4_esyscmd_s([case `od -An -v -tx1 -N 2 < VERSION.txt | tr -d ' \n'` in fffe|feff) echo '; the file is UTF-16: save it as UTF-8 or ASCII' ;; *) if od -An -v -tx1 < VERSION.txt | grep ' 00' > /dev/null; then echo '; the file holds a NUL byte as UTF-16 does: save it as UTF-8 or ASCII'; fi ;; esac]))
m4_bmatch(gaol_m4_version[]gaol_m4_version_utf16, [^\(0\|[1-9][0-9]*\)\.\(0\|[1-9][0-9]*\)\.\(0\|[1-9][0-9]*\)$], [],
          [m4_fatal([VERSION.txt holds "]gaol_m4_version[" (bytes in hexadecimal: ]m4_esyscmd_s([od -An -v -tx1 -N 32 < VERSION.txt | tr -s ' \n' ' ' | sed -e 's/^ *//' -e 's/ *$//'])[), where it should hold the version of GAOL, three numbers without leading zeros such as 5.0.0]gaol_m4_version_utf16)])
dnl autom4te (its cache) and automake follow the files that m4_include reads,
dnl not those of m4_esyscmd_s: VERSION.txt is included too, into the diversion
dnl KILL, which m4 discards, so that a change of VERSION.txt generates configure
dnl again, and makes make do it in maintainer mode (GAOL v5)
m4_divert_push([KILL])m4_include([VERSION.txt])m4_divert_pop([KILL])

# configure --help ends with where to report bugs, the issues of GAOL v5, and
# the page of GAOL v5 (GAOL v5)
AC_INIT([gaol],[gaol_m4_version],[https://github.com/Jordan08/GAOL/issues],[gaol],[https://github.com/Jordan08/GAOL])
# make dist gives gaol-<version>.tar.gz, the files that the EXTRA_DIST of the
# Makefile.am list with those automake distributes itself: the archive that
# package_source of CMake and meson dist --formats gztar give (GAOL v5: it was
# no-dist, the archives being made by CMake alone; see doc/building.md).
# no-define: no PACKAGE nor VERSION in gaol/gaol_configuration.h, which the
# code using GAOL includes.
# automake 1.13 at least: the parallel test harness of tests/Makefile.am
# (LOG_COMPILER, TEST_EXTENSIONS), AM_TESTS_ENVIRONMENT and AM_DEFAULT_SOURCE_EXT
# (GAOL v5: 1.7, the version of GAOL 4)
AM_INIT_AUTOMAKE([gnu 1.13 no-define subdir-objects])

AM_MAINTAINER_MODE([disable])
# In maintainer mode, the rule of automake that regenerates
# gaol/gaol_configuration.h.in runs no autoheader, which would overwrite that
# template, written by hand (GAOL v5)
AUTOHEADER=true

AC_CONFIG_SRCDIR([gaol/gaol_config.h])

# The version of GAOL, read from VERSION.txt when configure runs, without the
# UTF-8 byte order mark that some editors of Windows write at the start of a
# file (EF BB BF, made by printf as above), nor the blanks around it (the CR
# of the line ends of Windows among them) and the empty lines: GAOL_VERSION,
# and its three numbers gaol_major, gaol_minor and gaol_micro, refused unless
# they are three numbers without leading zeros, as with CMake and meson. The
# blanks are the six of ASCII, the class space of the C locale, which CMake
# and meson strip too; the lines left are joined by a blank, as autoconf
# joins them above. A file of UTF-16 characters starts with its byte order
# mark (FF FE, FE FF) or holds NUL bytes, which the shell drops from the text
# of a command (they are taken out of it before): od finds them, and the file
# is refused. The error gives the first bytes of the file in hexadecimal, for
# the characters it does not show, and says to save a file of UTF-16
# characters as UTF-8 or ASCII (GAOL v5)
gaol_bom=`printf '\357\273\277'`
GAOL_VERSION=`LC_ALL=C tr -d '\000' < "$srcdir/VERSION.txt" | LC_ALL=C sed -e "1s/^$gaol_bom//" -e 's/^[[[:space:]]]*//' -e 's/[[[:space:]]]*$//' -e '/^$/d' | tr '\n' ' ' | sed -e 's/ $//'`
gaol_version_utf16=
case `od -An -v -tx1 -N 2 < "$srcdir/VERSION.txt" | tr -d ' \n'` in
  fffe|feff) gaol_version_utf16="; the file is UTF-16: save it as UTF-8 or ASCII" ;;
  *) if od -An -v -tx1 < "$srcdir/VERSION.txt" | grep ' 00' > /dev/null; then
       gaol_version_utf16="; the file holds a NUL byte as UTF-16 does: save it as UTF-8 or ASCII"
     fi ;;
esac
gaol_version_ok=no
if test -z "$gaol_version_utf16" &&
   expr "x$GAOL_VERSION" : 'x[[0-9]][[0-9]]*\.[[0-9]][[0-9]]*\.[[0-9]][[0-9]]*$' > /dev/null; then
  case .$GAOL_VERSION in
    *.0[[0-9]]*) ;;
    *) gaol_version_ok=yes ;;
  esac
fi
if test "${gaol_version_ok}" = no; then
  gaol_version_bytes=`od -An -v -tx1 -N 32 < "$srcdir/VERSION.txt" | tr -s ' \n' ' ' | sed -e 's/^ *//' -e 's/ *$//'`
  AC_MSG_ERROR([VERSION.txt holds "$GAOL_VERSION" (bytes in hexadecimal: $gaol_version_bytes), where it should hold the version of GAOL, three numbers without leading zeros such as 5.0.0$gaol_version_utf16])
fi
gaol_major=`expr "x$GAOL_VERSION" : 'x\([[0-9]]*\)'`
gaol_minor=`expr "x$GAOL_VERSION" : 'x[[0-9]]*\.\([[0-9]]*\)'`
gaol_micro=`expr "x$GAOL_VERSION" : 'x[[0-9]]*\.[[0-9]]*\.\([[0-9]]*\)'`
AC_MSG_NOTICE([the version of GAOL, from VERSION.txt: $GAOL_VERSION])
gaol_version_warning=""
if test "x$GAOL_VERSION" != "x[]gaol_m4_version"; then
  gaol_version_warning="GAOL is configured as $GAOL_VERSION, which VERSION.txt holds, but configure was generated for GAOL gaol_m4_version, which configure --version and configure --help still give: generate configure again, as doc/building.md says"
  AC_MSG_WARN([$gaol_version_warning])
fi
# gaol/gaol_configuration.h.in is written by hand, not by autoheader: it holds
# the macros of the configuration of GAOL, the same as the headers the CMake and
# the meson builds write (cmake/gaol_configuration.h.in,
# gaol/gaol_configuration_meson.h.in; see doc/building.md), and nothing else
# (GAOL v5)
AC_CONFIG_HEADERS([gaol/gaol_configuration.h])
AC_COPYRIGHT([Copyright (c) 2001 Swiss Federal Institute of Technology, Switzerland
Copyright (c) 2002-2016 Laboratoire d'Informatique de Nantes-Atlantique, France
Copyright (c) 2017-2020 Laboratoire des Sciences du Numérique de Nantes, France
Copyright (c) 2026 ENSTA, France])

AC_CONFIG_MACRO_DIR([m4])

AC_DEFINE_UNQUOTED([GAOL_MAJOR_VERSION],[$gaol_major],[Major version for gaol])
AC_DEFINE_UNQUOTED([GAOL_MINOR_VERSION],[$gaol_minor],[Minor version for gaol])
AC_DEFINE_UNQUOTED([GAOL_MICRO_VERSION],[$gaol_micro],[Micro version for gaol])
AC_DEFINE_UNQUOTED([GAOL_VERSION],["$GAOL_VERSION"],[Version number for gaol])
# Version for the manuals: GAOL_EDITION and GAOL_UPDATED are those of the
# manual of GAOL 4 (manual/v4), GAOL_V5_EDITION and GAOL_V5_UPDATED those of
# the manual of GAOL v5 (manual/v5)
GAOL_EDITION="4.6"
GAOL_UPDATED="18 September 2026"
GAOL_V5_EDITION="5.1"
GAOL_V5_UPDATED="6 December 2026"
AC_SUBST(GAOL_EDITION)
AC_SUBST(GAOL_UPDATED)
AC_SUBST(GAOL_V5_EDITION)
AC_SUBST(GAOL_V5_UPDATED)
AC_SUBST(GAOL_VERSION)


# The version of the shared library, libgaol.so.5.0.0 for GAOL 5.0.0, its
# soname libgaol.so.5, as the CMake and the meson builds name it (VERSION and
# SOVERSION, version and soversion): libtool makes libgaol.so.<c-a>.<a>.<r> of
# -version-info c:r:a, hence c = major + minor, r = micro, a = minor. It
# made libgaol-5.0.so.0 of -release 5.0 (GAOL v5).
LT_VERSION_INFO="`expr $gaol_major + $gaol_minor`:$gaol_micro:$gaol_minor"
AC_SUBST(LT_VERSION_INFO)

# libtool 2.5.4, whose macros m4/ holds: --enable-pic is theirs, and libtool
# 2.4.2 linked libgaol with -flat_namespace on macOS 11 and later (see
# doc/building.md) (GAOL v5: 2.2.6)
LT_PREREQ([2.5.4])
# CFLAGS and CXXFLAGS left empty when not given, rather than the "-g -O2" that
# AC_PROG_CC and AC_PROG_CXX give them otherwise: LT_INIT calls AC_PROG_CC, and
# the C sources (CORE-MATH) were compiled with "-g -O2 ... -O3". The C and C++
# sources get -O3 alike, and --enable-debug -g (see below).
# A universal build of macOS (GAOL v5, as CMAKE_OSX_ARCHITECTURES of CMake with
# several architectures): several -arch in the flags of the compilers, which
# compile each source once per architecture with one configuration, e.g.
#   ./configure CFLAGS="-arch arm64 -arch x86_64" CXXFLAGS="-arch arm64 -arch x86_64" \
#               LDFLAGS="-arch arm64 -arch x86_64"
# The intervals are chosen by the architecture being compiled, SSE2 for x86_64
# and NEON for arm64 where --enable-simd allows them (GAOL_UNIVERSAL_SSE2 and
# GAOL_UNIVERSAL_NEON of gaol/gaol_configuration.h, which the header turns into
# GAOL_USING_SSE2_INSTRUCTIONS and GAOL_USING_NEON_INSTRUCTIONS according to
# __x86_64__ and __aarch64__); the checks made for one target fail for the
# other, so those of the processor are not made: the fused multiply-add
# instructions and the AVX-512 path stay off, and so does the dependency
# tracking of automake, whose compilers' options do not take several -arch.
gaol_archs=""
gaol_previous=""
for gaol_word in $CXXFLAGS; do
    if test "${gaol_previous}" = "-arch"; then
        case " ${gaol_archs} " in
          *" ${gaol_word} "*) ;;
          *) gaol_archs="${gaol_archs} ${gaol_word}" ;;
        esac
    fi
    gaol_previous=$gaol_word
done
gaol_universal=no
if test `echo ${gaol_archs} | wc -w` -gt 1; then
    gaol_universal=yes
    enable_dependency_tracking=no
fi
: ${CFLAGS=""}
: ${CXXFLAGS=""}
AC_PROG_CC
AC_PROG_CXX
# A static library by default, compiled as position-independent code, as CMake
# builds it (BUILD_SHARED_LIBS=OFF, CMAKE_POSITION_INDEPENDENT_CODE=ON) and
# meson (default_library=static, b_staticpic=true): --enable-shared builds the
# shared library libgaol.so.<major>.<minor>.<micro> as well (--enable-shared
# --disable-static: it alone), --without-pic the code that is not
# position-independent (GAOL v5: both libraries by default). ./configure --help
# says "[default=use both]" of --enable-pic all the same: the text is libtool's,
# which pic-only does not change (doc/building.md)
LT_INIT([disable-shared pic-only])
# A shared library of code that is not position-independent is refused: libtool
# would compile libgaol.so without -fPIC with --disable-pic (or --without-pic),
# which CMake and meson never do, whatever their setting; --disable-pic is for
# the static library alone, which is the default (GAOL v5: configure built it)
if test "${enable_shared}" = yes && test "${pic_mode}" = no; then
    AC_MSG_ERROR([--enable-shared with --disable-pic (or --without-pic): the shared library needs position-independent code, which CMake and meson give it whatever their setting; --disable-pic is for the static library alone (--disable-shared, the default)])
fi

# GAOL is compiled in C++11 (gaol/Makefile.am), as with CMake and meson, and
# the tests and the examples in C++17 (tests/Makefile.am,
# examples/Makefile.am): the standard is not in CXXFLAGS, which comes after
# the flags of each directory and would override theirs
GAOL_CXX_STD="-std=c++11"
# The standard library of Visual C++ needs C++14 (GAOL v5): Clang with its
# driver for the target of Visual C++ (clang++ for x86_64-pc-windows-msvc or
# i686-pc-windows-msvc, not clang-cl) simulates it (_MSC_VER), and -std=c++11
# does not compile the headers of that library
AC_LANG_PUSH([C++])
AC_MSG_CHECKING([whether the C++ compiler simulates Visual C++, so that it needs C++14])
AC_COMPILE_IFELSE([AC_LANG_PROGRAM([[#ifndef _MSC_VER
#error neither Visual C++ nor a compiler that simulates it
#endif]], [[]])],[gaol_simulates_msvc=yes],[gaol_simulates_msvc=no])
AC_MSG_RESULT(${gaol_simulates_msvc})
AC_LANG_POP([C++])
GAOL_MSVC_CPPFLAGS=""
if test "${gaol_simulates_msvc}" = yes; then
    GAOL_CXX_STD="-std=c++14"
    # The lexer includes <unistd.h>, which Visual C++ has not
    # (cmake/msvc/unistd.h), and the warnings of its C runtime that the other
    # builds turn off
    GAOL_MSVC_CPPFLAGS='-I$(top_srcdir)/cmake/msvc -D_CRT_SECURE_NO_WARNINGS -D_CRT_NONSTDC_NO_WARNINGS'
fi
AC_SUBST([GAOL_CXX_STD])
AC_SUBST([GAOL_MSVC_CPPFLAGS])

# GAOL_CHECK_CXX_FLAG(flag, variable): whether the C++ compiler accepts flag,
# with -Werror, so that a flag it only warns about (Clang and
# -fexpensive-optimizations) counts as refused. GAOL_CHECK_C_FLAG likewise for
# the C compiler.
AC_DEFUN([GAOL_CHECK_CXX_FLAG],
[AC_LANG_PUSH([C++])
gaol_save_CXXFLAGS=$CXXFLAGS
CXXFLAGS="-Werror $1"
AC_MSG_CHECKING([whether the C++ compiler accepts $1])
AC_COMPILE_IFELSE([AC_LANG_PROGRAM([[]], [[]])],[$2=yes],[$2=no])
AC_MSG_RESULT([${$2}])
CXXFLAGS=$gaol_save_CXXFLAGS
AC_LANG_POP([C++])])
AC_DEFUN([GAOL_CHECK_C_FLAG],
[AC_LANG_PUSH([C])
gaol_save_CFLAGS=$CFLAGS
CFLAGS="-Werror $1"
AC_MSG_CHECKING([whether the C compiler accepts $1])
AC_COMPILE_IFELSE([AC_LANG_PROGRAM([[]], [[]])],[$2=yes],[$2=no])
AC_MSG_RESULT([${$2}])
CFLAGS=$gaol_save_CFLAGS
AC_LANG_POP([C])])
# GAOL_ADD_FLAG(flag): adds flag to CXXFLAGS and CFLAGS where each compiler
# accepts it. GAOL_ADD_INTERVAL_FLAG(flag) is the same for the flags of interval
# arithmetic, which CXXFLAGS and CFLAGS hold for the sources of GAOL and
# CORE-MATH, and keeps those of the C++ compiler in GAOL_INTERVAL_CXXFLAGS, for
# the tests and the example that compute in other rounding directions
# themselves, and for the benchmark of make perf (tests/Makefile.am).
# The other tests and examples are compiled as the code using GAOL
# is (GAOL v5; it was given all these flags by gaol.pc): with GAOL_USER_CXXFLAGS,
# CXXFLAGS without them, and GAOL_PC_CFLAGS, the flags gaol.pc gives,
# -fno-fast-math, -frounding-math without --enable-preserve-rounding, and those
# of a 32-bit x86 processor.
AC_DEFUN([GAOL_ADD_FLAG],
[GAOL_CHECK_CXX_FLAG([$1], [gaol_cxx_takes])
if test "${gaol_cxx_takes}" = yes; then
    CXXFLAGS="${CXXFLAGS} $1"
fi
GAOL_CHECK_C_FLAG([$1], [gaol_c_takes])
if test "${gaol_c_takes}" = yes; then
    CFLAGS="${CFLAGS} $1"
fi])
# GAOL_ADD_LIBRARY_FLAG(flag): adds flag to GAOL_LIBRARY_CXXFLAGS and
# GAOL_LIBRARY_CFLAGS where each compiler accepts it: the flags of the library
# alone (gaol/ and 3rd/), as CMake and meson give them, not those of the tests,
# the examples and the benchmarks, which are compiled as the code using GAOL.
AC_DEFUN([GAOL_ADD_LIBRARY_FLAG],
[GAOL_CHECK_CXX_FLAG([$1], [gaol_cxx_takes])
if test "${gaol_cxx_takes}" = yes; then
    GAOL_LIBRARY_CXXFLAGS="${GAOL_LIBRARY_CXXFLAGS} $1"
fi
GAOL_CHECK_C_FLAG([$1], [gaol_c_takes])
if test "${gaol_c_takes}" = yes; then
    GAOL_LIBRARY_CFLAGS="${GAOL_LIBRARY_CFLAGS} $1"
fi])
AC_DEFUN([GAOL_ADD_INTERVAL_FLAG],
[GAOL_ADD_FLAG([$1])
if test "${gaol_cxx_takes}" = yes; then
    GAOL_INTERVAL_CXXFLAGS="${GAOL_INTERVAL_CXXFLAGS} $1"
fi])
GAOL_INTERVAL_CXXFLAGS=""
GAOL_PC_CFLAGS=""
# What CXXFLAGS holds of the user, before any flag of GAOL, to which the flags
# that are not those of interval arithmetic are added too (-O3, -g, --coverage)
GAOL_USER_CXXFLAGS=$CXXFLAGS

# The sources of CORE-MATH in C99 with the GNU extensions, which the inline
# assembly of atan2 needs, as CMake (gnu99) and meson give it (GAOL v5: configure
# left the standard of the C compiler, and meson took gnu11). Not in CFLAGS,
# which come after the flags of each directory and would override theirs
GAOL_CHECK_C_FLAG([-std=gnu99], [c_takes_gnu99])
GAOL_C_STD=""
if test "${c_takes_gnu99}" = yes; then
    GAOL_C_STD="-std=gnu99"
fi
AC_SUBST([GAOL_C_STD])

# The compilers CMakeLists.txt refuses, for the same reasons (see there):
# - Clang for 32-bit ARM processors, which does not honour the rounding
#   direction: built by Clang 21, 4556 of 16000 random products, squares and
#   cubes did not enclose their exact values;
# - a compiler that takes -frounding-math and says it does not honour the
#   rounding direction on the target ("overriding currently unsupported
#   rounding mode on this target"), as Clang 14 for 64-bit ARM processors;
# and before them the targets of Windows that gaol/gaol_config.h refuses when
# compiling, with what to build instead (GAOL v5): ARM64EC, Windows on 32-bit
# ARM with a compiler other than Visual C++, and mingw-w64 for 64-bit ARM of
# version 12 or later linked with msvcrt.dll (GAOL_MINGW_OWN_MATH of
# gaol/gaol_mingw_own_math.h, which the check includes).
# GAOL_REFUSE_COMPILER(language, compiler, flags) checks the compiler of one
# language, flags being the variable its flags are in. It is called for the C++
# compiler and for the C compiler, which builds CORE-MATH. The flags of the user
# are kept for the tests, as CMake and meson keep them: a --target or a -m32 in
# them changes what the compiler honours (GAOL v5).
AC_DEFUN([GAOL_REFUSE_COMPILER],
[AC_LANG_PUSH([$1])
gaol_save_cppflags=$CPPFLAGS
CPPFLAGS="$CPPFLAGS -I$srcdir"
AC_MSG_CHECKING([whether the $1 compiler targets ARM64EC])
AC_COMPILE_IFELSE([AC_LANG_PROGRAM([[#if defined(_M_ARM64EC)
#error ARM64EC
#endif]], [[]])],[gaol_refused_target=no],[gaol_refused_target=yes])
AC_MSG_RESULT(${gaol_refused_target})
if test "${gaol_refused_target}" = yes; then
    AC_MSG_ERROR([GAOL cannot be built with the $1 compiler $2 for ARM64EC.
ARM64EC, the 64-bit ARM code of Windows that keeps the conventions of x64, is no target of GAOL: GAOL would take its paths for x64 there, which set the rounding direction through the MXCSR of the SSE instructions, not known to reach the FPCR that rounds the ARM64 instructions the code runs.
Build GAOL, and the code using it, for ARM64, where GAOL computes with the NEON instructions: in the environment of vcvarsall.bat arm64 (x64_arm64 on an x64 machine), without /arm64EC in CFLAGS and CXXFLAGS; with clang-cl, --target=aarch64-pc-windows-msvc rather than arm64ec-pc-windows-msvc.])
fi
AC_MSG_CHECKING([whether the $1 compiler targets Windows on a 32-bit ARM processor, other than Visual C++])
AC_COMPILE_IFELSE([AC_LANG_PROGRAM([[#if defined(_WIN32) && (defined(__arm__) || defined(_M_ARM)) && !defined(__aarch64__) && (defined(__MINGW32__) || defined(__clang__))
#error Windows on a 32-bit ARM processor
#endif]], [[]])],[gaol_refused_target=no],[gaol_refused_target=yes])
AC_MSG_RESULT(${gaol_refused_target})
if test "${gaol_refused_target}" = yes; then
    AC_MSG_ERROR([GAOL cannot be built with the $1 compiler $2 for Windows on a 32-bit ARM processor.
On 32-bit ARM processors the fma() of mingw-w64's own math library, which a mingw-w64 before version 12, or linked with msvcrt.dll, gives GAOL, is not fused (fmacd, which is vmla.f64, a product and a sum each rounded), and Clang, the compiler of mingw-w64 there and clang-cl, does not honour the rounding direction: the intervals GAOL computes would not enclose the values they should.
Windows 11 runs on 64-bit ARM processors: build GAOL for 64-bit ARM, with MSYS2 CLANGARM64, llvm-mingw in its UCRT variant, or Visual Studio (with CMake, -A ARM64). On a processor that has 32-bit ARM only, build GAOL under Linux with GCC (armhf).])
fi
AC_MSG_CHECKING([whether the $1 compiler is a mingw-w64 for 64-bit ARM of version 12 or later linked with msvcrt.dll])
AC_COMPILE_IFELSE([AC_LANG_PROGRAM([[#include "gaol/gaol_mingw_own_math.h"
#if GAOL_MINGW_OWN_MATH && defined(__aarch64__) && __MINGW64_VERSION_MAJOR >= 12
#error mingw-w64 for 64-bit ARM linked with msvcrt.dll
#endif]], [[]])],[gaol_refused_target=no],[gaol_refused_target=yes])
AC_MSG_RESULT(${gaol_refused_target})
if test "${gaol_refused_target}" = yes; then
    AC_MSG_ERROR([GAOL cannot be built with the $1 compiler $2 for this mingw-w64 for 64-bit ARM.
This mingw-w64, of version 12 or later and linked with msvcrt.dll rather than the UCRT, gives GAOL the fma() and round() of mingw-w64's own math library: on 64-bit ARM only mingw-w64 before version 12 is tested so (llvm-mingw 20230320), and no toolchain of version 12 or later linking msvcrt.dll is known to build GAOL there.
Build GAOL with a mingw-w64 of version 12 or later that links the UCRT (MSYS2 CLANGARM64, or llvm-mingw in its UCRT variant), with mingw-w64 11, or with Visual Studio (with CMake, -A ARM64).])
fi
CPPFLAGS=$gaol_save_cppflags
AC_MSG_CHECKING([whether the $1 compiler is Clang for a 32-bit ARM processor])
AC_COMPILE_IFELSE([AC_LANG_PROGRAM([[#if defined(__arm__) && !defined(__aarch64__) && defined(__clang__)
#error Clang for a 32-bit ARM processor
#endif]], [[]])],[clang_arm32=no],[clang_arm32=yes])
AC_MSG_RESULT(${clang_arm32})
if test "${clang_arm32}" = yes; then
    AC_MSG_ERROR([GAOL cannot be built with the $1 compiler $2, Clang for a 32-bit ARM processor.
Clang does not honour the rounding direction on 32-bit ARM processors: it does not support -frounding-math there (overriding currently unsupported rounding mode on this target) and optimizes floating-point operations as if they were always rounded to nearest. GAOL computes with the rounding direction set upward, so that the intervals it computes would not enclose the values they should (built by Clang 21, 4556 of 16000 random products, squares and cubes did not). The C compiler builds CORE-MATH and the C++ compiler the rest of GAOL: neither may be Clang there.
Build GAOL with GCC, which honours the rounding direction on 32-bit ARM processors: CXX=g++ CC=gcc ./configure, or CXX=arm-linux-gnueabihf-g++ CC=arm-linux-gnueabihf-gcc to cross-compile.])
fi
gaol_save_flags=$$3
$3="$gaol_save_flags -frounding-math"
AC_MSG_CHECKING([whether the $1 compiler accepts -frounding-math])
AC_COMPILE_IFELSE([AC_LANG_PROGRAM([[]], [[]])],[has_rounding_math_opt=yes],[has_rounding_math_opt=no])
AC_MSG_RESULT(${has_rounding_math_opt})
if test "${has_rounding_math_opt}" = yes; then
    # The message of the compiler, as CMake looks for it, and meson for the
    # group of the warning that gives it, rather than any warning made an
    # error: a warning the flags of the user give (an option of the link with
    # Clang, "argument unused during compilation") refused the compiler with
    # this message (GAOL v5)
    AC_MSG_CHECKING([whether the $1 compiler honours the rounding direction on this target])
    AC_COMPILE_IFELSE([AC_LANG_PROGRAM([[]], [[]])],
      [AS_IF([grep "unsupported rounding mode" conftest.err >/dev/null 2>&1],
             [honours_rounding=no], [honours_rounding=yes])],
      [honours_rounding=no])
    AC_MSG_RESULT(${honours_rounding})
    if test "${honours_rounding}" = no; then
        AC_MSG_ERROR([GAOL cannot be built with the $1 compiler $2 for this target.
This compiler does not honour the rounding direction on this target, and says so of -frounding-math (overriding currently unsupported rounding mode on this target). GAOL computes with the rounding direction set upward, so that the intervals it computes would not enclose the values they should (built by Clang 14 for 64-bit ARM processors, bounds of pow() and nth_root() did not). The C compiler builds CORE-MATH and the C++ compiler the rest of GAOL: neither may be such a compiler.
Build GAOL with a compiler that honours the rounding direction on this target, such as GCC or a later version of Clang (Clang 18 does on 64-bit ARM processors), for instance: CC=clang-18 CXX=clang++-18 ./configure (the clang-18 of Ubuntu 24.04, or any later version), or, where no such Clang is installed, CC=gcc CXX=g++ ./configure.])
    fi
fi
$3=$gaol_save_flags
AC_LANG_POP([$1])])
GAOL_REFUSE_COMPILER([C++], [$CXX], [CXXFLAGS])
GAOL_REFUSE_COMPILER([C], [$CC], [CFLAGS])
# mingw-w64 whose fma() or round() is wrong (GAOL_MINGW_OWN_MATH of
# gaol/gaol_config.h: before version 12, or linked with msvcrt.dll; and Cygwin
# for fma()) is built with GAOL's own: gaol_round() for round(), and for fma()
# the instruction with -mfma, which the build takes where the processor runs
# it, and gaol_fma() without (see CMakeLists.txt); gaol/gaol_config.h refuses,
# when compiling, mingw-w64 for 32-bit ARM, and for 64-bit ARM from version 12
# on when linked with msvcrt.dll (tests/refused_mingw_arm.cpp, with simulated
# macros)

# --enable-simd
AC_ARG_ENABLE(simd,
                [AS_HELP_STRING([--enable-simd],
                        [compute the intervals with the vector instructions of the processor, SSE2 on x86 and NEON on 64-bit ARM, rather than with the FPU @<:@default=yes@:>@])],
                [simd=${enable_simd}],
                [simd="yes"])
# On x86 processors (the target of the compiler, rather than the processor of
# the machine building, as CMakeLists.txt): the intervals are computed with
# SSE2 instructions (gaol_interval_sse_impl.h), -msse3 is given where the
# compiler takes it, and on 32-bit x86 the doubles are
# computed with SSE2 (-mfpmath=sse) rather than on the x87 unit, where CORE-MATH
# rounds some results twice and some bounds are wrong (see CMakeLists.txt), but
# for a processor without SSE2 (below, GAOL v5). On
# 32-bit Windows (MinGW-w64, MSYS2), where the memory of new is aligned on 8
# bytes and an SSE2 interval needs 16, the SSE2 intervals need the compiler to
# ask for aligned memory, -faligned-new=8, which the code using GAOL is given
# too (GAOL_PC_CFLAGS; GAOL v5, see CMakeLists.txt). A compiler that does not
# take it keeps the FPU intervals there. Clang with its driver for a target of
# Visual C++ has no such flag to give, and takes the SSE2 intervals that keep
# their bounds as two doubles (GAOL_SSE2_UNALIGNED_STORAGE of gaol/gaol_config.h).
using_sse2=no
has_sse3=no
using_neon=no
# On a 32-bit x86 processor without SSE2 (GAOL v5), the doubles are computed on
# the x87 unit, with GCC and -ffloat-store (GAOL_USING_X87_UNIT, see
# CMakeLists.txt): when the machine building does not run a program compiled
# with -msse2 -mfpmath=sse, or on --disable-sse2, a setting of the developers
# that --help does not list (GAOL_SSE2=OFF of CMake; --enable-sse2 keeps SSE2
# on a machine without it). When cross-compiling, SSE2 stays.
AC_ARG_ENABLE(sse2, [], [sse2_asked=${enable_sse2}], [sse2_asked=""])
using_x87=no
if test "${sse2_asked}" = no && test "${gaol_universal}" = yes; then
    AC_MSG_WARN([--disable-sse2 is read on a 32-bit x86 target only, and this one is not: it changes nothing])
fi
AC_ARG_ENABLE(arm64, [], [arm64_asked=${enable_arm64}], [arm64_asked="yes"])
if test "${arm64_asked}" = no && test "$simd" = yes; then
    AC_MSG_WARN([--disable-arm64 is no longer an option: the NEON intervals of 64-bit ARM processors follow --enable-simd (--disable-simd computes the intervals with the FPU)])
fi
arm64="$simd"
if test "${gaol_universal}" = yes; then
    AC_MSG_NOTICE([universal build of macOS (${gaol_archs}): the intervals are chosen by the architecture being compiled])
    if test "$simd" = yes; then
        case " ${gaol_archs} " in
          *" x86_64 "*)
            AC_DEFINE([GAOL_UNIVERSAL_SSE2],1,[Define this to 1 for the SSE2 intervals of the x86_64 part of a universal build of macOS])
            gaol_universal_sse2=yes ;;
        esac
        case " ${gaol_archs} " in
          *" arm64 "*)
            AC_DEFINE([GAOL_UNIVERSAL_NEON],1,[Define this to 1 for the NEON intervals of the arm64 part of a universal build of macOS])
            gaol_universal_neon=yes ;;
        esac
    fi
else
AC_LANG_PUSH([C++])
AC_MSG_CHECKING([whether the target is an x86 processor])
AC_COMPILE_IFELSE([AC_LANG_PROGRAM([[#if !(defined(__i386__) || defined(__x86_64__))
#error not an x86 processor
#endif]], [[]])],[target_x86=yes],[target_x86=no])
AC_MSG_RESULT(${target_x86})
AC_MSG_CHECKING([whether the target is a 32-bit x86 processor])
AC_COMPILE_IFELSE([AC_LANG_PROGRAM([[#if !defined(__i386__)
#error not a 32-bit x86 processor
#endif]], [[]])],[target_x86_32=yes],[target_x86_32=no])
AC_MSG_RESULT(${target_x86_32})
AC_MSG_CHECKING([whether the target is 32-bit Windows])
AC_COMPILE_IFELSE([AC_LANG_PROGRAM([[#if !(defined(_WIN32) && !defined(_WIN64))
#error not 32-bit Windows
#endif]], [[]])],[target_win32=yes],[target_win32=no])
AC_MSG_RESULT(${target_win32})
AC_LANG_POP([C++])
if test "${sse2_asked}" = no && test "${target_x86_32}" != yes; then
    AC_MSG_WARN([--disable-sse2 is read on a 32-bit x86 target only, and this one is not: it changes nothing])
fi
if test "${target_x86}" = yes; then
    if test "${target_x86_32}" = yes; then
        if test "${sse2_asked}" = no; then
            using_x87=yes
            AC_MSG_NOTICE([doubles computed on the x87 unit: --disable-sse2])
        elif test -z "${sse2_asked}"; then
            # After a program without SSE2: where none runs (a runtime library
            # missing), SSE2 stays, as when cross-compiling (see CMakeLists.txt)
            AC_LANG_PUSH([C++])
            AC_CACHE_CHECK([whether this machine runs a program], [gaol_cv_machine_runs_a_program],
            [AC_RUN_IFELSE([AC_LANG_PROGRAM([[]], [[volatile double a = 1.0; return a == 1.0 ? 0 : 1;]])],
                [gaol_cv_machine_runs_a_program=yes], [gaol_cv_machine_runs_a_program=no], [gaol_cv_machine_runs_a_program="no, cross-compiling"])])
            gaol_save_CXXFLAGS=$CXXFLAGS
            CXXFLAGS="${CXXFLAGS} -msse2 -mfpmath=sse"
            AC_CACHE_CHECK([whether this machine runs a program compiled with -msse2 -mfpmath=sse], [gaol_cv_machine_runs_sse2],
            [AC_RUN_IFELSE([AC_LANG_PROGRAM([[#include <emmintrin.h>]],
[[volatile double a = 1.0, b = 0.5;
return _mm_cvtsd_f64(_mm_add_sd(_mm_set_sd(a), _mm_set_sd(b))) == 1.5 ? 0 : 1;]])],
                [gaol_cv_machine_runs_sse2=yes], [gaol_cv_machine_runs_sse2=no], [gaol_cv_machine_runs_sse2="yes, cross-compiling"])])
            CXXFLAGS=$gaol_save_CXXFLAGS
            AC_LANG_POP([C++])
            if test "${gaol_cv_machine_runs_a_program}" = yes && test "${gaol_cv_machine_runs_sse2}" = no; then
                using_x87=yes
                AC_MSG_NOTICE([doubles computed on the x87 unit: this machine does not run a program compiled with -msse2 -mfpmath=sse])
            fi
        fi
        if test "${using_x87}" = yes; then
            # The C++ compiler, and the C one, which builds CORE-MATH
            AC_LANG_PUSH([C++])
            AC_COMPILE_IFELSE([AC_LANG_PROGRAM([[#if !defined(__GNUC__) || defined(__clang__) || defined(_WIN32) || defined(__CYGWIN__)
#error not GCC, or Windows
#endif]], [[]])],[gaol_x87_compiler=yes],[gaol_x87_compiler=no])
            AC_LANG_POP([C++])
            AC_LANG_PUSH([C])
            AC_COMPILE_IFELSE([AC_LANG_PROGRAM([[#if !defined(__GNUC__) || defined(__clang__) || defined(_WIN32) || defined(__CYGWIN__)
#error not GCC, or Windows
#endif]], [[]])],[],[gaol_x87_compiler=no])
            AC_LANG_POP([C])
            if test "${gaol_x87_compiler}" != yes; then
                AC_MSG_ERROR([GAOL computes its doubles on the x87 unit of a 32-bit x86 processor without SSE2 with GCC only, and not with MinGW-w64 or Cygwin: Clang ignores -ffloat-store, which rounds each double variable to a double there, and no job of the continuous integration runs MinGW-w64 or Cygwin there. Build GAOL with GCC, or for a processor with SSE2.])
            fi
            GAOL_ADD_INTERVAL_FLAG([-mfpmath=387])
            GAOL_PC_CFLAGS="${GAOL_PC_CFLAGS} -mfpmath=387 -ffloat-store"
            # GCC 13 and later keep the temporaries in long double in the strict
            # modes of C++ otherwise, which -ffloat-store does not store (see
            # CMakeLists.txt)
            GAOL_ADD_INTERVAL_FLAG([-fexcess-precision=fast])
            if test "${gaol_cxx_takes}" = yes; then
                GAOL_PC_CFLAGS="${GAOL_PC_CFLAGS} -fexcess-precision=fast"
            fi
            AC_DEFINE([GAOL_USING_X87_UNIT],1,
                [Define this to 1 where the doubles are computed on the x87 unit of a 32-bit x86 processor without SSE2])
            AC_MSG_WARN([GAOL computes its doubles on the x87 unit, for a 32-bit x86 processor without SSE2: on this kind of processor, nothing ensures that every interval GAOL computes is the tightest one (results rounded to nearest are rounded twice, in the registers of the x87 unit and then to a double). Built for a processor with SSE2, GAOL computes with SSE2.])
        else
            GAOL_ADD_INTERVAL_FLAG([-msse2 -mfpmath=sse])
            if test "${gaol_cxx_takes}" = yes; then
                GAOL_PC_CFLAGS="${GAOL_PC_CFLAGS} -msse2 -mfpmath=sse"
            fi
        fi
    fi
    has_aligned_new=yes
    simulates_msvc=no
    if test "$simd" = yes && test "${target_win32}" = yes; then
        # Clang with its driver for a target of Visual C++ simulates it (_MSC_VER):
        # no flag asks for the aligned memory of its STL, and its SSE2 intervals
        # need none (see CMakeLists.txt)
        simulates_msvc=${gaol_simulates_msvc}
        if test "${simulates_msvc}" != yes; then
            GAOL_CHECK_CXX_FLAG([-faligned-new=8], [has_aligned_new])
        fi
        if test "${has_aligned_new}" = no; then
            AC_MSG_NOTICE([SSE2 intervals left out on 32-bit Windows: the compiler has no way to ask for the aligned memory they need (-faligned-new=8)])
        fi
    fi
    if test "$simd" = yes && test "${has_aligned_new}" = yes && test "${using_x87}" != yes; then
        GAOL_CHECK_CXX_FLAG([-msse2], [has_sse2])
        if test "${has_sse2}" = yes; then
            using_sse2=yes
            CXXFLAGS="${CXXFLAGS} -msse2"
            # And the C sources, those of CORE-MATH, as CMake gives them (GAOL v5)
            GAOL_CHECK_C_FLAG([-msse2], [c_has_sse2])
            if test "${c_has_sse2}" = yes; then
                CFLAGS="${CFLAGS} -msse2"
            fi
            GAOL_INTERVAL_CXXFLAGS="${GAOL_INTERVAL_CXXFLAGS} -msse2"
            if test "${target_win32}" = yes && test "${simulates_msvc}" != yes; then
                CXXFLAGS="${CXXFLAGS} -faligned-new=8"
                GAOL_INTERVAL_CXXFLAGS="${GAOL_INTERVAL_CXXFLAGS} -faligned-new=8"
                GAOL_PC_CFLAGS="${GAOL_PC_CFLAGS} -faligned-new=8"
            fi
            AC_DEFINE([GAOL_USING_SSE2_INSTRUCTIONS],1,
                [Define this to 1 if SSE2 instructions are to be used])
            GAOL_CHECK_CXX_FLAG([-msse3], [has_sse3])
            if test "${has_sse3}" = yes; then
                CXXFLAGS="${CXXFLAGS} -msse3"
                GAOL_INTERVAL_CXXFLAGS="${GAOL_INTERVAL_CXXFLAGS} -msse3"
                GAOL_CHECK_C_FLAG([-msse3], [c_has_sse3])
                if test "${c_has_sse3}" = yes; then
                    CFLAGS="${CFLAGS} -msse3"
                fi
                AC_DEFINE([GAOL_USING_SSE3_INSTRUCTIONS],1,
                    [Define this to 1 if SSE3 instructions are to be used])
            fi
        fi
    fi
fi
# On 64-bit ARM processors, with --enable-simd (GAOL v5; --enable-arm64 was an
# option of its own, independent of --enable-simd, and is gone: it is read no
# more), the intervals are computed with NEON instructions
# (gaol_interval_neon.h), as CMakeLists.txt and meson.build do (see
# CMakeLists.txt). Where the test below compiles, whatever the processor of the
# machine building: GCC, Clang and AppleClang for AArch64 under Linux and macOS,
# and the Clang of MinGW-w64 and MSYS2 for Windows (GAOL v5), with the
# intrinsics of <arm_neon.h> and the registers of the rounding mode. NEON needs
# no flag. Not for 32-bit ARM or x86, where the intervals are computed with the
# FPU (SSE2 on x86, above). The refusals above (Clang 14, Clang on 32-bit ARM)
# come first. The program is the same as that of CMakeLists.txt and meson.build.
if test "$arm64" = yes; then
    AC_LANG_PUSH([C++])
    AC_MSG_CHECKING([whether the compiler takes the NEON intrinsics and the registers of the rounding mode for a 64-bit ARM target])
    AC_COMPILE_IFELSE([AC_LANG_SOURCE([[#if !defined(__aarch64__)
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
}]])],[using_neon=yes],[using_neon=no])
    AC_MSG_RESULT(${using_neon})
    AC_LANG_POP([C++])
    if test "${using_neon}" = yes; then
        AC_DEFINE([GAOL_USING_NEON_INSTRUCTIONS],1,
            [Define this to 1 if NEON instructions are to be used])
    fi
fi
fi
# --enable-preserve-rounding, which the AVX-512 path follows (GAOL v5)
AC_ARG_ENABLE(preserve-rounding,
            [AS_HELP_STRING([--enable-preserve-rounding],
                            [restore the rounding direction after each operation, rather than leaving it upward @<:@default=no@:>@])],
            [preserve_rounding=${enable_preserve_rounding}],
            [preserve_rounding="no"])
if test "${preserve_rounding}" = yes; then
   AC_DEFINE([GAOL_PRESERVE_ROUNDING],1,[define this to 1 if rounding direction should be preserved])
fi
# --enable-prefer-avx512: the AVX-512 path of +, -, *, /, sqr, sqrt and, with
# FMA, the integer powers beyond 1 and -1 within the range of their kernel
# (doc/using.md), as CMakeLists.txt and meson.build take it (see
# CMakeLists.txt). The compiler has to accept its instructions in a function
# with __attribute__((target("avx512f"))) and __builtin_cpu_supports(), which
# GCC and Clang on x86-64 do, but GCC for Windows, which does not align the
# stack for AVX-512 (see CMakeLists.txt): no flag, the attribute is per
# function.
# It is no option of the user (GAOL v5; the build decides, as CMakeLists.txt
# says, from the measures of doc/simd.md): the path spares the store of the
# rounding direction every operation pays with --enable-preserve-rounding, where
# every operation gains, and costs without it. So it is on where
# --enable-preserve-rounding is, and off otherwise. --enable-prefer-avx512
# asks for it without, --disable-prefer-avx512 refuses it with: settings of the
# developers, and of the users who build a package for any processor, which
# --help does not list. A default the compiler or the architecture cannot take
# degrades silently, where --enable-prefer-avx512 without the path is an error.
# The path is taken where the machine building runs it (GAOL_AVX512_ARITHMETIC
# below).
AC_ARG_ENABLE(prefer-avx512, [],
            [prefer_avx512=${enable_prefer_avx512}; prefer_avx512_explicit=yes],
            [prefer_avx512=${preserve_rounding}; prefer_avx512_explicit=no])
# The program is linked, not only compiled: __builtin_cpu_supports() needs
# __cpu_model, which the link finds in the library of the compiler (GAOL v5;
# CMake and meson link it too). The 64-bit ABI of x86-64 only, not x32
# (__ILP32__, 32-bit pointers), which CMake leaves out of the path too
# (CMAKE_SIZEOF_VOID_P) and which no job builds (GAOL v5: x32 took the path
# with configure and meson)
have_avx512_target=no
if test "${using_sse2}" = yes; then
    AC_LANG_PUSH([C++])
    AC_MSG_CHECKING([whether the compiler takes the AVX-512 instructions in a function with the target attribute])
    AC_LINK_IFELSE([AC_LANG_PROGRAM([[#include <immintrin.h>
#if !defined(__x86_64__) || defined(__ILP32__)
#error not the 64-bit ABI of x86-64
#endif
#if (defined(_WIN32) || defined(__CYGWIN__)) && defined(__GNUC__) && !defined(__clang__)
#error GCC for Windows does not align the stack for AVX-512
#endif
__attribute__((target("avx512f"))) double er_add(double a, double b)
{
    const __m512d x = _mm512_set1_pd(a);
    const __m512d y = _mm512_set1_pd(b);
    return _mm_cvtsd_f64(_mm512_castpd512_pd128(
        _mm512_add_round_pd(x, y, _MM_FROUND_TO_POS_INF | _MM_FROUND_NO_EXC)));
}]], [[return __builtin_cpu_supports("avx512f") != 0 ? 0 : 1;]])],
        [have_avx512_target=yes], [have_avx512_target=no])
    AC_MSG_RESULT(${have_avx512_target})
    AC_LANG_POP([C++])
    if test "${have_avx512_target}" = yes; then
        AC_DEFINE([GAOL_HAVE_AVX512_TARGET],1,
            [Define this to 1 if the compiler takes the AVX-512 instructions in a function with the target attribute])
    fi
fi
if test "${prefer_avx512}" = yes; then
    if test "${have_avx512_target}" = no; then
        if test "${prefer_avx512_explicit}" = yes; then
            AC_MSG_ERROR([--enable-prefer-avx512 takes the SSE2 intervals of x86-64, with Clang, or GCC except on Windows (MinGW-w64, Cygwin)])
        fi
        # The default --enable-preserve-rounding derived, and the compiler
        # or the architecture takes no path: the operations keep setting
        # the direction upward and giving it back, as a build with
        # --enable-preserve-rounding always did (GAOL v5)
        AC_MSG_NOTICE([no AVX-512 path of +, -, *, /, sqr, sqrt and, with FMA, the integer powers beyond 1 and -1 within the range of their kernel: the operations keep setting the rounding direction upward])
        prefer_avx512="no"
    else
        AC_DEFINE([GAOL_PREFER_AVX512],1,
            [Define this to 1 to ask for the AVX-512 path of +, -, *, /, sqr, sqrt and, with FMA, the integer powers beyond 1 and -1 within the range of their kernel])
    fi
fi
# GAOL_AVX512_ARITHMETIC: +, -, *, /, sqr, sqrt and, with FMA, the integer
# powers beyond 1 and -1 within the range of their kernel (doc/using.md) take
# the AVX-512 path, as CMakeLists.txt decides it: the path preferred, a compiler
# that takes it, and a machine building that runs it, which a program compiled
# and run tells. When cross-compiling no program can be run, and the path is
# left out, unless gaol_cv_machine_runs_avx512=yes is given to configure
# (GAOL_MACHINE_RUNS_AVX512 of CMake) to say that the machine running GAOL runs
# it. The library then needs a processor with the AVX-512 instructions, and the
# operations test nothing as they run (GAOL v5)
avx512_arithmetic=no
if test "${prefer_avx512}" = yes; then
    AC_LANG_PUSH([C++])
    AC_CACHE_CHECK([whether this machine runs the AVX-512 instructions], [gaol_cv_machine_runs_avx512],
    [AC_RUN_IFELSE([AC_LANG_PROGRAM([[#include <immintrin.h>
__attribute__((target("avx512f"))) double er_add(double a, double b)
{
    const __m512d x = _mm512_set1_pd(a);
    const __m512d y = _mm512_set1_pd(b);
    return _mm_cvtsd_f64(_mm512_castpd512_pd128(
        _mm512_add_round_pd(x, y, _MM_FROUND_TO_POS_INF | _MM_FROUND_NO_EXC)));
}]], [[volatile double one = 1.0, tiny = 8.67361737988403547205962240695953369140625e-19;
return __builtin_cpu_supports("avx512f") != 0 && er_add(one, tiny) > 1.0 ? 0 : 1;]])],
        [gaol_cv_machine_runs_avx512=yes], [gaol_cv_machine_runs_avx512=no], [gaol_cv_machine_runs_avx512="no, cross-compiling"])])
    avx512_arithmetic="${gaol_cv_machine_runs_avx512}"
    AC_LANG_POP([C++])
    if test "${avx512_arithmetic}" = yes; then
        AC_DEFINE([GAOL_AVX512_ARITHMETIC],1,
            [Define this to 1 where +, -, *, /, sqr, sqrt and, with FMA, the integer powers beyond 1 and -1 within the range of their kernel take the AVX-512 path])
    else
        AC_MSG_NOTICE([the AVX-512 path left out: this machine does not run the AVX-512 instructions, or GAOL is cross-compiled])
    fi
fi

# No option for the intervals of floats, gaol::intervalf and gaol::interval2f,
# unfinished, which only a developer of GAOL compiles (see gaol/gaol_config.h)

# The fused multiply-add instructions of the processor, as CMakeLists.txt and
# meson.build take them (see CMakeLists.txt): -mfma on x86,
# where it defines __FMA__, but with GCC for Windows (MinGW, Cygwin), which
# does not align the stack for the 256-bit registers of the AVX that -mfma
# turns on (GCC bug 54412): -mfma -mprefer-vector-width=128 there, for x86-64
# and 32-bit x86, which keeps the vectorizer to the 128-bit registers;
# -mfpu=neon-vfpv4 -mfloat-abi=hard on 32-bit ARM, where FMA is not on
# already.
# Given to the C and C++ sources (GAOL, CORE-MATH), and no longer to the code
# using GAOL (GAOL v5). -ffp-contract=off stays. There is
# no option (GAOL v5; --enable-fma was one, on by default): they are taken
# whenever the machine building runs a program compiled with them, which a
# program compiled and run tells; --disable-fma, a setting of the developers
# that --help does not list, leaves them out, for a library for any processor of
# the architecture. When cross-compiling no program can be run, and they are left
# out, unless gaol_cv_machine_runs_fma=yes is given to configure
# (GAOL_MACHINE_RUNS_FMA of CMake) to say that the machine running GAOL has them
# (see CMakeLists.txt: macOS 14 under Rosetta).
AC_ARG_ENABLE(fma, [], [fma=${enable_fma}], [fma="yes"])
# GAOL_CHECK_FMA_FLAGS(flags, macro, variable): whether the C++ and the C
# compilers, given flags, define macro, and link a program so compiled
AC_DEFUN([GAOL_CHECK_FMA_FLAGS],
[$3=no
AC_MSG_CHECKING([whether $1 gives the fused multiply-add instructions])
AC_LANG_PUSH([C++])
gaol_save_CXXFLAGS=$CXXFLAGS
CXXFLAGS="${CXXFLAGS} $1"
AC_LINK_IFELSE([AC_LANG_PROGRAM([[#if !defined($2)
#error no fused multiply-add instructions
#endif]], [[]])],[$3=yes])
CXXFLAGS=$gaol_save_CXXFLAGS
AC_LANG_POP([C++])
if test "${$3}" = yes; then
    AC_LANG_PUSH([C])
    gaol_save_CFLAGS=$CFLAGS
    CFLAGS="${CFLAGS} $1"
    AC_LINK_IFELSE([AC_LANG_PROGRAM([[#if !defined($2)
#error no fused multiply-add instructions
#endif]], [[]])],[],[$3=no])
    CFLAGS=$gaol_save_CFLAGS
    AC_LANG_POP([C])
fi
AC_MSG_RESULT([${$3}])])
gaol_fma_flags=""
if test "$fma" = yes && test "${gaol_universal}" = yes; then
    AC_MSG_NOTICE([fused multiply-add instructions left out: universal build of macOS, -mfma fails for its arm64 part, which has them without a flag])
elif test "$fma" = yes && test "${using_x87}" = yes; then
    # They compute in the SSE registers, which a processor without SSE2 has not
    # (GAOL v5, see CMakeLists.txt)
    AC_MSG_NOTICE([fused multiply-add instructions left out: the doubles are computed on the x87 unit])
elif test "$fma" = yes; then
    AC_LANG_PUSH([C++])
    AC_COMPILE_IFELSE([AC_LANG_PROGRAM([[#if !((defined(_WIN32) || defined(__CYGWIN__)) && defined(__GNUC__) && !defined(__clang__))
#error not GCC for Windows
#endif]], [[]])],[gaol_mingw_gcc=yes],[gaol_mingw_gcc=no])
    AC_COMPILE_IFELSE([AC_LANG_PROGRAM([[#if !defined(__x86_64__) && !defined(__i386__)
#error not an x86 target
#endif]], [[]])],[gaol_x86=yes],[gaol_x86=no])
    AC_COMPILE_IFELSE([AC_LANG_PROGRAM([[#if !defined(__arm__) || defined(__ARM_FEATURE_FMA)
#error not a 32-bit ARM target without FMA
#endif]], [[]])],[gaol_arm32_without_fma=yes],[gaol_arm32_without_fma=no])
    AC_LANG_POP([C++])
    if test "${gaol_mingw_gcc}" = yes; then
        # Both options, or none: -mfma alone lets GCC spill 256-bit registers
        # to a stack it does not align on Windows (see CMakeLists.txt)
        if test "${gaol_x86}" = yes; then
            GAOL_CHECK_FMA_FLAGS([-mfma -mprefer-vector-width=128], [__FMA__], [gaol_has_fma])
            if test "${gaol_has_fma}" = yes; then
                gaol_fma_flags="-mfma -mprefer-vector-width=128"
            else
                AC_MSG_NOTICE([fused multiply-add instructions left out: this GCC for Windows takes no -mfma -mprefer-vector-width=128 (the option is from GCC 8), and -mfma alone leaves its 256-bit registers on a stack it does not align])
            fi
        else
            AC_MSG_NOTICE([fused multiply-add instructions left out: GCC for Windows takes them for x86 only])
        fi
    else
        GAOL_CHECK_FMA_FLAGS([-mfma], [__FMA__], [gaol_has_fma])
        if test "${gaol_has_fma}" = yes; then
            gaol_fma_flags="-mfma"
        elif test "${gaol_arm32_without_fma}" = yes; then
            GAOL_CHECK_FMA_FLAGS([-mfpu=neon-vfpv4 -mfloat-abi=hard], [__ARM_FEATURE_FMA], [gaol_has_fma])
            if test "${gaol_has_fma}" = yes; then
                gaol_fma_flags="-mfpu=neon-vfpv4 -mfloat-abi=hard"
            fi
        fi
    fi
    if test -n "${gaol_fma_flags}"; then
        # fma(a, b, -1) is -2^-60 exactly, which a product rounded first gives as 0.
        # __builtin_fma, not std::fma: the test is built without optimization,
        # and std::fma is then a call of the fma() of the library, which is not
        # the instruction to run (and that of Cygwin gives 0: GAOL v5)
        AC_LANG_PUSH([C++])
        gaol_save_CXXFLAGS=$CXXFLAGS
        CXXFLAGS="${CXXFLAGS} ${gaol_fma_flags}"
        AC_CACHE_CHECK([whether this machine runs a program compiled with ${gaol_fma_flags}], [gaol_cv_machine_runs_fma],
        [AC_RUN_IFELSE([AC_LANG_PROGRAM([[#include <cmath>
#if defined(__GNUC__)
#  define GAOL_TEST_FMA(a, b, c) __builtin_fma(a, b, c)
#else
#  define GAOL_TEST_FMA(a, b, c) std::fma(a, b, c)
#endif]],
[[volatile double a = 1.0 + 1.0 / 1073741824.0, b = 1.0 - 1.0 / 1073741824.0, c = -1.0;
return GAOL_TEST_FMA(a, b, c) == -1.0 / 1152921504606846976.0 ? 0 : 1;]])],
            [gaol_cv_machine_runs_fma=yes], [gaol_cv_machine_runs_fma=no], [gaol_cv_machine_runs_fma="no, cross-compiling"])])
        CXXFLAGS=$gaol_save_CXXFLAGS
        AC_LANG_POP([C++])
        if test "${gaol_cv_machine_runs_fma}" != yes; then
            AC_MSG_NOTICE([fused multiply-add instructions left out: this machine does not run a program compiled with ${gaol_fma_flags}, or GAOL is cross-compiled (gaol_cv_machine_runs_fma=yes says that the machine running GAOL has them)])
            gaol_fma_flags=""
        fi
    fi
    CXXFLAGS="${CXXFLAGS} ${gaol_fma_flags}"
    CFLAGS="${CFLAGS} ${gaol_fma_flags}"
    GAOL_INTERVAL_CXXFLAGS="${GAOL_INTERVAL_CXXFLAGS} ${gaol_fma_flags}"
fi
# GAOL_USING_FMA_INSTRUCTIONS: the library compiled for x86 with -mfma runs only
# on a processor that has the instructions, and gaol_fma() of
# gaol/core/gaol_interval_core.h is then the instruction in an asm statement of
# the code using GAOL (GAOL v5; see CMakeLists.txt). -mfma is taken only where it
# defines __FMA__, on x86 (GAOL_CHECK_FMA_FLAGS above)
case " ${gaol_fma_flags} " in
    *" -mfma "*)
        AC_DEFINE([GAOL_USING_FMA_INSTRUCTIONS],1,
            [Define this to 1 where the library is compiled for x86 with the fused multiply-add instructions])
        ;;
esac




# The 128-bit integer of the accurate phases of CORE-MATH and of GAOL's exact
# products (gaol/math/gaol_u128.h): the type of the compiler where it has one,
# else two 64-bit halves, which gaol_u128.h takes by itself (Visual C++ and the
# 32-bit targets of GCC). The check asks that header, as CMakeLists.txt does,
# and says which; CPPFLAGS=-DGAOL_U128_FORCE_EMULATION=1 has the halves where
# the compiler has a type, a setting of the developers (GAOL v5).
AC_LANG_PUSH([C++])
gaol_save_CPPFLAGS=$CPPFLAGS
CPPFLAGS="$CPPFLAGS -I$srcdir"
AC_MSG_CHECKING([whether the compiler has a 128-bit integer type])
AC_COMPILE_IFELSE([AC_LANG_PROGRAM([[#include "gaol/math/gaol_u128.h"
#if !GAOL_U128_NATIVE
#error the compiler has no 128-bit integer type
#endif]], [[]])],[gaol_has_u128=yes],[gaol_has_u128=no])
AC_MSG_RESULT([${gaol_has_u128}])
CPPFLAGS=$gaol_save_CPPFLAGS
AC_LANG_POP([C++])
if test "${gaol_has_u128}" = no; then
    AC_MSG_NOTICE([128-bit integer: the two halves of gaol/math/gaol_u128.h, as with Visual C++ and on a 32-bit target])
fi


# The mathematical library
#
# GAOL bounds every one of its elementary functions with CORE-MATH
# (https://core-math.gitlabpages.inria.fr, MIT licence), whose sources are in
# 3rd/math-core and are compiled into libgaol itself (3rd/Makefile.am makes of
# them a convenience library, which gaol/Makefile.am puts into libgaol): there
# is no library to find, to build apart or to link along with GAOL.
#
# CORE-MATH is correctly rounded in the rounding direction in effect, so GAOL
# takes its values as bounds without moving them outward and without switching
# the rounding direction (gaol/math/gaol_double_op.h).
# -fno-lto for the sources of CORE-MATH, where the interprocedural optimization
# costs, while it makes GAOL's own operations faster (see doc/three-builds.md).
# It comes before CFLAGS on the command line, and the last of the two wins: a
# -flto in CFLAGS reaches these sources all the same (GAOL v5)
GAOL_CHECK_C_FLAG([-fno-lto], [core_math_takes_fno_lto])
CORE_MATH_NO_LTO=""
if test "${core_math_takes_fno_lto}" = yes; then
   CORE_MATH_NO_LTO="-fno-lto"
fi
AC_SUBST([CORE_MATH_NO_LTO])

# CORE-MATH asks for its computations to be rounded to double precision
# (FLT_EVAL_METHOD = 0, see 3rd/math-core/README.md), which GAOL gets on x86 by
# computing with SSE2 and which this asks the compiler for as well; not on the
# x87 unit, where GCC 9 computes expressions of constants with it at compile
# time, rounded to nearest (GAOL v5, see CMakeLists.txt)
GAOL_CHECK_C_FLAG([-fexcess-precision=standard], [core_math_takes_excess_precision])
CORE_MATH_EXCESS_PRECISION=""
if test "${core_math_takes_excess_precision}" = yes && test "${using_x87}" != yes; then
   CORE_MATH_EXCESS_PRECISION="-fexcess-precision=standard"
fi
AC_SUBST([CORE_MATH_EXCESS_PRECISION])

AC_MSG_NOTICE([elementary functions: CORE-MATH, from 3rd/math-core (correctly rounded)])



# --enable-verbose-mode: a line on the standard error when GAOL initializes and
# cleans up, a setting of the developers that --help does not list (GAOL v5)
AC_ARG_ENABLE(verbose-mode, [],
                 [verbose=${enable_verbose_mode}],
                 [verbose="no"])
if test "$verbose" = yes; then
  AC_DEFINE(GAOL_VERBOSE_MODE,1,
        [Define this to 1 to enable verbose mode])
fi

# The build type, as CMAKE_BUILD_TYPE and --buildtype of meson (GAOL v5): the
# Release build by default, and --enable-debug the Debug build, GAOL compiled
# for debugging: -g, no optimization, no NDEBUG (GAOL checks its assertions,
# with assert), and GAOL_DEBUGGING. It gave g++ alone -g -ansi -Weffc++
# -pedantic, on top of the optimizations of --enable-optimize.
AC_ARG_ENABLE(debug,
            [AS_HELP_STRING([--enable-debug],
                            [build GAOL for debugging, as the Debug build of CMake: -g, no optimization, and GAOL checks its assertions (GAOL_DEBUGGING); the Release build otherwise @<:@default=no@:>@])],
            [debug=${enable_debug}],
            [debug="no"])

# The Release build is the default, and --enable-optimize is gone (GAOL v5; it
# was the Release build, and --disable-optimize compiled with -O): CMake never
# had it, and meson's is gone
optimize="yes"
GAOL_ALIGN_CXXFLAGS=""
GAOL_ALIGN_CFLAGS=""
# The flags of the library alone (GAOL_ADD_LIBRARY_FLAG), as CMake and meson
# give them: the optimizations added to -O3, hidden visibility, the warnings
GAOL_LIBRARY_CXXFLAGS=""
GAOL_LIBRARY_CFLAGS=""
if test "$debug" = yes; then
    optimize="no (--enable-debug)"
    AC_DEFINE(GAOL_DEBUGGING,1,[Define this to 1 to have GAOL check its assertions (Debug build)])
    CXXFLAGS="${CXXFLAGS} -g"
    CFLAGS="${CFLAGS} -g"
    GAOL_USER_CXXFLAGS="${GAOL_USER_CXXFLAGS} -g"
else
    # With any compiler, each flag where the compiler accepts it (they were
    # added when the compiler was named g++ exactly, and clang++ or g++-13
    # compiled without any optimization), and NDEBUG, as the Release build of
    # CMake and meson define it. -O3 for everything that is compiled, the
    # other optimizations for the library alone, as CMake (GAOL_RELEASE_FLAGS)
    # and meson give them: the tests, the examples and the benchmarks are
    # compiled as the code using GAOL, and make perf measures what CMake does
    GAOL_ADD_FLAG([-O3])
    if test "${gaol_cxx_takes}" = yes; then
        GAOL_USER_CXXFLAGS="${GAOL_USER_CXXFLAGS} -O3"
    fi
    for gaol_flag in -funroll-loops -fomit-frame-pointer -fexpensive-optimizations; do
        GAOL_ADD_LIBRARY_FLAG([${gaol_flag}])
    done
    CPPFLAGS="${CPPFLAGS} -DNDEBUG"
    # -falign-functions=64, explained in CMakeLists.txt, for the library alone
    # as CMake gives it, not for the tests, the examples and the benchmarks:
    # substituted into gaol/Makefile.am and 3rd/Makefile.am, not added to
    # CXXFLAGS and CFLAGS
    GAOL_CHECK_CXX_FLAG([-falign-functions=64], [gaol_cxx_takes_align])
    if test "${gaol_cxx_takes_align}" = yes; then
        GAOL_ALIGN_CXXFLAGS="-falign-functions=64"
    fi
    GAOL_CHECK_C_FLAG([-falign-functions=64], [gaol_c_takes_align])
    if test "${gaol_c_takes_align}" = yes; then
        GAOL_ALIGN_CFLAGS="-falign-functions=64"
    fi
fi
AC_SUBST([GAOL_ALIGN_CXXFLAGS])
AC_SUBST([GAOL_ALIGN_CFLAGS])
GAOL_CHECK_CXX_FLAG([-fvisibility-inlines-hidden -fvisibility=hidden], [has_visibility_opt])
if test "${has_visibility_opt}" = yes; then
    GAOL_LIBRARY_CXXFLAGS="${GAOL_LIBRARY_CXXFLAGS} -fvisibility-inlines-hidden -fvisibility=hidden"
    AC_DEFINE(GAOL_HAVE_VISIBILITY_OPTIONS,1,
                [Define this to 1 if the compiler supports the "-fvisibility" option])
fi
# The C sources (CORE-MATH) hidden too, as CMake builds them: the symbols of the
# shared library are the same with the three builds (GAOL v5)
GAOL_CHECK_C_FLAG([-fvisibility=hidden], [c_has_visibility_opt])
if test "${c_has_visibility_opt}" = yes; then
    GAOL_LIBRARY_CFLAGS="${GAOL_LIBRARY_CFLAGS} -fvisibility=hidden"
fi

GAOL_LIBRARY_CFLAGS="${GAOL_LIBRARY_CFLAGS} -Wall -Wconversion"
GAOL_LIBRARY_CXXFLAGS="${GAOL_LIBRARY_CXXFLAGS} -Wall -Wconversion"
AC_SUBST([GAOL_LIBRARY_CXXFLAGS])
AC_SUBST([GAOL_LIBRARY_CFLAGS])


# -ffloat-store only where doubles are still computed on the x87 unit
# (FLT_EVAL_METHOD not 0), whose 80-bit registers keep more digits than a
# double. It was added wherever SSE2 was not used, 64-bit ARM included, where
# doubles gain nothing from it (as CMakeLists.txt)
AC_LANG_PUSH([C++])
OLD_CXXFLAGS=$CXXFLAGS
CXXFLAGS="${CXXFLAGS} -ffloat-store"
AC_MSG_CHECKING(whether doubles are computed in extended precision, with -ffloat-store accepted)
AC_COMPILE_IFELSE([AC_LANG_PROGRAM([[#include <cfloat>
#if defined(FLT_EVAL_METHOD) && FLT_EVAL_METHOD == 0
#error doubles are computed in double precision
#endif]], [[]])],[float_store_needed=yes],[float_store_needed=no])
AC_MSG_RESULT(${float_store_needed})
if test "${float_store_needed}" = no; then
    CXXFLAGS=${OLD_CXXFLAGS}
else
    GAOL_INTERVAL_CXXFLAGS="${GAOL_INTERVAL_CXXFLAGS} -ffloat-store"
    # And the C sources, as CMake and meson give it (GAOL v5)
    GAOL_CHECK_C_FLAG([-ffloat-store], [c_has_float_store])
    if test "${c_has_float_store}" = yes; then
        CFLAGS="${CFLAGS} -ffloat-store"
    fi
fi
AC_LANG_POP([C++])

# --disable-exceptions: GAOL aborts to signal an error rather than raising an
# exception, a setting of the developers that --help does not list (GAOL v5)
AC_ARG_ENABLE(exceptions, [],
              [exceptions=${enable_exceptions}],
              [exceptions="yes"])
if test "$exceptions" = "yes"; then
   AC_DEFINE(GAOL_EXCEPTIONS_ENABLED,1,
    [Define this to 1 to allow raising exceptions instead of simply aborting])
fi


# --enable-coverage: GAOL and its tests compiled with the counters of gcov
# (--coverage), and the target coverage of the top Makefile, which runs the
# tests and writes the report in coverage/ with gcovr, as GAOL_COVERAGE of CMake
# and enable-coverage of meson (GAOL v5). GCC and Clang only; the build should be
# the Debug one for the counts to follow the source.
AC_ARG_ENABLE(coverage,
            [AS_HELP_STRING([--enable-coverage],
                            [compile GAOL and its tests with the counters of gcov, and add the target coverage, which runs the tests (--with-tests) and writes the report in coverage/; GCC and Clang, with --enable-debug @<:@default=no@:>@])],
            [coverage=${enable_coverage}],
            [coverage="no"])
if test "${coverage}" = yes; then
    GAOL_CHECK_CXX_FLAG([--coverage], [gaol_cxx_coverage])
    GAOL_CHECK_C_FLAG([--coverage], [gaol_c_coverage])
    if test "${gaol_cxx_coverage}" != yes || test "${gaol_c_coverage}" != yes; then
        AC_MSG_ERROR([--enable-coverage needs GCC or Clang: the compiler takes no --coverage])
    fi
    AC_CHECK_PROG(GCOVR, gcovr, gcovr, no)
    if test "${GCOVR}" = no; then
        AC_MSG_ERROR([--enable-coverage needs gcovr, which was not found: pip install gcovr, or apt install gcovr])
    fi
    AC_CHECK_PROG(PYTHON3, python3, python3, no)
    if test "${PYTHON3}" = no; then
        AC_MSG_ERROR([--enable-coverage needs python3, which writes the page of conclusions of coverage/])
    fi
    if test "${debug}" != yes; then
        AC_MSG_WARN([--enable-coverage without --enable-debug: the optimizations move the code around, and the counts no longer follow the source])
    fi
    CFLAGS="${CFLAGS} --coverage -fprofile-update=atomic"
    CXXFLAGS="${CXXFLAGS} --coverage -fprofile-update=atomic"
    GAOL_USER_CXXFLAGS="${GAOL_USER_CXXFLAGS} --coverage -fprofile-update=atomic"
    LDFLAGS="${LDFLAGS} --coverage"
fi
AC_SUBST([GCOVR])
AC_SUBST([PYTHON3])
AM_CONDITIONAL([COVERAGE], [test "${coverage}" = yes])

# --with-tests: the unit tests of tests/, built by make and run by make test
# and make check, as WITH_TESTS of CMake and with-tests of meson (GAOL v5)
AC_ARG_WITH([tests],
            [AS_HELP_STRING([--with-tests],
                            [build the unit tests of tests/, which make test and make check run @<:@default=no@:>@])],
            [with_tests=${withval}],
            [with_tests="no"])
AM_CONDITIONAL([WITH_TESTS], [test "${with_tests}" = yes])
# The time limit of a test: 300 seconds, which meson gives all of them and CMake
# gives numbers (GAOL_NUMBERS_TIMEOUT), by timeout of GNU coreutils (gtimeout
# where Homebrew installs it). A test that hangs fails, rather than holding the
# build until something stops it (GAOL v5)
AC_CHECK_PROGS([GAOL_TIMEOUT], [timeout gtimeout])
AM_CONDITIONAL([GAOL_HAVE_TIMEOUT], [test -n "${GAOL_TIMEOUT}"])
# -Wno-psabi for the tests where the compiler takes it, as
# tests/CMakeLists.txt gives it (GAOL v5)
GAOL_CHECK_CXX_FLAG([-Wno-psabi], [gaol_cxx_wno_psabi])
GAOL_TESTS_CXXFLAGS=""
if test "${gaol_cxx_wno_psabi}" = yes; then
    GAOL_TESTS_CXXFLAGS="-Wno-psabi"
fi
AC_SUBST([GAOL_TESTS_CXXFLAGS])
# tests/rounding_direction.cpp, which is compiled without the flag of the fused
# multiply-add instructions, is told that the library has it (GAOL v5)
AM_CONDITIONAL([GAOL_LIBRARY_FMA], [test -n "${gaol_fma_flags}"])
# intervalf and interval2f, the tests of the intervals of floats: built and run
# only where a developer of GAOL defines GAOL_FLOAT_INTERVALS in
# gaol/gaol_config.h, interval2f where the build uses the SSE3 instructions
# (not in a universal build of macOS, has_sse3 being no there), as
# tests/CMakeLists.txt and tests/meson.build read the same line of the file
# ([[:space:]] after the name: the CR of a file checked out with CRLF line
# endings, which CMake and Python drop). Not an option: make runs configure
# again when the file changes (CONFIG_STATUS_DEPENDENCIES of Makefile.am, with
# --with-tests) (GAOL v5)
gaol_float_intervals=no
if grep -E ['^[[:blank:]]*#[[:blank:]]*define[[:blank:]]+GAOL_FLOAT_INTERVALS([[:space:]]|$)'] "${srcdir}/gaol/gaol_config.h" >/dev/null 2>&1; then
    gaol_float_intervals=yes
fi
AM_CONDITIONAL([GAOL_FLOAT_INTERVALS_TESTS], [test "${gaol_float_intervals}" = yes])
AM_CONDITIONAL([GAOL_INTERVAL2F_TESTS], [test "${gaol_float_intervals}" = yes && test "${has_sse3}" = yes])

# --with-examples: the examples of examples/, built by make and run by make
# check, as WITH_EXAMPLES of CMake and with-examples of meson (GAOL v5)
AC_ARG_WITH([examples],
            [AS_HELP_STRING([--with-examples],
                            [build the examples of examples/, which make check runs @<:@default=no@:>@])],
            [with_examples=${withval}],
            [with_examples="no"])
AM_CONDITIONAL([WITH_EXAMPLES], [test "${with_examples}" = yes])
# The threads of the example 13_rounding_environment (std::thread), which the
# glibc before 2.34 needs -pthread for
GAOL_CHECK_CXX_FLAG([-pthread], [gaol_cxx_pthread])
PTHREAD_FLAGS=""
if test "${gaol_cxx_pthread}" = yes; then
    PTHREAD_FLAGS="-pthread"
fi
AC_SUBST([PTHREAD_FLAGS])
# tests/automatic_cleanup.cpp and tests/bad_snprintf.cpp, on Linux only, and with
# a static libgaol: a shared one initializes itself before the constructor of
# the first reads the rounding direction, and is out of the reach of the link
# option --wrap of the second, which CMake (BUILD_SHARED_LIBS) and meson
# (default_library) leave out too. libtool sets enable_static (yes by default).
# Not on Android, whose host_os (linux-android, linux-androideabi) begins with
# linux too: CMake (CMAKE_SYSTEM_NAME Android) and meson (android) leave the
# two tests out there (GAOL v5: configure alone built them)
case $host_os in
  *-android*) gaol_host_linux=no ;;
  linux*) gaol_host_linux=yes ;;
  *) gaol_host_linux=no ;;
esac
AM_CONDITIONAL([HOST_LINUX], [test "${gaol_host_linux}" = yes])
AM_CONDITIONAL([GAOL_STATIC_LIBRARY], [test "${enable_static}" = yes])

# The tools that compile the manual of GAOL v5 (make -C manual pdf)
AC_CHECK_PROG(PDFLATEX,pdflatex,pdflatex,no)
AC_CHECK_PROG(BIBTEX,bibtex,bibtex,no)
AC_CHECK_PROG(MAKEINDEX,makeindex,makeindex,no)
if test "$MAKEINDEX" = "no"; then
  AC_CHECK_PROG(MAKEINDEX,makeidx,makeidx,no)
fi
AM_CONDITIONAL(PDF_TO_LATEX,
               [test "${PDFLATEX}" != "no" -a "$MAKEINDEX" != "no" -a "$BIBTEX" != "no"])

# What GAOL's sources read of the system (gaol/gaol_fpu.h), as the CMake and
# the meson builds check it. The checks of headers, functions, types and
# sizes nothing read are gone, as AC_FUNC_MALLOC and AC_FUNC_REALLOC, which
# replaced malloc() and realloc() by rpl_malloc() and rpl_realloc() in a
# cross-compilation (GAOL v5).
AC_LANG([C++])
AC_CHECK_HEADER([fenv.h],
                [AC_DEFINE([GAOL_HAVE_FENV_H],1,[Define to 1 if you have the <fenv.h> header file.])],
                [], [/* fenv.h alone */])


# The flags of interval arithmetic, for the C++ and the C compiler, each where
# the compiler accepts it, as CMakeLists.txt gives them: -frounding-math,
# -ffp-contract=off (without it, compilers contract a multiplication and an
# addition into a fused one as if rounding to nearest: on 64-bit ARM,
# -(.5*l - .5*r) and -.5*l + .5*r both became fnma(.5, l, .5*r), and mid() a
# single double), -fno-fast-math (the fast-math optimizations would round to
# nearest and drop the checks of NaN and infinities)
AC_LANG([C])
for gaol_flag in -frounding-math -ffp-contract=off -fno-fast-math; do
    GAOL_ADD_INTERVAL_FLAG([${gaol_flag}])
done
# -fno-fast-math for the code using GAOL too (GAOL_PC_CFLAGS: gaol.pc, and the
# tests and the examples compiled as that code), as CMakeLists.txt gives it to
# gaol::gaol (GAOL v5: given again after #449, which had taken it out with the
# other flags): after the flags of the project, it turns off -ffast-math,
# -ffinite-math-only, and -fno-honor-nans and -fno-honor-infinities of Clang,
# which no macro shows and which break the inline functions of GAOL
GAOL_CHECK_CXX_FLAG([-fno-fast-math], [gaol_cxx_takes_no_fast_math])
if test "${gaol_cxx_takes_no_fast_math}" = yes; then
    GAOL_PC_CFLAGS="${GAOL_PC_CFLAGS} -fno-fast-math"
fi
# -frounding-math for the code using GAOL too, after -fno-fast-math, without
# --enable-preserve-rounding, as CMakeLists.txt gives it to gaol::gaol, where
# the reason is: GAOL leaves the doubles of the program rounded upward from its
# initialization on, and without it GCC computes some of them when compiling,
# to nearest (GAOL v5: given again after #449, which had taken it out)
if test "${preserve_rounding}" != yes; then
    GAOL_CHECK_CXX_FLAG([-frounding-math], [gaol_cxx_takes_rounding_math])
    if test "${gaol_cxx_takes_rounding_math}" = yes; then
        GAOL_PC_CFLAGS="${GAOL_PC_CFLAGS} -frounding-math"
    fi
fi
# The tests project_options_* (tests/Makefile.am), one for each option of a
# project that the -fno-fast-math of gaol.pc turns off, where the C++ compiler
# takes the options: -ffast-math and -ffinite-math-only, and -fno-honor-nans and
# -fno-honor-infinities, which are options of Clang alone (GAOL v5)
GAOL_CHECK_CXX_FLAG([-ffast-math -ffinite-math-only], [gaol_cxx_takes_fast_math_options])
GAOL_CHECK_CXX_FLAG([-fno-honor-nans -fno-honor-infinities], [gaol_cxx_takes_no_honor_options])
AM_CONDITIONAL([GAOL_TAKES_FAST_MATH_OPTIONS], [test "${gaol_cxx_takes_fast_math_options}" = yes])
AM_CONDITIONAL([GAOL_TAKES_NO_HONOR_OPTIONS], [test "${gaol_cxx_takes_no_honor_options}" = yes])
# -fno-section-anchors with GCC 12 for a 64-bit ARM target (Debian 12), as
# CMakeLists.txt gives it, where the reason is: with -frounding-math, GCC
# writes std::numeric_limits<double>::denorm_min() in a constant initializer
# as a 16-byte long double, and the constants after it in the anchor of the
# section (-fsection-anchors) are read 8 bytes too early: a constant array of
# tests/numbers.cpp was read wrongly, and the test never ended
AC_LANG_PUSH([C++])
AC_MSG_CHECKING([whether the C++ compiler is GCC 12 for a 64-bit ARM target])
AC_COMPILE_IFELSE([AC_LANG_PROGRAM([[
#if defined(__clang__) || !defined(__GNUC__) || __GNUC__ != 12 || !defined(__aarch64__)
#error not GCC 12 for a 64-bit ARM target
#endif
]], [[]])],[gaol_gcc_12_aarch64=yes],[gaol_gcc_12_aarch64=no])
AC_MSG_RESULT([${gaol_gcc_12_aarch64}])
AC_LANG_POP([C++])
if test "${gaol_gcc_12_aarch64}" = yes; then
    GAOL_ADD_INTERVAL_FLAG([-fno-section-anchors])
fi
AC_SUBST([GAOL_PC_CFLAGS])
AC_SUBST([GAOL_INTERVAL_CXXFLAGS])
AC_SUBST([GAOL_USER_CXXFLAGS])


AC_CONFIG_FILES([gaol.pc
                 Makefile
                 3rd/Makefile
                 gaol/Makefile
                 tests/Makefile
                 examples/Makefile
                 manual/Makefile
                 manual/v4/gaol_version.tex
                 manual/v5/gaol_version.tex])

AC_OUTPUT

gaol_sse2_text=${using_sse2}
gaol_neon_text=${using_neon}
if test "${gaol_universal}" = yes; then
  gaol_sse2_text="by architecture: ${gaol_universal_sse2:-no} for x86_64"
  gaol_neon_text="by architecture: ${gaol_universal_neon:-no} for arm64"
fi
printf "\nConfigured gaol v. ${GAOL_VERSION} on $host\n"
printf "CC\t\t\t= ${CC}\n"
printf "CFLAGS\t\t\t= ${CFLAGS}\n"
printf "CXX\t\t\t= ${CXX}\n"
printf "CXXFLAGS\t\t= ${CXXFLAGS}\n"
printf "elementary functions\t= CORE-MATH (3rd/math-core, correctly rounded)\n"
printf "optimize\t\t= $optimize\n"
printf "debug\t\t\t= $debug\n"
printf "coverage\t\t= ${coverage}\n"
printf "preserve rounding\t= ${preserve_rounding}\n"
printf "AVX-512 path preferred\t= ${prefer_avx512}\n"
printf "AVX-512 path taken\t= ${avx512_arithmetic}\n"
printf "exceptions\t\t= $exceptions\n"
printf "fused multiply-add\t= ${gaol_fma_flags:-no}\n"
printf "128-bit integer type\t= ${gaol_has_u128}\n"
printf "universal macOS\t\t= ${gaol_universal} ${gaol_archs}\n"
printf "SSE2\t\t\t= ${gaol_sse2_text}\n"
printf "SSE3\t\t\t= ${has_sse3}\n"
printf "NEON\t\t\t= ${gaol_neon_text}\n"
printf "tests\t\t\t= ${with_tests}\n"
printf "examples\t\t= ${with_examples}\n"
printf "pdflatex\t\t= $PDFLATEX\n"
printf "makeindex\t\t= $MAKEINDEX\n"
printf "bibtex\t\t\t= $BIBTEX\n"
# The warning of a configure generated for another version than that of
# VERSION.txt, again after the summary, where it is seen (GAOL v5)
if test -n "$gaol_version_warning"; then
  AC_MSG_WARN([$gaol_version_warning])
fi
