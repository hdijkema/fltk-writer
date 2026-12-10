# ADR 107: reserve footnote pages over shared canonical text

Accepted 2026-12-10. SDK 0.31 / writer 0.13.

## Context

Hans explicitly requested footnotes alongside endnotes. Appending note stories is
insufficient: their main-text references and footer content compete for page space.
The immutable document, source-addressable markers, numbering, paragraph shaper,
renderer and independent native note contexts already exist.

## Make or Reuse Open Source

Reuse Turjan's existing LGPL paragraph shaping/spacing, source labels, retained
glyphs and Cairo/PDF output. A second external pagination engine would introduce
another model, editing history and font/layout authority for a small missing
facility. Implement one compact private FootnoteFlow queue in the optional layout
target. No new dependency, public aggregate, source field or widget is warranted.
Normal builds stay offline and the allocator can be maintained independently.

## Decision and behavior

Measure original footnote paragraphs once. Trial body lines/keep groups/table bands
against footer allocations before painting. Trials copy cursors/IDs, not glyphs.
Short feasible notes reserve their whole body with the reference. Long notes use
remaining space and continue in source order. Multiple inseparable references may
delay later note starts when simultaneous starts are physically impossible even
on a fresh page. Repeated headers never clone note text. Default separators and
page-bottom/beneath-text positions reuse retained geometry.

Reference-bearing table bands stay intact; oversized ones reject. Long carry drains
before continuing tables or appended endnotes. Existing nonreference row splits
remain unchanged. Core TextEditor and fltk-writer retain independent note contexts
and shared history; the host owns file safety and recovery v27-v29 as before.

## Qualification and limits

Installed synthetic geometry, independent Poppler/pypdf/font/raster checks and
serial two-window native input cover both note kinds. A keep-with-next regression
caught a stranded heading; joint reservations now guard it. Tests include repeated
headers, impossible bands, edits/Undo and co-located multipage notes. See QUALITY
for exact final campaigns. This is not a new Word fidelity/performance result.

Actual DOCX footnote/endnote parts, authored body-marker/separator fidelity, note
tables, explicit breaks inside footnotes, page counters, bidi/hidden/legacy/secondary
references, rich clipboard and insertion/return UI remain separate gates. The next
file increment must cover both kinds with strict export/reopen and independent XML.
