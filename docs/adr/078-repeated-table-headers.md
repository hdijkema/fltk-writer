# 078: Repeated leading table headers

Status: implemented native profile, 2026-12-05; qualification recorded in Typelior.
SDK 0.16 / writer 0.1.10.

## Make or Reuse Open Source

Extend existing Turjan row bands, immutable topology/history, Cairo output and
writer caret projection. Reuse FLTK controls, OptionalNumber and shared SVGButton;
no new widget, dependency, framework or alternate text/layout authority is needed.
A compact prefix count is sufficient for the contiguous leading-row requirement
in [Microsoft's TableHeader reference](https://learn.microsoft.com/en-us/dotnet/api/documentformat.openxml.wordprocessing.tableheader?view=openxml-3.0.1).
The appearance-only flag remains independent.

Continuation instances share source IDs but have explicit repeated metadata.
Reserve prefix plus next intact data band, reject impossible fits, and choose one
header-bottom edge at a continuation junction. Keep physical caret occurrence
across relayout rather than resolving every edit to the first matching source ID.
Row/corner handles remain primary-only. Source properties remain canonical.

Conditional v18 persists the count without altering default historical bytes or
SQLite schema. Typelior owns private draft/preflight and all integration tests.
This is not split-row/nested pagination, floating tables or a Word parity claim.
Text-to-table conversion remains a separate planned transaction, not implemented.

Keep-with-next lookahead shares the complete prefix-plus-data reservation. Native
caret lookup short-circuits ordinary/exact-page matches, retaining existing input
cost rather than scanning the whole document for every caret operation.

Qualification: full source/installed host suites 33/33 each, final layout/PDF 25/25,
native viewport 5/5 and installed standalone core 1/1. Final focused app smoke tests
in both configurations and viewport checks cover the later lookahead/caret changes.
See Typelior QUALITY.md for artifact paths, performance observations and limits.
