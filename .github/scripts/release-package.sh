#!/bin/sh
# One configuration of the packages of a GitHub Release (GAOL v5): the workflow
# Release (.github/workflows/release.yml) runs it for each of its
# configurations, on the machine of the job or in its container, from the root
# of GAOL's sources:
#
#   sh .github/scripts/release-package.sh build
#       configures GAOL in build/, checks what the configuration took (the
#       compiler, the intervals, the fused multiply-add instructions, the
#       AVX-512 path, the runtime of Visual C++, the version of macOS the
#       library is built for), builds it, runs its unit tests (those that
#       compute with intervals, under Intel SDE, for the AVX-512 path),
#       and makes its packages in packages/: the archive
#       gaol-<version>-<name>.tar.gz (.zip on Windows), whose contents it
#       checks, and the package of the system the configuration asks for
#   sh .github/scripts/release-package.sh installed <prefix>
#       checks the licences installed in <prefix>, and builds the unit tests of
#       tests/find_package with the GAOL found there, and runs them
#   sh .github/scripts/release-package.sh archive
#       extracts the archive in release-archive/, and does what installed does
#       with the GAOL of the archive, found where it was extracted
#
# The configuration is given by the environment, the keys of the matrix of the
# workflow:
#
#   RELEASE_NAME        the configuration in the names of the files:
#                       ubuntu-26.04-amd64, windows-x64-vc18...
#   RELEASE_COMPILER    the start of the identification CMake gives the C++
#                       compiler (GNU 13., MSVC 19.4, AppleClang...): the
#                       compiler of the configuration, not another one the
#                       runner or a previous step put first
#   RELEASE_TARGET      the options of cmake that both GAOL and
#                       tests/find_package take: the generator, the platform
#                       and the toolset of Visual Studio, the architecture of
#                       macOS (read by the shell: quotes are kept)
#   RELEASE_OPTIONS     the options of cmake of GAOL alone (read by the shell)
#   RELEASE_NATIVE      the package of the system: DEB (.deb), productbuild
#                       (.pkg of macOS), NSIS (.exe of Windows), or nothing
#   RELEASE_DEB_RELEASE the Debian revision of the .deb: 0<codename>0, which
#                       gives libgaol-dev_<version>-0<codename>0_<arch>.deb
#   RELEASE_INTERVALS   the intervals the configuration has to take: sse2,
#                       neon or fpu (.github/scripts/check-intervals.sh)
#   RELEASE_FMA         the flags of the fused multiply-add instructions the
#                       configuration has to take (-mfma, /arch:AVX2...), as
#                       its line "Fused multiply-add flags:" writes them;
#                       nothing where there are none to take (64-bit ARM has
#                       the instructions without a flag, and GAOL refuses
#                       /arch:AVX2 for Visual C++ x86)
#   RELEASE_AVX512      true for the AVX-512 path of the arithmetic, which is
#                       built with GAOL_PRESERVE_ROUNDING, the setting where it
#                       makes the operations faster than the SSE2 path does
#                       (with the direction left upward, the SSE2 path is
#                       faster at most of them: doc/simd.md)
#   RELEASE_SDE         the program of Intel SDE that runs the unit tests of
#                       the AVX-512 path (sde64, or sde.exe on Windows)
#   RELEASE_MINOS       the version of macOS the library is built for, which
#                       the objects of libgaol.a have to carry
#   RELEASE_BIN         a directory to put first in PATH, where the programs
#                       find their DLLs (the MinGW-w64 of the job, whose
#                       libstdc++-6.dll the one of Git for Windows would hide)
#
# Every configuration is told that the processor that runs GAOL has the fused
# multiply-add instructions (-DGAOL_MACHINE_RUNS_FMA=1), which the
# configuration then takes, where it takes them, without running its own
# check (Visual C++ for x86 takes none): a package of the Release needs a
# processor with them, as the libraries the users build where they run them
# (on x86, Intel Haswell and AMD Piledriver and later ones; on 32-bit ARM, an
# ARMv7 with VFPv4 and NEON). The AVX-512 path is told so as well
# (-DGAOL_MACHINE_RUNS_AVX512=1): the runners of GitHub have the AVX-512
# instructions or not, according to the machine they get, and SDE emulates a
# processor that has them. The other configurations refuse the path
# (-DGAOL_PREFER_AVX512=OFF), which would leave out the processors without
# them.
#
# Copyright (c) 2026 ENSTA, France
#
# By: Jordan NININ (created 2026-12-10)
#
# GAOL is a software distributed WITHOUT ANY WARRANTY. Read the associated
# COPYING.LIB file for information.

