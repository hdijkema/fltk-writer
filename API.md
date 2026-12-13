# Reusable formatting component (0.24.1)

`find_package(fltk-writer 0.24.1 CONFIG REQUIRED COMPONENTS formatting)` exports
`fltk-writer::formatting`. Include `<fltk_writer/formatting.h>`. This component
requires only canonical turjan::core; no FLTK/layout, storage or runtime discovery.

```cpp
fltk_writer::ParagraphFormatPatch patch;
patch.after = 120; // authored twips
fltk_writer::apply_format(document, range, patch);
auto common = fltk_writer::paragraph_format(document.snapshot(), range);
```

Call commands on the Document owner thread and enforce the host editor's read-only
policy before calling. Document/Snapshot and ranges are caller-owned; the module
keeps no editor or environment service. Queries return independent common paragraph
properties (empty means mixed); absent patch values preserve existing formatting.
Selected-character commands remain TextEditor operations. Explicit paragraph IDs
support structural table selections without flattening stories. Each command is
atomic; canonical validation errors leave the prior snapshot published. Presets
register/reuse stable-key editable named styles, not copies of UI labels.
See [header contract](include/fltk_writer/formatting.h.design.md),
[implementation](src/formatting.cpp.design.md) and
[second-host consumer](tests/formatting-consumer/main.cpp).

Character-query scope: paragraph_format_for currently aggregates family, size,
bold/italic and character spacing/kerning/ligatures, plus paragraph layout/style
properties. Its remaining character effect/color fields are not aggregated here;
the editor must merge TextEditor::character_format() for selection-aware effects,
colors and run formatting (as Typelior currently does). Extracting that combined
selection-aware state/action layer is the next migration step, not part of this
behavior-preserving move.

Full ribbon/dialog/environment/printing API extraction is still pending under
[ADR-121](docs/adr/121-reusable-editor-and-environment.md). The APIs below remain
the existing native widget and engine-compatibility contracts.

# C++ component API - experimental 0.1.9

Current repository boundary (2026-11-29): canonical engine implementation now lives
in turjan-docengine. This repository owns native widgets and temporary engine
source-compatibility forwards. See [ADR-033](docs/adr/033-independent-engine.md)
for the current package/ownership contract. Earlier design/milestone detail below
is retained where it describes valid legacy API or project history.

## Targets and headers

- `fltk-writer::core`: `<fltk_writer/document.h>`, headless C++20, utf8proc 2.12+.
- `fltk-writer::view`: `<fltk_writer/view.h>`, optional FLTK 1.4.5 diagnostic widget.
- `fltk-writer::shaping`: `<fltk_writer/shaping.h>`, optional headless HarfBuzz adapter.
  Enable FLTK_WRITER_BUILD_SHAPING and request package COMPONENTS shaping.
- `fltk-writer::layout`: `<fltk_writer/layout.h>`, optional basic paragraph/page flow.
  Enable FLTK_WRITER_BUILD_LAYOUT and request package COMPONENTS layout.

```cpp
auto document = std::make_shared<fltk_writer::Document>();
const auto initial = document->snapshot();
const auto paragraph = initial->paragraphs.front()->id;
document->edit("Typing", [&](fltk_writer::Edit& edit) {
    edit.insert({paragraph, 0}, "Hello");
    edit.append_paragraph("Second paragraph");
});
const auto frozen = document->snapshot(); // safe background input
document->undo();                         // both operations undo together
```

Document starts with one empty paragraph. LF is a soft line break inside text;
split_paragraph creates a structural paragraph boundary. insert/erase use UTF-8
byte offsets at codepoint boundaries. Input is validated without normalization;
NUL and CR are rejected. append/split allocate IDs that are never reused, including
after rollback or undo. join requires adjacent paragraphs and keeps the first ID.
Position values are transaction-local; retain LiveRange handles for moving
selections. Ordered story/table/object topology is now implemented; see the structural API
below. Selected-character family/size/B/I runs are implemented by Turjan SDK 0.2;
sections and rich-object layout remain future work.

## Atomicity, history and ownership

`edit(label, action)` modifies a private copy-on-write draft. An exception aborts
publication/history. IDs consumed by an aborted draft are not reused. The Edit
reference is valid only inside action. No-op empty insert/erase returns false.
A successful batch publishes one new revision and one undo entry. undo/redo publish
fresh monotonic revisions too. A new edit clears redo. `Document(limit)` bounds
undo count (default 128); clear_history drops history while external snapshots stay
valid. No disk persistence is implemented.

