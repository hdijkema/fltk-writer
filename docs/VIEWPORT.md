# Native paginated view

Step 3.2 adds three concrete pieces to the existing model/layout architecture:

```mermaid
flowchart LR
    D[Document edit / undo] --> S[Immutable snapshot]
    S --> W[Shared LayoutSession worker]
    W --> L[Canonical LayoutResult]
    L --> A[FLTK view A: zoom / scroll / selection]
    L --> B[FLTK view B: zoom / scroll / selection]
    L --> P[PageRenderer: bitmap / PDF]
    A --> P
    B --> P
```

The model/layout/renderer live in Turjan++; the paginated widget lives here. Typelior supplies fonts,
commands and integration tests. Diagnostic `Fl_Writer_View` stays available as a
separate lightweight target; its row metrics never drive document layout.

## Public use and ownership

```cpp
#include <fltk_writer/paged_view.h>
auto session = std::make_shared<fltk_writer::LayoutSession>(document, fonts);
auto* view = new fltk_writer::Fl_Paged_Writer_View(0, 0, 800, 700, session);
view->zoom(1.0);
```

Construct inside a current FLTK group, which owns the widget. The session shares
the document and the fixed font plan. Multiple widgets/windows share one session;
their selection, scroll positions, zoom and workspace appearance are independent.
Create/use/destroy the session and widgets on the document/GUI owner thread.

Document changes replace a single pending snapshot and cancel obsolete work.
The worker reads immutable data, performs no GUI calls and publishes only a result
whose snapshot is still current. Its final owner disconnects and joins it.
Cancellation is cooperative; a third-party shaping/analysis call is not preempted.
A widget polls via a scoped timer. The last complete page stays visible during
pending work or failure; old geometry is unavailable for hit testing as soon as
the document changes. The pending label appears only before the first result.
Errors retain authored content and are displayed over the retained page.

At zoom 1.0, one physical inch maps to 96 FLTK logical pixels. Paper positions
include the view's scroll offset; page gaps/borders have fixed logical dimensions.
`page_rectangle` returns absolute logical coordinates, and `hit_at` applies the
inverse transform to canonical twip carets. Paper origins round by at most half a
logical pixel for drawing. Zoom never calls the layout engine or changes breaks.
Monitor scale changes only raster density. Moving between monitor scales is
implemented; a multiple-monitor DPI campaign has not been performed.

Mouse press/drag creates a tracked text selection, displayed with a filled themed
background and contrasting text. The inherited selection_color property is the
styling entry point; FLTK contrast chooses legible white/dark glyphs. The host's
CSS/theme sets colors; dark_workspace alone controls the surrounding canvas.
Edits/undo transform it through the existing Document authority. On layout refresh,
endpoints snap to current grapheme boundaries if an edit joined combining marks.
Ctrl+wheel zooms; wheel and native scrollbars move; PageUp/Down scroll by a viewport.
Dragging through page gaps keeps the last valid endpoint. Step 4.1 supplies basic
typing/compose/clipboard and a blinking caret; real OS input qualification,
deferred vertical keys and drag autoscroll remain open. See [EDITING.md](EDITING.md).

## Rendering and memory

`PageRenderer` consumes canonical glyph IDs and exact retained font bytes with
Cairo/FreeType. Both RGB and PDF use these positions; neither backend reshapes or
repaginates. PDF includes font subsets and text mappings. The explicit filesystem
destination belongs to the host; a failed write can leave a partial file. There is
no save/recovery policy hidden in the component.

Only intersecting pages and 256-logical-pixel tiles are drawn. Each view's LRU cache
holds at most 16 MiB of owned RGB data, with device-density samples. This bound
excludes a temporary new raster, Cairo/FreeType resources and native image caches;
it is not a process-memory guarantee. Rendering visible tiles happens on the GUI
thread. Background full layout is implemented; incremental layout, asynchronous
raster scheduling and representative long-document measurements remain later work.

Publication compares old/new glyph paint inputs, skipping matching line prefixes
and suffixes. The renderer measures actual outlines including overhangs; their
union plus two logical pixels determines dirty tiles and visible screen damage.
Unchanged tiles/pages are reused. Offscreen edits evict affected tiles without
screen repaint; unchanged polls/scroll positions do nothing. Caret/selection use
separate old/new overlay damage. Drawing skips tiles outside FLTK's actual clip.
Page-size changes, zoom, scrolling, resize/theme changes and window exposure can
still repaint the complete visible canvas. See [ADR-034](adr/034-incremental-repaint.md).
Incremental repaint does not imply incremental shaping or pagination.
Selected glyph tiles use a temporary renderer palette and share the same LRU limit.
Changing selection colors evicts selected variants only; canonical/PDF colors do
not change. Native tests inspect actual light/dark/pale-selection pixels and compare
partial versus complete paints, including selection clearing.

## Build and package boundary

Enable `FLTK_WRITER_BUILD_PAGED_VIEW=ON`; this enables renderer, layout and shaping.
Supply independently built FLTK, utf8proc, HarfBuzz, FriBidi, UniBreak, FreeType and
Cairo SDKs. `CAIRO_ROOT` names the qualified static Cairo SDK; `FriBidi_ROOT` names
its SDK. Other packages use `CMAKE_PREFIX_PATH` or their package DIR variables.
No normal build downloads libraries or fonts.

Installed consumers request `COMPONENTS paged-view` and link
`fltk-writer::paged-view`. New headless code requests Turjan's renderer directly;
the old `fltk-writer::renderer` target remains a compatibility forward. Core-only requests do not discover
or link the rendering stack. See [ADR-030](adr/030-native-page-viewport.md).
The API remains experimental 0.1; the cancellation parameter changes the layout
symbol, so rebuild/reinstall consumers together rather than mix older libraries.

The declared [basic-flow-v1 limits](LAYOUT.md) continue to apply. Native pages do
not imply rich-object layout, DOCX import/export, complete editing or Word parity.
Verification belongs to [Typelior's viewport suite](../../typelior/tests/viewport/README.md)
and its existing independent four-page output test.

## Initial table presentation

Canonical LayoutPage::cells supplies equal-column rectangles and line story IDs.
The renderer handles glyph clipping/grid paint identically for raster/PDF. The
view compares old/new cell boxes and damages their changed border rectangles as
well as glyph ink, preserving unrelated tiles. Vertical movement follows physical
y and preferred x across pages, excluding other columns; cross-story Shift/drag
selection is refused. See [ADR-035](adr/035-editable-tables.md) and the engine's
[explicit profile](../../../turjan-docengine/docs/LAYOUT.md).
