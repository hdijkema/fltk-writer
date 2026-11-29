# ADR-024: revisioned bookmarks/fields before layout; own stories for text frames

Status: accepted initial semantic profile; rich object/story implementation pending.

## Make or Reuse Open Source analysis

Reuse the existing document transaction, stable ID allocator, snapshot history and
anchor transformation rules. A separate annotation store or UI-owned field text
would duplicate state and break atomic undo/background snapshots. A compact
document-specific Bookmark/Field value model is justified; a whole external editor
engine would conflict with ADR-019. No generic parser, Unicode algorithm or format
library is reimplemented by this change. Future DOCX field parsing/packaging remains
at the format boundary with open-source XML/ZIP facilities.

## Decision

Store bookmarks and anchored semantic field definitions in DocumentState. IDs are
document-local, monotonic and never rebound by label. Edits move anchors immediately
in their private draft; undo/redo restores metadata with authored text. Missing
targets are explicit. REF first projects plain authored text; PAGE/NUMPAGES/PAGEREF
project caller-supplied revision-bound layout occurrences, without creating revisions.
Stale layouts are rejected even after undo. No page count is guessed from text.

Fields are not sentinel bytes; the first profile does not yet allocate inline
geometry/caret slots or delete fields implicitly with selected text. That requires
the actual run/object editing model. Automatic display values are computed layout
data, not authored text. Rich/nested fields, formatting switches and convergence
of pagination-dependent values need separate qualification.

Text boxes must own editable stories with fields, range semantics, internal margins,
wrap/position/z-order and optional linked flow. Table cells, notes and headers/
footers need the same snapshot/history authority. Repeated header/footer fields
get per-page occurrences rather than cloned authored text. Do not implement these
as labels, duplicate app documents or magic characters in the flat paragraph vector.

## Evidence and remaining gates

Typelior's headless model scenarios test real bookmark/reference operations through
editing, structural changes, deletion, undo, stale contexts and missing targets.
Page contexts are synthetic test inputs, not a paginator. See
[field/object contract](../FIELDS-AND-OBJECTS.md). The richer story/table/text-box/
footnote structures remain required early probes; this increment does not complete
them or phase 2, and it introduces no GUI widget or new external dependency.
