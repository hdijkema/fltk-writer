# Complete reusable editor boundary (2026-12-13)

[ADR-121](docs/adr/121-reusable-editor-and-environment.md) is the current ownership
decision: writer owns the reusable editor, document dialogs/panels and document
ribbon, built on the existing generic libraries. Typelior composes the standard
component and environment adapters. Engine independence and bare-canvas use remain.
The first delivered extraction is public headless formatting (0.24.1); the full UI,
file/HTTP hooks and print workflow remain implementation work. The chronological
architecture below does not mean all those capabilities are already extracted.

# Architecture

Current repository boundary (2026-11-29): canonical engine implementation now lives
in turjan-docengine. This repository owns native widgets and temporary engine
source-compatibility forwards. See [ADR-033](docs/adr/033-independent-engine.md)
for the current package/ownership contract. Earlier design/milestone detail below
is retained where it describes valid legacy API or project history.

Status: independent C++ core selected in [ADR-019](docs/adr/019-native-cpp-component.md).
Document transactions/snapshots, canonical story/block topology, optional directed
shaping/basic headless layout and a diagnostic FLTK view are implemented.
[The current layout contract](docs/LAYOUT.md) and [progress](../typelior/docs/ROADMAP.md#shared-implementation-roadmap--three-levels) separate
these from the remaining editor/format/book features in the broader diagram below.
Hard constraints: FLTK, open source dependencies, offline operation, headless use
and documented module/API contracts. Actual public contracts are in [API.md](API.md).

```mermaid
flowchart TD
  UI[FLTK windows and formatting inspector] --> API[Commands and read projections]
  Scheme[Embedded Scheme] --> API
  Batch[Headless tools] --> API
  API --> Engine[C++ document engine and transaction authority]
  Engine --> Model[Semantic model and resource store]
  Engine --> Layout[Resolve, shape and paginate]
  Layout --> Paint[Display lists, hit testing and PDF]
  Engine --> Formats[DOCX and ODT with loss reports]
  UI --> Services[Recovery, history and preferences]
  Services --> API
  ZC4[Anathrion ZC4 adapter] --> API
```

The engine never includes FLTK headers. UI CSS and document styles are separate:
changing dark mode must not modify a document or its PDF. FLTK CSS supplies
Word/Excel-like controls, not a DOCX style cascade.

## Ownership and execution

One document session owns the model, resources, revision and undo history. Each
window owns its caret, selection, scroll, zoom and focus. Closing one window does
not close another view's document. A range is a document reference, never a borrowed
pointer into Rust or a paragraph vector. Change notifications rebase all anchors.

Start with serialized mutations on one document-owning thread. FLTK drawing stays
on its GUI thread. Background export/autosave receives an immutable revision-tagged
snapshot; stale results cannot replace newer layout. The implemented Document
publishes an atomic shared immutable Snapshot. Other commands/subscription/history
operations require its owner thread. Async/AI edits require an expected revision;
a mismatch rejects the action before it runs. The old OpenDoc experiment remains
separate and does not define this core's threading contract.

Autosave uses a consistent revision, atomic replacement and recoverable history,
with age/size limits and cleanup. Failure retains the live draft and previous
checkpoint. Anathrion alone decides how snapshots relate to SQLite; the widget must
not invent a parallel patient store. All experiments use synthetic documents.

## Interfaces

The canonical model is C++, not a writable mirror of a Rust tree. Public Document
and Edit now expose paragraph operations and immutable snapshots. Future Range,
Table, Style and review objects must use this same transaction authority. Scheme
and AI proposals use the same commands. A standalone C ABI is not implemented yet.
Optional Rust/other native adapters use opaque handles, explicit frees, UTF-8
lengths and version checks; exceptions/panics may not cross those boundaries.

Interactive editing also needs hit testing, caret geometry, visual-line movement,
selection rectangles, dirty-page notifications and incremental layout. OpenDoc's
audited C SDK does **not** expose these. That finding is research context; the new
C++ core will implement these interfaces against its own layout. See the
[source audit](docs/research/engine-audit.md) and current roadmap.

## Typing end to end

IME commit -> view resolves engine position -> insert command validates/mutates ->
inverse and revision recorded -> all view anchors rebase -> dirty paragraphs
reshape -> paginate until stable -> visible dirty pages redraw. Autosave queues a
completed revision independently. The probe covers commands/exports, not the IME,
anchor-rebasing or incremental native editor bridge.

## Maintenance distinction

Consuming a frozen C SDK needs Rust chiefly for building upstream releases.
Changing typography needs Rust debugging, tests and upstream merge work. A fork
must name its maintainer, archived sources, patch queue and upgrade regressions.
The owner has chosen a new C++ core to control the architecture and typography.
That makes us responsible for correctness and performance; the successful Rust
experiments remain reference evidence and fallback options. Generic libraries
continue to follow Make or Reuse Open Source rather than wholesale replacement.

## Implemented step 3.2 boundary

[VIEWPORT.md](docs/VIEWPORT.md) is the current concrete page-view architecture:
one shared background LayoutSession over immutable Document snapshots, per-view
navigation/selection and bounded visible-region sampling, and one Cairo/FreeType
renderer consumed by both native display and PDF output. The diagnostic row view
remains a distinct target. Typelior supplies preview fonts and integration tests;
no application commands/storage or clinical data enter the widget component.

## Anathrion embedding and host-owned extensions

The accepted [extension contract](docs/HOST-EXTENSIONS.md) now records replaceable
context menus and interactive marker/drawing requirements, including hit routing,
custom paint, capture, tooltips, clipping, lifetime and stale-layout rules. These
are planned widget hooks; no public provider API is claimed implemented yet.
Font selection is delivered separately through a FLTK-only chooser plus Typelior
canonical adapter, demonstrating the host/component boundary without adding app
dependencies to writer.
