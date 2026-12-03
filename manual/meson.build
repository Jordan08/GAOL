# Meson build of GAOL: the manual
#
# Copyright (c) 2025 Raphaël Chenouard
# Copyright (c) 2026 ENSTA, France
#
# By: Raphaël Chenouard, Jordan NININ (created 2025-11-25; from
#     doc/meson.build; modified in 2026: the manual of GAOL v5; the
#     documentation Doxygen wrote from the sources (gaol_doxygen.cfg.in) is
#     gone, as the Doxyfile of the root; the manual of GAOL 4 is no longer
#     built)
#
# GAOL is a software distributed WITHOUT ANY WARRANTY. Read the associated
# COPYING.LIB file for information.
#
# The manual: meson compile -C <build directory> pdf (build-pdf.sh) builds the
# manual of GAOL v5 and writes its PDF in manual/ of the sources,
# Manual_GAOLv5.pdf, not in the build directory, which keeps the files of
# LaTeX. The manual of GAOL 4 is not built: its PDF, manual/v4/Manual_GAOLv4.pdf,
# was built once (see build-pdf.sh) (GAOL v5: v4/meson.build, which nothing
# read, is removed). Its edition
# and its date are those of configure.ac (GAOL_V5_EDITION, GAOL_V5_UPDATED);
# v5/meson.build writes its gaol_version.tex
pdflatex = find_program('pdflatex', required: false)
bibtex = find_program('bibtex', required: false)
makeindex = find_program('makeindex', required: false)
if pdflatex.found() and bibtex.found() and makeindex.found()
  v5_version_data = configuration_data()
  v5_version_data.set('GAOL_V5_EDITION', '5.0')
  v5_version_data.set('GAOL_V5_UPDATED', '12 November 2026')
  v5_version_data.set('GAOL_VERSION', meson.project_version())
  subdir('v5')
  run_target(
    'pdf',
    command: [find_program('sh'), files('build-pdf.sh'),
              join_paths(meson.current_source_dir(), 'v5'), join_paths(meson.current_build_dir(), 'v5'),
              join_paths(meson.current_source_dir(), 'Manual_GAOLv5.pdf')],
  )
else
  warning('pdflatex, bibtex or makeindex not found: the manual cannot be built')
endif
