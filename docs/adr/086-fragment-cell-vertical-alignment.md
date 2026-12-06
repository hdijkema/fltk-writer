# ADR 086: Align continued cell content within each physical occurrence

Status: accepted bounded implementation, 2026-12-06.

## Evidence and Make or Reuse Open Source analysis

Reuse Turjan's measured unit slices, source cursors, shaping and Cairo output.
No external layout/widget framework is needed for one content translation.
Before choosing global versus physical-fragment alignment, generate four synthetic
single-row/span center/bottom DOCX cases and capture them in a bounded new Word
16.0.20625 instance. It refuses existing Word sessions and uses disabled macros,
read-only named inputs and fresh outputs. Independent PDF extraction and reviewed
first-page rasters place each short marker once on page zero, centered/bottom in
that physical frame. Later pages do not repeat or globally relocate the marker.

## Decision and architecture

SDK 0.18.4 normalizes measured alignment slack out of per-cell natural flow.
Authored paragraph leading/trailing spacing remains separate. Cell prefixes and
keep/widow/header constraints use those natural extents. After frame size is known,
place_cell translates the complete chosen flow, including nested rows/cells/headers
and rotated child reference frames. Root borders/source measurements stay fixed.
The same emission serves single-row and connected-span continuations. Exhausted
owners retain an aligned source-end caret without ink. Intact rows use their
existing complete-cell alignment. Writer 0.1.13 needs no new input/render code.

## Verification and limits

Typelior owns natural-geometry/Word-observation/PDF/raster/native/recovery scenarios.
Reviewed Word baseline hashes and source regeneration are offline CI equipment;
Word/pywin32 are not build/runtime dependencies. The comparison qualifies marker
occurrence and fragment-alignment policy. Exact font bytes, automatic/minimum row
height mapping, row packing and whole-document pagination differ or remain outside
this decision; no universal Word parity is claimed. Rotated outer continuation,
individually oversized logical rows inside spans, recursive child-band splitting
and the full physical multi-window/DPI campaign remain open. No ABI/model/checkpoint
change or added library/widget is introduced.
