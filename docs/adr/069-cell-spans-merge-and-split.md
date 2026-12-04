# ADR 069: canonical spanning cells and complete B.1 editing paths

Date: 2026-12-04. Status: implemented; qualification recorded by Typelior.

## Make or Reuse Open Source

Reuse Turjan ownership/snapshots/history, the shared layout/renderer, the existing
paged canvas, native FLTK menus and property-dialog composition. No new document
engine, GUI framework, table widget or dependency is added. Compact span/merge/
split code belongs to the existing engine; the view and host keep their roles.

## Canonical decision

Table.cells contains unique owning stories ordered by anchor. Empty spans preserves
legacy dense cells; explicit extents describe positive row/column coverage with no
holes, overlap or reused owner. Coverage validation bounds new spanning grids to
64x64. Selection closure includes entire intersecting cells. Complete owned blocks
move into the upper-left owner during merge, preserving paragraph/object/bookmark/
field IDs. Split refines shared axes using gcd, leaves contents top-left and creates
empty styled owners; unrelated cells span new units. Automatic heights may expand.
Band edits expand/shrink crossings and remove only owners with no remaining area.
Document snapshot history and paragraph anchors remain the authority.

## Geometry and integration

Measure each owner once at combined column width; row-height sum constraints
support vertical spans. Connected spans stay in one page band under the existing
unsplit-row profile; oversized bands reject. One LayoutCell per owner drives
hit/selection/grid/PDF. Unit-column resolution supports dragging/properties even
when all visible owners span columns. fltk-writer 0.1.4 exposes readonly-checked
merge/split methods and retains the replaceable context API. Typelior supplies
selection-aware native menu/ribbon actions and a private split dialog/preflight.
Common appearance remains in fltk-css.

## Compatibility and qualification

SDK 0.11 changes Table, TableCellAddress and LayoutCell layouts: rebuild all static
clients. Conditional host v12 extends v11 with complete keyed span records. Old
profiles remain exact; older applications reject unsupported v12. SQLite schema
is unchanged. No general DOCX engine import/export is added.

Typelior owns model/history/reference/nested/attachment/malformed input tests,
v12 recovery/reopen, real native merge/split/Cancel/readonly, installed SDK tests
and independent PDF borders/content. A synthetic merged DOCX is opened/resaved/
exported by an isolated bounded Word process; an offline baseline checks owner
count, retained text and physical merged width. It does not establish full Word
pixel/row-height/pagination parity. Further table split/join is B.2; row/cell
properties, styling, header pagination, floating/captions and full interoperability/
performance/accessibility remain later milestones.