set -e

fail() {
  echo "::error::$RELEASE_NAME: $*"
  exit 1
}

# A path as the programs of Windows read it (C:/...), where the shell is the
# one of Git for Windows; the path itself elsewhere
native_path() {
  if command -v cygpath > /dev/null 2>&1; then
    cygpath -m "$1"
  else
    printf '%s\n' "$1"
  fi
}

# The tests of a build directory: under SDE for the AVX-512 path, which runs
# the programs of the directory that compute with intervals, from the
# subdirectory of the configuration with Visual Studio; with ctest otherwise
run_tests() {
  if [ -n "$RELEASE_SDE" ]; then
    dir=$1/$2
    if [ -d "$dir/Release" ]; then dir=$dir/Release; fi
    sh .github/scripts/sde-tests.sh "$RELEASE_SDE" "$dir"
  else
    (cd "$1" && ctest -C Release --output-on-failure --no-tests=error -j 4)
  fi
}

# The tests of tests/find_package, built with the GAOL installed in $1, which
# CMake has to find there and not elsewhere
installed() {
  prefix=$(native_path "$1")
  doc=$prefix/share/doc/gaol
  ls -l "$doc" || fail "no $doc"
  grep -q "GNU LIBRARY GENERAL PUBLIC LICENSE" "$doc/COPYING.LIB" || fail "no COPYING.LIB of GAOL in $doc"
  grep -q "Permission is hereby granted" "$doc/LICENSE.CORE-MATH" || fail "no licence of CORE-MATH in $doc"
  rm -rf build-find-package
  eval "set -- $RELEASE_TARGET"
  cmake -S tests/find_package -B build-find-package "$@" -DCMAKE_BUILD_TYPE=Release "-DCMAKE_PREFIX_PATH=$prefix" > find-package.log 2>&1 || {
    cat find-package.log
    fail "tests/find_package does not configure with the GAOL of $prefix"
  }
  cat find-package.log
  # The line of tests/find_package/CMakeLists.txt that tells which GAOL it
  # found: the one of the prefix, in its library directory (lib/,
  # lib/<multiarch>/, lib64/), not one installed in a directory of the system
  # or below the prefix (/usr/local for /usr)
  found=$(sed -n 's/^-- GAOL found in //p' find-package.log | tr -d '\r')
  case "$found" in
    "$prefix"/lib*/cmake/gaol) ;;
    *) fail "tests/find_package found GAOL in '$found', not in $prefix" ;;
  esac
  cmake --build build-find-package --config Release -j 4
  run_tests build-find-package .
}

if [ -n "$RELEASE_BIN" ]; then
  PATH="$(command -v cygpath > /dev/null 2>&1 && cygpath -u "$RELEASE_BIN" || echo "$RELEASE_BIN"):$PATH"
  export PATH
fi
[ -n "$RELEASE_NAME" ] || fail "RELEASE_NAME is not set"

# The version, as the builds read VERSION.txt: without the byte order mark of
# UTF-8 and the six blanks of ASCII
version=$(LC_ALL=C sed "1s/^$(printf '\357\273\277')//" VERSION.txt | tr -d ' \t\r\n\v\f')
package=gaol-$version-$RELEASE_NAME
case $(uname -s) in
  MINGW* | MSYS* | CYGWIN*) archive=ZIP; extension=zip ;;
  *) archive=TGZ; extension=tar.gz ;;
esac

