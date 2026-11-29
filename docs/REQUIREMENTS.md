# Requirements and acceptance criteria

Owner requests, 2026-11-27. This is an acceptance specification, not a claim that
these capabilities already exist in this repository.

## Document editing

| Area | Required behavior | Evidence before acceptance |
| --- | --- | --- |
| AI co-writing | Optional host-selected AI; snapshot context, version-checked commands, grouped undo and later attribution/review | Stale proposals never overwrite intervening edits; same commands/history as user and Scheme |
| Text and formatting | Unicode text, selection, character formatting and reusable character/paragraph styles | Mixed styles survive editing, undo and save/reopen |
| Paragraph structure | Paragraph marks differ from soft line breaks; spacing, alignment, tabs/stops, margins and first/hanging indents | Layout and document structure survive round trips |
| Tables | Insert/edit rows/cells, widths, borders and cell formatting | Text edits and navigation do not corrupt table structure |
| Pictures | Inline pictures and floating, anchored pictures with text wrapping | Position/wrapping/anchor survive edits, pagination and round trips |
| Text frames | Editable anchored/floating text boxes with their own stories, linked flow, internal margins, positioning, rotation, wrap and z-order | Text, fields and formatting survive edits, undo, pagination and declared roundtrips |
| Bookmarks/references | Stable named ranges, REF/PAGEREF and explicit missing-target handling | Text edits/split/join/undo retain attachment; reused labels never silently rebind targets |
| Page fields | PAGE/NUMPAGES and later section/number-format variants in body, frames, headers/footers | Values derive from current layout occurrence; no stale result or authored-text rewrite |
| Page layout | Sections, page size/margins, pagination, headers/footers and explicit page breaks | Representative documents render and print consistently |
| Review | Comments, tracked insertions/deletions/format changes, author/date metadata, accept/reject | Review state survives DOCX save/reopen and undo |
| Multiple views | Same document in multiple windows, each with its own cursor, selection, zoom and scroll | Editing in one view updates others without duplicate documents or file races |
| Undo/history | Coherent grouped edits from UI and macros; recoverable autosave/history | Undo works across windows; interrupted storage recovers a committed version |

Lists/numbering, hyperlinks, bookmarks, fields/cross-references, copy/paste,
search/replace, printing and PDF export belong in the feature inventory as part
of normal word-processing use. Coverage must be explicit; unsupported features
must not disappear silently.

## Formats and compatibility

DOCX is the preferred standard document format. Validate read/edit/write, not
just ZIP/XML generation. Test comments, revisions, drawings, floating anchors,
text frames, relationships, styles and media. Unsupported package parts require
an explicit preservation/reporting policy. Fidelity must be demonstrated using
synthetic documents and independent readers/rendering, not assumed from an SDK's
format-support list.

ZC4 import must inspect its actual versioned document serialization, embedded
images and classification metadata. No real patient records are test fixtures.
The generic library knows nothing about patient schemas or database encryption.
The Anathrion adapter must preserve original data, IDs and classification links,
report unsupported constructs and avoid a destructive migration. Retaining
SQLite compatibility remains an independent application requirement.

## Object model and extensions

Expose a familiar object hierarchy: Application/Documents, Document, Sections,
Paragraphs, Ranges/Selection, Styles, Tables/Rows/Cells, InlineShapes, Shapes/
TextFrames, Comments and Revisions. The exact public API follows engine proof
and concrete use cases; do not create disconnected placeholder classes.

Macro extensions should be Scheme-like and operate through that same API.
Macro edits use the same validation, transaction, notification and undo path as
interactive edits. Document handles and ranges need documented lifetime and
position semantics; no raw mutable engine pointers cross the script boundary.
Imported document macros/external content must not execute automatically.

## Performance and robustness

Use a reproducible synthetic corpus: short notes; mixed-format medium documents;
long documents; image/table-heavy documents; and review-heavy documents. Record
document sizes, engine/build, fonts, hardware and cold/warm state.

Measure input latency (including tail latency), first display, reflow, scrolling,
open/save, memory growth and several simultaneous views/documents. No unmeasured
performance guarantee is an acceptance result. UI responsiveness must remain
usable during serialization/autosave. A failure must not replace the last good
file or publish half-written application data.

Test rapid editing/undo, cross-view edits, cancellation, stale render results,
font/image failures and interrupted saves. For every format round trip compare
text, model structure, review metadata and rendered pages. Validate Windows first;
do not claim macOS/Linux support before their builds and native tests run.
