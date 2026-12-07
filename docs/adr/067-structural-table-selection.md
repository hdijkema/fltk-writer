# ADR 067: structural cell selections, replaceable menus and first table properties

Date: 2026-12-04. Status: accepted initial structural selection/property profile.

## Make or Reuse Open Source

Reuse Turjan stable story/paragraph IDs, LiveRange history, ownership cleanup,
canonical geometry and the existing paged canvas. Reuse native FLTK menus/tabs
and Typelior's private property-dialog composition. A separate table widget,
selection engine or widget repository would duplicate ownership or hit geometry.
No external dependency is added. Preserve the engine/widget/host boundary.

## Engine authority

Turjan SDK 0.10 adds view-local tracked cell rectangles to TextEditor, atomic
selected-content clearing and validated TableProperties. Row/column deletion
handles selected bands in one edit; character/paragraph formatting targets all
selected text, including nested tables. Ordinary TextRanges still cannot cross
stories. Plain copied text is quoted TSV; paste clears a rectangle and inserts
in its first cell rather than distributing incoming TSV. Structural history can
restore retained endpoints; typing exits structural mode explicitly.

Properties currently include preferred widths, left/center/right alignment,
left indent and UTF-8 title/description. Layout applies those dimensions through
shared LayoutCell geometry. Metadata is retained, not an accessibility export
implementation. Public value-layout changes require static consumer rebuilds.

## Reusable view API

fltk-writer 0.1.3 exposes selection/query/clear methods and a wholly replaceable
`table_context_menu` callback. The callback receives the originating view, immutable
snapshot, owner/cell IDs, optional rectangle and window-local logical coordinates.
It runs on the GUI thread. Empty disables it; the host owns all labels/actions,
and must retain callback captures while installed. Right-click, Menu and Shift-F10
share the same path. A click inside a rectangle preserves it; outside moves the
caret before asking the host. Geometry must be current; no stale nearest-cell hit.

Left/top gutters select rows/columns; the top-left corner selects a table.
Ctrl-click selects a cell, Shift extends a rectangle, and dragging between cells
of one owner changes to structural selection. Escape clears it. Theme-aware cell
overlays use existing damage/palette infrastructure; there are no per-cell widgets.
Nested selection resolves the innermost matching cell, preserving unique owners.

## Host workflows and storage

Typelior composes native context entries and ribbon controls using the same
Application commands. Property pages currently expose only Table, Column and
Alternative text, all functioning. Native callbacks edit a private draft; canonical
layout preflight runs before acceptance. OK commits once against captured revision;
Cancel leaves canonical state/history untouched. Width redistribution preserves
total twips by cumulative rounding; no pixel-derived dimensions are persisted.

Conditional v11 recovery extends complete v10 with keyed properties. v1-v10
profiles remain exact if no properties are authored; SQLite schema is unchanged.
Readers predating v11 reject it safely instead of dropping those properties.

## Qualification and remaining work

Typelior owns headless selection/clear/format/history, v11 recovery/SQLite and
native ribbon/gutter/keyboard/menu/modal tests. Installed SDK consumers and
layout/PDF regression suites exercise the revised public layouts and geometry.
The detailed [table plan](../../../typelior/docs/ROADMAP.md#tables-table-editing-plan) tracks
merge/split/spans next, Row/Cell property pages, header pagination, borders,
shading, floating placement, captions and full interoperability/performance/input
qualification. A floating formatting toolbar is a separate host workflow.
