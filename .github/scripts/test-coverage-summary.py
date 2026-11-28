#!/usr/bin/env python3
# The test of coverage/coverage_summary.py (GAOL v5), which writes the page of
# conclusions of the coverage from the JSON of gcovr, on reports made for the
# purpose: the same lines in the two forms that gcovr writes them, one entry of
# a line (gcovr 7) and one for each function that holds it (gcovr 8). Python
# alone, a fraction of a second, no build: the configuration Coverage of
# .github/workflows/linux.yml runs it first.
#
#   python3 .github/scripts/test-coverage-summary.py
#
# COVERAGE_SUMMARY gives another copy of the program to test (to check that a
# test fails on a copy with a deliberate error).
#
# Copyright (c) 2026 ENSTA, France
#
# By: Jordan NININ (created 2026-11-28)
#
# GAOL is a software distributed WITHOUT ANY WARRANTY. Read the associated
# COPYING.LIB file for information.

import json
import os
import re
import subprocess
import sys
import tempfile
import unittest

HERE = os.path.dirname(os.path.abspath(__file__))
SUMMARY = os.environ.get('COVERAGE_SUMMARY',
                         os.path.join(HERE, '..', '..', 'coverage', 'coverage_summary.py'))


def entry(number, count, branches=(), function=None, **more):
    """An entry of a line, as gcovr writes it."""
    e = {'line_number': number, 'count': count, 'branches': [{'count': b} for b in branches]}
    if function is not None:
        e['function_name'] = function
    e.update(more)
    return e


def run(files, *options):
    """The status, the output and the page for files {path: [entry...]}."""
    with tempfile.TemporaryDirectory() as d:
        source, target = os.path.join(d, 'coverage.json'), os.path.join(d, 'README.md')
        with open(source, 'w') as f:
            json.dump({'files': [{'file': path, 'lines': lines} for path, lines in files.items()]}, f)
        p = subprocess.run([sys.executable, SUMMARY, source, target] + list(options),
                           capture_output=True, text=True)
        page = open(target, encoding='utf-8').read() if os.path.exists(target) else ''
    return p.returncode, p.stdout + p.stderr, page


def row(page, path):
    """The cells of the row of a file: lines, covered, %, branches."""
    return [c.strip() for c in re.search(r'^\| `%s` \|(.*)\|$' % re.escape(path), page, re.M).group(1).split('|')]


# Line 10 is in the two instances of a template, of which one runs; line 11 is in
# both and runs in neither; line 12 is in one function; line 13 is no code
GCOVR_7 = [entry(10, 7, (3, 4)), entry(11, 0, (0, 0)), entry(12, 2), entry(13, 0, **{'gcovr/noncode': True})]
GCOVR_8 = [entry(10, 7, (3, 4), 'f<int>'), entry(10, 0, (0, 0), 'f<double>'),
           entry(11, 0, (0, 0), 'f<int>'), entry(11, 0, (0, 0), 'f<double>'), entry(12, 2, (), 'g'),
           entry(13, 0, **{'gcovr/noncode': True})]


class Lines(unittest.TestCase):
    def check(self, lines):
        status, out, page = run({'gaol/a.h': lines})
        self.assertEqual(status, 0, out)
        self.assertEqual(row(page, 'gaol/a.h'), ['3', '2', '66.7', '50.0 %'])
        self.assertIn('- `gaol/a.h`: 11\n', page)
        self.assertIn('Coverage of GAOL: 66.7 % of 3 lines', out)

    def test_one_entry_of_a_line(self):
        self.check(GCOVR_7)

    def test_an_entry_for_each_function(self):
        self.check(GCOVR_8)

    def test_the_order_of_the_entries(self):
        self.check(GCOVR_8[::-1])

    def test_the_branches_of_the_instances(self):
        # The first branch is taken in one instance, the second in the other
        lines = [entry(10, 1, (1, 0), 'f<int>'), entry(10, 1, (0, 1), 'f<double>')]
        self.assertEqual(row(run({'gaol/a.h': lines})[2], 'gaol/a.h'), ['1', '1', '100.0', '100.0 %'])
        # An instance with more branches than the other
        lines = [entry(10, 1, (1,), 'f<int>'), entry(10, 1, (0, 0, 1), 'f<double>')]
        self.assertEqual(row(run({'gaol/a.h': lines})[2], 'gaol/a.h'), ['1', '1', '100.0', '66.7 %'])

    def test_core_math_apart(self):
        status, out, page = run({'gaol/a.h': GCOVR_8, '3rd/math-core/sin.c': [entry(1, 1), entry(2, 0), entry(3, 0)]})
        self.assertIn('Coverage of GAOL: 66.7 % of 3 lines', out)
        self.assertEqual(row(page, '3rd/math-core/sin.c')[:2], ['3', '1'])


class FailUnder(unittest.TestCase):
    def status(self, files, *options):
        return run(files, *options)[0]

    def test_above_and_below(self):
        lines = [entry(n, 1) for n in range(8)] + [entry(n, 0) for n in (8, 9)]
        self.assertEqual(self.status({'gaol/a.h': lines}, '--fail-under', '80'), 0)
        self.assertEqual(self.status({'gaol/a.h': lines}, '--fail-under', '80.1'), 1)
        self.assertEqual(self.status({'gaol/a.h': lines[1:]}, '--fail-under', '80'), 1)

    def test_the_lines_and_not_the_entries(self):
        # 2 lines of 3 run, in 2 entries of 5, and 2 of 3 in 4 entries of 5
        self.assertEqual(self.status({'gaol/a.h': GCOVR_8}, '--fail-under', '66'), 0)
        more = [entry(10, 1, (), 'f%d' % i) for i in range(3)] + [entry(11, 0), entry(12, 1)]
        self.assertEqual(self.status({'gaol/a.h': more}, '--fail-under', '67'), 1)

    def test_no_line(self):
        self.assertEqual(self.status({}, '--fail-under', '80'), 1)
        self.assertEqual(self.status({'3rd/math-core/sin.c': [entry(1, 1)]}, '--fail-under', '80'), 1)

    def test_not_asked(self):
        self.assertEqual(self.status({'gaol/a.h': [entry(1, 0)]}), 0)


if __name__ == '__main__':
    unittest.main()
