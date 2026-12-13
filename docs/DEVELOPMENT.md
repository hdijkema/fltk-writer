# Reusable editor extraction (2026-12-13)

Current ownership: [ADR-121](adr/121-reusable-editor-and-environment.md). The complete
document UI/ribbon belongs here, while generic widgets remain in their libraries
and application environment services remain replaceable. Migration is incremental.
The first delivered component is formatting, version 0.24.1, with no GUI dependency:

```cmake
find_package(fltk-writer 0.24.1 CONFIG REQUIRED COMPONENTS formatting)
target_link_libraries(my_editor PRIVATE fltk-writer::formatting)
```

Include fltk_writer/formatting.h and use canonical Document/Snapshot inputs. For
example, `fltk_writer::ParagraphFormatPatch patch; patch.bold = true;` followed by
`fltk_writer::apply_format(document, range, patch);` creates one atomic command.
Use TextEditor for selected-run formatting; these helpers format whole paragraphs.
Hosts own documents and enforce read-only policy. No files/fonts/runtime are owned.

Configure tests/formatting-consumer independently with installed writer/engine and
utf8proc prefixes; pass -DCMAKE_DISABLE_FIND_PACKAGE_FLTK=ON to prove the headless
boundary. Source-build contracts use the same test. Existing chronological SDK and
feature notes below do not mean every editor dialog/ribbon has already migrated.

## Extraction verification (2026-12-13)

