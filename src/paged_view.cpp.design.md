# Native page editing, transforms and raster cache

Data creates Canvas and two scrollbars as FLTK-owned children, and owns a shared
session, TextEditor, renderer and LRU tile cache. The destructor removes its GUI
timeout before Data and child lifetime ends. resize positions children explicitly.
LayoutSession performs background full layout; all widget/input/paint operations
stay on the owner thread.

refresh polls the latest current result without scheduling a paint when nothing
changes. Pending work keeps the preceding LayoutResult, scroll extents and tiles
visible; the pending message is used only before the first result. Public current
geometry/hits remain unavailable. Errors overlay the retained page. replace_layout
compares exact paint inputs (same_ink), skips matching line prefixes/suffixes and
unions measured old/new glyph outlines via PageRenderer::ink_bounds. Two logical
pixels cover antialias/rounding. Only intersecting tiles are evicted and only the
visible dirty rectangle is damaged; offscreen changes request no paint. Added or
removed pages invalidate paper extents. Page dimensions/zoom reset caches; changed
scroll offsets require a full visible repaint. Same-position scrolling is a no-op.

TextEditor normalizes transformed grapheme endpoints only when needed, preserving
tracked identity for exact undo. caret_hint disambiguates clicked bidi/wrap stops.
update_overlays tracks old/new caret/selection rectangles separately and damages
only their union; blinking and selection do not discard paper tiles. Stale overlays
are removed while layout is pending. Caret reveal no longer repaints when scrolling
is unnecessary. All damage coordinates are absolute FLTK logical pixels, clipped
to Canvas before propagation to the window.

Selection fills the logical boxes with a themed background and contrasting glyphs,
rather than rectangle outlines. update_palette resolves the view's inherited FLTK
selection_color plus fl_contrast(FL_WHITE, background), including indexed RGB changes.
Changed colors evict only selected tile variants and damage current selections.
draw_tiles uses identical canonical positions with the renderer's temporary palette,
clipped to selection rectangles. Selected and ordinary tile variants share one
16 MiB LRU/cache accounting; changed glyph ink invalidates both. Theme colors do
not enter Document, history, canonical layout, PDF or the normal paper raster.

The shared forward/inverse transform uses zoom*96/1440 twips-to-logical-pixels,
fixed page gaps and borders. Paper origins round within half a logical pixel.
Only visible pages and 256-logical-pixel tiles are sampled at monitor density.
Tiles outside FLTK's paint clip are skipped even when visible in the viewport.
An LRU caps owned RGB data at 16 MiB, excluding temporary/native/font resources.
Cairo uses the retained exact glyph/font geometry; selection/caret overlays do not
enter the canonical bitmap/PDF document output. Raster sampling is still on GUI.

Canvas routes FLTK compose before shortcuts to preserve AltGr text and passes UTF-8
replacement byte counts to TextEditor. Focus/navigation reset composition and IME
spot; drawing supplies fl_set_spot. Plain clipboard delivery, hard/soft breaks,
grapheme deletion, basic movement and history use canonical commands. Mouse drag
uses current hits; page gaps retain its last valid endpoint. Read-only blocks
mutation. UI exceptions become observable diagnostics rather than escaping callbacks.

Up/Down retain a preferred physical x; logical horizontal motion remains available
during pending layout. Vertical/line navigation currently has no effect while
current geometry is unavailable; deferred navigation is still open. Real OS IME
candidate/cancellation, external clipboard, full visual-bidi/word movement and
other platforms remain unqualified. Native/headless Typelior scenarios test the
implemented paths and screen/PDF geometry independently.

Ctrl+Left/Right now routes to TextEditor::move_word, with Shift extending the
tracked selection. Ordinary arrows retain grapheme movement. These logical commands
require no current page geometry and work during pending layout; moved resets the
preferred vertical x/click hint, reveals when current geometry arrives and damages
only overlays. Word classification/profile limits belong to the core contract;
this is not physical visual-bidi or dictionary navigation.

Ctrl+Backspace/Delete routes to TextEditor::erase_word(-1/+1); plain keys retain
whole-grapheme deletion. The adapter resets FLTK composition and preferred vertical
x, then uses moved for local overlay damage and later caret reveal. Read-only
views consume deletion keys without mutating/bubbling them to an outer shortcut.
The command requires no current layout and follows the core's conservative
paragraph deletion policy, which differs from navigation over empty paragraphs.

