/*-*-C++-*------------------------------------------------------------------
 * GAOL -- not Just Another Interval Library
 *--------------------------------------------------------------------------
 * The refusal of -fno-honor-nans and -fno-honor-infinities of Clang, which
 * gaol/gaol_config.h includes (GAOL v5).
 *
 * -fno-honor-nans, given without -fno-honor-infinities, does to the empty
 * interval what -ffinite-math-only does (with Clang 21, the sum of the empty
 * set and [1, 2] was not empty), and -fno-honor-infinities, given without
 * -fno-honor-nans, does it to the infinite bounds (with Clang 21,
 * interval(double) gave the empty set for every double, its test of an
 * infinite argument folded, and 1.0 / [0, 1] was empty, losing all its
 * solutions; with the FPU intervals, interval::universe() was empty; with
 * Clang 20, programs crashed). No macro shows them, which gaol_config.h could
 * refuse, but Clang 18 and later warn about a NaN or an infinity written
 * under them (-Wnan-infinity-disabled, on by default): the two static_assert
 * below write one each, between a push and a pop that turn the warning into
 * an error for them alone. The compilation stops on the line of the option
 * given, which Clang shows under the error and which holds the reason and the
 * remedy (a terminal may cut it to its width); -fno-fast-math after the option
 * turns it off, and the error with it. The conditions of the assertions are
 * true: the error comes from the warning, not from the assertion.
 *
 * Clang drops the warnings of a system header, those that the pragma turns
 * into errors too, and the headers of GAOL are system headers where they are
 * found through -isystem, as CMake gives the include directories of gaol::gaol
 * from find_package(gaol), or in /usr or /usr/local. The line marker below,
 * a GNU extension whose own warning (-Wgnu-line-marker, under -pedantic) the
 * pragma turns off, makes the lines that follow it lines of a user header: the
 * refusal holds there too, and the other headers of GAOL, which this one does
 * not change, stay what they are. It is why the check is a header of its own:
 * the end of an included file gives back the kind of the file that includes
 * it.
 *
 * -w silences the refusal too, as it does every warning, and Clang 17, which
 * has no such warning, is not stopped. The tests refused_no_honor_nans,
 * refused_no_honor_infinities, refused_no_honor_nans_system and
 * refused_no_honor_nans_turned_off (tests/CMakeLists.txt) and
 * tests/refused_options.sh check the refusal, under -I and under -isystem.
 *--------------------------------------------------------------------------
 * Copyright (c) 2026 ENSTA, France
 *
 * By: Jordan NININ (created 2026-12-03)
 *--------------------------------------------------------------------------
 * GAOL is a software distributed WITHOUT ANY WARRANTY. Read the associated
 * COPYING.LIB file for information.
 *--------------------------------------------------------------------------*/

#ifndef GAOL_HONOR_CHECK_H
#define GAOL_HONOR_CHECK_H

#if defined(__clang__) && defined(__has_warning) && defined(__cplusplus)
#  if __cplusplus >= 201103L && __has_warning("-Wnan-infinity-disabled")
#    pragma clang diagnostic push
#    pragma clang diagnostic ignored "-Wgnu-line-marker"
# 57 "gaol/gaol_honor_check.h"
#    pragma clang diagnostic error "-Wnan-infinity-disabled"
static_assert(__builtin_isnan(__builtin_nan("")), "GAOL cannot be compiled with -fno-honor-nans (remove it, or put -fno-fast-math after it): its empty interval has NaN bounds, which the compiler then takes never to occur");
static_assert(__builtin_isinf(__builtin_inf()), "GAOL cannot be compiled with -fno-honor-infinities (remove it, or put -fno-fast-math after it): its unbounded intervals have infinite bounds, which the compiler then takes never to occur");
#    pragma clang diagnostic pop
#  endif
#endif

#endif /* GAOL_HONOR_CHECK_H */
