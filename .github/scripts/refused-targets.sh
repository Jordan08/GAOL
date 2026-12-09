#!/bin/sh
# refused-targets.sh [WORK_DIR]: checks that the three builds refuse, when
# configuring, the targets of Windows that gaol/gaol_config.h refuses when
# compiling, and that each refusal says what to build instead (GAOL v5):
#
#  - ARM64EC (_M_ARM64EC);
#  - Windows on a 32-bit ARM processor with a compiler other than Visual C++
#    (mingw-w64: _WIN32, __MINGW32__ and __arm__; and Clang, where clang and
#    clang++ are installed: _WIN32 and __arm__);
#  - mingw-w64 for 64-bit ARM of version 12 or later linked with msvcrt.dll
#    (_WIN32, __MINGW32__, __MINGW64_VERSION_MAJOR 12 and __aarch64__, without
#    _UCRT);
#
# and that they accept the neighbours of these targets that GAOL takes:
# mingw-w64 for 64-bit ARM of version 12 that links the UCRT (_UCRT too, as
# MSYS2 CLANGARM64), mingw-w64 11 for 64-bit ARM (llvm-mingw 20230320), and
# Visual C++ for 32-bit ARM (_WIN32 and _M_ARM, without __clang__ nor
# __MINGW32__).
#
# No job has these toolchains: the macros that their compilers define are
# defined by hand, with -D. A refused target is tried for the C compiler alone,
# then for the C++ compiler alone, as each build checks both (the C compiler
# builds CORE-MATH): each such configuration has to fail, and its messages to
# name the compiler, the target, and what to build instead. An accepted one is
# tried for both compilers at once, and has to configure. This checks the
# logic of the refusals, not a real toolchain; the target of the compilers has
# to be x86, where __arm__ and __aarch64__ are not already defined, or the
# script says it skips (exit status 77).
#
# Run from the root of the tree, with the compilers of CC and CXX (gcc and g++
# by default), cmake, the configure of the tree, and meson with ninja:
#
#   sh .github/scripts/refused-targets.sh [WORK_DIR]
#
# WORK_DIR, a new temporary directory by default, holds the directories and the
# logs of the configurations, which are removed when every check passes (and
# WORK_DIR with them, if it is then empty). The configuration "Refused targets
# of Windows" of build-systems.yml runs it. Exits 1 after the last check where
# a check failed, 0 where all pass.
#
# Copyright (c) 2026 ENSTA, France
#
# By: Jordan NININ (created 2026-12-09)
#
# GAOL is a software distributed WITHOUT ANY WARRANTY. Read the associated
# COPYING.LIB file for information.

CC=${CC:-gcc}
CXX=${CXX:-g++}
export CC CXX
src=$(pwd)
if [ ! -f "$src/gaol/gaol_config.h" ] || [ ! -x "$src/configure" ]; then
  echo "refused-targets.sh: run it from the root of the tree of GAOL" >&2
  exit 2
fi
if ! printf '#if !defined(__x86_64__) && !defined(__i386__)\n#error not x86\n#endif\n' \
     | $CXX -x c++ -fsyntax-only - > /dev/null 2>&1; then
  echo "SKIP: the compilers do not target x86"
  exit 77
fi
work=${1:-$(mktemp -d)}
mkdir -p "$work"
status=0

# failed <what>: the log of the configuration, on lines of its own (meson ends
# its own with a bar of progress), then the failure
failed() {
  cat "$dir.log"
  printf '\nFAIL: %s\n' "$1"
  status=1
}

# run_build <build> <name> <C flags> <C++ flags>: configures GAOL with <build>
# (cmake, configure or meson) in the directory <name> of WORK_DIR, the log in
# <name>.log; sets dir, flat (the messages with their blanks and line breaks
# folded into single spaces: CMake breaks the lines of a message where it
# likes) and configured (the exit status)
run_build() {
  dir="$work/$1-$(printf '%s' "$2" | tr -c 'A-Za-z0-9' '_')"
  rm -rf "$dir" && mkdir -p "$dir"
  case $1 in
    cmake)
      cmake -S "$src" -B "$dir" "-DCMAKE_C_FLAGS=$3" "-DCMAKE_CXX_FLAGS=$4" > "$dir.log" 2>&1 ;;
    configure)
      (cd "$dir" && CFLAGS=$3 CXXFLAGS=$4 "$src/configure") > "$dir.log" 2>&1 ;;
    meson)
      CFLAGS=$3 CXXFLAGS=$4 meson setup "$dir" "$src" > "$dir.log" 2>&1 ;;
  esac
  configured=$?
  flat=$(tr -s ' \t\r\n' '    ' < "$dir.log")
}

