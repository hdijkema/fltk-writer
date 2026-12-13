# Native paginated editor API

Fl_Paged_Writer_View is an optional reusable FLTK group. The parent owns the widget;
it retains a shared LayoutSession/Document. Each view owns its TextEditor selection,
zoom, scroll, appearance and tile cache. All operations belong to the GUI/Document
thread. Editing defaults enabled; editable(false) prevents mutation while retaining
navigation/copy. Basic editing is described in EDITING.md, with explicit platform
qualification gaps.

At zoom 1.0 one inch is 96 logical pixels; monitor scale changes raster sampling
only. page_rectangle returns absolute logical coordinates and hit_at inverts that
transform to canonical geometry. Gaps/outside/stale geometry return no Hit. layout
never presents a previous snapshot as current. Native scrollbar positions are
clamped; zoom .25..4 rejects invalid values unchanged.

Selection endpoints are current body grapheme boundaries. Mouse movement and host
select/insert/clipboard commands share the same tracked editor. editor exposes
headless commands directly; advanced callers arrange immediate reveal/notifications.
Normal clipboard is 1, isolated in-process tests use 0. Host-translated pending_label
is copied. Errors remain observable and displayed. No platform input callback writes
on a background thread. Typelior may open multiple windows sharing this session.

refresh polls immutable results with a scoped GUI timer. Stale hit geometry is
unavailable immediately; presentation retains the preceding pages/tiles while
pending, but selection/reveal require current layout. Changed glyph ink invalidates
only intersecting tiles and visible rectangles; caret/selection overlays have their
own damage. Idle polling and unchanged scrolling do not redraw. dark_workspace
affects surrounding chrome, never authored paper/font/page inputs. cached_bytes
counts owned RGB tiles, excluding native/font caches and temporary new rasters.
Inherited selection_color supplies the background; FLTK contrast resolves selected
text (white on the supplied blue themes, dark on a pale custom accent). Themes can
set ordinary FLTK selection colors without a new writer-specific styling API.
Selected palette variants share the same RGB cache bound as ordinary paper.
See VIEWPORT.md and EDITING.md for ownership, support and performance limits.

## Editable-table host commands

insert_table(rows, columns) and remove_table() delegate to the canonical TextEditor,
require an editable view and propagate invalid-context errors. They update local
selection/reveal and notify the ordinary host callback. UI dimensions/dialog policy
belong to Typelior. No table model or storage is owned by the widget.

## Row/column command wrappers

insert_table_row(after)/insert_table_column(after) enforce editable(), delegate to
the headless editor, clear preferred horizontal navigation and use the ordinary
moved/reveal/callback path. They do not maintain another table or style model.
Native tests qualify cross-window undo and rejection by a read-only view. Repaint
compares partial/full output after row insertion and column-width recomputation,
then undo; canonical grid damage remains the only paint authority.

## Nested insertion

insert_table accepts a collapsed body/cell caret and delegates nested authoring to
the engine, preserving editable()/reveal/callback behavior. Native hit testing uses
the deepest canonical cell; no separate nested grid is owned by the widget.

Licensing: the owner-approved project grant is now LGPL-2.0-only WITH FLTK-exception.
Only the attribution header changes; behavior and API contracts remain unchanged.
See docs/LICENSING.md for third-party boundaries.

## Row/column deletion (0.1.1)

Fl_Paged_Writer_View::remove_table_row/column delegate to the current-cell engine
commands, reject read-only before editing, reset goal-x and invoke the existing
moved path for caret reveal/overlay/host notification. No table content or geometry
is duplicated in the widget. Owner-thread only; one shared atomic engine history
entry supplies Undo across views. Last-band deletion removes that table and reveals
the parent story. Typelior's native smoke covers callbacks, cell boxes and rejection.

## Preferred table widths (2026-12-04)

set_table_column_widths(table,widths) exposes the canonical physical command to
hosts (numeric dialogs, scripts and reset). Read-only rejects, text selection stays
registered and no implicit scroll follows. Internal separator dragging is native
canvas behavior, with guide-only feedback, release-only commit and cancellation.
See ../../../../turjan-docengine/docs/TABLE-WIDTHS.md for ownership/model constraints.

