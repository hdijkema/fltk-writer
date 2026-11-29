# ADR-035: Reuse canonical cell stories for the first editable tables

Status: accepted, implemented for the bounded profile below.
Date: 2026-11-29.

## Problem

The model already owns tables and cell stories, but editing and layout only handle
body paragraphs. A usable table must retain those identities, shared history and
recovery while using the same typography and screen/PDF positions as body text.

## Make or Reuse Open Source

Reuse the existing LGPL Turjan Table/story topology, transactional primitives,
LiveRange/history maps and paragraph shaping. Extend its layout with row measurement
instead of introducing another document engine or a widget-owned table buffer.
Reuse Cairo clipping and path strokes for grid painting and ordinary FLTK inputs
for Typelior's dimensions dialog. No new dependency, fork or external service is
needed. Existing libraries already cover this bounded slice; a new table framework
would duplicate ownership and complicate clipboard/history integration.

## Decision

TextEditor resolves one body or cell story for ordinary commands. Cross-cell ranges
and intervening table blocks reject. Body insertion splits a paragraph and inserts
the table before the suffix in one transaction; a private range reposition enters
the first cell without discarding original undo metadata. Cell append mutation
maps retain a parent boundary for selections registered after table insertion.
Table removal reuses the canonical ownership closure and exact range restoration.

Layout shares paragraph_lines between body and cells. Columns divide content width
equally, padding is 108 twips and grid width 10 twips. Row height is the maximum
cell stack. Rows paginate intact; oversized rows, nested layout and cell explicit
page breaks reject. LayoutPage owns cell rectangles, LineBox records story identity.
The renderer clips cell glyphs and paints grid paths from this canonical result.

Tab/Shift+Tab navigate row-major and exit to neighboring body paragraphs without
adding rows. Physical vertical movement keeps its column. Text selection stays in
one story. Changed cell boxes invalidate grid tiles alongside existing glyph damage.
Typelior provides Insert/Table and Table/Delete table and persists existing v1 fields.

## Consequences and limits

No schema, binary checkpoint or license change. The experimental C++ layout
structures change, so rebuild source/installed consumers together. The dialog
permits 1..16 dimensions; the headless command permits 1..64, subject to layout fit.
This delivers ordinary cell text, not Word table parity: merged cells, custom
widths/borders, repeating headers, row splitting, nested layout and rich table-wide
selection/clipboard are later extensions. Inline images are a separate next slice.

## Verification

Typelior owns synthetic core cell/history/late-caret tests, native editing and
partial/full grid repaint comparisons, app insert/remove/undo, isolated SQLite
table recovery and an independent two-page PDF/font/text/grid check. The original
four-page body layout and frozen pre-extraction checkpoint remain unchanged.
See [recorded results and the open intermittent smoke observation](../../../typelior/docs/PHASE4-PROGRESS.md#first-editable-rectangular-tables-2026-11-29).
