# 075: Shared table sizing and cell geometry

Status: sizing/margins implementation delivered, 2026-12-04. SDK 0.14, writer 0.1.8.

## Make or Reuse Open Source decision

Extend Turjan's existing logical grid and recursive layout. Reuse shared writer
input, native controls, fltk-utils numbers, ribbon split menus and SVG buttons;
no new widget class, layout framework, database dependency or host CSS.

Logical row geometry is emitted independently of spans. Row/corner gestures keep
only guide state until release, cancel on Escape/focus/stale snapshots, preflight
against immutable session fonts and commit through expected-revision history.
Whole sizing retains column/row proportions; row distribution uses the tallest
selected actual row to avoid clipping text. Fitting measures canonical paragraphs
and nested tables, while window fitting follows parent-relative width.

Store optional percent width/RTL table order and cell-owned margin sides, preserving
default byte profiles. Conditional v15 owns complete ID-keyed records; derived
row geometry is not serialized. Margins inherit on new cells; nested values remain
independent and merge retains the upper-left owner. Invalid dimensions reject.

Source reference: Microsoft documents logical/visual RTL cells in
[BiDiVisual](https://learn.microsoft.com/en-us/dotnet/api/documentformat.openxml.wordprocessing.bidivisual).
This implementation explicitly uses physical margin sides and mirrored logical
column positions; it does not claim all OOXML bidi property mirroring semantics.

## Verification and remaining section scope

Synthetic headless/native/recovery/layout/PDF and installed consumers qualify each
increment. Sections 1.2/1.3 also include borders, fills, text orientation and broad
physical/DPI/performance evidence; those are not complete merely because sizing
controls exist. Keep their checklist gates honest and attach actual evidence.


The later appearance increment is recorded in ADR 076. Full section completion
remains distinct from these delivered sizing controls; text orientation and broad
physical-input/professional-flow gates remain unchecked in the host table plan.
