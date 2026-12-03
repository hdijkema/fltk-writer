# ADR 066: preferred physical table columns and native separator dragging

Date: 2026-12-04. Status: accepted initial width profile.

## Problem and Make or Reuse Open Source decision

The full table scope includes resize, merge/split, headers, properties, borders,
shading, floating placement and captions. Existing rectangular/nested table
ownership is the foundation. Reuse Turjan's model/history/layout and fltk-writer's
paged canvas, shared renderer and viewport transform. Adding another document
engine or independent table widget would duplicate geometry and ownership.
No external dependency is needed for this compact extension.

## Canonical width contract

Append Table::column_widths, empty for automatic equal fill or preferred physical
twip widths per column. Validate count, text padding and bounded total before
mutation; equal values are no-ops. Column insertion duplicates adjacent preference,
deletion removes it, row edits retain it. Static SDK clients rebuild against
Turjan 0.9.0; fltk-writer 0.1.2 requires that ABI.

Preferred tables stay narrower than their container or fit down proportionally.
Recursive structural minima prevent containing columns from crushing nested grids;
fix constrained columns then redistribute the remaining extent. Automatic columns
retain equal geometry and reject an impossible nested fit. LayoutCell remains the
single geometry consumed by text, selection/hits, painting and PDF.

## Native gesture

Use current cell edges with logical-pixel hit tolerance, preferring nested edges.
Store the starting layout/revision and resolved twip widths in one transient gesture.
Drag changes only adjacent columns, preserves total extent and draws a dashed guide
without intermediate document edits or reflow. Release commits once with revision
validation. Escape/unfocus/read-only/viewport/new-revision changes cancel. Selection
registration stays intact and history restores automatic mode if originally empty.
The public width setter supports exact host numeric controls and automatic reset.

## Host persistence and qualification

Conditional payload v10 extends complete v9 with owner-checked widths; automatic-only
v1-v9 documents keep exact byte profiles and the SQLite schema is unchanged. Older
readers explicitly reject v10. Test exact reads/writes, malformed/truncated records,
SQLite reopening and persisted Undo/Redo.

Core tests cover model validation/history/import/bands. Native tests drive actual
canvas events at multiple zooms, verify no drag-time publication and exercise Cancel,
concurrent edits, readonly and automatic reset. Unequal/nested layout and independent
PDF border fixtures qualify the same geometry; installed SDK clients must build.

Guide-only feedback is not live document reflow. Whole-table/row resizing, numeric
properties, structural selections, spans/merge/split, borders/shading, repeated
headers/row splitting, floating wrap, captions and full Word/DOCX/performance/
accessibility qualification remain open in Typelior's full table plan.

Native captures inspect both the guide and resulting cell layout. Hover resolves
only current-page edges; recursive minima and width materialization run only on
mouse-down. This avoids unnecessary per-move work but does not constitute a measured
large-table performance qualification.
