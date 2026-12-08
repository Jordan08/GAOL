#!/usr/bin/env python3
# The picture at the top of README.md (GAOL v5): the two enclosures of
# x (1 - x) for x in [0.4, 0.6] that the program of "A first program" in
# README.md prints, drawn over the function, whose range there is
# [0.24, 0.25]. Python 3 alone: the script reads the two lines the program
# prints and writes the SVG, so that the picture shows what GAOL computes:
#
#   ./first | python3 doc/images/first-program.py > doc/images/first-program.svg
#
# Copyright (c) 2026 ENSTA, France
#
# By: Jordan NININ (created 2026-12-08)
#
# GAOL is a software distributed WITHOUT ANY WARRANTY. Read the associated
# COPYING.LIB file for information.

import re
import sys

# The expressions of the program, in the order of its two lines of output
EXPRESSIONS = ("x * (1.0 - x)", "0.25 - sqr(x - 0.5)")
X_LOW, X_HIGH = 0.4, 0.6

# The window of the plot, in the units of the function, and its place in the
# picture, in pixels
WX_LOW, WX_HIGH = 0.35, 0.65
WY_LOW, WY_HIGH = 0.14, 0.38
LEFT, TOP, WIDTH, HEIGHT = 64, 52, 300, 250
PICTURE_WIDTH, PICTURE_HEIGHT = 780, 360

SANS = "-apple-system, 'Segoe UI', Helvetica, Arial, sans-serif"
MONO = "ui-monospace, SFMono-Regular, Menlo, Consolas, monospace"
ORANGE, BLUE, INK, GREY = "#e37400", "#1a73e8", "#202124", "#9aa0a6"


def px(x):
    return LEFT + (x - WX_LOW) / (WX_HIGH - WX_LOW) * WIDTH


def py(y):
    return TOP + (WY_HIGH - y) / (WY_HIGH - WY_LOW) * HEIGHT


def f(x):
    return x * (1.0 - x)


def read_enclosures(text):
    """The two intervals "[a, b]" the program prints, as given and as floats."""
    # The \r of a program built for Windows, read by a Python that keeps them
    text = text.replace("\r", "")
    found = re.findall(r"^\[([^,\]]+), ([^,\]]+)\]$", text, re.MULTILINE)
    try:
        if len(found) != len(EXPRESSIONS):
            raise ValueError
        return [(low, high, float(low), float(high)) for low, high in found]
    except ValueError:
        sys.exit("first-program.py: expected the %d lines of the first program "
                 "on the standard input, got %r" % (len(EXPRESSIONS), text))


def polyline(x_low, x_high, colour, width):
    points = []
    for i in range(61):
        x = x_low + (x_high - x_low) * i / 60
        points.append("%.1f,%.1f" % (px(x), py(f(x))))
    return ('<polyline points="%s" fill="none" stroke="%s" stroke-width="%s"/>'
            % (" ".join(points), colour, width))


def box(low, high, colour, opacity):
    top, bottom = py(high), py(low)
    return ('<rect x="%.1f" y="%.1f" width="%.1f" height="%.1f" fill="%s" '
            'fill-opacity="%s" stroke="%s" stroke-width="2"/>'
            % (px(X_LOW), top, px(X_HIGH) - px(X_LOW), bottom - top, colour,
               opacity, colour))


def legend(y, mark, code, value):
    return [mark,
            '<text x="430" y="%d" font-family="%s" font-size="15" fill="%s">%s</text>'
            % (y, MONO, INK, code),
            '<text x="430" y="%d" font-family="%s" font-size="15" fill="%s">%s</text>'
            % (y + 22, MONO, INK, value)]