All commands, history queries and subscriptions run on the construction thread.
Only snapshot() is callable concurrently; every returned Snapshot is immutable and
can outlive Document. Document must remain alive while calling its methods. First
state-vector copies/ID lookups are O(paragraph count), not yet optimized for large
documents. Do not cast away constness from published data.

## AI and asynchronous commands

```cpp
const auto request = document->snapshot();
// A worker/provider reads request and generates a proposal. Later on owner thread:
document->edit(request->revision, "AI suggestion", [&](fltk_writer::Edit& edit) {
    edit.insert({paragraph, 0}, "Suggested text: ");
});
```

If the revision changed, `RevisionConflict` is thrown **before** action runs. Host
policy can regenerate, rebase after review or discard the proposal. The library
does not silently overwrite or automatically merge it. A successful compound
suggestion is one ordinary undoable batch. No AI provider/network/review UI is
implemented. See [AI co-writing](docs/AI-COWRITING.md).

## Content notifications

`observe(noexcept_callback, context)` returns a move-only Connection. Retain it
while its context is alive, then disconnect/destroy it on the owner thread before
destroying context. Document keeps weak tokens. Callback receives committed before/
after Snapshots and may read/subscribe/disconnect; mutation during callbacks or
inside an edit action raises logic_error. Callback must not throw. New listeners
start on the next publication; disconnected pending recipients are skipped.

## FLTK view

```cpp
auto* first = new fltk_writer::Fl_Writer_View(10, 10, 400, 250, document);
auto* other = new fltk_writer::Fl_Writer_View(420, 10, 400, 250, document);
```

FLTK's parent owns both widgets; widgets share the document. Selection/scroll are
independent. Host commands update both through scoped subscriptions. Mouse/arrow
navigation chooses paragraphs; select_paragraph(id) supports host navigation.
Removed IDs fall back to the first paragraph in this diagnostic view. No logical
text caret, shaping, page layout, IME, rich text or editor input is present yet.
The row renderer is an inspector, not the planned document-layout implementation.

## Errors

Invalid text/ranges/adjacency: invalid_argument/out_of_range. Wrong owner/reentrant
commands: logic_error. Stale proposals: RevisionConflict. Exhaustion: overflow_error.
Allocation failures propagate before publication. Callbacks are noexcept contracts.
API/ABI stability and general DOCX/Word compatibility are not claimed for 0.1.

## Live ranges and Unicode navigation (phase 2)

`Document::track(TextRange)` registers transient view metadata without changing
content revision/history. Endpoints contain a Position plus `Affinity::before` or
`after`. Insertion at that exact position leaves a before endpoint in front and
moves an after endpoint past inserted bytes. Reversed selections are allowed.
`LiveRange::value()` returns the current value on the creating thread; copies
share the same tracked selection. To move a selection, track a replacement range
and release the old handle. A handle can outlive Document as a frozen value.

Insert/delete/split/join maps update all endpoints before content observers run.
Deletion collapses covered endpoints to its start. Undo restores their exact
pre-deletion coordinates; redo restores the matching later endpoints. Ranges
created after an edit use inverse maps on undo and are then bookmarked for exact
redo, including an undone append. Split equality follows affinity; join keeps the
first paragraph ID. Undo append maps late endpoints to the preceding paragraph's
end. Aborted transactions do not move ranges. Connections and ranges retain no
owning Document pointer. Live ranges are not persistent comments/review metadata.

`grapheme_boundaries(text)` returns byte boundaries for extended grapheme clusters
using utf8proc's stateful algorithm. Use these for future caret/backspace behavior.
Low-level Edit still accepts any valid codepoint boundary, allowing explicit
combining-mark operations without normalization. Tracking also accepts codepoint
boundaries, so hosts must choose grapheme boundaries for user-facing selections.
The diagnostic FLTK view still selects paragraph IDs; it has no text caret yet.

## Initial style and physical input model

`<fltk_writer/style.h>` defines authored dimensions as signed integer twips
(1/1440 inch, 20 twips/point). `DocumentState::page` holds positive page dimensions
and nonnegative margins with a positive body. `Edit::set_page` validates before
changing the draft. Zoom/widget dimensions never enter this data.

