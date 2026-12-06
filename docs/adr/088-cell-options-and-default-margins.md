# ADR 088: Cell policy, native fitting and live table-default margins

Status: accepted, 2026-12-07. Make or Reuse Open Source decision.

## Decision and ownership

Extend existing Turjan++ cell stories and table properties, reusing its line
shaper, source units, immutable history and Cairo output. No extra formatting
engine or new FLTK widget is required. CellOptions holds wrapping, fitting and
margin inheritance; owning tables hold default margins. The single cell_margins
query serves validation, sizing, rotated text, recursive flow and continuation.
Opting out materializes visible margins, while inherited defaults remain live.

The native fit implementation derives per-explicit-line horizontal geometry and
an outline factor, preserving font height, authored style, source IDs/bytes and
explicit line breaks. The renderer uses the factor for ink and output; writer
same_ink compares it. Wrap off retains full source with cell-frame ink clipping.

Microsoft's [tcFitText reference](https://learn.microsoft.com/en-us/dotnet/api/documentformat.openxml.wordprocessing.tablecellfittext)
describes fitting via character spacing. Its [noWrap reference](https://learn.microsoft.com/en-us/dotnet/api/documentformat.openxml.wordprocessing.nowrap)
also depends on width/autofit policy. This native glyph/advance fitting and strict
no-automatic-break profile does not claim exact Word spacing/autofit equivalence.
Do not describe it as a complete OOXML mapping before independent reference tests.

## Compatibility and qualification

Public model/layout fields change: SDK 0.19.0 and writer 0.1.14 require complete
static-consumer rebuilds. Host conditional v21 writes complete keyed table-default
and cell-option sections. Legacy custom margins infer explicit ownership, legacy
default margins infer inheritance; profiles with no new semantic distinction
retain exact old bytes. Stored explicit padding stays latent while inheriting; opting out deliberately
starts from currently visible padding.

Host model/layout/PDF tests qualify line counts, source/hit/caret conservation,
physical inline extent, nested defaults, explicit opt-out, Undo, searchable output
and v21 reopening/malformed data. Owned native nested dialogs qualify outer Cancel
and one atomic Undo. No physical DPI, sustained multiple OS-window, universal DOCX
roundtrip or newly observed Word fit equivalence is implied.
