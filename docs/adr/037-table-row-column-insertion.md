# ADR-037: Grow canonical tables without replacing surviving cell identities

Status: accepted and implemented. Date: 2026-11-30.

## Make or Reuse Open Source

Reuse Turjan's canonical row-major Table/cell stories, append/style primitives,
immutable history and existing LiveRange mutation maps. Reuse equal-column layout,
grid repaint and ordinary ribbon buttons rather than cloning a widget-side table
or adding another model/grid library. No new dependency, fork or stored field.

## Decision

Edit::insert_table_row/column accepts a before index including the end. Allocate
only the inserted cell stories/empty paragraphs, preserving every surviving ID.
New paragraphs copy the corresponding adjacent cell's first direct paragraph style
without page-break-before. Result dimensions are bounded to 64 each before allocation.
The whole enclosing Document edit validates/publishes atomically.

Cell append maps use the matching neighboring paragraph boundary for late-caret
inverse transforms. TextEditor resolves its current cell, inserts above/below or
left/right, and enters the matching new cell through private LiveRange reposition,
retaining exact original undo metadata. Existing references/other views stay stable.

The paged view enforces editable(), delegates, reveals and notifies. Typelior maps
contextual Rows/Columns buttons and Table menu to the same commands. Existing
layout recomputes equal widths/row placement; changed grids join existing damage.
Recovery continues encoding the same topology through payload v1.

## Limits and verification

This is insertion only. Row/column deletion, merged/custom-width cells and nested
interactive layout remain explicit later work. Canonical topology can retain nested
table structures, but the current renderer profile still rejects their layout.
Page fit limits can reject a layout even when dimensions satisfy editor bounds.

Typelior checks surviving IDs/text, row-major membership, inherited formatting,
original/late caret undo, checkpoint import, invalid indices/bounds, cross-window
and read-only wrappers, column geometry, partial/full paint, actual four ribbon
callbacks with typing/undo and grown 3x3 SQLite reopen/edit/flush.
