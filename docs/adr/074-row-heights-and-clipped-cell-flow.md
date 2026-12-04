# 074: Logical row heights and clipped cell flow

Status: accepted, 2026-12-04. Engine 0.13.0, writer 0.1.7.

## Make or Reuse Open Source decision

Extend existing Turjan row measurement, stable ownership/history and common
renderer rather than introduce a separate layout dependency or UI-only heights.
Reuse FLTK native choices, fltk-utils OptionalNumber, shared CSS and SvgButton
for the Row page/ribbon entry. No new widget class, framework or dependency.

Author an optional complete logical-row vector: automatic/zero, minimum/positive,
exact/positive twips. Equal edits are no-ops and all-auto canonical storage retires.
Insertion inherits a neighbor; deletion removes a record; refinement preserves
summed heights; split/join slice/concatenate rows. Nested rows stay independent.

Content grows automatic/minimum rows; spanning deficits use only flexible rows.
Exact rows keep their outer rectangle even when content overflows. Retain all
content and report a vertical overflow issue. After final page offsets, compute
ancestor clipping once. Shared visible bounds govern raster/PDF ink, nested
borders, hit/selection/caret/IME/reveal/navigation and incremental damage.

Host Row drafts support current/selected logical rows and centimetres; changing
other pages or pressing plain OK preserves mixed heights. Preflight and one
revision-checked commit combine row/width/table/cell edits. Cancel publishes none.
Conditional v14 stores the complete optional row sets; earlier byte profiles and
SQLite schema stay unchanged. Older readers reject the unsupported version.

## Reference and qualification limits

Microsoft documents auto/atLeast/exact row rules and positive twip heights:
[TableRowHeight](https://learn.microsoft.com/en-us/dotnet/api/documentformat.openxml.wordprocessing.tablerowheight?view=openxml-3.0.1).
Its implementation notes also describe Word adding largest bottom cell padding
for exact heights: [MS-OI29500 trHeight](https://learn.microsoft.com/en-us/openspecs/office_standards/ms-oi29500/5919e0bd-e6ce-477e-8d66-0e5282f5c506).
Turjan's authored value currently measures the complete outer row; this intentional
bounded contract is not full Word rendering/DOCX parity. A new live Word reference
was not run because an existing Word session was open; it was left untouched.

Synthetic core/model, isolated codec/SQLite, nested/span layout, direct raster and
independent PDF checks qualify this profile; native property/ribbon/readonly and
installed SDK/application checks complement it. Manual row dragging/distribution,
custom margins, split-row pagination and full DPI/physical-input/platform/performance
qualification remain separate checklist items.
