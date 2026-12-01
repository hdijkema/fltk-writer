# ADR-054: Word-style Font tab and canonical effects

Status: accepted for initial functional profiles, 2026-12-01.

The reference Font dialog combines visible family/face/point lists, independent
text/underline color, patterned underlining and a three-column effect grid. The
previous compact form obscured those relationships and incorrectly included the
marker. Functional effects require canonical editing/output/persistence, not only
matching labels.

Make or Reuse Open Source: extend fltk-fontchooser with expanded presentation;
reuse native FLTK tabs/browsers/inputs/tri-state controls and the existing reusable
color palettes. Native SVG images supply pattern samples. Reuse existing utf8proc
mapping/classification, HarfBuzz glyph/cluster metrics and Cairo vector/PDF paths.
No additional framework, commercial SDK, cloud service or license change is needed.

Turjan SDK 0.5 appends properties and preserves enum values 0-2. It validates
conflicts and carries effects through patches/mixed state/typing/history/layout.
Caps preserve authored UTF-8 and clusters. Small caps are explicitly synthetic;
hidden omits glyph runs by default while retaining logical endpoints. Paint paths
do not duplicate PDF text. PDF ActualText preserves ambiguous original mappings.

Typelior conditionally appends payload v6, retaining old encodings/readers and the
SQLite schema. Static engine consumers rebuild together. The host owns the Font
draft and presentation; fltk-writer remains reusable and engine-independent of FLTK.

Qualification: synthetic native exclusion/cancel/application, command/undo/mixed,
v1-v6 roundtrips/truncation, pinned-font glyph/geometry checks and independent
Poppler PDF/RGB extraction/raster inspection. Windows is the qualified platform.
No Word/locale/accessibility/performance parity or font-designed small caps is
claimed. Show-hidden, structural hidden-break behavior and advanced typography
remain explicit later work. No inert Advanced tab is added.
