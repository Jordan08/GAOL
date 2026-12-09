#!/usr/bin/env python3
# Tools of GAOL v5: no inline function of the headers that GAOL installs
# computes with the rounding direction.
#
# What rounds is in the library, compiled with the flags of interval
# arithmetic: the code using GAOL is compiled with its own, and -frounding-math
# is not among them with GAOL_PRESERVE_ROUNDING (gaol::gaol and gaol.pc give it
# without, for the doubles of the program). This compiles the headers alone,
# without that flag, with -fkeep-inline-functions of GCC, which gives every
# inline function that is no template its code, and reads the assembly for the
# instructions that round
# (add, sub, mul, div, sqrt, fused multiply-add, conversions, rounding with the
# direction of the control register: those of check_order.py) in the functions
# of GAOL. round_upward_if_needed() of gaol/gaol_fpu.h is the one that has some,
# the two sums by which it tells the direction in effect: the library calls it,
# and no inline function of the interface. The script fails where it does not
# find them, having read nothing then.
#
#     python3 check_inline.py [--cxx COMPILER] --include DIR...
#
# The directories are those of gaol/gaol.h and of gaol/gaol_configuration.h:
# the sources and a build, or the include directory of an installed GAOL. The
# compiler is GCC for x86-64; Clang has no such option. The headers are compiled
# for x86-64, where std::floor() and the others are made of additions and
# conversions, and for x86-64-v3, where std::fma() is an instruction.
#
# The instructions of an asm statement, between the lines #APP and #NO_APP that
# GCC writes around them, are left out for the functions of ASM_STATEMENTS only:
# the compiler writes them as they are and does not compute them, and, volatile,
# does not take one for another, which the assembly does not show (a statement
# that is not volatile is merged across a change of the direction: see
# tests/other_functions.cpp). gaol_fma() is the one, the fused multiply-add in a
# volatile statement where the library has the instruction
# (GAOL_USING_FMA_INSTRUCTIONS of gaol/gaol_configuration.h); an asm statement
# that rounds in another function fails, until it is read and added there.
#
# Not seen: the templates, the functions of the integers of
# gaol/core/gaol_interval_detail.h, whose conversions and one sum are exact; a call
# of a function of the C library that rounds (round(), rint()...), the one of
# std::round() in the round_ties_to_away() of GAOL 5.0 for instance; and what
# another compiler than GCC makes of them (tests/elementary.cpp and
# tests/rounding_direction.cpp, compiled without the flags, are what sees it).
#
# Copyright (c) 2026 ENSTA, France
#
# By: Jordan NININ (created 2026-11-30)
#
# GAOL is a software distributed WITHOUT ANY WARRANTY. Read the associated
# COPYING.LIB file for information.

import argparse
import os
import re
import shlex
import subprocess
import sys
import tempfile

import check_order

OPTIONS = ['-O2', '-O2 -march=x86-64-v3']
OURS = re.compile(r'\b(gaol|gaol_core|gaol_detail|gaol_ieee1788)::')
EXPECTED = 'gaol_core::round_upward_if_needed()'
# The functions whose asm statements are read and volatile (see above)
ASM_STATEMENTS = {'gaol_core::gaol_fma(double, double, double)'}


def asm_statement_lines(text):
    """The numbers of the lines between #APP and #NO_APP: the instructions of the asm statements"""
    lines, inside = set(), False
    for n, raw in enumerate(text.splitlines(), 1):
        s = raw.strip()
        if s == '#APP':
            inside = True
        elif s == '#NO_APP':
            inside = False
        elif inside:
            lines.add(n)
    return lines


def rounding_functions(text):
    """{function of GAOL: the mnemonics of its instructions that round}, and {function of GAOL: the mnemonics of
    those of its asm statements}, of an assembly file"""
    asm = check_order.Assembly(text)
    pretty = check_order.demangle([name for name, _ in asm.functions])
    starts = sorted((entry, name) for name, entry in asm.functions)
    statements = asm_statement_lines(text)
    found, written = {}, {}
    for i, ins in enumerate(asm.insns):
        if not ins.rounds:
            continue
        owners = [name for entry, name in starts if entry <= i]
        name = pretty.get(owners[-1], owners[-1]) if owners else '?'
        if OURS.search(name):
            (written if ins.line in statements else found).setdefault(name, set()).add(ins.mnemonic)
    return found, written


def main():
    p = argparse.ArgumentParser(description='Inline functions of the installed headers of GAOL that round.')
    p.add_argument('--cxx', default='g++', help='GCC for x86-64 (%(default)s)')
    p.add_argument('--include', action='append', required=True, metavar='DIR', help='a directory of the headers')
    a = p.parse_args()
    bad = 0
    with tempfile.TemporaryDirectory() as t:
        source, target = os.path.join(t, 'inline.cpp'), os.path.join(t, 'inline.s')
        with open(source, 'w') as f:
            f.write('#include "gaol/gaol.h"\n')
        for options in OPTIONS:
            command = shlex.split(a.cxx) + ['-std=c++11'] + options.split() + ['-fkeep-inline-functions', '-Werror']
            command += ['-I' + d for d in a.include] + ['-S', source, '-o', target]
            r = subprocess.run(command, capture_output=True, text=True)
            if r.returncode != 0:
                sys.exit('check_inline.py: %s\n%s' % (' '.join(command), r.stderr[-2000:]))
            with open(target, encoding='utf-8', errors='replace') as f:
                found, written = rounding_functions(f.read())
            if EXPECTED not in found:
                sys.exit('check_inline.py: %s: %s not found among the functions that round: nothing was checked'
                         % (options, EXPECTED))
            for name in sorted(found):
                if name != EXPECTED:
                    bad += 1
                    print('%s: %s rounds: %s' % (options, name, ', '.join(sorted(found[name]))))
            for name in sorted(written):
                if name in ASM_STATEMENTS:
                    print('%s: %s: %s in an asm statement, left out' % (options, name, ', '.join(sorted(written[name]))))
                else:
                    bad += 1
                    print('%s: %s rounds in an asm statement not known to be volatile: %s'
                          % (options, name, ', '.join(sorted(written[name]))))
            print('%s: %d inline function(s) of the headers that round, %s apart' % (options, len(found) - 1, EXPECTED))
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