Typelior's native repaint scenario also compares partial paint to a forced complete
paint after wrapping, deletion/history, glyph/page-size changes and selection. It
checks real window clips, retained pending pixels, offscreen/idle no-ops and local
cursor blinking. Layout itself remains a complete background calculation; this
change does not claim incremental pagination or representative document latency.

## Cell input and table damage

Tab/Shift+Tab in cells calls move_cell; in body text Tab remains authored text.
Vertical motion compares physical line y across pages, retaining preferred x and
excluding cell columns that do not contain it. Ctrl+Home/End locate body paragraphs.
Shift movement/drag refuses cross-story extension, preserving the current selection.
Logical cell edits continue while background layout is pending; geometry commands
still require current output. insert_table/remove_table wrap core commands with the
existing moved/reveal/callback path and read-only guard.

Data::invalidate maps canonical ink rectangles through zoom/scroll with the existing
two-logical-pixel guard. Publication compares LayoutCell values as well as glyph
inputs and invalidates changed old/new grid rectangles including half border width.
Unchanged grid tiles are retained. Native tests compare partial versus forced full
paint after table insertion, row growth, selection, removal and undo. This remains
incremental repaint over full coalesced background layout.

## Row/column command wrappers

insert_table_row(after)/insert_table_column(after) enforce editable(), delegate to
the headless editor, clear preferred horizontal navigation and use the ordinary
moved/reveal/callback path. They do not maintain another table or style model.
Native tests qualify cross-window undo and rejection by a read-only view. Repaint
compares partial/full output after row insertion and column-width recomputation,
then undo; canonical grid damage remains the only paint authority.

## Character formatting integration

The view already paints retained per-run faces/sizes; same_ink compares each shaped
run's size, face and glyph positions, so mixed formatting participates in partial
damage/tile invalidation. It never substitutes paragraph-default font for a run.
Native Ctrl+Z/Ctrl+Y additionally clear this editor's pending typing attributes,
matching application menu behavior. Selection/input still use canonical TextEditor.
The actual native tests now cover independent-window pending size, styled key input,
undo clearing and exact partial/full repaint with mixed sizes and themed selection.

## Authored appearance and selected ink

Selected-tile RasterPalette overrides authored ink and suppresses document highlights
under contrasted selection. Normal tiles keep explicit RGB/highlight. Renderer ink
bounds include fills/decorations/script shifts, so incremental damage clears old
appearance. This rendering change adds no custom context-menu/marker host hooks.

## Appearance invalidation and fractional DPI

same_ink now compares line top/height, run baseline shifts and authored underline/
strike/color/highlight as well as glyph/font inputs. A paint-only change must evict
affected tiles even when glyph metrics are identical. Transient damage includes a
two-logical-pixel fringe for fractional device rounding. Caret paints a bounded
filled rectangle rather than a native stroke whose endpoint could escape that clip.
This fixes an observed one-black-device-pixel remainder at 125% display scaling.

No full-widget refresh/cache flush is introduced. Native regression checks actual
red/yellow pixels after paint-only changes and their disappearance after clear,
as well as exact partial/full repaint, blink bounds and retained tiles.

The state-poll timer schedules its next add_timeout after refresh completes. There
is no catch-up polling when rendering or instrumentation exceeds 30 ms; caret blink
continues to use steady-clock elapsed time. Destruction removes this timer as before.

## Screen sampling (2026-12-02)

The Windows adapter reads the native font smoothing type/orientation and chooses renderer LCD RGB/BGR only when ClearType is enabled; other screen paths use grayscale_hinted. Canvas::draw compares the choice and evicts cached tiles only on change. Physical-DPI tile drawing stays unchanged. same_ink now compares complete CharacterStyle so new underline color/effects cannot leave stale pixels after a paint-only edit.

## Paragraph/architecture increment (2026-12-02)

same_ink also compares clip_to_line. Exact-at-natural-height can otherwise retain identical glyph positions while changing painted shadow/overhang pixels. Native repaint tests prove invalidation and exact Undo.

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