# refused <build> <language> <flags> <target> <instead>: <flags> given to the
# compiler of <language> (C or C++) alone, the configuration has to fail,
# naming the compiler, the target and the advice <instead>
refused() {
  if [ "$2" = C ]; then
    run_build "$1" "$2$4$CC" "$3" ''
  else
    run_build "$1" "$2$4$CXX" '' "$3"
  fi
  what="$1, $4, $3 for the $2 compiler ($CC, $CXX)"
  if [ $configured -eq 0 ]; then
    failed "$what: configured, not refused"
    return
  fi
  for phrase in "GAOL cannot be built with the $2 compiler " " for $4." "$5"; do
    case $flat in
      *"$phrase"*) ;;
      *)
        failed "$what: refused, but the messages do not say \"$phrase\""
        return ;;
    esac
  done
  echo "PASS: $what: refused, with what to build instead"
}

# accepted <build> <flags> <target>: <flags> given to both compilers, the
# configuration has to succeed
accepted() {
  run_build "$1" "accepted$3" "$2" "$2"
  what="$1, $3, $2"
  case $flat in
    *"GAOL cannot be built"*)
      failed "$what: refused"
      return ;;
  esac
  if [ $configured -ne 0 ]; then
    failed "$what: not configured"
    return
  fi
  echo "PASS: $what: accepted"
}

# Clang for Windows on 32-bit ARM: with the clang and clang++ of the system,
# where they are installed
gcc_cc=$CC gcc_cxx=$CXX
if command -v clang > /dev/null 2>&1 && command -v clang++ > /dev/null 2>&1; then
  have_clang=yes
else
  have_clang=no
  echo "SKIP: Clang for Windows on a 32-bit ARM processor, no clang and clang++"
fi
for build in cmake configure meson; do
  for lang in C C++; do
    refused "$build" "$lang" "-D_M_ARM64EC=1" "ARM64EC" "for ARM64, where GAOL computes with the NEON instructions"
    refused "$build" "$lang" "-D_WIN32=1 -D__MINGW32__=1 -D__arm__=1" "Windows on a 32-bit ARM processor" \
      "build GAOL for 64-bit ARM, with MSYS2 CLANGARM64"
    refused "$build" "$lang" "-D_WIN32=1 -D__MINGW32__=1 -D__MINGW64_VERSION_MAJOR=12 -D__aarch64__=1" \
      "this mingw-w64 for 64-bit ARM" "Build GAOL with a mingw-w64 of version 12 or later that links the UCRT"
    if [ $have_clang = yes ]; then
      CC=clang CXX=clang++
      refused "$build" "$lang" "-D_WIN32=1 -D__arm__=1" "Windows on a 32-bit ARM processor" \
        "build GAOL for 64-bit ARM, with MSYS2 CLANGARM64"
      CC=$gcc_cc CXX=$gcc_cxx
    fi
  done
  accepted "$build" "-D_WIN32=1 -D__MINGW32__=1 -D__MINGW64_VERSION_MAJOR=12 -D__aarch64__=1 -D_UCRT=1" \
    "mingw-w64 12 for 64-bit ARM linking the UCRT"
  accepted "$build" "-D_WIN32=1 -D__MINGW32__=1 -D__MINGW64_VERSION_MAJOR=11 -D__aarch64__=1" \
    "mingw-w64 11 for 64-bit ARM"
  accepted "$build" "-D_WIN32=1 -D_M_ARM=7" "Visual C++ for 32-bit ARM"
done

if [ $status -eq 0 ]; then
  for build in cmake configure meson; do
    rm -rf "$work/$build-"*
  done
  rmdir "$work" 2> /dev/null
else
  echo "The directories and logs of the configurations are in $work"
fi
exit $status
