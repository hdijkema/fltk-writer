# ADR-027: put story and block topology in the canonical document

Status: accepted storage direction after a working structural probe, 2026-11-28.
The canonical topology is now implemented as the first phase 3.1 increment; see
[STORIES.md](../STORIES.md). The original research rationale follows below. Rich
object layout/editor functionality remains pending.

## Make or Reuse Open Source analysis

Reuse the existing core's IDs, immutable snapshots, transactions, anchor transforms,
history and field evaluator. Implement the missing compact document topology in
that same authority. A writable application-side graph would be a second model;
importing another engine's complete model would also require conversion and
synchronized history. No existing selected dependency supplies this topology.

## Concrete experiment

[Typelior's headless structure probe](../../../typelior/poc/structure/README.md)
passes **1/1** against the installed core. A research graph references actual
paragraph IDs without copying text. It contains a table with cell content, a
character-anchored image, two linked frames sharing one text-box story, a separate
note story, a review-like bookmark and a PAGE field in a frame. It validates unique
paragraph ownership, cell counts, noncyclic ownership/flow, geometry, anchor
attachment through prefix/undo, and different synthetic page occurrences.

A negative case is decisive: changing cell content plus an external graph, then
undoing only Document, leaves the graph inconsistent. This is a tested reason to
reject the sidecar architecture, not a production workaround.

## Canonical contract for the next increment

Store ordered story blocks, tables/cells and anchored object topology in
DocumentState alongside authored text and metadata. Content and topology publish
or roll back together and share one undo authority. Stable IDs must remain unique
and never be recycled after rollback/undo. Extend existing position/anchor mapping
without hiding structure in text sentinel bytes.

Body, note and text-box stories remain distinct. Table cells own block content;
linked frames refer to one story with explicit acyclic flow. Repeated header/footer
or frame occurrences get layout-specific page values without cloning authored
content. Define valid ranges across blocks and reject invalid cross-story ranges.
An adapter for the current paragraph APIs must have an explicit compatibility
contract; do not silently change field/reference semantics.

Before exposing this to an editor, test mixed paragraph/table ordering, structural
edits with undo/rollback, deleted targets, linked-frame cycles and snapshot readers.
Comments/authorship, tracked revisions, wrapping, note placement, section variants
and table/frame layout are later features. The proof does not implement them.
