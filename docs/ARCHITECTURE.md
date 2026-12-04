# Architecture proposal

Current repository boundary (2026-11-29): canonical engine implementation now lives
in turjan-docengine. This repository owns native widgets and temporary engine
source-compatibility forwards. See [ADR-033](adr/033-independent-engine.md)
for the current package/ownership contract. Earlier design/milestone detail below
is retained where it describes valid legacy API or project history.

The current expanded architecture is [design.md](../design.md). This document
retains the original component-boundary sketch; the native ABI proof and audited
editor/font gaps are documented in [the source audit](research/engine-audit.md).

Current component direction and actual contracts are ADR-019 and API.md: a C++ core
and optional diagnostic FLTK view. The original engine-neutral sketch below is
historical design context; no Rust engine is linked into the component targets.

Historical sketch status: the independent C++ direction is now selected by
ADR-019; current phase 2 proof results are linked from README.md. The owner's
feature requirements are in [REQUIREMENTS.md](REQUIREMENTS.md).

```mermaid
flowchart TD
    App[Host application / Anathrion] --> API[Document object API]
    Macro[Scheme-like macros] --> API
    View[FLTK editor views] --> API
    API --> Engine[Chosen document / layout engine]
    Engine --> Render[View rendering / invalidation]
    Render --> View
    API --> History[Transactions / undo / version notifications]
    App --> Storage[Application persistence adapter]
    Storage --> Formats[DOCX and legacy import adapters]
    Formats --> Engine
```

## Ownership and the document model

One document is authoritative. Multiple views share that document, undo state,
revision history and content version; they keep independent selections, carets,
scroll positions and zoom. Opening another view is different from opening a
second independent copy of the same file.

Prefer an existing engine's model when it satisfies requirements. The familiar
public facade must not introduce a second document tree that silently diverges
from the layout engine. If a new model is required, its ownership and mutation
path must be proven first. Suggested object names describe use cases, not a
commitment to emulate Word's complete COM/VBA API.

Persistent anchors need stable identities and explicit edit behavior. A range's
position units and treatment of paragraph marks, soft breaks, embedded objects
and Unicode must be documented. Legacy Qt/ZC4 offsets cannot be treated as byte
positions or assumed equivalent to an engine's indexing.

## Editing, threads and storage

The FLTK GUI thread owns widgets. Engine thread affinity follows the selected
engine's actual contract. Do not assume concurrent engine access is safe.
Where engine operations run off the GUI thread, use one concrete owner/queue and
versioned messages; reject stale render results and avoid sharing mutable widget
state across threads.

UI and macro edits pass through the same command/transaction path. Grouped
operations produce one coherent undo step. Comments and tracked revisions are
document content, not decorations stored only in one view.

Autosave/history is required, but its implementation depends on export/snapshot
capabilities. Persistence must operate on a consistent version and atomically
publish a completed result. Retain recoverable history with a cleanup policy.
Anathrion controls encryption and SQLite integration; the generic component must
not silently write patient snapshots to unencrypted temporary files.

## Scheme extension boundary

Evaluate an embeddable Scheme implementation such as s7, rather than inventing
an ad hoc evaluator with accidental language semantics. No interpreter has yet
been selected. Bind the public document operations, with explicit handle
lifetimes, errors, cancellation and execution limits. File/network capabilities
belong to host policy and are not automatically granted to loaded documents.

## Before implementing the full editor

Prove native FLTK embedding, document fidelity and multi-view behavior with a
small engine adapter. Measure the required workload and exercise reviews,
comments, pictures and frames. Choose the engine from that evidence, then define
the concrete public headers and per-source designs. A styled plain-text editor
alone does not satisfy the accepted requirements.

## Host extension boundary required for Anathrion

[HOST-EXTENSIONS.md](HOST-EXTENSIONS.md) is the accepted contract for fully
replaceable/suppressible menus, interactive semantic markers, host paint/hit layers,
pointer capture/tooltips and scoped callbacks. It explicitly distinguishes current
selection/layout/range foundations from public hooks not yet implemented. Future
integration must retain independent views, current geometry, immutable revision
contexts, owner-thread commands and host-controlled encrypted persistence.
Typelior's new font picker is an independent host component, not a writer dependency.

## Structural table interaction, 0.1.3

The paged view exposes tracked cell/row/column/table selections, themed overlays,
gutter gestures and a replaceable GUI-thread table-context callback. Turjan 0.10
owns clear/format/history and aligned/indented geometry; hosts own menus/dialogs.
Rebuild static consumers. See [contracts, workflow and remaining scope](adr/067-structural-table-selection.md).

## Merge/split and spanning geometry, 0.1.4

Reuse canonical SDK 0.11 coverage/edits/history and shared cell geometry. The view
adds readonly-checked merge/split forwarding and span-aware separator widths; the
host supplies native commands/drafts. Rebuild static consumers. See
[ownership, compatibility and qualification limits](adr/069-cell-spans-merge-and-split.md).

## B.2 table split/join (0.1.5)

Paged views forward `split_table()` (returns lower ID) and `join_table()` to the
canonical TextEditor after readonly checking, reset horizontal navigation goals
and invalidate through the existing moved path. Engine 0.11.1 supplies queries,
owner movement and history. No widget-specific topology or host menu policy is
introduced. Current row selection/caret determines the split; host controls can
use table_split_allowed/table_join_candidate for consistent enabled state.
See [ADR 070](adr/070-table-split-and-join.md).
