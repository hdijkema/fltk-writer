# AI co-writing boundary

Requirement: AI can write with the user in the same document. It must use the
ordinary document model/commands, so text, history, views and later review metadata
remain consistent. No separate mutable AI copy is a second document authority.

Implemented now: a worker can retain an immutable Snapshot. The host later submits
supported commands on the owner thread with the request's expected revision. The
core rejects stale proposals before invoking their action. An accepted multi-edit
proposal is one atomic undo batch, updates every view and can be undone normally.
Revisions remain monotonic through undo, preventing stale-request revalidation.

The host chooses local/remote providers, triggers, contextual range and whether
to preview, directly apply or use tracked suggestions. No provider interface or
network dependency is added before a concrete integration. Entire-document context
is not a requirement; the host may extract only the intended text from a snapshot.
Anathrion owns clinical context and any access/disclosure policy; the reusable
component has no database credentials or automatic document upload.

Proposed lifecycle:

```mermaid
sequenceDiagram
    participant U as User/host
    participant D as C++ Document
    participant A as AI worker
    U->>D: snapshot()
    D-->>A: Immutable revision and selected context
    A-->>U: Proposal targeting base revision
    U->>D: edit(base revision, label, commands)
    alt Revision unchanged
      D-->>U: One committed action; notify views
    else Revision changed
      D-->>U: RevisionConflict; action never invoked
    end
```

Not implemented: provider calls, streaming, proposal UI, range-aware automatic
rebasing, author attribution, tracked changes and cancellation of an active model.
Initially collect streamed output in a transient proposal, then commit it together.
Live chunk commits would need explicit history grouping and range semantics; do
not pretend current per-transaction undo solves that automatically. Cancellation
before commit leaves content unchanged. Future accepted AI revisions must preserve
author/provenance and pass the same validation as user/Scheme operations.

tests/document.cpp exercises stale-after-typing, stale-after-undo, non-invocation
on conflict, and grouped acceptance/undo. This is an edit-safety boundary test, not
an AI-model correctness or clinical-content validation test.