## Structural tables, 0.1.3 (2026-12-04)

Public select_table/select_cells/table_selection/clear_table_selection expose per-view canonical-editor selection without authoring revisions. TableContext owns an immutable snapshot/value IDs and optional normalized range; coordinates are window-local logical pixels. table_context_menu installs/replaces a GUI-thread callback, empty to disable; hosts retain captures and own native commands/labels. See ../../docs/adr/067-structural-table-selection.md for full lifetime and interaction contracts.

## Spanning cell integration, 0.1.4

merge_cells/split_cell forward canonical operations after a readonly guard. Existing selection/context APIs now carry span-closed rectangles. Hosts still own menus, labels, property drafts and optional layout preflight.

## B.2 (2026-12-04)

New additive split_table()/join_table() commands expose engine topology with a readonly guard. Lower-table ID is a value; references do not outlive a snapshot.

## Vertical cell alignment (2026-12-04)

align_cells_vertically(CellVerticalAlignment) is a reusable view command for selected root cells or the caret cell. It rejects read-only views before mutation; the host retains ribbon/menu/property policy.

## Row heights (2026-12-04)

set_row_height(TableRowHeight) forwards a selected logical row/caret-cell scope in one history step. Read-only views reject. Host controls retain policy and unit conversion.

## Table sections 1.2/1.3: sizing and cell geometry

Reusable distribute_rows and auto_fit_table commands guard readonly, require current geometry, preflight privately and publish one history edit. They use canonical heights, fonts and parent extents.

## Explicit selection navigation contract (0.1.16)

select(range) still requires current geometry and changes only the view's
selection/reveal metadata. It now explicitly clears any preceding physical
arrow-navigation goal, so the next across-line movement begins at the placed
caret. Other views, authored snapshots and history remain unchanged.

## Select All scope (0.3)

The widget Select All command means the whole main document, including nested
tables and intervening paragraphs. The editor's legacy scoped select_all remains
available explicitly to embedding callers. Mixed block selection metadata is
queried through editor().block_selection(); ordinary selection() retains the
pointer endpoints. All operations stay on the owner thread.

## Screen-only formatting marks (0.4)

formatting_marks(bool) changes a GUI-thread, per-view display flag; its getter is
noexcept and the default is false. The flag is independent across views sharing a
LayoutSession. A toggle requests one canvas repaint without clearing tile rasters
or changing document/history, selection, zoom, scroll or shared layout identity.
Ordinary engine rendering/PDF/DOCX never receives this flag. Host applications
choose controls, translation, persistence and whether their windows synchronize.
Supported marks are paragraph ends, consumed LF, spaces, nonbreaking spaces, tabs
and terminal cell-paragraph ends. This is diagnostic display, not paragraph-mark
character formatting, hidden-text display, section-break banners or annotations.

## Content context and activation hooks (0.6) (2026-12-09)

context_menu provides snapshot-owned source, canonical hit and window-local coordinates before table fallback. Return true to handle, false to continue; an empty handler disables the generic hook. hyperlink_activation receives a synchronous owned link value on Ctrl+left click, including readonly views. Plain click selects text; no callback means ordinary input. The host owns menus, URL policy and any launch. Callbacks are replaceable and arguments must not be retained by reference.

## Managed endnote profile (2026-12-10)

Selection accepts current body/cell/note editing boundaries. Owned note contexts share existing input/view APIs; source ranges still stay in one story. No new widget, buffer or persisted counter exists.


The view now consumes immediate bounded local publications as well as worker
results. Tile extent is a private rendering choice, not a public API guarantee.
Damage clips bound sampling/traversal; monitor density and canonical positions
remain authoritative. See the implementation design and ADR 117 for qualification.

## Table toolbar request
`table_toolbar(callback)` is optional, replaceable host policy. After a corner click releases below the drag threshold, it receives an immutable TableContext with established whole-table selection and window-local logical coordinates. A right-click invokes it immediately before the existing context-menu callback. Deliberate drag/cancellation never opens it. The writer owns gestures/engine commands; embedding apps own modeless toolbar contents and dismissal. An empty hook preserves selection without host UI.
