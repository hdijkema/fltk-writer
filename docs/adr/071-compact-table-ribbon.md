# ADR 071: compose the table ribbon with existing native components

Date: 2026-12-04. Status: implemented in Typelior; no component API change.

## Make or Reuse Open Source

Reuse fltk-ribbon automatic Column layout, SplitButton, compact-group panels and
native menu keyboard behavior; fltk-toolbar SvgButton image ownership/DPI/disabled
rendering; fltk-css shared ribbon roles; and the existing MIT Fluent System Icons
subset, pinned at the same reviewed revision. No new widget, application CSS,
external framework or generated icon artwork is necessary.

## Composition and ownership

Typelior owns only command grouping and assets. Table provides a selection split
control (default whole table, arrow for cell/row/column/table) and Properties. Insert provides directional row/column insertion, Delete identifies destructive scope,
Merge and split combines cell/table topology actions, and Column size provides
distribution/automatic widths. Existing commands/state/history remain authoritative.
Compact captions have explicit scope tooltips and Dutch translations.

Generic FLTK libraries continue to own layout, popup behavior and styling. Fixed
host column widths are chosen to fit both languages at ordinary widths; shared
collapse priorities keep groups reachable on narrow windows. Runtime foreground
recoloring preserves original pinned SVG bytes/hashes. No engine/storage changes.

## Verification and limits

The native smoke retains actual table workflow/history coverage and additionally
checks selection menu callbacks. Optional captures inspect English/Dutch, light/
dark and 600px compact presentation. This is the current functional A/B action
surface; row/cell properties, borders/shading/headers and full physical input/DPI/
platform qualification remain later milestones. Do not expose inactive placeholders
for unimplemented engine features.
