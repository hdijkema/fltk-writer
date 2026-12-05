# ADR 082: Per-cell row continuations before general recursive pagination

Decision: implement a bounded native engine profile before nested/merged flow.
Use independent whole-line cell cursors and one canonical story per cell. Reuse
existing HarfBuzz/FriBidi shaping, Cairo paint/PDF, layout clipping and writer hit/
selection geometry. A separate document engine dependency or a port of a large
word processor would duplicate the current model/history and is not justified
for this increment (Make or Reuse Open Source).

A common horizontal clipping cut was rejected because cells can have different
font/line heights and would lose or repeat glyphs. Derived continuation flags and
logical source heights make the boundary explicit. Default split permission is
false for old-format compatibility. Unsupported recursive/vertical/rotated flow
stays intact or fails on oversize; no constraint is silently ignored.

Typelior preflights the Row draft and appends conditional recovery v20. Writer
suppresses fragment row/corner scaling handles while retaining numeric properties,
column sizing and stable source input. See engine TABLE-ROW-CONTINUATIONS.md.

Full nested pagination, keep-with-next chains, live Word qualification and the
physical multi-window/DPI campaign are separate unfinished work.
