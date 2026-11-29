# ADR-036: Own decoded image resources before adding image layout/input

Status: accepted, resource/history/persistence foundation implemented; layout and
native authoring remain pending.
Date: 2026-11-29.

## Problem

The original image object carries an anchor and frame geometry only. Adding image
painting/paste without canonical owned bytes would leave dangling decoder buffers,
missing recovery content or a second asset authority in the widget. Snapshot and
undo behavior must work before image authoring is enabled.

## Make or Reuse Open Source

Reuse Turjan's existing anchored objects, immutable snapshots and shared history,
and Typelior's bounded codec/SQLite recovery worker. Use an ordinary owned vector
and shared const allocation; no asset framework or separate resource database is
needed for this first slice. Existing FLTK image decoders and Cairo pixel surfaces
are candidates for the later host/render adapters; this decision does not add,
download or claim qualification of another decoder. No commercial component or
cloud service is introduced.

## Decision

ImageData copies tightly packed, top-to-bottom straight-alpha RGBA8 into bounded
owned storage. Pixel dimensions are separate from authored FrameGeometry twips.
Dimensions are 1..8192 per axis and at most 16M pixels, with exact byte counts.
Edit::add_image validates/copies pixels and reuses canonical bookmark attachment.
AnchoredObject holds shared_ptr<const ImageData>; null preserves old metadata-only
images. Normal edits/snapshots/history share the immutable allocation. Object or
owning-story removal drops current references; undo restores them. Checkpoint
import independently deep-copies resources across the external ownership boundary.

No core image codec, GUI resource or file path is stored. Host decoding and any
color conversion must supply the documented pixel profile. Original compressed
file bytes, metadata/ICC preservation and compression remain separate decisions.

Typelior writes exactly the existing payload v1 for states without pixel resources.
Resource-bearing states use v2: the original base registries followed by bounded
object-ID/dimensions/binary-pixel records. Readers accept v1/v2. SQLite application
identity, schema version, WAL and sequence CAS remain unchanged. Total payload cap
remains 64 MiB including all pixels and metadata; exceeding it reports an error.

## Consequences and limits

No per-keystroke pixel copy or new core dependency. Raw RGBA consumes more storage
than compressed source files. Several images, or a maximum-size image plus metadata,
can exceed the recovery cap. This is a correctness foundation, not a large-image
performance or distribution-size qualification.

Backward reading is maintained; old binaries cannot read v2 and may fall back to an
older checkpoint. Mixed app versions must not share a recovery store. Existing
real stores are not opened or migrated by tests. Rebuild all experimental C++ ABI
consumers after the AnchoredObject structure extension.

This step supplies no image layout, inline marker/caret behavior, file dialog,
paste, floating wrap or PDF image export. Unsupported object layout still rejects.
The next slice must add canonical geometry/rendering before exposing image input.

## Verification

Typelior's core-only image scenario checks caller-buffer independence, alpha bytes,
shared snapshots/history, removal/undo/redo, deep import and malformed input.
Isolated recovery checks exact v2 roundtrip, dimensions/geometry/pixels, truncated
bytes/unknown-version rejection and conditional v1 after removal. The frozen
pre-extraction v1 payload remains the byte compatibility regression.
