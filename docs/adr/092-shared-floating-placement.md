# ADR 092: reuse existing anchored frames for floating placement

Date: 2026-12-07. Status: accepted model-edit boundary; layout/UI remain pending.

## Make or Reuse Open Source decision

The existing native engine already has validated bookmarks, AnchoredObject,
FrameGeometry, image pixels and linked text-frame stories capable of owning tables.
Extend that implementation with one atomic placement command instead of adding a
second object hierarchy, table model, external document engine or GUI framework.
No additional open-source dependency is needed for this bounded model operation.
Corpus reuse and per-file provenance follow ADR 091, not a new binary test bundle.

SDK 0.19.3 exposes set_object_placement(id,anchor,geometry). A fully validated
private candidate preserves even a caller-caught invalid edit's draft; equal values
are a no-op. Content/pixels/linked-frame identities and existing checkpoint bytes
remain authoritative. The simple metadata copy is for accepted edits, not each
mouse movement. Footnotes retain their independent placement responsibility.

## Consequences

No public value layout or codec version changes. New callers link SDK 0.19.3;
writer remains 0.1.14. Host tests cover model/history, recovery and installed-core
consumption. This does not deliver floating painting, text exclusion, handles or
DOCX exchange. Current layout still rejects anchored objects explicitly.

Use a common future placement/exclusion path for images/text and tables, borrowing
existing table measurement and shared screen/PDF/hit geometry. Word floating
tables use tblpPr; wrapping a native table in a text story does not make exporting
it as a Word text box equivalent. Reference frames, distances to text, overlap,
page overflow and float/unfloat ownership require explicit subsequent decisions.

See [the ordered host plan](../../../typelior/docs/ROADMAP.md#floating-floating-units-shared-foundation-and-delivery-plan) and
[qualification](../../../typelior/docs/QUALITY.md). First external corpus checks
qualify three pinned DOCX packages and expected XML properties, not engine import.
