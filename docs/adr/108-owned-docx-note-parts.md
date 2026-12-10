# ADR 108: reuse owned note stories for strict DOCX parts

Accepted 2026-12-10. SDK 0.32 / writer 0.14.

## Context and Make or Reuse Open Source

Hans requested completing note DOCX interoperability before header/image work.
The immutable ownership graph, source atoms, paragraph/style reader, numbering,
layout, history and renderer already exist. Reuse those facilities and existing
pugixml/miniz OPC conversion. A separate document engine or opaque raw-XML note
store would create another editing/identity authority. No dependency is added.

## Decision

Index related footnote/endnote parts by separate source IDs, validate content types
and standard separator templates, then create the same exclusive atom/bookmark/
object/story graph used by Edit. Defer note paragraph conversion until body source
exists. Resolve styles, bookmarks and hyperlinks in each note's own part context.
Missing/duplicate targets or ownership, malformed namespace/ID/selector/boolean data
and misplaced body markers reject. Custom rules/marks and unused normal bodies are
explicit unsupported losses. There is no network fetch or temporary XML in state.

AnchoredObject gains optional NoteMarker with resolved style and one owned NBSP
gap. It governs the derived leading numeral without changing note prose/defaults.
Absent values retain former native defaults. DOCX imports materialize appearance;
the native default materializes on roundtrip, including its owned gap. The generated
number never becomes editable source. Full linked character-style identity remains
outside the current style model, with the existing informational flattening report.

Export emits real reference/own-marker elements, note part content types/internal
relationships and standard initial/continuation rule templates. Internal ownership
bookmarks are excluded. Each part owns external hyperlink relationships; same IDs
across different note kinds/parts cannot alias. Edit::set_note_marker uses existing
atomic history; conditional checkpoint v30 stores all marker fields and leaves
former byte profiles unchanged. SQLite does not change.

note_navigation_target resolves either reference side to owned note text and the
reverse direction without layout/GUI state. Typelior adds localized context actions
using existing select/reveal and snapshot/widget lifetime guards. No new widget.

## Evidence and bounds

Independent Python OPC/XML packages cover both kinds, alternate paths/prefixes,
part-local links/bookmarks, empty/multiple-paragraph notes, two cycles and negative
controls. Model/recovery and installed layout/native tests qualify editing/history,
marker appearance and navigation. The local target's note-only diagnostic derivative
retains all main/note text over two strict cycles; its original still rejects the
header. Exact campaigns and private derivative scope are recorded in host QUALITY.

Custom separator stories/marks, note tables, full linked styles, page-counter/bidi/
legacy layout, rich clipboard and insertion UI remain open. No new Word visual
fidelity, full original admission, platform or large-document performance is implied.
