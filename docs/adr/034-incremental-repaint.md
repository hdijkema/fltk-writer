# ADR-034: Retain published pages and repaint changed ink

Status: accepted, implemented for the current body-text rendering profile.
Date: 2026-11-29.

## Problem

Typing invalidated current layout. Canvas replaced all page content with a pending
message; every 30 ms pending poll requested another full canvas paint. Publication
then cleared all RGB tiles and geometry requested another full redraw. Cursor
movement/blinking also redrew the complete canvas. This caused visible flashes
and unnecessary raster work even for one letter.

## Make or Reuse Open Source

Reuse FLTK's existing absolute-coordinate rectangular damage/clip propagation and
the existing bounded RGB tile cache. Reuse Cairo/FreeType outline extents rather
than approximating ink from nominal line height or adding another graphics system.
Turjan PageRenderer exposes a small thread-confined ink_bounds query sharing the
same exact faces/glyph placements as RGB/PDF. No dependency or file format changes.

## Decision

Keep the last complete LayoutResult for presentation while a newer revision is
pending or fails. Public layout/page/hit/navigation APIs still require current
snapshot identity; visible old text never authorizes an edit using old coordinates.
Transient selection/caret overlays are removed until current geometry is available.
The pending label is used only before the first result; errors remain visible.

On publication, compare rendered line inputs per page. Matching prefixes/suffixes
need no repaint. Combine measured old/new outline bounds for changed lines, adding
two logical pixels for antialias/rounding. Evict only intersecting cached tiles;
damage only the corresponding visible rectangle. Offscreen changes invalidate
their cached tiles without screen damage. New/deleted pages damage paper extents;
changed page dimensions reset geometry/cache. Zoom, scrolling, resize, theme or
external window exposure may still require a complete visible canvas paint.

Track old/new overlay rectangles separately. Blinking/navigation/selection damage
those rectangles, not paper caches. Unchanged scroll and idle refresh are no-ops.
Painting samples tiles only when they intersect FLTK's actual paint clip.

Selection presentation now fills logical selection boxes using the view's ordinary
FLTK selection_color and contrasting text. Reuse Cairo's positioned-glyph painter
with a temporary palette, instead of inverting pixels or duplicating text drawing.
Normal/selected tile variants share the same LRU bound. Theme changes evict only
selected variants. Typelior's CSS supplies light/dark accents; authored styles and
normal/PDF colors remain independent. Native pixel checks include a pale custom
accent that requires dark selected text.

## Verification and remaining work

Typelior owns native repaint regression tests: pending exposure retains identical
pixels, typing uses a small real paint clip and retains tiles, offscreen/idle edits
do not repaint, cursor blinks locally, and partial paint equals forced full paint
after wrap/delete/history/format/page changes. Renderer tests check raster ink
against measured outlines, including deliberately raised glyphs outside line boxes.
Existing independent screen/PDF verification remains in place.

This is incremental rendering. LayoutSession still computes a complete background
layout for each uncancelled revision. Incremental shaping/pagination and measured
long-document responsiveness remain roadmap phase 5. Future painted decorations,
objects/colors must join ink comparison/bounds before enabling their rendering.