case "$1" in
  build) ;;
  installed)
    [ -n "$2" ] || fail "usage: release-package.sh installed <prefix>"
    installed "$2"
    exit 0 ;;
  archive)
    rm -rf release-archive
    mkdir release-archive
    (cd release-archive && cmake -E tar xf "../packages/$package.$extension")
    installed "$PWD/release-archive/$package"
    exit 0 ;;
  *)
    echo "usage: release-package.sh build | installed <prefix> | archive" >&2
    exit 2 ;;
esac

options="-DCMAKE_BUILD_TYPE=Release -DWITH_TESTS=ON -DGAOL_MACHINE_RUNS_FMA=1"
if [ "$RELEASE_AVX512" = true ]; then
  [ -n "$RELEASE_SDE" ] || fail "the AVX-512 path, and no SDE to run its tests (RELEASE_SDE)"
  options="$options -DGAOL_PRESERVE_ROUNDING=ON -DGAOL_PREFER_AVX512=ON -DGAOL_MACHINE_RUNS_AVX512=1"
else
  options="$options -DGAOL_PREFER_AVX512=OFF"
fi
rm -rf build packages
eval "cmake -S . -B build $RELEASE_TARGET $options $RELEASE_OPTIONS" > configure.log 2>&1 || {
  cat configure.log
  fail "the configuration failed"
}
cat configure.log

# What the configuration took. A package built by another compiler than the
# one of its name (the GCC or the clang the runner puts first in PATH), or that
# falls back on the FPU intervals, or leaves out the fused multiply-add
# instructions or the AVX-512 path, is not the one asked for, and no test tells
# it
[ -n "$RELEASE_COMPILER" ] || fail "RELEASE_COMPILER is not set"
compiler=$(tr -d '\r' < configure.log | sed -n 's/^-- The CXX compiler identification is //p' | head -n 1)
echo "The C++ compiler: $compiler (expected to start with '$RELEASE_COMPILER')"
case "$compiler" in
  "$RELEASE_COMPILER"*) ;;
  *) fail "the C++ compiler is $compiler, whose identification does not start with '$RELEASE_COMPILER'" ;;
esac
sh .github/scripts/check-intervals.sh build/gaol/gaol_configuration.h "$RELEASE_INTERVALS"
fma=$(tr -d '\r' < configure.log | sed -n 's/^-- Fused multiply-add flags: *//p' | sed 's/ *$//' | tail -n 1)
echo "Fused multiply-add flags: '$fma' (expected: '$RELEASE_FMA')"
[ "$fma" = "$RELEASE_FMA" ] || fail "the fused multiply-add flags are '$fma', not '$RELEASE_FMA'"
grep -E "^#define GAOL_(AVX512_ARITHMETIC|PRESERVE_ROUNDING) " build/gaol/gaol_configuration.h || true
if [ "$RELEASE_AVX512" = true ]; then
  grep -q "^#define GAOL_AVX512_ARITHMETIC 1" build/gaol/gaol_configuration.h || fail "the AVX-512 path is not the one of the build"
  grep -q "^#define GAOL_PRESERVE_ROUNDING 1" build/gaol/gaol_configuration.h || fail "the AVX-512 path built without GAOL_PRESERVE_ROUNDING"
elif grep -q "^#define GAOL_AVX512_ARITHMETIC 1" build/gaol/gaol_configuration.h; then
  fail "the AVX-512 path is in a package other than the AVX-512 variants: only the processors with those instructions would run it"
fi

