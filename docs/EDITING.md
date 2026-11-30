# Initial native editing profile (step 4.1)

The paged widget now edits canonical body and table-cell paragraphs. Each view owns a
`TextEditor` with one tracked selection over a shared Document. Typelior supplies
application commands, chrome, translations and recovery storage.

```mermaid
flowchart LR
    K[FLTK key / compose / paste] --> E[View-local TextEditor]
    E --> T[One Document transaction]
    T --> R[Live ranges and immutable revision]
    R --> L[Shared background layout]
    R --> S[Host checkpoint worker]
    L --> V[Independent window caret / selection / scroll]
```

## Commands and history

Typing replaces the current selection atomically. Enter splits a paragraph;
Shift+Enter stores an LF soft break inside it. Tab inserts an authored tab in body text and navigates between table cells.
Backspace/Delete remove whole extended graphemes or join adjacent paragraphs.
Selected multi-paragraph text can be replaced as one operation; intermediate
tables reject explicitly. The first retained paragraph supplies the resulting
paragraph style. Clipboard text preserves whitespace and normalizes CRLF/CR to
paragraph boundaries; plain text cannot preserve the soft/hard-break distinction.
Rich clipboard formats are not implemented.

Ctrl+Backspace/Delete deletes one logical word/punctuation span using the existing
Unicode token policy, or exactly the current selection. Within a paragraph it
stops at that paragraph's start/end; at an edge it joins exactly one adjacent
paragraph without deleting its words. It never skips several empty paragraphs as
word navigation can. Table/document boundaries are no-ops, with no new revision or
undo entry. Each deletion is one undoable transaction with exact caret/selection,
paragraph identity/style and reference restoration. No-op still closes typing.

`Document::new_edit_group` allocates a transient document-local token.
`edit_grouped` merges consecutive history entries for that token while publishing
every individual revision normally. Another command/view, undo or redo closes the
merge chain. TextEditor groups typing within one second and breaks grouping on
navigation, selection, paste and paragraph commands. Original range identities and
the complete sequence of primitive mutation maps remain available for exact undo.
No background worker is allowed to write the Document.

## Caret and input boundary

The native canvas shows a blinking insertion caret and filled themed selections
with contrasting glyphs. Mouse dragging selects; Shift extends from the anchor. Left/Right move
logical graphemes, Home/End use line boundaries, Ctrl+Home/End use document ends,
and Up/Down keep a preferred physical x across lines/pages. Shift extends these
movements. PageUp/PageDown and scrollbars navigate the viewport.
Ctrl+Left/Right moves by basic logical word/punctuation tokens; Ctrl+Shift extends
the selection. Complete graphemes, internal apostrophes, Unicode spaces and paragraph
boundaries are handled without a current layout. Empty paragraphs are skipped and
tables are barriers. Existing nonextended selections first collapse toward motion.
Classification uses pinned Unicode letter/mark/number/connector categories, not
dictionary or complete UAX29 segmentation; unspaced CJK/Thai runs are not segmented.

Caret/hit geometry comes only from the current LayoutResult. Vertical/line
navigation waits for a current result in the sense that a key received while it
is unavailable currently has no effect; queued vertical navigation is still open.
Logical typing/deletion/horizontal movement remain available during background
layout. The preceding complete page stays visible while recomputation is pending;
the pending message appears only before the first layout. Input latency,
dictionary word navigation, visual bidi navigation and drag autoscroll remain
unqualified/open. Selected-character family/size/B/I is implemented below.

Typelior's alignment commands now act on all touched paragraphs in one body/cell story atomically,
with a caret targeting one paragraph and an endpoint at the following paragraph's
start excluding it. Reversed selections work. Left, center, right and justified
alignment have toolbar/menu entries. Font family/size/B/I operate on selected
graphemes (including one letter/word), or set future typing attributes at a caret.
A format command is one undoable edit; a caret choice is local until text is typed.
Movement, paragraph preset and host undo/redo clear obsolete pending attributes.
Body and cell text share the same span/shaping path; paragraph presets reset direct
spans. Underline/color/highlight, linked styles and paragraph-mark formatting remain
later work. See [ADR-042](adr/042-selected-character-formatting.md). Hyperlink recognition/activation and image clipboard
insertion remain unimplemented, explicitly tracked in roadmap phases 4.2 and 6.1.

