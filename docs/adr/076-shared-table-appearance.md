# 076: Shared logical-grid appearance

Status: implemented and qualified for the native profile, 2026-12-05.

## Make or Reuse Open Source

Extend existing Turjan logical grid rather than add an independent formatting
model. Reuse Cairo vector patterns/strokes, fltk-colorchooser, native FLTK controls,
fltk-utils numbers, shared CSS/ribbon. No new dependency or custom widget.

Sparse shared edge segments retain different perimeter portions after merging and
avoid ambiguous opposing native borders. Missing inherits; explicit none removes.
Cell shading belongs to the unique cell story. Presets resolve in layout so screen
and PDF share results; application theme does not rewrite document colors.

Microsoft's [tcBorders interpretation](https://learn.microsoft.com/en-us/openspecs/office_standards/ms-oi29500/7c791c5d-44c3-4fe8-abdd-8f136761bb93)
shows that OOXML imports will need an explicit opposing-border conflict adapter.
The current native model does not claim that import adapter exists.

The host stores conditional v16 complete ID-keyed records and uses private drafts,
canonical preflight and one Undo. The sample preview is illustrative 3x3 geometry;
actual selected/nested geometry is validated separately on acceptance.

See engine TABLE-APPEARANCE.md and Typelior [table chapter](../../../typelior/docs/ROADMAP.md#tables-table-editing-plan) for evidence and
remaining pagination/interoperability/device qualification boundaries.


Final evidence: source/installed host 32/32 each, layout/PDF 21/21, viewport 4/4
and standalone installed core 1/1. Repaint qualification caught and fixed an
untracked corner handle; shared border-only edits now have independent pixel
equality checks. Broad section completion gates remain open as documented.
