# ADR 068: shared logical cell addressing before merged-cell topology

Date: 2026-12-04. Status: accepted preparatory API; merged-cell model remains open.

## Problem and Make or Reuse Open Source decision

Word-level table editing requires horizontal/vertical spans, split/refine, coherent
band edits, stable content/references and matching selection/layout. The current
engine has unique row-major cell stories. Selection, band commands and layout
repeat rectangular index formulas. Cosmetic merging or duplicate story ownership
would break history, field scope, nested objects and cell traversal.

Reuse Turjan's canonical topology/history and shared rendering. Add two compact
pure queries to the existing structure module rather than another table engine,
GUI widget, external framework or mutable grid sidecar. Actual callers use them
now; they are not an unused alternative model. No dependency/license change.

## Accepted implementation

SDK 0.10.1 adds table_cell_at(table,row,column) and optional table_cell_address
(table,story), with a concrete zero-based TableCellAddress value. Both check safe
rectangular cardinality before lookup. Forward access rejects outside indices;
reverse access returns absent for a foreign story. No mutation/allocation on valid
input or retained references. Forward is O(1), reverse O(cells), matching the
previous lookup complexity. Full unique ownership remains validate_structure's
job, not a scan on every layout point query.

TextEditor rectangle normalization/extraction/caret placement and band commands,
Edit band-neighbor access and nested/row layout share this boundary. Sequential
owned-story traversal is distinct from coordinate lookup. No existing public
value layout, checkpoint bytes or SQLite schema changes. Installed clients using
new symbols must link the rebuilt archive; older clients remain compatible.

## Next implementation and evidence gates

Explicit spans/coverage must retain one content owner. Decide the stored extent
representation, then implement coverage validation, rectangle closure, atomic
merge/split content moves, live-range/history maps and band refinement. Nested
stories, bookmarks/fields/objects and frozen snapshots must retain their IDs and
ownership. Span-aware layout/hits/PDF and versioned host recovery are required
before native Merge/Split actions become available.

The Typelior table plan now orders six milestones: basic editing, merge/split,
complete properties, borders/styles, pagination/flow/captions and interoperability/
production qualification. It includes a B.1 checklist and Word/reference gates.
Current query tests cover roundtrips, foreign owners, invalid indices, zero/overflow/
short grids and unchanged snapshots; installed engine consumer exercises exports.
Existing selection/band/history, recovery, native and layout suites guard current
behavior. This increment does not claim that merge/split is implemented.
