#!/usr/bin/env bash
# The whole comparison: setup.sh, run_cases.sh, run_enclosure.sh, run_bench.sh
# and run_lines.sh (see README.md)
#
# Copyright (c) 2026 ENSTA, France
#
# By: Jordan NININ (created 2026-09-20)
#
# GAOL is a software distributed WITHOUT ANY WARRANTY. Read the associated
# COPYING.LIB file for information.

set -euo pipefail
# The paths given relative are taken from the directory run_all.sh is started
# in, not from the one of the scripts
for v in WORK PREFIX FILIB_DIR PROFIL_TGZ; do
  case "${!v:-/}" in /*) ;; *) export "$v=$PWD/${!v}" ;; esac
done
cd "$(dirname "$0")"
./setup.sh
./run_cases.sh
./run_enclosure.sh
./run_bench.sh
./run_lines.sh
