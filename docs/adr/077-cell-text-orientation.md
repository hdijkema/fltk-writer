# 077: Canonical quarter-turn cell text

Status: delivered native quarter-turn profile, 2026-12-05; SDK 0.15 / writer 0.1.9.

## Make or Reuse Open Source

Reuse Turjan's HarfBuzz/Unicode line shaping, Cairo transforms/vector PDF and writer
selection/input pipeline. Do not add a second vertical text engine or GUI framework.
A small quarter-turn reference frame preserves immutable glyph/cluster ownership
while sharing forward/inverse physical geometry among all consumers. Native FLTK
choice controls extend the existing private Cell properties draft.

Direct paragraph rotation is separate from nested table orientation. Automatic and
exact-height measurement/overflow rules are explicit in CELL-TEXT-DIRECTION.md.
This does not implement upright East Asian vertical shaping or claim Word parity.
Conditional v17 retains authored cell direction without changing older byte profiles.

Qualification must include model/history, layout/input, actual native arrow/draft
behavior, partial/full raster equality and independent searchable PDF proof before
checking the roadmap item. Keep broader physical input/pagination gates separate.


Final evidence: source/installed host 32/32 each, layout/PDF 23/23, viewport 4/4
and installed standalone core 1/1. Centered multiline cases require full inline
hit bands and alignment-independent intrinsic measurement; those regressions are
covered explicitly. Physical along/across keyboard navigation is exercised for
both quarter-turns, including retained inline position and history restoration.
Broader pagination/physical-DPI/Word compatibility gates remain open.