FLTK `compose` supplies UTF-8 replacement bytes. The adapter calls it before
shortcut interpretation to preserve AltGr text, and uses `fl_set_spot` for the
candidate position plus reset on focus/navigation. TextEditor rejects a replacement
if another view changed the revision/caret after its previous composition span.
The inspected Windows driver delivers committed UTF-8 and resets compose state.
Actual Windows candidate UI/dead-key OS delivery, CJK fallback font availability,
marked-text cancellation and macOS/Linux input methods still need qualification.
The automatic event-payload tests do not claim those checks have passed.

Copy/cut/paste use FLTK's clipboard service. Normal commands select clipboard 1;
isolated tests select clipboard 0, inspected to remain inside the Windows process.
The user clipboard is never replaced by tests. System clipboard interoperability
with other applications remains a separate manual qualification.

## Ownership and host APIs

`Fl_Paged_Writer_View` defaults to editable. `editable(false)` prevents mutation
while leaving navigation/copy available. `insert_text`, `select_all`,
`copy_selection`, `cut_selection`, `paste` and `focus_editor` are host commands.
`editor()` exposes headless commands for advanced host use; callers using it
directly remain responsible for immediate UI selection notifications/reveal.
All run on the GUI/Document owner thread. FLTK owns widget children; each view
shares its session/document. Scoped timers and joined workers retain their
existing lifetime contracts.

Typelior's View/New window creates another real native window sharing session and
history. Closing it releases the widgets through FLTK's deferred deletion path.
Closing the application first flushes automatic recovery. Theme and translated UI
labels change no authored document geometry. Host translation callbacks can wrap
gettext; a complete catalog/runtime distribution is not bundled at this stage.

## Recovery import boundary

`Document::checkpoint()` captures one snapshot and the current allocator frontier
on the owner thread. `Document(checkpoint)` creates a new independent owner/history,
deep-copies allocations and validates text/styles/topology/metadata/frontier before
publication. IDs retired by undo remain unavailable after recovery. It never
restores a C++ memory image or live selections. The host encodes the checkpoint;
the generic engine has no SQLite dependency. See
[Typelior recovery](../../typelior/docs/RECOVERY.md).

Step 4.1 remains **in progress** until the outstanding platform/input qualification
is complete. The basic editing/recovery implementation and its automated evidence
are usable; this is not complete Word-compatible input or document interchange.

## Initial editable tables

The host may call insert_table(rows, columns) at a collapsed body caret, then edit
independent cell stories with ordinary text/Enter/word/undo commands. Tab and
Shift+Tab visit cells row-major and exit to adjacent body paragraphs at outer edges;
they do not add rows. Select-all and plain copy/paste operate within the current
cell. Shift dragging/navigation cannot extend through another story. The host may
remove the current table atomically; undo restores cell text and existing live
selections. Nested insertion is supported; whole-table text selection remains open.
Typelior supplies the Insert/Table dialog (1..16 rows/columns) and Table/Delete
table menu. The engine command permits 1..64; layout has additional page-fit limits.

## Insert rows/columns (2026-11-30)

Cell-context commands insert rows above/below and columns left/right, preserving
all existing text/IDs. The editor enters the corresponding new cell, inherits
neighbor paragraph formatting and retains exact selection metadata for undo.
Typelior exposes these through Table tools and the Table menu; the view wrappers
enforce read-only state. Dimension/index limits reject without publication.
Row/column deletion, merges, custom widths and split rows remain open.

## Nested tables (2026-11-30)

Insert/Table now accepts a collapsed cell caret and inserts an inner table between
the split parent paragraphs. Inner text/row/column/delete actions target the nearest
owner. Tab from inner edges exits to the parent prefix/suffix. Clicks choose the
deepest canonical cell; shared-window undo retains exact parent/inner caret values.
Depth is limited to 16 table levels. Entire outer rows stay together and reject if
too tall; table-wide/cross-story text selection, merges, custom widths and row splits
remain open. There is no format migration: existing canonical topology is reused.