Writer source-build contracts 3/3 and a fresh installed headless formatting consumer
1/1 pass. Typelior rebuild plus its four formatting/style/model workflows and seven
native smoke/style-pane/font tests pass (15 selected checks total across hosts).
No engine behavior, persistence format or IO workflow changed. Detailed evidence:
[Typelior QUALITY](../../typelior/docs/QUALITY.md#first-reusable-editor-extraction-2026-12-13).

# Widget development and package boundary

fltk-writer owns native views and reusable editor policy/UI. [Turjan++](../../turjan-docengine/README.md)
owns the standalone engine; [Typelior](../../typelior/README.md) owns the app and
integration/reference tests. Source/data behavior remains at the current roadmap
profile; moving repositories does not complete open input/format qualifications.

## Source checkout mode

CMake >= 3.24, C++20 and FLTK >= 1.4.5 are required. The default engine checkout
is ../turjan-docengine (a sibling repository inside FLTK). Override FLTK_WRITER_ENGINE_SOURCE when
needed. Ordinary configuration performs no downloads.

```bat
cmake -S . -B build/widgets -G "Visual Studio 17 2022" -A x64 -DFLTK_WRITER_BUILD_PAGED_VIEW=ON -DFLTK_WRITER_NATIVE_TESTS=ON [SDK options]
cmake --build build/widgets --config Release
ctest --test-dir build/widgets -C Release --output-on-failure
```

Paged view requests the engine's renderer/layout/shaping. Explicit SDKs must be
available for utf8proc, HarfBuzz, FriBidi, UniBreak, FreeType and Cairo. CAIRO_ROOT
and FriBidi_ROOT identify their qualified SDKs; other packages use prefixes/DIRs.
Diagnostic view alone needs only engine core and FLTK. Core contracts now run from
turjan-docengine, not a copied widget-owned implementation.

## Independently installed engine

Set FLTK_WRITER_USE_INSTALLED_ENGINE=ON and turjan-docengine_DIR (or its prefix).
The standalone validated widget build is build/ui-split; its SDK is build/install-ui.
It builds against turjan-docengine/build/install-full without reading engine source.
Global imported dependency visibility also supports source-subdirectory consumers.

Installed users request find_package(fltk-writer CONFIG REQUIRED COMPONENTS view)
or COMPONENTS paged-view and link the corresponding fltk-writer:: target. The
config discovers the separate engine and only the GUI dependencies actually needed.
Supply both widget and engine prefixes plus their independent SDK dependencies.

Legacy engine headers remain thin forwards; legacy core/shaping/layout/renderer
targets are INTERFACE compatibility forwards that add the wrapper include directory
and link canonical turjan targets. There is no second core archive or state model.
Core-only compatibility remains headless. New non-GUI code requests turjan-docengine
directly. Existing binaries must be rebuilt: 0.1 does not promise a stable C++ ABI.

## Ownership and tests

[VIEWPORT.md](VIEWPORT.md) and [EDITING.md](EDITING.md) describe GUI-thread input,
current layout transforms, independent selections and scoped widget timers.
Background layout workers belong to the engine. Typelior owns SQLite recovery.
Page presentation retains the last result while work is pending, without exposing
stale geometry to interaction. Publication invalidates only changed outline bounds
and intersecting tiles; overlays use separate rectangular damage. The existing
FLTK clip limits actual drawing. See [ADR-034](adr/034-incremental-repaint.md) and
Typelior's native repaint test. Background layout is still complete, not incremental.
Selection colors use the standard widget selection_color property and FLTK contrast.
Both palette variants use Cairo glyph painting and share one bounded tile cache;
the app's CSS determines its theme accents, with no engine style mutation.
All tests use synthetic data/explicit paths; no normal user recovery, ZC4 database,
key, Word process or native system clipboard is used by mandatory tests.

The extraction matrix checks minimal/full engine packages, independent widgets,
legacy source consumers, Typelior source/installed builds and a byte-identical
pre-extraction checkpoint. Real OS IME/clipboard, other platforms, representative
performance and full format compatibility remain separately qualified work.
See [ADR-033](adr/033-independent-engine.md) and the shared roadmap.

## First table slice

The engine reuses canonical tables/cell stories, paragraph shaping and history;
the adapter adds host wrappers, cell navigation and grid-aware dirty regions.
Typelior owns its ordinary FLTK dimensions dialog, menu, synthetic model/native/
recovery/PDF qualification and optional app capture. No new library or stored
schema is introduced. Rebuild installed SDK consumers after LayoutCell/LineBox
structure changes. [Decision and limits](adr/035-editable-tables.md).

## Character format engine SDK 0.2

Installed engine discovery requires 0.2, including package-config dependencies.
Rebuild the widget SDK against the new Paragraph/TextEditor layouts. Native undo/
redo clears pending typing attributes; painting already uses canonical per-run
font/size/glyph inputs. [ADR-042](adr/042-selected-character-formatting.md) links the
core, host, layout and storage contract. No FLTK dependency moves into core.

Managed document styles live in Turjan SDK 0.3, independently of native widgets.
Typelior owns the native draft manager and model/layout/recovery feature tests;
this package requires the matching engine ABI and supplies the same editor input.
[ADR-043](adr/043-managed-paragraph-styles.md) records ownership and exact scope.

## Explicit font resources

Consumers now require Turjan SDK 0.3.1 and rebuild statically. Typelior discovers
system fonts and calls LayoutSession.set_fonts; writer still receives canonical
snapshots/resources and owns no OS font picker, resource catalog or database policy.
Variable coordinates stay attached to exact engine FontFace inputs. See
[ADR-045](adr/045-system-fonts-and-style-preview.md).

SDK 0.3.2 additionally supports explicit missing-face FontSynthesis inputs. Rebuild
the static adapter and consumers; OS selection/real-face preference stays in the
host and actual ink/metrics stay in Turjan. Writer needs no synthetic paint path.

## Two-host integration guard

New UI work must remain usable from Typelior and Anathrion. Implement/check the
[host-extension contract](HOST-EXTENSIONS.md) before advertising custom paint/hit/
menu providers. Current work records that requirement, not a public hook API.
The independent font chooser's source/installed tests belong to its own repository;
Typelior owns exact-font preview/document invariants. No writer binary change.

## Character appearance and local paint, SDK 0.4

The paginated adapter consumes the rebuilt 0.4 style/layout/palette structures.
Paint-only properties and shifted runs participate in same_ink; bounds come from
the canonical renderer. Selection overrides authored paint. Bounded caret fills/
damage fringe handle fractional DPI without flushing full page rasters. Typelior
owns actual pixel/cache/clear tests. See
[ADR-051](adr/051-character-appearance-font-group.md). Host menu/marker hooks remain open.

## Native screen sampling (2026-12-02)

The paged adapter requires Turjan 0.5.1 and chooses LCD RGB/BGR from Windows
ClearType preferences for opaque physical-DPI tiles. Preference changes invalidate
tiles, not layout/history. Other screen paths use hinted gray. Export uses portable unhinted gray. same_ink compares complete character
paint state, including new effects and underline color. PDF/export remains portable.
See [ADR-056](adr/056-screen-font-sampling.md).

## Table band commands, 0.1.1

Fl_Paged_Writer_View::remove_table_row/column act on the current cell, reject
read-only before mutation, reset horizontal navigation goal and use the standard
caret reveal/notification path. Turjan SDK 0.8.1 owns nested deletion, selection
mapping and exact atomic Undo; the host supplies menus/persistence. Removing the
last band removes that table only. Existing equal-column layout remains unchanged.
See [ADR-065](adr/065-table-band-deletion-and-ribbon-previews.md).

## Preferred column resize, 0.1.2

The native canvas offers internal separator dragging with a resize cursor, a
non-authoring dashed guide and one revision-checked release commit. Escape,
read-only, lost focus, viewport changes or a newer document cancel. Hosts can use
set_table_column_widths(table,widths), including empty automatic reset, without
changing selection or implicitly scrolling. Static clients rebuild for SDK 0.9.
See [decision and limits](adr/066-preferred-table-columns.md).

## Structural table interaction, 0.1.3

The paged view exposes tracked cell/row/column/table selections, themed overlays,
gutter gestures and a replaceable GUI-thread table-context callback. Turjan 0.10
owns clear/format/history and aligned/indented geometry; hosts own menus/dialogs.
Rebuild static consumers. See [contracts, workflow and remaining scope](adr/067-structural-table-selection.md).

## Merge/split and spanning geometry, 0.1.4

Reuse canonical SDK 0.11 coverage/edits/history and shared cell geometry. The view
adds readonly-checked merge/split forwarding and span-aware separator widths; the
host supplies native commands/drafts. Rebuild static consumers. See
[ownership, compatibility and qualification limits](adr/069-cell-spans-merge-and-split.md).

## B.2 table split/join (0.1.5)

Paged views forward `split_table()` (returns lower ID) and `join_table()` to the
canonical TextEditor after readonly checking, reset horizontal navigation goals
and invalidate through the existing moved path. Engine 0.11.1 supplies queries,
owner movement and history. No widget-specific topology or host menu policy is
introduced. Current row selection/caret determines the split; host controls can
use table_split_allowed/table_join_candidate for consistent enabled state.
See [ADR 070](adr/070-table-split-and-join.md).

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


## Table sizing and appearance (2026-12-04)

Writer 0.1.8 uses SDK 0.14 logical row geometry for row/corner guides and exact-font preflight. Existing PagedView owns transient gesture state; Turjan owns all authored widths/heights/margins/appearance. Typelior owns property dialogs and persistence. No widget-specific style data enters the document.


## Cell text orientation (2026-12-05)

Writer 0.1.9 consumes SDK 0.15 quarter-turn geometry for caret/selection/hit/reveal/context/IME and physical arrow navigation. goal_x retains the preferred physical cross-line coordinate: x for ordinary lines, y for rotated columns. Host dialogs/persistence remain in Typelior; no app-specific widget or CSS was added.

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

## Simple row continuations

See ADR 082 and engine docs/TABLE-ROW-CONTINUATIONS.md. Writer 0.1.12 uses SDK
0.18.0 continuation geometry for existing hit/edit/selection and suppresses unsafe
fragment row/corner scaling. This is a bounded profile, not full table pagination.

## Cell paragraph links

SDK 0.18.1 extends direct cell continuation to keep-with-next chains without an
ABI change. Writer 0.1.12 needs no new input/render path; rebuilt static SDK
libraries provide the behavior. See ADR 083 and engine TABLE-ROW-CONTINUATIONS.md.
Native linked-row edit/Undo cases live in Typelior tests/viewport/row_fragments.cpp.

Nested row-band continuation: see [ADR 084](adr/084-nested-row-band-continuations.md). SDK 0.18.2 reuses writer 0.1.12 geometry/input paths; rebuild static consumers.

## Connected span compatibility (writer 0.1.13)

SDK 0.18.3 supplies whole-row span pages. source_height marks flowed row geometry
whose physical height must not become an authored row size through row/corner
handles. Existing canonical source hit/edit and independent column resize remain
shared. No new widget, ABI or checkpoint is introduced. See ADR 085.

Per-fragment vertical cell alignment: see [ADR 086](adr/086-fragment-cell-vertical-alignment.md). SDK 0.18.4 reuses writer 0.1.13 geometry/input paths.

## Recursive nested rows (2026-12-07)

- [x] Reuse SDK 0.19.2 row/span fragmentation for oversized opted-in nested rows.
- [x] Preserve canonical text/IDs, all-level native headers, logical heights and existing writer input API.
- [ ] Rotated/floating flow, general DOCX interoperability and full physical stress.

See [ADR 090](adr/090-recursive-nested-row-fragments.md) and the host table plan for qualified scope. Writer remains 0.1.14; checkpoint remains v21.

## Fractional-DPI document tile presentation

Writer 0.3.1 keeps rendered tile dimensions and origins in agreement with Windows
GDI's physical image placement. The correction belongs to paged_view.cpp, where
GUI scale, scroll and native images are known. Engine layout/render and file
formats remain unchanged. See the adjacent paged_view design and Typelior's
QUALITY record for the controlled regression and actual display qualification.

## Formatting-mark diagnosis, writer 0.4

The new view-local flag stays outside the canonical document/session and print
renderer. An installed consumer tests actual screen pixels and invariants, plus
whitespace-only/Undo damage against complete redraw. Mark geometry is derived
from retained carets/clusters, LF boundaries and owning stories, with no second
line-breaking algorithm. Source/installed host qualification is in Typelior QUALITY.

## Contextual spacing qualification (2026-12-09)

Writer 0.5.0 is a rebuild for engine 0.23 public paragraph aggregates. Source and exported dependency discovery consistently require 0.23.0. No new view API or widget-side spacing algorithm is introduced; contextual layout remains engine-owned.

## Reusable content hooks

The paged view resolves hyperlink hit/cursor/activation through retained canonical geometry. Generic content context precedes table callbacks, with copied callback and widget lifetime tracking. This supports a host such as Anathrion without importing Typelior menus or URI launch policy. Writer 0.6/engine 0.24 are rebuilt together.


## Single-level numbering adapter baseline

Writer 0.7 and engine 0.25 must be rebuilt together. Paragraph/DocumentState retain
counter semantics; PlacedRun identifies generated label ink. Existing renderer,
line invalidation, layout session and native TextEditor are reused. The adapter adds
no list-specific renderer or application menu dependency. See ADR 101 and Typelior's
single ROADMAP/QUALITY for qualified scope and remaining chapter-numbering gates.

## SDK 0.26 / writer 0.8

Rebuild against the enlarged CharacterStyle/Patch/State and RunProperties
aggregates. Optional ligatures are resolved/shaped by Turjan, never reimplemented
in the view. Typelior qualifies all masks, font fallback, native editing and
installed viewport regressions. ADR 102 records the reuse decision.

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

## Endnote input/profile (2026-12-10)

Writer 0.12 requires SDK 0.30. The paged view consumes ordinary retained endnote lines,
reuses existing raster tiles/caret/selection overlays and scopes navigation to the
active canonical note story. Real cell kinds alone select cell context clipping.
There is no new widget, note buffer or numbering owner. See ADR 106, the installed
two-window native probe and host QUALITY for actual qualification and remaining
DOCX/footnote/navigation-control gates.

## Footnote input/profile (2026-12-10)

Writer 0.13 requires SDK 0.31 for page-bottom/beneath-text footnote allocation and
ordered continuations. The same paged-view input/overlay code serves both note
kinds; no second widget, painter, buffer or numbering owner is added. The serial
installed two-window input fixture now runs both modes. Actual note-part DOCX
mapping, insertion/return controls and rich clipboard remain open. See ADR 107
and Typelior's single ROADMAP/QUALITY for qualified scope and remaining limits.


## Managed DOCX notes (2026-12-10, SDK 0.32)

Writer 0.14 requires SDK 0.32 for enlarged note-marker values. The same paged-view select/reveal/input consumes canonical note_navigation_target. DOCX remains headless engine work; Typelior owns navigation menus and v30 recovery. Custom rules/marks, full linked styles, rich clipboard and insertion UI remain open. See ADR 108 and host QUALITY.


Writer 0.15 / SDK 0.33 repeats independently owned default-header source and paints
owned inline image atoms using canonical LineBox geometry. Header keyboard and
pointer selection remain local to the header; body/cell/note navigation keeps its
existing scope. Image geometry/pixel ownership participates in tile invalidation.
No separate FLTK image/header widget or persistence authority is introduced. See
[ADR 109](adr/109-owned-headers-inline-images.md) and the paged_view design. Typelior
owns native two-window and actual host/ribbon integration qualification.


## First-page frames and typed source atoms (writer 0.16)

Owned text-box stories use the same local input/formatting/range model as notes and headers. Physical hit tests choose a containing frame before neighboring main text; keyboard navigation and Select All stay inside the frame. Generated formula rules participate in retained-ink invalidation. The host still owns menus, file paths and recovery. See [ADR 110](adr/110-editable-memo-stories-and-fields.md).


Writer 0.17 / SDK 0.35 add editable footer roles and retained frame appearance.
Engine page_stories owns final header/footer/frame geometry; the widget keeps
selection/navigation local and reuses bounded invalidation. See ADR 111.


## Structured report integration (writer 0.18 / SDK 0.36)

Rebuild installed consumers for section-local header/control/index model values and
final retained page labels. Existing source-story selection/navigation and generated
ink invalidation consume stabilized geometry; no parallel widget or field rendering
model is added. Typelior owns the local control value dialog/context command. See
ADR 112 for module boundaries, local binding normalization and qualification limits.

## Text-column input (writer 0.19 / SDK 0.37)

Body lines retain physical text-column identities from the engine. Multi-column
Up/Down follows retained reading order, carrying preferred x relative to the column
origin. Single-column/table/rotated/secondary-story navigation retains its physical
path. No canonical story split, alternate renderer or widget-specific reflow is
introduced. See ADR 113 for bounded layout/balancing and qualification limits.


Scientific documents reuse typed engine MathNode boxes and offline linked-image geometry. docx_fonts owns standard font-alternative metadata, the host FontCatalog owns actual OS choice, and conditional checkpoint v36 retains it. No widget-specific formula/XML logic is added. See writer ADR 114 and the consolidated ROADMAP/QUALITY for scope and measured acceptance.


Margin sidebars reuse engine frame_layout for physical origins and bounded anchor-page convergence, with docx_drawing_color normalizing package theme appearance. Typelior owns conditional recovery v37 and qualification; the widget consumes retained geometry. See ADR 115 and the consolidated ROADMAP/QUALITY.

SDK 0.40 / writer 0.22 adds publication indexes and private worker paragraph measurement reuse. Typelior owns conditional v38 resource-sharing/paragraph recovery, independent phase/native timing harnesses and the private Word reference campaign. Widget paint equality includes canonical solid paragraph bands. Complete page flow remains; see ADR 116 and the shared ROADMAP/QUALITY for measured scope.


## Immediate input integration (0.23 / SDK 0.41)

Rebuild all static consumers: DocumentState and LayoutPage registry containers
change ABI and LayoutResult gains private derived flow checkpoints. The engine's
SharedVector public header is installed with the package. Generic input/formatting
APIs and UTF-8/twip authority remain unchanged. See [ADR 117](adr/117-immediate-visible-typing.md).

The paged view refreshes from an owned committed-document observer on the UI
thread, retains unchanged page payloads, and repairs only changed physical tile
strips. Normal worker publication still uses the existing polling path. The host
qualifies both the isolated two-view widget and the actual application including
ribbon/status/style dock and isolated automatic recovery. No physical input or
compositor latency is implied by event-to-flush measurements.


## Paragraph reference blocks (SDK 0.41)

Canonical revisions now share ParagraphRegistry blocks of 256 immutable paragraph
references. Inline writes detach one block; structural insertion/erasure remains
linear. Const iteration/indexing preserves source order, identities and ownership.
The registry is random access, not contiguous. Foreign admission still isolates
pre-existing mutable aliases. The adjacent paragraph_registry.h design documents
these public borrow/failure contracts. Checkpoint v38 and DOCX fields are unchanged.

## Cell-split qualification: LCD tile repair (2026-12-13)

The host's structural-latency regression campaign also checks retained paint at
fractional display scale. Dirty normal tiles repair full-width horizontal strips
to preserve their horizontal Cairo sampling origin. Formatting-mark diagnostics
restore each touched tile completely because a shallow marker-only region may
overlap a neighbor glyph's fringe. See paged_view.cpp.design.md. Cache size, local
window damage, source/geometry and normal screen/PDF antialias policy are unchanged.

## Word-like table affordances (2026-12-13)

The paged canvas composes private table_handles geometry with existing source
selection and structural commands. Current page rows/cells determine handles and
seam indices; no hover operation shapes text or changes document state. Pointer
selection remains view-local; plus activation validates a private candidate and
publishes one revision-checked source edit. Typelior owns ribbon appearance and
menus, the engine owns shared edges/shading, and the widget owns input/overlays.
See table_handles.h.design.md and paged_view.cpp.design.md.

## Corner action ownership
Single corner release below the gesture threshold requests host modeless UI after structural selection. Deliberate drag previews and commits a real engine move only after full private preflight. Existing bottom-right resize remains separate. Typelior supplies reusable font/size/palette controls in fltk-utils ModelessPopup; Anathrion can replace or disable both toolbar and context hooks. Engine rejects unsupported floating layouts instead of substituting a text box. See ADR 119 and the consolidated roadmap.

## Word reference and scripting direction
[ADR 120](adr/120-word-oracle-corpora-and-lua-direction.md) distinguishes pinned
LibreOffice inputs from Word-authoritative behavior and failing compatibility
targets. Future Lua/Scheme bindings expose existing native objects outside writer;
DOCM/VBA preservation and migration remain in the single Typelior roadmap.


## Complete reusable editor boundary
The current native canvas is reusable; property dialogs, styles panels and some
selection-aware controllers still reside in Typelior. This is tracked as an
ownership correction, not the intended final embedding contract. See Typelior's
[13 December audit](../../typelior/docs/ARCHITECTURE.md#ownership-audit-2026-12-13)
and the single shared roadmap. An optional writer editor-UI target should reuse
the generic FLTK libraries without forcing ribbon/dock/application recovery onto
canvas-only consumers. No new UI API is delivered by this audit.
