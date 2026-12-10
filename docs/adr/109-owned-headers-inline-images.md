# ADR 109: repeating header stories and owned inline images

Accepted 2026-12-10. SDK 0.33 / writer 0.15.

## Context and Make or Reuse Open Source

The current complete-document target needs a default header containing ordinary
text and two pictures. One resource named PNG actually contains JPEG bytes.
Reusing body/note paragraph conversion, immutable stories, exclusive source atoms,
history, layout and Cairo output keeps one editing authority. A raw-XML header
cache would preserve bytes without making the content editable.

For pixels, reuse the small standalone LodePNG PNG decoder/encoder and the
JPEG-only in-memory portion of stb_image. Both are pinned and vendored unchanged;
normal builds never download. LodePNG has a zlib license; stb's MIT alternative is
selected. Both can be independently built/maintained and introduce no commercial,
cloud, OS codec or vendor runtime dependency. Their notices install with optional
DOCX. Neither codec enters the public core/layout/renderer dependency surface.
Their source hashes and revisions live in the engine's third_party manifests.

Alternatives: platform imaging would require different runtime/error/codec
behavior per OS; libpng plus libjpeg-turbo would add SDK/build discovery for this
small initial profile; larger office/image frameworks would add substantial
unused behavior; a new codec implementation would duplicate mature parsing work.
No fork or translation of an upstream implementation is necessary.

## Decision and ownership

Append StoryKind::header and store one optional default repeating story binding
plus physical top distance in DocumentState. The bound story owns itself under
the body root; it never becomes a body block. Existing paragraph APIs handle
typing, formatting, Enter, local selection, Undo and shared views.

Extend the existing exclusive U+FFFC ownership contract to decoded inline images.
Each image has one after-affinity bookmark, existing AnchoredObject identity,
physical dimensions, immutable ImageData and optional accessibility text. Ordinary
deletion removes pixels/owner/atom together; Undo restores the immutable graph.
Literal U+FFFC remains ordinary text. Note numbering/navigation explicitly ignore
image owners. Floating placement on an inline image rejects.

Layout reserves image advance/ascent and stores InlineImage on the same retained
LineBox used by caret/cluster geometry. Header paragraphs are measured once; their
bottom raises the body start when necessary. Each page receives a derived physical
occurrence sharing the same canonical story. The existing raster/PDF renderer
paints Cairo-owned premultiplied surfaces cached by weak immutable pixel keys.
Writer tile comparisons include images so changed geometry cannot reuse stale ink.

Centered/right header-style tab stops are canonical rather than discarded even
when a particular paragraph contains no TAB. Named-style patches retain inheritance
and explicit empty overrides. Layout measures the following tab field, including
inline images, before determining its aligned start.

DOCX resolves each header/image by its exact part-local relationship identity,
validates internal targets/types and uses expanded XML names. It decodes signatures,
not just extensions, reporting the observed JPEG/PNG naming normalization. Export
emits a real header part/reference, standard DrawingML, local image relationships
and lossless PNG from canonical decoded pixels. Initial JPEG decoding is preserved
as pixels on later saves; original compressed bytes/names and sub-twip extents are
not canonical. Identity-equivalent transforms normalize; unsupported nontrivial
rotation/crop, floating pictures and header variants remain explicit reports.

Typelior conditional checkpoint v31 appends the binding/distance, image metadata
and aligned-tab policy, admits image atoms in the ownership list and appends the
new story enum. Historical v1-v30 documents keep their former payload profiles.
The SQLite schema is unchanged. The actual host formatting adapter admits headers;
standalone widget success alone is insufficient integration evidence.

## Qualification and limits

Typelior owns independent generated OPC/PNG fixtures, malformed/resource boundary
tests, decoded pixel/history/recovery/layout contracts, two-window physical input
and the real Application's DOCX/ribbon workflow. Private user input remains read-only
and is only rendered/edited in ignored owned output directories. ROADMAP and QUALITY
record executed results and the complete-target acceptance, rather than assuming
Word fidelity from successful import. No first/even/multiple-section header/footer,
arbitrary image effect, color-management or general Word parity claim is made.


Import bounds include both per-resource dimensions/pixels and a 64-MiB aggregate decoded RGBA budget, including repeated uses. A small compressed resource cannot cause unbounded canonical image allocations. Per-job paragraph/byte picture indexes avoid registry scans during each grapheme measurement.