ColumnDrag retains the exact starting LayoutResult, table/index/page, materialized
resolved twip widths, structural min/max delta and guide extent. separator_at uses
current cell boxes, logical hit tolerance and innermost matching edge. Mouse move
sets a horizontal resize cursor. Drag damages only old/new guide strips; release
uses revision-checked Document::edit once. Escape/unfocus/read-only/scroll/zoom/
widget resize/new document cancels. No shared intermediate edits or text-selection
changes occur. A newer revision cannot be overwritten by a stale mouse gesture.

Hover maps directly to one current visible page and scans its cell edges without
materializing widths or walking descendants. Only mouse-down prepares resolved
widths and structural constraints. This bounds hover work by visible-page cells;
large-table latency/memory is still a separate measurement target.

Adopting replacement geometry cancels an active column drag even when the
Document snapshot is unchanged (for example after font-resource replacement).
Unrelated text/layout updates do not reset the mouse cursor without an active drag.

## Structural tables, 0.1.3 (2026-12-04)

Data retains only cell-drag kind/transient gesture and the host context callback; canonical rectangles remain in TextEditor. Current-page LayoutCell boxes authorize precise innermost cell/gutter hits. Ctrl/Shift/cross-cell drag build rectangles; left/top/corner gutters expand row/column/table. Escape clears mode. Cell overlays reuse themed contrasted selection tiles and damage strips, suppressing the ordinary caret. Right-click and Menu/Shift-F10 preserve an existing range within it, otherwise position the caret, then invoke a copied callback. Empty hooks disable table menus; no app-specific labels or database code enter this component.

## Spanning cell integration, 0.1.4

Separator hits use the trailing logical column of a spanning owner. Mouse-down materializes actual unit widths through the shared engine resolver, preserving total twips via cumulative rounding. Ctrl/Shift selection resolves its initial owner through table_cell_at. Merge/split forward to TextEditor, reuse overlay/notification paths and preserve readonly/selection policy.

## B.2 (2026-12-04)

Forward split/join to TextEditor, clear goal_x and use moved/retained view refresh. Reject readonly before mutation; no local layout/topology copy. Host context hooks remain replaceable.

## Vertical cell alignment (2026-12-04)

Forward vertical alignment through TextEditor after the read-only guard, clear navigation goal and use existing moved/invalidation handling. Shared engine geometry supplies ink, hit/selection/caret/PDF; do not cache separate widget cell properties.

## Row heights (2026-12-04)

Forward row commands through TextEditor. Consume final visible_vertical_bounds for nested cell/context/gutter/separator hits, grid/text selection overlays, caret/IME placement, reveal and vertical navigation. Fully clipped content stays editable logically but paints no out-of-cell caret; changed line clips participate in incremental ink comparison. Reuse shared geometry instead of a widget-specific clipping model.

## Table sections 1.2/1.3: sizing and cell geometry

Generalize column gesture state to table resizing: real row boundaries and visible bottom-right corner use guide-only feedback, Escape/focus/stale cancellation, private preview and expected-revision release. Whole resizing preserves ratios/row rules, clips no data and becomes physical on an explicit width change. Row distribution uses the tallest selected measured row; content/window fitting uses canonical shaping or percent parent width. Existing gutter/context/caret behavior remains independent.


## Table appearance extension

Border-only layout changes invalidate affected cached tile rectangles, including stroke width. Row/corner sizing and content/window fitting preflight immutable copies before revision-checked edits.


## Sizing/appearance qualification

The corner handle is a retained transient PixelRectangle, recomputed with selection/current-layout/readonly/scroll changes. Both its old and new rectangle damage independently of text-selection overlays. Drawing no longer introduces an untracked out-of-cell frame. Native partial/full captures verify insertion, removal, history and paint-only changes.


## Cell text orientation (SDK 0.15 / writer 0.1.9)

Direct cell paragraph flows retain horizontal glyph/cluster shaping and a canonical
quarter-turn frame. Projection drives ink, hit/selection/caret, navigation and PDF;
nested tables keep independent direction. Host Cell properties uses private drafts
and conditional v17 complete ID records. See engine CELL-TEXT-DIRECTION.md for
exact/auto measurement, inheritance, clipping and current qualification limits.