# /MD with Visual Studio: every configuration of the two projects whose objects
# are in gaol.lib, gaol and gaol_core_math (the C sources of CORE-MATH, an
# object library, which Visual Studio compiles with a project of its own),
# takes the DLL runtime (MultiThreadedDLL), which the programs of the users
# link with by default; /MT (MultiThreaded) would refuse them, and a gaol.lib
# of both too. Each of the four configurations has to name that runtime:
# another one, a configuration without any and a project that does not exist
# fail
if [ -f build/gaol.sln ] || [ -f build/gaol.slnx ] || [ -f build/gaol.vcxproj ]; then
  for project in build/gaol.vcxproj build/gaol_core_math.vcxproj; do
    runtimes=$(grep -o "<RuntimeLibrary>[A-Za-z]*</RuntimeLibrary>" "$project" | sort | uniq -c || true)
    echo "$project:"
    echo "$runtimes"
    if [ "$(echo "$runtimes" | awk '{ print $1, $2 }')" != "4 <RuntimeLibrary>MultiThreadedDLL</RuntimeLibrary>" ]; then
      fail "$project: not the DLL runtime, /MD, in each of the four configurations"
    fi
  done
fi

cmake --build build --config Release -j 4

# The version of macOS the library is built for: without a deployment target
# the objects of libgaol.a carry the one of the runner, and the linker of a
# program built for an earlier macOS warns of each one it takes
if [ -n "$RELEASE_MINOS" ]; then
  versions=$(otool -l build/libgaol.a | awk '$1 == "minos" { print $2 }' | sort -u)
  echo "minos of the objects of libgaol.a: $versions"
  [ "$versions" = "$RELEASE_MINOS" ] || fail "libgaol.a is built for macOS $versions, not $RELEASE_MINOS"
fi

run_tests build tests

# The packages: the archive, gaol-<version>-<name>, and the package of the
# system. The .deb keeps the name of Debian (CPACK_DEBIAN_FILE_NAME), whose
# revision names the system it is built on
mkdir packages
(cd build && cpack -G "$archive" -C Release -D "CPACK_PACKAGE_FILE_NAME=$package")
mv "build/$package.$extension" packages/
case "$RELEASE_NATIVE" in
  DEB)
    [ -n "$RELEASE_DEB_RELEASE" ] || fail "a .deb without RELEASE_DEB_RELEASE"
    (cd build && cpack -G DEB -C Release -D "CPACK_DEBIAN_PACKAGE_RELEASE=$RELEASE_DEB_RELEASE")
    deb=libgaol-dev_$version-${RELEASE_DEB_RELEASE}_$(dpkg --print-architecture).deb
    [ -f "build/$deb" ] || { ls build/*.deb || true; fail "no $deb"; }
    mv "build/$deb" packages/
    dpkg-deb --info "packages/$deb"
    dpkg-deb --contents "packages/$deb" ;;
  productbuild)
    # Without the prefix the files of the .pkg go in /Applications
    (cd build && cpack -G productbuild -C Release -D CPACK_PACKAGING_INSTALL_PREFIX=/usr/local -D "CPACK_PACKAGE_FILE_NAME=$package")
    mv "build/$package.pkg" packages/
    pkgutil --payload-files "packages/$package.pkg" ;;
  NSIS)
    (cd build && cpack -G NSIS -C Release -D "CPACK_PACKAGE_FILE_NAME=$package")
    mv "build/$package.exe" packages/ ;;
  '') ;;
  *) fail "unknown package of the system: $RELEASE_NATIVE" ;;
esac
ls -l packages

# The archive holds the headers, the library, the CMake package of GAOL and the
# licences, in gaol-<version>-<name>/: the library and the package in lib/,
# lib/<multiarch>/ on Debian and Ubuntu (CMAKE_INSTALL_PREFIX=/usr), or lib64/
# on manylinux
cmake -E tar tf "packages/$package.$extension" | tr -d '\r' > archive.list
for file in include/gaol/gaol.h share/doc/gaol/COPYING.LIB share/doc/gaol/LICENSE.CORE-MATH; do
  grep -q -x "$package/$file" archive.list || fail "no $file in $package.$extension"
done
grep -q -E "^$package/lib[^/]*/(.*/)?(libgaol\\.a|gaol\\.lib)\$" archive.list || fail "no library in $package.$extension"
grep -q -E "^$package/lib[^/]*/(.*/)?cmake/gaol/gaolConfig\\.cmake\$" archive.list || fail "no CMake package in $package.$extension"
echo "$package.$extension: $(wc -l < archive.list) entries"
