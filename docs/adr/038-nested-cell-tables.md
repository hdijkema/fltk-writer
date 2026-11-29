# ADR-038: Measure nested tables through canonical cell flow

Status: accepted and implemented. Date: 2026-11-30.

## Make or Reuse Open Source

Reuse existing canonical Table/cell-story topology, text split/history and shared
paragraph shaping. Extend table row measurement recursively rather than introducing
a separate nested-grid model, renderer or document library. Existing Cairo cell
clips/grid and native tile damage already consume LayoutCell geometry. No additional
dependency, fork, commercial component or file/schema migration is required.

## Decision

TextEditor inserts into the selected body/cell story at a collapsed caret. Original
LiveRange registration is retained for exact parent-caret undo. Inner row/column/
delete actions resolve the nearest owner, and Tab exits use parent story blocks.
The editor rejects a seventeenth table level before mutation.

table_rows recursively receives physical left/content width and returns local-y
cells/lines and row heights. Inner rows stack between parent paragraphs and increase
the containing row's height. Only outer body rows paginate, intact. Layout also
guards raw canonical topology at 16 levels, rejecting excessive depth, too-narrow
columns, cell page breaks and oversized outer rows. Temporary glyph geometry is
moved into final ownership rather than repeatedly copied.

Owner rectangles precede descendants. Reverse containment search chooses the
deepest hit story, then uses existing stored carets. The renderer clips text to the
matching story rectangle and strokes the same nested grid for screen/PDF. Existing
grid comparison handles changed parent height and nested rectangle damage.

## Consequences and verification

Existing v1 structure encoding already represents nesting. Selection remains in one
story and cannot flatten an intervening inner table. Row splitting, merges, authored
widths, rich table-wide selection and Word fidelity remain separate work.

Typelior tests parent/inner identity, typing, inner row insertion/deletion/undo,
parent Tab exits, editor/raw-layout depth guards, deepest hits and containment.
An independent Poppler/pypdf fixture compares nested PDF text/cell envelopes to
direct Cairo raster. Native partial/full paint and actual app editing/history plus
isolated grown/nested recovery exercise the complete component path. These tests
use synthetic data without Word, user recovery or system clipboard access.