## Repeated header increment (2026-12-05)

Retain a preferred caret page across hit invalidation and choose the nearest matching source occurrence. Repeated row/corner selectors are omitted; source properties remain shared.

See engine docs/TABLE-HEADERS.md and Typelior [table chapter](../../typelior/docs/ROADMAP.md#tables-table-editing-plan) for contracts, qualification and open flow limits.

Caret lookup returns immediately for the ordinary first occurrence or an exact
preferred page. Only a moved preferred occurrence needs the nearest-page fallback;
ordinary input does not acquire an unconditional scan of all document lines.

## Simple row continuations (2026-12-05)

Writer 0.1.12 requires SDK 0.18.0. Page pieces retain canonical paragraph/story/byte
identity and use the existing preferred-page caret mechanism. Row handles on
fragments and whole-table scaling on fragmented tables are suppressed to avoid
writing physical piece sizes into source rows. Intact resize edits preserve split
permission. See ADR 082 and engine TABLE-ROW-CONTINUATIONS.md; nested flow remains open.

## Connected span compatibility (writer 0.1.13)

SDK 0.18.3 supplies whole-row span pages. source_height marks flowed row geometry
whose physical height must not become an authored row size through row/corner
handles. Existing canonical source hit/edit and independent column resize remain
shared. No new widget, ABI or checkpoint is introduced. See ADR 085.

Nonfinal span pages fill available space through the last flexible row; final
pages grow only for terminal tails. First-group reservation remains minimal.
For column dragging on a continued spanning owner, the visible logical row under
the pointer resolves the full width. Using the off-page owner-start row would omit
neighboring columns and author an incorrect reduced extent. Native tests require
the full total width after each release, not merely nonempty preferences.

The logical-row containment includes the bottom edge accepted by separator hits.
This prevents falling back to an off-page owner row at the exact page-frame edge.

## Cell options increment (2026-12-07)

Writer 0.1.14 requires SDK 0.19.0 after its public model/layout extension. All
static consumers rebuild. same_ink compares derived PlacedRun.inline_scale as a
paint input, so fit-only changes invalidate retained tiles. Existing cell source,
selection/context APIs and FLTK widget/theme ownership remain unchanged.
See ADR 088 for native fit semantics and interoperability limits.

## Explicit placement and physical navigation goal (0.1.16)

select(range) clears goal_x, the view-local remembered physical coordinate for
across-line navigation. An API placement starts a new goal from that caret,
including after switching between quarter-turn directions. Retaining the previous
goal could select the end of a new rotated line despite placement at its start.
No authored state, geometry, paint cache or command/history model is added.
Typelior's installed two-window regression covers both rotations, reverse arrows,
Shift, zoom and source immutability. Incomplete synthetic event payloads were a
separate host-test cause; production compose/key handling is unchanged.

## Document and mixed-block selection (writer 0.3)

Public select_all and Ctrl+A call the engine's select_document, including from
inside a cell. Pointer/Shift selection may cross structural stories through the
engine's mixed scope; same-table rectangular cell dragging remains separate.
Overlays choose the BlockSelection geometry overload, retaining cached document
ink and theme contrast. Arrow collapse uses source order, not a stale physical goal.
No host-specific document traversal or copied text buffer is introduced.

## Physical tile pixels at fractional Windows DPI (0.3.1)

TileImage is a private Fl_RGB_Image subclass with the same borrowed RGB ownership:
Tile owns the bytes and destroys the image before its RasterImage. Its cache_size_
override retains data_w/data_h as physical dimensions. FLTK 1.4 GDI normally adds
an extra image pixel at fractional DPI to avoid gaps; stretching an already
rasterized document tile makes text blurry and clips strokes when the next tile
is drawn. Other application images and FLTK's global image policy are unchanged.

Windows GDI also truncates scaled window coordinates toward zero. A tile at a
negative window coordinate after scrolling can overlap the next positive tile by
one physical pixel. tile_phase records this signed placement residual for each
axis. The raster origin includes residual/device/scale, so every tile samples the
same page-to-physical-pixel transform even where native rectangles overlap. Phase
is part of the LRU key; scrolling can reuse matching variants without repainting
or rerunning layout. The existing 16 MiB RGB bound still applies. Default paper and
selected-ink images use the same path. There is no model, PDF, DOCX or history change.

The host's installed native repaint test reproduces a 13 pt cell baseline at a
256-pixel tile boundary beside an 11 pt cell. It compares retained text ink with
an untiled production raster across four scroll offsets. The original implementation
loses roughly 21% of ink in this fixture at 125% Windows scale. Whole-widget redraw
alone cannot detect this bug because it repeats the same image tiling. Other
platforms and a complete per-monitor DPI campaign remain unqualified.

## Formatting-mark screen overlay (writer 0.4)

Data::show_marks is local presentation state. draw_marks asks formatting_marks.h
for transient canonical-page geometry from each visible retained line/source pair.
After normal page/selected-ink tiles are painted, it projects marks through the
existing page/zoom/scroll transform, applies page/cell/line clipping and paints
neutral glyphs or arrow/dot strokes. Selection chooses contrasting marker ink.
Pilcrow/cell-end glyphs use FLTK's standard UI font; they do not load or change
engine font bindings. Stale retained pages use their own immutable document.

replace_layout compares both ordinary ink and marker geometry when enabled. The
existing changed-line prefix/suffix reconciliation includes old/new marker bounds
in local damage, so empty-paragraph/whitespace-only edits erase old marks even
when no glyph ink changed. Blink/selection and unchanged lines retain ordinary
clipping/cache behavior. The flag itself is not a cache key and does not invalidate
shared layout; only explicitly toggling the display requests a full canvas paint.

The installed public-API fixture checks actual marker pixels, view independence,
source/layout/cache/selection/scroll invariance, zooms, dark workspace, whitespace
Undo and partial-versus-full repaint. Normal raster output remains identical and
normal PDF contains no diagnostic symbols. Device/platform and broader control
character coverage remain explicit limits.

## Hyperlink input routing (2026-12-09)

Canonical hit geometry finds Paragraph hyperlink metadata for hand cursor and Ctrl-click activation. The widget never parses or launches a URI. Generic content context callbacks are copied before invocation and guarded for widget deletion before table fallback. Existing table selection/resize and keyboard-context coordinate projection stay intact; source/layout/export are unchanged by browsing.

## Independent note-story interaction (2026-12-10)

Note hits use canonical retained line/story positions and the normal TextEditor.
Ctrl+A and Ctrl+Home/End stay inside an active note; body Ctrl+A retains whole-body
mixed table behavior. Vertical navigation stays inside the same note, while body/
cell navigation excludes note lines. Shift-click across a note boundary starts a
new local selection; dragging across that boundary leaves the local range intact.
No host-specific note buffer, painter or persisted counter is introduced.


## Header/image integration

Header stories participate in story-local navigation/Select All and cross-story pointer-selection guards. Image geometry/pixel ownership participates in same_ink so tile reuse cannot hide a resized/replaced picture. Existing caret occurrence hints retain the selected physical page; repeating headers keep one source identity.


## Editable memo stories (qualified Windows profile)

Frame stories use isolated source selection/navigation like header/note stories. Retained mathematical rule geometry participates in same_ink invalidation alongside runs/images, preventing semantic formula edits from retaining stale overbars.


## Book page stories (Windows profile qualified)

Footer stories participate in local Home/End/vertical/Select All and cross-story pointer guards. Changes to frame rectangles invalidate only their old/new page-local bounds; no complete-document redraw is introduced. Rotated image ink bounds come from the engine.

## Equal-width text columns (SDK 0.37 / writer 0.19)

Multi-column body Up/Down follows retained reading order and translates the preferred x across column origins. Ordinary table/rotated/secondary-story physical navigation keeps its prior path. Source geometry and stable paragraph offsets remain engine-owned.


## Large-document increment (SDK 0.40)

Paint equality includes paragraph fill color/band so fill-only changes invalidate retained tiles. Measured ink bounds include the full band; input and cache placement still consume canonical line coordinates.

## Immediate typing increment (SDK 0.41)

Unchanged page payload identities skip deep paint comparison. Caret lookup first checks the known physical page. Owned document observers refresh directly on the owner thread so shared views receive a local publication without the 30-ms polling delay. Selection normalization repositions its existing live range without registering a new one during notification; the connection expires with the view. The initiating view also refreshes after its edit returns.


## Immediate input refinement (SDK 0.41)

Changed canonical ink marks physical subrectangles in retained RGB tiles instead of evicting whole tiles. On next paint, Cairo renders only the union of dirty strips at the identical page/device sampling phase; rows are copied into the existing allocation and the native image cache is invalidated. Both selection palettes follow the same path. Zoom/DPI/palette changes retain their full-cache rules; offscreen damage remains lazy.


Changed pages completely outside the canvas retire their retained tiles directly.
They do not measure old/new glyph outlines or schedule visible damage. Geometry
publication and scrollbar/caret updates remain current; a later scroll rasterizes
the changed page afresh. A two-logical-pixel border fringe protects exposure edges.


LineBox run, caret and cluster vectors also use immutable shared values with
mutable detachment. Replacing one page line therefore shares the other lines'
shaped glyph payloads instead of deep-copying them. This is derived layout state;
canonical UTF-8, source offsets and serialized formats are unchanged. Static
consumers must rebuild for the SDK 0.41 ABI. Existing vector borrow rules apply.

## Fractional-DPI LCD repair qualification (2026-12-13)

Dirty repair retains the original tile's horizontal raster origin by restoring
full-width horizontal strips. Moving the horizontal origin for a narrow patch can
change LCD fringe pixels at fractional display scales even though geometry is
unchanged. With diagnostic formatting marks visible, a tiny mark-only invalidation
may intersect just a neighbor glyph's fringe; restore the entire touched tile in
that mode. Other tiles, the retained RGB allocation, sampling phase, selection
palette and local screen damage are preserved. Normal typing still uses strips.

Installed native repaint and formatting-mark Undo compare every physical pixel
with freshly rasterized output at the active display scale. This correction was
qualified at 125 percent; existing 75/100/150 percent logical-zoom, selection,
rotated and shared-view controls remain required. No engine glyph/layout/PDF
coordinates or antialias policy changed.

## Table affordances and selection (2026-12-13)

Table handles are transient view overlays derived from the current physical page.
The innermost hovered frame shows a top-left whole-table selection handle and a
terminal bottom-right resize handle. Existing current-layout resizing remains the
authority; the top-left control selects, it does not move/reorder the table.

Inner row/column gutters and cell padding select source bands/cells without Ctrl.
Dragging in a gutter extends the corresponding closed source range, including
merged owners. The outer gutter is separate: a blue plus/guide inserts a canonical
row or column at that visible seam. A private checkpoint/preflight precedes one
expected-revision commit; only success enters the new owner. Read-only, pending
geometry, repeated/continued/hidden seams and the engine dimension limit cannot
author an insertion. Hover scans the current page; no text is measured on MOVE.

Hover damage covers only old/new handles and seam guides. Source publication,
zoom, scrolling and leaving the canvas remove stale controls. Nothing is stored
in Document, history, normal raster tiles, PDF or DOCX. Installed native table
controls qualify source scopes, drag, insertion/Undo, nested/RTL ownership and
logical zoom; full platform/physical-input qualification remains separate.

Text bounds and rounded first-caret positions take precedence over the narrow
inside-cell selection gutter, including rotated/indented lines. Source publication
cancels obsolete raw pointer-drag anchors while tracked selections still transform
through the engine. Right-clicking a corner/band gutter routes its structural
scope through the existing replaceable table-context callback. Fragmented table
ends do not advertise a resize action the existing resize path cannot perform.

## Corner click/move and lower-corner cell selection
A corner press selects first and records an immutable gesture picture. Motion under four logical pixels is still a click; release requests the host toolbar. Deliberate motion shows only an outline and bounded margin coordinates. Release freezes resolved column widths, privately preflights a real `move_table` candidate and commits once at the expected revision. Escape, source replacement, owner focus loss and read-only state prevent stale publication. Current complete body tables are movable; nested/fragmented tables retain selection. Lower-left (RTL: lower-right) cell corner hit zones do not depend on authored padding; actual text/caret bounds still take precedence. Existing resize square/row/column separator gestures remain separate.
