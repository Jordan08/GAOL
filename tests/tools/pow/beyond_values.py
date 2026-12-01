#!/usr/bin/env python3
# Tools of GAOL v5: the correct roundings of x^y in the four rounding
# directions, computed with mpmath (3000 bits) apart from CORE-MATH and from
# GAOL, for the table of pow_beyond_the_doubles() in tests/core_math.cpp: the
# powers that overflow or underflow by far, and those that fall just above
# 2^-1075.
#
#     python3 beyond_values.py [--file tests/core_math.cpp]
#     printf '0x1p+265,0x1.5b5e5d4dad97fp+1015\n' | python3 beyond_values.py --rows
#
# The first form reads the rows {x, y, {rn, ru, rd, rz}} of the table (to
# nearest, upward, downward, toward zero), recomputes each from its x and y and
# compares: the exit status is 1 where a value differs. The second form reads
# pairs "x,y" (hexadecimal doubles, one per line) on its standard input and
# prints the rows to put in the table. The pairs of the table are those of the
# file pow.wc of CORE-MATH that its authors added for the defects of
# exact_pow(), qint_toi() and qint_tod() (upstream commits 6ab02d67, 75519465,
# 457b0640 and 4531625f), and the limits where exact_pow() decides.
#
# Copyright (c) 2026 ENSTA, France
#
# By: Jordan NININ (created 2026-12-01)
#
# GAOL is a software distributed WITHOUT ANY WARRANTY. Read the associated
# COPYING.LIB file for information.

import argparse
import math
import os
import re
import struct
import sys

import mpmath

mpmath.mp.prec = 3000

MAX = sys.float_info.max
TINY = math.ldexp(1.0, -1074)
NAMES = {'inf': math.inf, '-inf': -math.inf, 'max_double': MAX, '-max_double': -MAX,
         'tiny': TINY, '-tiny': -TINY, '0.0': 0.0, '-0.0': -0.0}


def hexfloat(d):
    """d as the table of the test writes it: no trailing zeros, the names of the limits."""
    for name, value in NAMES.items():
        if d == value and math.copysign(1.0, d) == math.copysign(1.0, value):
            return name
    m, e = math.frexp(abs(d))
    fraction = ('%013x' % int((m * 2 - 1) * (1 << 52))).rstrip('0')
    return ('-' if d < 0 else '') + '0x1' + ('.' + fraction if fraction else '') + 'p%+d' % (e - 1)


def value_of(text):
    text = text.strip()
    return NAMES[text] if text in NAMES else float.fromhex(text)


def next_up(x):
    return math.nextafter(x, math.inf)


def roundings_of_positive(v):
    """(nearest, upward, downward, toward zero) of v > 0, an mpf that may be beyond the doubles."""
    if v > mpmath.mpf(MAX):
        # the least value that rounds to nearest to +oo is 2^1024 - 2^970
        return ((math.inf if v >= mpmath.mpf(2) ** 1024 - mpmath.mpf(2) ** 970 else MAX), math.inf, MAX, MAX)
    if v < mpmath.mpf(TINY):
        # below the least subnormal: 2^-1075, the middle, rounds to 0 (the even significand)
        return (TINY if v > mpmath.mpf(TINY) / 2 else 0.0, TINY, 0.0, 0.0)
    lo = float(v)
    while mpmath.mpf(lo) > v:
        lo = math.nextafter(lo, 0.0)
    while mpmath.mpf(next_up(lo)) <= v:
        lo = next_up(lo)
    hi = lo if mpmath.mpf(lo) == v else next_up(lo)
    if lo == hi:
        return lo, hi, lo, lo
    below, above = v - mpmath.mpf(lo), mpmath.mpf(hi) - v
    if below != above:
        near = lo if below < above else hi
    else:  # a tie: the even significand
        near = lo if struct.unpack('<q', struct.pack('<d', lo))[0] % 2 == 0 else hi
    return near, hi, lo, lo


def roundings(x, y):
    """(nearest, upward, downward, toward zero) of x^y, x and y doubles."""
    X, Y = mpmath.mpf(x), mpmath.mpf(y)
    negative = False
    if x < 0:
        assert y == math.floor(y), 'a negative base needs an integer exponent'
        # an exponent from 2^53 on is even
        negative = abs(y) < 2.0 ** 53 and int(y) % 2 == 1
        X = -X
    n, u, d, z = roundings_of_positive(mpmath.power(X, Y))
    return (-n, -d, -u, -d) if negative else (n, u, d, z)


def row(x, y):
    return '{%s, %s, {%s}}' % (hexfloat(x), hexfloat(y), ', '.join(hexfloat(r) for r in roundings(x, y)))


def table_rows(path):
    text = open(path).read()
    start = text.index('void pow_beyond_the_doubles()')
    start = text.index('const Case cases[] = {', start)
    end = text.index('};', start)
    body = text[start + len('const Case cases[] = {'):end]
    return re.findall(r'\{([^{}]+),\s*\{([^{}]+)\}\}', body)


def main():
    parser = argparse.ArgumentParser(description='Roundings of x^y, against the table of pow_beyond_the_doubles()')
    parser.add_argument('--file', default=os.path.join(os.path.dirname(os.path.abspath(__file__)),
                                                       '..', '..', 'core_math.cpp'))
    parser.add_argument('--rows', action='store_true', help='print the rows of the pairs "x,y" read on the standard input')
    args = parser.parse_args()
    if args.rows:
        for line in sys.stdin:
            if line.strip():
                x, y = (value_of(t) for t in line.split(','))
                print('      ' + row(x, y) + ',')
        return 0
    rows = table_rows(args.file)
    bad = 0
    for pair, values in rows:
        x, y = (value_of(t) for t in pair.split(','))
        want = tuple(value_of(t) for t in values.split(','))
        got = roundings(x, y)
        same = all(w == g and math.copysign(1.0, w) == math.copysign(1.0, g) for w, g in zip(want, got))
        if not same:
            bad += 1
            print('MISMATCH x = %s, y = %s: table %s, computed %s' % (hexfloat(x), hexfloat(y), values.strip(), row(x, y)))
    print('%d rows, %d mismatches' % (len(rows), bad))
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main())
