#!/bin/sh
# refused-targets.sh [WORK_DIR]: checks that the three builds refuse, when
# configuring, the targets of Windows that gaol/gaol_config.h refuses when
# compiling, and that each refusal says what to build instead (GAOL v5):
#
#  - ARM64EC (_M_ARM64EC);
#  - Windows on a 32-bit ARM processor with a compiler other than Visual C++
#    (here mingw-w64: _WIN32, __MINGW32__ and __arm__);
#  - mingw-w64 for 64-bit ARM of version 12 or later linked with msvcrt.dll
#    (_WIN32, __MINGW32__, __MINGW64_VERSION_MAJOR 12 and __aarch64__, without
#    _UCRT).
#
# No job has these toolchains: the macros that their compilers define are
# defined by hand, with -D, for the C compiler alone, then for the C++ compiler
# alone, as each build checks both (the C compiler builds CORE-MATH). Each of
# the 18 configurations (3 targets, 2 compilers, 3 builds) has to fail, and its
# messages to name the compiler, the target, and what to build instead. This
# checks the logic of the refusals, not a real toolchain; the target of the
# compilers has to be x86, where __arm__ and __aarch64__ are not already
# defined, or the script says it skips (exit status 77).
#
# Run from the root of the tree, with the compilers of CC and CXX (gcc and g++
# by default), cmake, the configure of the tree, and meson with ninja:
#
#   sh .github/scripts/refused-targets.sh [WORK_DIR]
#
# WORK_DIR, a new temporary directory by default, holds the directories of the
# configurations, and is removed when every check passes. The job "Refused
# targets" of build-systems.yml runs it. Exits 1 after the last check where a
# check failed, 0 where all pass.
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

# refused <build> <language> <flags> <target> <instead>: configures GAOL with
# <build> (cmake, configure or meson), <flags> given to the compiler of
# <language> (C or C++) alone, and checks that the configuration fails, naming
# the compiler, the target and the advice <instead>. The messages are read with
# their blanks and line breaks folded into single spaces: CMake breaks the
# lines of a message where it likes.
refused() {
  build=$1 lang=$2 flags=$3 target=$4 instead=$5
  dir="$work/$build-$(printf '%s' "$lang$target" | tr -c 'A-Za-z0-9' '_')"
  rm -rf "$dir" && mkdir -p "$dir"
  cflags='' cxxflags=''
  if [ "$lang" = C ]; then cflags=$flags; else cxxflags=$flags; fi
  case $build in
    cmake)
      cmake -S "$src" -B "$dir" "-DCMAKE_C_FLAGS=$cflags" "-DCMAKE_CXX_FLAGS=$cxxflags" > "$dir.log" 2>&1 ;;
    configure)
      (cd "$dir" && CFLAGS=$cflags CXXFLAGS=$cxxflags "$src/configure") > "$dir.log" 2>&1 ;;
    meson)
      CFLAGS=$cflags CXXFLAGS=$cxxflags meson setup "$dir" "$src" > "$dir.log" 2>&1 ;;
  esac
  configured=$?
  flat=$(tr -s ' \t\r\n' '    ' < "$dir.log")
  what="$build, $target, $flags for the $lang compiler"
  if [ $configured -eq 0 ]; then
    failed "$what: configured, not refused"
    return
  fi
  for phrase in "GAOL cannot be built with the $lang compiler " " for $target." "$instead"; do
    case $flat in
      *"$phrase"*) ;;
      *)
        failed "$what: refused, but the messages do not say \"$phrase\""
        return ;;
    esac
  done
  echo "PASS: $what: refused, with what to build instead"
}

for build in cmake configure meson; do
  for lang in C C++; do
    refused "$build" "$lang" "-D_M_ARM64EC=1" "ARM64EC" "for ARM64, where GAOL computes with the NEON instructions"
    refused "$build" "$lang" "-D_WIN32=1 -D__MINGW32__=1 -D__arm__=1" "Windows on a 32-bit ARM processor" \
      "build GAOL for 64-bit ARM, with MSYS2 CLANGARM64"
    refused "$build" "$lang" "-D_WIN32=1 -D__MINGW32__=1 -D__MINGW64_VERSION_MAJOR=12 -D__aarch64__=1" \
      "this mingw-w64 for 64-bit ARM" "Build GAOL with a mingw-w64 of version 12 or later that links the UCRT"
  done
done

if [ $status -eq 0 ]; then
  rm -rf "$work"
else
  echo "The directories and logs of the configurations are in $work"
fi
exit $status