def svg(enclosures):
    (low1, high1, l1, h1), (low2, high2, l2, h2) = enclosures
    out = [
        '<svg xmlns="http://www.w3.org/2000/svg" width="%d" height="%d" '
        'viewBox="0 0 %d %d" role="img" aria-labelledby="title desc">'
        % (PICTURE_WIDTH, PICTURE_HEIGHT, PICTURE_WIDTH, PICTURE_HEIGHT),
        '<!-- Copyright (c) 2026 ENSTA, France\n\n'
        '     By: Jordan NININ (created 2026-12-08)\n\n'
        '     GAOL is a software distributed WITHOUT ANY WARRANTY. Read the associated\n'
        '     COPYING.LIB file for information.\n\n'
        '     Written by doc/images/first-program.py from the output of the program\n'
        '     of "A first program" in README.md: not to be edited by hand. -->',
        '<title id="title">Two enclosures of x (1 - x) for x in [0.4, 0.6] '
        'computed by GAOL</title>',
        '<desc id="desc">x * (1.0 - x) gives [%s, %s]; 0.25 - sqr(x - 0.5), the '
        'same function, gives [%s, %s]; the range of the function is '
        '[0.24, 0.25].</desc>' % (low1, high1, low2, high2),
        '<rect x="0.5" y="0.5" width="%d" height="%d" rx="8" fill="#ffffff" '
        'stroke="#dadce0"/>' % (PICTURE_WIDTH - 1, PICTURE_HEIGHT - 1),
        '<text x="24" y="32" font-family="%s" font-size="17" font-weight="bold" '
        'fill="%s">x (1 &#8722; x) for x in [0.4, 0.6]: two expressions, two '
        'enclosures</text>' % (SANS, INK),
    ]
    # The axes and their ticks
    out.append('<path d="M%d %d V%d H%d" fill="none" stroke="%s"/>'
               % (LEFT, TOP, TOP + HEIGHT, LEFT + WIDTH, GREY))
    for x in (0.4, 0.5, 0.6):
        out.append('<path d="M%.1f %d v6" stroke="%s"/>' % (px(x), TOP + HEIGHT, GREY))
        out.append('<text x="%.1f" y="%d" font-family="%s" font-size="13" '
                   'text-anchor="middle" fill="%s">%s</text>'
                   % (px(x), TOP + HEIGHT + 22, SANS, INK, x))
    for y in (0.16, 0.25, 0.36):
        out.append('<path d="M%d %.1f h-6" stroke="%s"/>' % (LEFT, py(y), GREY))
        out.append('<text x="%d" y="%.1f" font-family="%s" font-size="13" '
                   'text-anchor="end" fill="%s">%s</text>'
                   % (LEFT - 10, py(y) + 4.5, SANS, INK, y))
    out.append('<text x="%.1f" y="%d" font-family="%s" font-size="13" '
               'text-anchor="middle" fill="%s">x</text>'
               % (LEFT + WIDTH / 2, TOP + HEIGHT + 42, SANS, INK))
    # The enclosures, then the function over them
    out.append(box(l1, h1, ORANGE, "0.15"))
    out.append(box(l2, h2, BLUE, "0.35"))
    out.append(polyline(WX_LOW, WX_HIGH, GREY, "1.5"))
    out.append(polyline(X_LOW, X_HIGH, INK, "2.5"))
    # The legend
    out += legend(92, '<rect x="400" y="79" width="18" height="18" fill="%s" '
                  'fill-opacity="0.15" stroke="%s" stroke-width="2"/>' % (ORANGE, ORANGE),
                  EXPRESSIONS[0], "&#8594; [%s, %s]" % (low1, high1))
    out += legend(162, '<rect x="400" y="149" width="18" height="18" fill="%s" '
                  'fill-opacity="0.35" stroke="%s" stroke-width="2"/>' % (BLUE, BLUE),
                  EXPRESSIONS[1], "&#8594; [%s, %s]" % (low2, high2))
    out.append('<path d="M400 241 h18" stroke="%s" stroke-width="2.5"/>' % INK)
    out.append('<text x="430" y="246" font-family="%s" font-size="15" fill="%s">'
               'the function x (1 &#8722; x)</text>' % (SANS, INK))
    out.append('<text x="430" y="268" font-family="%s" font-size="15" fill="%s">'
               'its range: [0.24, 0.25]</text>' % (SANS, INK))
    out.append('<text x="400" y="312" font-family="%s" font-size="14" fill="#5f6368">'
               'Both contain the range; the first is wider</text>' % SANS)
    out.append('<text x="400" y="332" font-family="%s" font-size="14" fill="#5f6368">'
               'because x appears twice in it.</text>' % SANS)
    out.append("</svg>")
    return "\n".join(out) + "\n"


if __name__ == "__main__":
    sys.stdout.write(svg(read_enclosures(sys.stdin.read())))
