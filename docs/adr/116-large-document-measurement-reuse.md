# ADR 116: Shared resources and bounded paragraph measurement reuse

Status: implemented and qualified on Windows (2026-12-12).

## Decision and ownership

Keep the canonical document, immutable snapshots, atomic history and complete
paginator. Optimize repeated work without changing authored fonts, source order,
paragraphs or page dimensions to obtain a faster or matching result.

Engine core seals exact-owner registry indexes before publication. Copied mutable
candidates use linear lookup until validated/publication; text-only revisions
share unchanged ID-position maps across history. No reader lazily mutates an
index. Recovery admission still isolates foreign pixels, cloning each shared
resource once rather than each placement.

Exact-owner lookup also checks the actual shared control-block lifetime. Address
reuse after destruction cannot revive a copied stale index; an explicit core
contract reconstructs a candidate at the former state's exact storage address.

DOCX import decodes a package image part once. Generic binary content is accepted
only through complete bounded PNG/JPEG validation; it is not an executable or a
network capability. Standard export writes one PNG for shared immutable pixels
and independent physical placement relationships. Conditional host checkpoint v38
uses backward image-resource references and identity-checked paragraph appearance
tails, retaining historical v1..37 encoding for older feature sets.

Engine shaping shares one fully configured immutable HarfBuzz font per FontFace.
Only per-call buffers and outputs are mutable. A LayoutSession worker owns its
ParagraphCache; fixed font/options generations, source-owner checks, exact text,
style/span comparison, origin/width and cell options guard reuse. Generated fields,
markers, object-dependent atoms and float-band continuations are measured fresh.
Shared measurements never merge canonical paragraphs; copied output restores each
paragraph ID. Font replacement clears the cache and cancelled jobs cannot publish.

The 128 MiB cache payload budget excludes shared font/pixel resources and map
overhead. Equivalent paragraphs share a representative; a stable working set
avoids scan-driven LRU thrashing when content exceeds the budget. Every current
job still performs complete pagination. Incremental page reflow and incremental
transaction validation remain separate future work.

Table fitting resolves picture anchors once per operation, and border decoration
reuses widths for the same actual table extent instead of recomputing per row.
Standard export groups source bookmarks/objects by paragraph once, retaining
original Word bookmark IDs without rescanning every global object for every run.
Paragraph solid fills and automatic-spacing inheritance use the existing typed
style/line model; the native HTML default is one em, not a claim of exact Word
compatibility settings or all shading patterns.

## Make or Reuse Open Source analysis

Reuse existing C++ immutable document/history structures, standard-library maps,
HarfBuzz immutable font resources, pugixml package parsing and Cairo retained
paint. A replacement layout framework would not eliminate repeated host/registry
work and would invalidate established source/history/Word controls. Compact
private index/cache modules address the measured bottlenecks without a new
dependency or fork. The public uncached paginator remains the correctness oracle.

## Qualification

SDK 0.40 / writer 0.22 require matching static rebuilds. Host phase measurements
separate import/recovery, transaction, cold layout, worker publication and export.
Independent synthetic OPC inputs cover fill/spacing overrides and shared binary
images. Cached/cold source, line/glyph/caret and table geometry must agree before
delivery. Resource replacement, history, copied registry candidates, cancellation
and two owned native views exercise invalidation and publication.

Private originals and Word PDFs remain read-only and untracked. Full-reference
inventories, actual local timings and visual sampling limits belong in the shared
ROADMAP/QUALITY; neither a successful save nor a cache hit proves Word pagination
or physical keyboard-to-display latency.

The private campaign also retains the finite two-million-node XML cap required by
large canonical exports. Local Cairo 1.18.6 source and strict PDF inspection expose
repeated same-page XObject dictionary names. The renderer reuses Cairo through
occurrence-specific image-surface views sharing one converted backing allocation;
this avoids pixel duplication, binary patches and PDF byte rewriting. Synthetic
resource/format mutations and duplicate-key tests guard these boundaries. Actual
Release timing and remaining full-page/model work are recorded in host QUALITY;
the delivery does not claim Word latency or exact Word pagination.
