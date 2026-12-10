# ADR 106: reuse canonical paragraph flow for managed endnotes

Status: accepted. Date: 2026-12-10. Make or Reuse Open Source.

## Decision and reuse

Reuse Turjan's source-order note projector, canonical UTF-8 atoms, ordinary character
spans, HarfBuzz/FriBidi/libunibreak shaping, paragraph/table pagination and retained
Cairo screen/PDF output. A second document engine or painter would duplicate source
mapping, ownership/history and typography. No new runtime library or widget is
needed. A compact private NoteFlow provides one immutable job's derived ordering,
real story owners, story-local spacing and generated label inputs.

Managed references shape their resolved labels as isolated items. Geometry maps
the entire numeral to the original U+FFFC source extent and only its two caret
sides. Prefixes reserve actual glyph width and a nonbreaking gap before note text,
without editable source bytes. Normal line breaking binds the marker to its
preceding word unless authored whitespace/breaks separate them. Emergency overflow
remains the ordinary bounded behavior. Bidi markers remain explicitly unadmitted.

Append each original endnote story's paragraph blocks once in reference order.
Do not rewrite source text, add fake paragraph IDs, merge story ownership or
persist projected counters. Retained LineBox.story drives editing/hits and real
cell roles alone drive cell clipping. Keep/contextual-spacing chains stop at real
story boundaries. Reserve a default 240-twip separator area on initial/continuation
note pages and paint a rule only when that page actually contains note text.

Core TextEditor admits independent foot/endnote paragraph contexts. The paged view
keeps Ctrl+A, Ctrl+Home/End and vertical motion within an active note; Shift-click
and drag cannot create cross-note text ranges. Body mixed table selection retains
its existing behavior. Existing owned deletion/history restores other views' note
selections. Host-provided context menus retain real note source positions.

## Profile and limits

SDK 0.30 / writer 0.12 admit managed LTR endnote references with resolved counters,
paragraph-only note stories and default generated body markers/separators. Single-
section sectionEnd/documentEnd placement is equivalent in the current model.
Footnotes require a later page-reservation planner; page-based counters, legacy
attachments, secondary/hidden/bidi markers, note tables and other objects reject.
Actual DOCX note parts, authored marker styles/custom separators, navigation UI
and rich note clipboard are separate gates. There is no Word fidelity claim for
this default separator profile. Recovery remains v29 with no new authored fields.

Installed synthetic tests cover multi-glyph source atoms, word wrapping, combining
neighbors, nested/rotated/repeated-header cells, long notes, keep-lines, empty notes,
source editing/Undo and negative admission. Independent Poppler/pypdf checks verify
text order, embedded fonts and every generated page against retained raster ink.
A two-window native proof checks actual widget input/navigation/context/history.
The shared ROADMAP and QUALITY record exact campaigns and remaining qualification.
