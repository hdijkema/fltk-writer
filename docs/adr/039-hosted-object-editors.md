# ADR-039: Keep specialized object editors outside the word processor

Date: 2026-11-30.
Status: accepted architectural direction for future work. No hosted-object API,
payload format, process protocol or subwindow editor is implemented by this record.

## Intent

The owner proposes separate programs or reusable components for future specialized
objects. Double-clicking an object may open its editor in another window; a suitable
component may instead edit in a Typelior subwindow. Typelior remains focused on
writing, typography and publishing rather than incorporating diagram/chart tools.

## Make or Reuse Open Source

Prefer a suitable independent open-source editor and its documented file/component
API. Reuse existing canonical object identity, immutable snapshots, history, recovery
and ordinary image/vector rendering where applicable. If no suitable editor exists,
a compact separate program/component may be built for a selected concrete use case.
Record the chosen provider, license, dependencies and standalone maintenance/build
evidence before integrating it. No general plugin framework, provider registry,
mandatory external service or proprietary embedding SDK is introduced now.

## Future document contract

A hosted object needs a stable identity/anchor, a type identifier and format version,
owned native editing data, document placement and a retained renderable representation
(for example a declared image/vector profile). Native data remains inside the document
resource/checkpoint boundary rather than depending on a temporary file or installed
editor. The representation lets the document remain viewable, printable and exportable
without running an editor. Missing providers do not make retained content disappear.
Representation/source consistency and storage-version compatibility need fixtures.

The current AnchoredObject/ImageData model supplies part of this foundation only.
Opaque provider payloads, type metadata and vector fallback preservation still need
an explicit model/encoding/render design. This record does not claim existing support
for those properties or for arbitrary imported Word/OLE objects.

## Activation and editing flow

1. Typelior resolves an explicit double-click/Edit object action through a host-owned
   mapping from object type to an installed editor adapter. Documents contain type/data,
   not application-specific executable paths or shell command strings.
2. The adapter starts an independent editor with a scoped copy of native data, or
   opens a compatible reusable component in a host window. Exact file exchange/IPC/
   component ABI is chosen with the first real provider, not invented speculatively.
3. The editor returns updated native data and an updated renderable representation.
   It never writes live Document state or the host recovery database directly.
4. The host validates the result and target content version/identity. Deleted or
   independently replaced objects must not be resurrected/overwritten silently.
   Unrelated text edits should not by themselves invalidate a still-current object
   session. Conflicting results remain recoverable for explicit resolution.
5. One canonical owner-thread command applies native data, representation and any
   authored placement change atomically. Shared views update; undo restores both
   editing data and representation together; recovery persists the complete result.

Cancel, provider failure or a partial exchange preserves the original object.
The document remains renderable while an external editing session is active.

## Windows and components

External-program editing and subwindow component editing are two host adapters over
the same document contract. A subwindow requires an editor with a suitable reusable
component interface and explicit GUI ownership/focus/thread contracts. Embedding an
arbitrary foreign application window is not assumed. Future providers should remain
usable/maintainable independently of Typelior. The engine contains no GUI/process API.

## Deferred implementation and acceptance

First qualify one synthetic provider with complete roundtrip, cancellation, process/
component failure, missing-editor display/PDF, concurrent unrelated text edits,
target replacement/deletion conflict, shared views, atomic undo and reopen/recovery.
Keep image insertion and ordinary document features ahead of this optional extension.
Existing Word embedded-object import/preservation is a separate declared compatibility
profile; adopting this architecture does not establish OLE interoperability.
