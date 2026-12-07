# ADR-019: Start an independent C++ document component

Status: accepted direction; first document module implemented, full layout/editor
still pending. Supersedes ADR-001's whole-engine adoption direction, not its source
research or measured results.

Context: Hans wants an understandable, independently maintainable native component,
with professional typography, familiar document semantics and Scheme/AI co-writing.
The OpenDoc C-ABI proof and WordCraft headless tests have established real reuse
options and exposed integration/model/layout gaps. The owner now chooses a new C++
core, using Word as a reference for validated behavior.

Decision: develop a headless C++ document/model/operation/layout core with optional
FLTK views. Word is a behavioral reference, alongside public format documentation
and source/behavior evidence from open source engines. Word's alleged legacy burden
is a hypothesis, not an established architectural finding. Compatibility quirks
enter only as named, tested profile rules; a book profile can choose better output.

Make or Reuse Open Source still applies to each facility. Do not write font shaping,
Unicode, XML, ZIP, PDF or Scheme implementations when a suitable library exists.
Existing engines remain sources of lessons/tests and candidates for bounded adapters;
Rust component reuse is permitted, but no blanket Rust-to-C++ port is selected.
Any copied implementation retains its source/license obligations. No Word-derived
decompiled code enters this component. No Word decompilation has been performed.

First implementation: immutable paragraph snapshots, copy-on-write text edits,
structural split/join, atomic transaction publication, bounded shared undo/redo,
owner-thread commands and concurrent snapshot readers. UTF-8 decoding reuses
utf8proc 2.11.0 at d7bf128df773c2a1a7242eb80e51e91a769fc985 (MIT/Unicode data terms).
The FLTK target is explicitly a read-only diagnostic paragraph viewport, not the
planned paginated word-processing surface. It validates shared ownership/lifetimes.

AI integration: providers belong to the host. Generation reads a frozen revision;
applying a proposal uses the same atomic commands as user/macro edits and requires
the expected revision. A conflict rejects the action before invocation. Grouped
undo is present; AI generation, proposal UI, streaming and tracked author/review
metadata are future work. No account, service or network dependency is introduced.

Consequences: we own document semantics and layout correctness. First vector copies
are O(paragraph count); this is not yet an incremental performance result. Before
full frontend work, prove shaping/layout, logical anchor transforms, large-document
incremental=fresh equality and the book fixture. Preserve previous engine probes
as evidence/fallbacks. Full Word compatibility and a stable public ABI are not claimed.

Follow-up: [ADR-025](025-unicode-data-profile.md) upgrades the current qualified
Unicode dependency to utf8proc 2.12.0/data 18. The original pin above describes the
first implementation. Phase 2 foundation/research gates are now complete within
scope; see [current results](../../../typelior/docs/ROADMAP.md#stage2-phase-2-results-and-phase-3-entry-gate).
