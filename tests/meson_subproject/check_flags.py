"""The flags that a meson project using GAOL as a subproject gets from it
(GAOL v5).

    python3 check_flags.py <build directory> <source directory of the project>

Fails if a command of compile_commands.json that compiles a source of the
project, not of its subprojects, or a command of build.ninja that links an
executable of it, holds one of the flags GAOL is compiled with (-frounding-math,
-ffp-contract=off, /fp:strict, -mfma, /arch:AVX2, -mprefer-vector-width=128,
-fno-section-anchors, -ffloat-store, -msse3, -mfpu=neon-vfpv4, -mfloat-abi=hard)
or the option -mno-daz-ftz, or if the gaol.pc the subproject GAOL wrote in
meson-private does: gaol_dep gives the include directory and the library, and
the flags of gaol.pc, which the commands of the project have to hold:
-fno-fast-math with GCC and Clang (GAOL v5: it turns off the fast-math options
of the project, which come before it), and those of a 32-bit x86 processor (see
doc/using.md). With GCC and Clang, also fails if gaol.pc does not give
-fno-fast-math. Also fails if no source of GAOL is compiled with -frounding-math
or /fp:strict, the check then reading nothing.

Copyright (c) 2026 ENSTA, France

By: Jordan NININ (created 2026-10-06)

GAOL is a software distributed WITHOUT ANY WARRANTY. Read the associated
COPYING.LIB file for information.
"""
import json
import os
import shlex
import sys

GAOLS_OWN = ('-frounding-math', '-ffp-contract=off', '/fp:strict', '-mfma', '/arch:AVX2',
             '-mprefer-vector-width=128', '-fno-section-anchors', '-ffloat-store', '-mno-daz-ftz', '-msse3',
             '-mfpu=neon-vfpv4', '-mfloat-abi=hard')

build, source = sys.argv[1], sys.argv[2]
failed = 0
with open(os.path.join(build, 'meson-private', 'gaol.pc')) as pc:
    lines = pc.read().splitlines()
cflags = [line for line in lines if line.startswith('Cflags:')][0]
libs = [line for line in lines if line.startswith('Libs:')][0]
flags = [f for f in shlex.split(cflags[len('Cflags:'):])
         if not f.startswith('-I')]
for f in flags + shlex.split(libs[len('Libs:'):]):
    if f in GAOLS_OWN:
        failed += 1
        print('gaol.pc gives %s' % f)
with open(os.path.join(build, 'compile_commands.json')) as db:
    commands = json.load(db)
subprojects = os.path.join(os.path.normpath(source), 'subprojects') + os.sep
checked = 0
of_gaol = 0
gcc_like = False
for command in commands:
    path = os.path.normpath(os.path.join(command['directory'], command['file']))
    words = shlex.split(command['command'])
    if path.startswith(subprojects):
        of_gaol += '-frounding-math' in words or '/fp:strict' in words
        gcc_like = gcc_like or '-frounding-math' in words
        continue
    checked += 1
    given = [f for f in GAOLS_OWN if f in words]
    missing = [f for f in flags if f not in words]
    if given:
        failed += 1
        print('%s is compiled with %s' % (command['file'], ' '.join(given)))
    if missing:
        failed += 1
        print('%s is compiled without %s'
              % (command['file'], ' '.join(missing)))
# GCC and Clang: gaol.pc and gaol_dep give -fno-fast-math (GAOL v5)
if gcc_like and '-fno-fast-math' not in flags:
    failed += 1
    print('gaol.pc does not give -fno-fast-math')
print('%d command(s) of the project checked: none of the flags of GAOL, %s of gaol.pc; '
      '%d source(s) of GAOL compiled with them'
      % (checked, ' '.join(flags) or 'no flag', of_gaol))

# The links of the executables of the project: a statement "build <target>:
# cpp_LINKER ..." of build.ninja, whose variable LINK_ARGS follows on an
# indented line; those of the subprojects are under subprojects/
linked = 0
with open(os.path.join(build, 'build.ninja')) as ninja:
    statements = ninja.read().split('\nbuild ')
for statement in statements[1:]:
    head, _, rest = statement.partition('\n')
    target, _, rule = head.partition(': ')
    if not rule.startswith(('cpp_LINKER', 'c_LINKER')) or \
       target.startswith('subprojects/'):
        continue
    args = [line.strip()[len('LINK_ARGS = '):] for line in rest.split('\n')
            if line.startswith(' ') and line.strip().startswith('LINK_ARGS = ')]
    linked += 1
    words = shlex.split(args[0] if args else '')
    given = [f for f in GAOLS_OWN if f in words]
    if given:
        failed += 1
        print('%s is linked with %s' % (target, ' '.join(given)))
print('%d link(s) of the project checked' % linked)
sys.exit(1 if failed or not checked or not of_gaol or not linked else 0)