`Paragraph::style` holds resolved paragraph defaults: font-family request,
physical font size, bold/italic, alignment, before/after spacing, side/first-line
indents, explicit left tabs and page-break-before. Font requests do not prove the
face is installed; layout must later record resolved font file/hash/face/fallback.
`set_style` validates and replaces defaults while retaining nonredundant direct
`Paragraph::characters` spans. `clear_character_styles` explicitly resets spans. Split copies the style to both halves;
join keeps the first style; append starts with defaults. Formatting/page changes
share ordinary atomic undo and snapshots; equal values do not commit.

Character and layout groups each record a StyleOrigin plus a display style name.
This is group-level provenance only: named styles are copied values, not dynamic
links. Sparse selected-character spans store full resolved family/size/B/I values;
see [current engine API](../turjan-docengine/API.md#character-formatting-sdk-02).
Cascading inheritance, per-property origins, authored language and style-sheet
mutation remain future work. Optional bidi/shaping/layout APIs are described below. This small implemented
contract must not be mistaken for complete Word style semantics.

## Bookmarks and semantic fields (initial profile)

`Edit::add_bookmark(name, range)` returns a stable BookmarkId. Names are unique by
exact UTF-8 bytes (no normalization), nonempty, without NUL/CR/LF/TAB. Endpoints
follow insertion affinity and may span/reverse across paragraphs. Bookmarks are
snapshot-owned content, distinct from transient view LiveRange handles. Insert,
erase, split/join and undo transform/restore them atomically with authored text.
Text deletion collapses covered endpoints. IDs use the document's monotonic object
allocator alongside paragraph/field IDs; IDs consumed by aborted actions are lost.

`add_field(kind, anchor, target)` returns a FieldId for bookmark_text (REF),
bookmark_page (PAGEREF), page (PAGE) or num_pages (NUMPAGES). Reference targets must
exist at creation; page/total fields cannot take a target. `remove_bookmark` leaves
referencing fields explicitly unresolved; a same-name replacement never rebinds
old IDs. `remove_field` removes only the field. Missing IDs and invalid anchors/
kinds/names/targets reject the whole action if the exception escapes it.

Include `<fltk_writer/fields.h>` for read-only evaluate_field. It returns resolved,
needs_layout or missing_target, without modifying text/history. REF projects plain
authored text, LF between paragraphs, and does not expand nested fields. Page fields
require a caller-supplied FieldLayout with current revision and physical page bounds.
A stale context raises RevisionConflict, even after undo restores the same text.
Displayed numbers and physical page count are separate. Different header/footer
occurrences can display different PAGE values from the same authored field.

This is semantic foundation code, not a complete Word field engine or an inline
run/caret model. Decimal numbers only; no numbering format switches, recursive
fields, field-aware pagination/UI, import/export or disk persistence yet. See
[fields and structured objects](docs/FIELDS-AND-OBJECTS.md) for text boxes, separate
stories, page-number convergence and the remaining rich-layout work.

## Unicode data profile

`unicode_version() noexcept` returns the dependency-owned, process-lifetime UTF-8
version string (currently `18.0.0`); the caller must not free it. It does not mutate
a document or normalize text. This lets hosts record the actual data profile with
fixtures. The qualified dependency is utf8proc 2.12.0; future upgrades need renewed
conformance and layout evidence, even when accepted by CMake's minimum version.

## Canonical structure (phase 3.1)

Include structure.h (also included by document.h). DocumentState now owns stories,
tables and anchored objects. paragraphs is a storage registry; Story::blocks own
order. body_story is reserved zero; initial paragraph ID 1 and append_paragraph(text)
remain compatible. append_paragraph(story,text), insert_table, add_anchored_object,
link_text_box and structural removals share ordinary atomic history. Edit::state()
exposes a borrowed read-only draft; retain IDs rather than references across changes.

Each story has direct paragraph blocks and optional tables. Cells own independent
stories; linked text frames share one story; notes have separate content. Snapshot
lookups find_story/find_table/find_object/find_paragraph return borrowed values;
unknown IDs throw out_of_range. validate_structure rejects ambiguous/orphaned/cyclic
topology before publication. Cross-story ranges/joins reject; REF follows direct
story order and explicitly rejects intervening tables in this plain-text profile.
Removing a used object anchor rejects until the attached object is removed.

See [STORIES.md](docs/STORIES.md) for example code, deletion/late-range history,
compatibility, ownership and current limits. No object layout/image assets are
implied by this topology. Nothing is serialized by these new operations yet.

## Directed-run shaping (phase 3.1)

FontFace(span<uint8_t>, face_index) copies immutable font bytes. Copies share those
bytes/immutable native face; each shape_run creates its own mutable native font
and buffer, permitting independent worker calls. bytes() is borrowed for the shared
face's lifetime; no public HB/Cairo/FT types escape. A moved-from handle is only
assignable/destructible. The host supplies exact fonts rather than a family guess.

shape_run(face,text,size,properties) consumes explicit direction, ISO15924 script
and language, returning owned original UTF-8, visual-order glyphs with logical byte
clusters, grapheme boundaries, twip advances/offsets and signed y-up font extents.
Missing glyphs remain ID zero and their unique logical missing_clusters are reported;
there is no silent fallback. LF/TAB, invalid text/font/index/size/properties reject.
The shaper does not mutate Document or invent pixel-dependent metrics.

Paragraph bidi/itemization, resolved fallback, styled runs, line/page flow,
ligature caret geometry and hit testing are not implemented by shape_run. See
[the installed adapter tests](../typelior/tests/shaping/README.md).

## Initial paragraph/page layout (phase 3.1)

Enable FLTK_WRITER_BUILD_LAYOUT and request COMPONENTS layout to link the separate
fltk-writer::layout target. FontBinding matches family/bold/italic to ordered explicit
FontFace fallback values. layout_document(snapshot,bindings,options) returns a retained
source snapshot, named data/profile, pages, lines, final glyphs, caret/selection cells
and overflow diagnostics. It does not discover fonts, mutate history or use a GUI.

hit_test(result,page,x,y) uses physical twips and returns an actual page/line/stop
identity plus logical Position. selection_boxes accepts valid body grapheme endpoints,
including reversed ranges, and returns visual rectangles. Ambiguous bidi/wrap carets
remain distinct; internal ligature carets without usable GDEF data are marked
approximate. A painter consumes run.x, line.baseline and glyph advances/offsets:
convert twips to its output units, subtract font offset_y, and never reshape/reflow.

The [exact basic profile](docs/LAYOUT.md) includes natural lines/pages, tabs/soft
breaks, spacing/indents/alignment, bidi/fallback and basic rectangular tables.
It rejects anchored objects, oversized rows, inline
fields and RTL/justified tabs explicitly. Word fidelity, arbitrary script/font
qualification and incremental layout are not implied. The separately documented
native page widget below consumes this exact initial profile.

## Paginated native view and canonical output

The optional `fltk-writer::paged-view` target exposes `paged_view.h` and the shared
`LayoutSession` from `layout_session.h`. A session observes one Document and owns
one background full-layout worker; views poll its immutable current result. Edits
cancel/coalesce obsolete work. `result()` returns null while pending/failed and
`error()` reports a current failure. Destroying the final session joins its worker.

`Fl_Paged_Writer_View` owns independent zoom/scroll/selection/cache state.
`page_rectangle` and `hit_at` share the physical-to-screen transform. Zoom affects
sampling only. Select/drag uses tracked body/cell grapheme ranges; stale geometry never
accepts a hit. FLTK's parent owns its heap widgets. Session/widget operations stay
on the GUI/Document thread; worker inputs are immutable.
The last complete page picture stays visible while pending. A new result damages
changed glyph bounds and reuses unaffected tiles; caret/selection overlays damage
their own rectangles. This does not make stale geometry available for interaction
and does not change the engine's complete background pagination.
Filled selection uses the inherited FLTK selection_color and contrasting glyphs;
the host's theme controls its accent. Palette variants share the existing cache
limit and never modify authored styles or normal/PDF output.

The separate headless `fltk-writer::renderer` target exposes `render.h`:
`PageRenderer::rasterize` returns owned clipped RGB pixels and `write_pdf` writes
positioned text with embedded fonts to an explicit destination. Each renderer is
thread-confined. Raster dimensions/size are bounded; no output reshapes/reflows.
The complete [viewport contract](docs/VIEWPORT.md) describes errors, memory bounds,
cancellation, DPI, lifetimes and limits. Text input/recovery remain step 4.1.

## Initial body editing and checkpoints

TextEditor (text_editor.h, core target) owns view-local selection and commands over
Document. It provides plain replacement, grapheme deletion/movement, hard/soft
breaks, selected text, typing groups and guarded composition replacement. The
paged view now routes native keyboard/composition/clipboard to those commands and
provides caret painting/reveal plus read-only mode. See [EDITING.md](docs/EDITING.md)
for exact support and the outstanding platform/input qualification.
Ctrl+Left/Right uses the engine's basic logical word navigation, with Shift
extending the view's selection. These commands do not require current page geometry.
Ctrl+Backspace/Delete deletes a word span, clamped to the current paragraph, or
joins one separator at its edge. Selection deletion takes precedence. The core
erase_word command provides atomic undo and no-op table/document boundaries.

Document::checkpoint returns a coherent immutable state plus allocator frontier.
Document(checkpoint) validates/deep-copies that state into a fresh owner/history.
The host owns versioning, encoding and SQLite; no persistence dependency is added
to writer. Grouped edits coalesce undo while preserving each published revision.

## Initial editable tables

The paged view exposes insert_table(rows, columns) and remove_table(), guarded by
editable(). These delegate to TextEditor and update/reveal/notify the local view;
hosts choose dimension UI and handle invalid contexts. Tab/Shift+Tab navigate
row-major inside cells; Ctrl+A selects the current cell text. Cross-cell text
selection is not yet supported. Engine LayoutPage::cells supplies the rectangles
used for text hit-testing, clipping and grid paint. Changed grids join existing
glyph/overlay tile damage. [Exact profile](../turjan-docengine/docs/LAYOUT.md).

The paged view also exposes insert_table_row(after) and
insert_table_column(after). They require an editable cell context, delegate canonical
validation/history, enter/reveal the corresponding new cell and notify the host.
false inserts above/left; true below/right. Cross-window undo preserves original
caret identity. Existing equal-column layout recomputes widths after column growth.

Nested insert_table is supported at a collapsed cell caret. The engine measures
inner rows inside parent content width and returns all canonical cell rectangles.
The existing viewport, grid damage and renderer paths handle them; hits resolve to
the deepest containing story. Inner row/column/delete commands use that cell's
owner, and Tab exits into the parent cell. See the engine's 16-level/whole-row limits.

## Planned host extension surface

Existing hit_at/layout/editor/selection are the foundations, not complete custom
marker/menu APIs. Fully replacing/suppressing menus, interactive custom drawing,
hover/tooltips and pointer capture are accepted requirements in
[HOST-EXTENSIONS.md](docs/HOST-EXTENSIONS.md). These hooks are not implemented yet;
do not infer them from the architecture sketch. Typelior-only controls remain host
composition and never become embedding prerequisites.

## Character appearance in the paginated view

Rebuild against Turjan 0.4 for underline/strike, text color/highlight and scripts.
The paginated view keeps contrasted selection independent of authored paint and
damages only changed ink/overlays. The plain diagnostic view is not a second rich
renderer. Clear and Unicode simple case commands live in canonical TextEditor;
application ribbon/dialog/storage policy stays with each host. See
[appearance decision](docs/adr/051-character-appearance-font-group.md).

## Native screen sampling (2026-12-02)

The paged adapter requires Turjan 0.7.0 and chooses LCD RGB/BGR from Windows
ClearType preferences for opaque physical-DPI tiles. Preference changes invalidate
tiles, not layout/history. Other screen paths use hinted gray. Export uses portable unhinted gray. same_ink compares complete character
paint state, including new effects and underline color. PDF/export remains portable.
See [ADR-056](docs/adr/056-screen-font-sampling.md).

## Book character geometry

The adapter consumes Turjan 0.6 character scale/tracking/raise/kerning through canonical snapshots and LayoutSession. Existing full CharacterStyle paint comparisons include the new fields; no independent widget reflow is introduced. See [engine contract](../turjan-docengine/docs/BOOK-TYPOGRAPHY.md).

## Canonical paragraph line spacing

Turjan SDK 0.7 owns authored line heights and exact clipping. The viewport consumes
that geometry, including clipping-only cache invalidation; it does not calculate
another line layout. See [engine contract](../turjan-docengine/docs/PARAGRAPH-FORMATTING.md).

## Table band commands, 0.1.1

Fl_Paged_Writer_View::remove_table_row/column act on the current cell, reject
read-only before mutation, reset horizontal navigation goal and use the standard
caret reveal/notification path. Turjan SDK 0.8.1 owns nested deletion, selection
mapping and exact atomic Undo; the host supplies menus/persistence. Removing the
last band removes that table only. Existing equal-column layout remains unchanged.
See [ADR-065](docs/adr/065-table-band-deletion-and-ribbon-previews.md).

## Preferred column resize, 0.1.2

The native canvas offers internal separator dragging with a resize cursor, a
non-authoring dashed guide and one revision-checked release commit. Escape,
read-only, lost focus, viewport changes or a newer document cancel. Hosts can use
set_table_column_widths(table,widths), including empty automatic reset, without
changing selection or implicitly scrolling. Static clients rebuild for SDK 0.9.
See [decision and limits](docs/adr/066-preferred-table-columns.md).

## Structural table interaction, 0.1.3

The paged view exposes tracked cell/row/column/table selections, themed overlays,
gutter gestures and a replaceable GUI-thread table-context callback. Turjan 0.10
owns clear/format/history and aligned/indented geometry; hosts own menus/dialogs.
Rebuild static consumers. See [contracts, workflow and remaining scope](docs/adr/067-structural-table-selection.md).

## Merge/split and spanning geometry, 0.1.4

Reuse canonical SDK 0.11 coverage/edits/history and shared cell geometry. The view
adds readonly-checked merge/split forwarding and span-aware separator widths; the
host supplies native commands/drafts. Rebuild static consumers. See
[ownership, compatibility and qualification limits](docs/adr/069-cell-spans-merge-and-split.md).

## B.2 table split/join (0.1.5)

Paged views forward `split_table()` (returns lower ID) and `join_table()` to the
canonical TextEditor after readonly checking, reset horizontal navigation goals
and invalidate through the existing moved path. Engine 0.11.1 supplies queries,
owner movement and history. No widget-specific topology or host menu policy is
introduced. Current row selection/caret determines the split; host controls can
use table_split_allowed/table_join_candidate for consistent enabled state.
See [ADR 070](docs/adr/070-table-split-and-join.md).

## Vertical cell alignment (0.1.6)

`Fl_Paged_Writer_View::align_cells_vertically(turjan::CellVerticalAlignment)`
formats selected unique root cells, otherwise the caret cell, through the canonical
editor. Read-only views reject before mutation. The existing moved path refreshes
geometry and other views; there is no widget-side cell-property cache. Query the
editor for uniform/mixed state. Hosts own controls, menus and private property drafts.

Engine 0.12.0 owns Story metadata and complete-flow offsets, so nested tables,
selection/caret/hit and screen/PDF agree while outer borders remain fixed. Rebuild
static consumers and reinstall bundled SDK headers/archives. See ADR 073 for
scope, persistence and qualification limits.

## Row heights and exact-row clipping (writer 0.1.7)

`Fl_Paged_Writer_View::set_row_height(turjan::TableRowHeight)` rejects read-only
views before forwarding selected logical rows/caret-cell spans through the editor.
Normal moved/invalidation updates shared geometry, with no view-side authored rows.

The view uses SDK 0.13 `visible_vertical_bounds` for cell/menu/gutter/separator
hits, selection/caret/IME overlays, reveal and vertical navigation. Hidden content
remains logically editable; it cannot paint an out-of-cell caret or steal a hit
outside its clipped ancestor. Clip changes participate in incremental ink matching.
Hosts own units, property drafts and menus. Rebuild/reinstall all static clients
and bundled SDK headers/archives. See ADR 074 for validation and limits.


## Writer 0.1.8: table sizing and appearance

SDK 0.14 provides logical row geometry, parent-relative widths, physical cell
margins and shared border/shading styles. Rebuild all static clients. Paged view
row-edge/bottom-right-corner gestures retain only guide state until release;
Escape/focus/readonly/stale changes cancel. Release preflights a private snapshot
and publishes one revision-checked edit. Existing column interaction shares that
path. No gesture state is authored or persisted by the widget.

`distribute_rows()` sets selected rows, otherwise the table, to a minimum matching
the tallest resolved row. `auto_fit_table(true)` measures content using exact
session fonts; false selects parent-relative 100% width. Both require a current
editable table view, preflight before publication and form one Undo. Host controls
own numerical units, palettes and private property dialogs. Border-only changes
invalidate canonical stroke rectangles even when glyph geometry is unchanged.


## Writer 0.1.9: cell text orientation

Requires SDK 0.15. Native Cell properties is a host workflow; standalone consumers
can author `Edit::set_cell_text_direction` through their shared Document. Paged view
uses canonical projection for caret/selection, reveal, keyboard context and IME
placement. Up/down follows the text axis of a rotated paragraph; left/right follows
its neighboring text column while retaining the preferred physical inline position.
Mixed style/rotation paint invalidates old/new ink without a full document refresh.

Embedding hosts drawing annotations must project raw line/run/caret coordinates
with the engine helpers. Input still returns logical UTF-8 positions and the exact
layout snapshot; no rotated text copy or second document model exists. Nested tables
retain their own orientation. Rebuild all static consumers after these struct/API
changes. See ADR 077 and engine CELL-TEXT-DIRECTION.md for measurement and scope.

## Repeated source occurrences (0.1.10 / SDK 0.16)

Repeated table headers share canonical paragraph/story IDs with their original
source. PagedView retains a preferred caret page before invalidating an exact hit
on editing, selection or relayout. Fallback caret resolution chooses the nearest
valid occurrence, so continuation editing does not jump to the primary header.
All shared views render fresh immutable layout; no duplicate text is authored.
Repeated rows do not expose row/corner resize selectors. Original geometry and
ordinary column/property edits retain existing behavior. Native two-view editing,
Undo and readonly qualification belongs to Typelior's viewport suite. Public engine
struct changes require rebuilding static consumers. See engine TABLE-HEADERS.md.

## SDK 0.17 compatibility

Writer 0.1.11 requires SDK 0.17 and rebuilt static consumers for TableProperties.
The table keep-together option remains engine-owned; no widget-side pagination
state or additional dependency is introduced. See engine TABLE-HEADERS.md.

## Mixed selection (writer 0.3 / SDK 0.22)

Fl_Paged_Writer_View::select_all and Ctrl+A select the whole main story even when
the caret is in a cell. Pointer/Shift endpoints can cross tables and paragraphs;
editor().block_selection() exposes common-story structural bounds. Boundary tables
are whole structure, paragraph bytes remain exact. Ordinary selection() reports
pointer endpoints and may therefore project different child stories; it is not a
single cross-story LiveRange. Canonical boxes drive themed selection paint.
Selection is view-local and source/PDF content is unchanged. Readonly allows
selection/copy but rejects replacement. See ADR 098 for scope and limits.

## Formatting marks (0.4)

Fl_Paged_Writer_View::formatting_marks(true) shows screen-only paragraph ends,
manual LF breaks, spaces, nonbreaking spaces, tabs and cell-end marks. The default
is off. The value is local to each view, including read-only views. The owner GUI
thread may toggle it without editing the document, adding Undo, changing layout/
selection/scroll or clearing cached page tiles. Engine raster/PDF and DOCX remain
ordinary authored output. The host chooses synchronization and persistence.

Markers reuse canonical caret/cluster/quarter-turn/cell-clip geometry; trailing
collapsed spaces receive diagnostic gutter dots without moving logical carets.
This does not reveal hidden text or format/select paragraph marks as authored
characters, and does not draw section/page-break banners or unsupported objects.

## Engine 0.23 aggregate compatibility

Writer 0.5.0 requires engine 0.23.0. Its view API is unchanged; rebuilt object code matches the enlarged canonical ParagraphLayout/Patch aggregate. Contextual spacing is engine geometry, not a second widget-side spacing rule. Screen/PDF/carets/selection continue to use retained layout.

## Content menus and hyperlink activation (0.6)

context_menu(handler) receives ContentContext snapshot, canonical Position and window-local coordinates before table fallback. Return true to handle; false preserves existing table behavior. Empty handlers restore normal fallback. hyperlink_activation(handler) receives a synchronous owned link value on Ctrl+click; plain click selects, readonly links can activate. No widget URI launch or source mutation occurs. Callbacks run on the GUI owner thread and may be replaced/cleared; argument references must not escape. Engine 0.24 and all static consumers must match.


## Simple list engine compatibility (0.7)

Writer 0.7 requires rebuilt engine 0.25 aggregates. Existing editor()/native typing
uses canonical list-aware Enter and Backspace; generated labels share the normal
page paint/PDF pipeline and are not source text or additional caret positions.
No list state or numbering algorithm is owned by the widget. Host buttons/menus
should issue canonical list commands and choose paragraph indentation.

## Ligature aggregate compatibility (0.8)

Writer 0.8 requires engine 0.26 aggregates. Ligature policy remains canonical engine
formatting and HarfBuzz geometry; the view owns no alternate font-feature state.
Rebuild static applications and installed consumers. Native caret/selection and
screen/PDF continue to consume the same retained source-to-glyph layout.

## Endnote ownership prerequisite (2026-12-09)

SDK 0.27 / writer 0.9 distinguish endnote ownership while reusing existing note
stories, anchor maps and atomic history. Typelior recovery v27 preserves the new
roles. Numbering, inline reference geometry, note navigation/editing UI and DOCX
mapping are still separate gates. The renderer and strict DOCX path continue to
report/reject unimplemented note content; no invisible note is called supported.
The preceding ligature preview remains an independently qualified delivery.

## Atomic note references (2026-12-09)

SDK 0.28 / writer 0.10 match the enlarged AnchoredObject inline-reference flag.
Headless TextEditor body/cell selection and deletion use one source-addressable
U+FFFC atom; ownership and Undo remain in Turjan. Typelior checkpoint v28 persists
managed note IDs explicitly. Plain copy/paste retains only a literal object scalar,
without cloning note bodies or reference metadata. No clipboard access is performed
by the engine tests.

This completes the source/edit prerequisite only. The paginated view still rejects
note documents until generated marker geometry, note flow and editing contexts are
implemented; DOCX strict admission remains unchanged. No native note UI or complete
Word support is claimed. See ADR 104, the shared ROADMAP and QUALITY evidence.

## Note numbering / appearance policy (2026-12-09)

SDK 0.29 / writer 0.11 match the enlarged DocumentState and installed notes.h API.
Canonical settings and derived source-order decimal/Roman labels remain in Turjan;
reference appearance uses ordinary spans, with new superscript defaults isolated
from prose typing/replacement. Current/complete page contexts are required for page
restarts. The host persists nondefault policy via conditional v29 and translates
new DOCX diagnostic groups. Actual note paint/pagination, native note contexts,
body-marker/separator mapping and rich clipboard remain explicit roadmap gates.
No runtime dependency or new widget is introduced. See ADR 105 and QUALITY.

## Owned note-story input (writer 0.12 / SDK 0.30)

The paged view uses canonical endnote glyph/story geometry from the shared layout.
Existing select/select_paragraph, editor, hit_at and context_menu APIs expose actual
note positions. Ctrl+A/Ctrl+Home/End and vertical motion stay local to the active
note. Body Ctrl+A keeps whole-body mixed table behavior. Drag/Shift-click cannot
manufacture a range between different notes or between body and note stories.

Independent views share immutable layout/history but retain their own live selection.
Deleting the owned reference closes its story and restores/collapses those ranges
through existing Undo maps. Native insertion/return-to-reference controls and actual
DOCX note parts remain future host workflows. Footnote rendering remains unsupported.

## Footnote geometry/input (writer 0.13 / SDK 0.31)

Footnote rendering now shares the same retained view/input APIs. The engine reserves
page-bottom/beneath-text footers and continues original note lines in source order.
Local selection, typing, Undo and replaceable context callbacks retain real note
positions in independent views. No new widget, input mode or host painter is needed.
Actual DOCX note parts, authored marker/separator fidelity and insertion/return UI
remain separate gates. See ADR 107 and host QUALITY for bounded table/page limits.

## DOCX note component (writer 0.14 / SDK 0.32)

Managed note parts now roundtrip through the existing headless DOCX API. Enlarged
AnchoredObject retains explicit NoteMarker appearance; rebuild matching static
consumers. Canonical note_navigation_target supplies outbound/return positions for
ordinary select/reveal; Typelior exposes localized context actions. Custom rules/
marks, note tables, linked character-style identity, rich clipboard and insertion
UI remain separate gates. See ADR 108 and host QUALITY for qualified scope.
