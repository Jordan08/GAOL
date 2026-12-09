#!/bin/sh
# Prints, on one line, the flags of compilation that a CMake build of GAOL gives
# the C++ sources of the library and that start with -m or -f (-mfma,
# -frounding-math...), which gaol.pc and gaol::gaol no longer give the code using
# GAOL, but -fno-fast-math, and -frounding-math without GAOL_PRESERVE_ROUNDING
# (GAOL v5): those of the target gaol, from the files
# that the generator wrote, flags.make of the Makefiles or build.ninja of Ninja.
#
#   sh .github/scripts/library-flags.sh <build>
#
# Copyright (c) 2026 ENSTA, France
#
# By: Jordan NININ (created 2026-11-30)
#
# GAOL is a software distributed WITHOUT ANY WARRANTY. Read the associated
# COPYING.LIB file for information.
set -e
build=${1:?the directory of a CMake build of GAOL}
if [ -f "$build/CMakeFiles/gaol.dir/flags.make" ]; then
  flags=$(sed -n 's/^CXX_FLAGS = //p' "$build/CMakeFiles/gaol.dir/flags.make")
elif [ -f "$build/build.ninja" ]; then
  flags=$(tr -d '\r' < "$build/build.ninja" | sed -n '/^build CMakeFiles\/gaol\.dir\/gaol\/gaol_interval\.cpp\./,/^$/s/^ *FLAGS = //p')
else
  flags=""
fi
if [ -z "$flags" ]; then
  echo "library-flags.sh: the flags of the target gaol not found in $build" >&2
  exit 1
fi
# A native CMake of Windows may end the lines of these files with CR LF
printf '%s\n' "$flags" | tr -d '\r' | tr ' ' '\n' | grep -E '^-[mf]' | tr '\n' ' '
echo
