# Per-component Make or Reuse Open Source records

Date: 2026-11-27. Each record gives context/options, decision, consequences and a
revisit gate. Proposed reuse means no dependency is installed in the production
widget yet. General engine choice and licensing have separate ADRs.

Component-start update: ADR-019 now selects the independent C++ core. ADR-007's
utf8proc subset is adopted for UTF-8 validation; FLTK is used for the optional
diagnostic view. HarfBuzz/FreeType choices now have standalone source/build evidence in ADR-021/022;
production integration is still deferred. Other proposals remain future decisions. The earlier preference
for reusing whole-engine shaping/rendering must now be applied to selecting
libraries for the C++ core, not treated as adoption of a Rust engine.

## ADR-003: Native controls — reuse FLTK/fltk-css

Accepted constraint. Existing native components meet UI goals better than creating
a toolkit or embedding a browser. Reuse menus/toolbars/CSS and keep document layout
outside FLTK. Preserve current CSS behavior. Revisit only a demonstrated missing
native control, which should be a separate reusable widget repository.

## ADR-004: Text shaping — reuse the engine's shaper

Proposed. Options: Parley/Harfrust or WordCraft's fonts path already in an engine;
HarfBuzz for a separate C++ path. Reuse existing shaping to avoid inconsistent
metrics. Do not implement OpenType or add a parallel C++ shaper without a gap.
Gate: complex scripts, clusters, variable fonts and rendering/PDF glyph agreement.

## ADR-005: Fonts — reuse engine font storage/metrics

Proposed. Prefer existing parser/rasterizer over adding FreeType unconditionally.
FreeType remains an FTL-license candidate for a missing C++ facility. Extend the
native font-registration seam first; pin bytes and retain font notices. Gate:
EB Garamond and fallback/embedding tests on all platforms.

## ADR-006: Rendering/PDF — reuse engine output

Proposed. Reuse positioned glyphs, renderer and PDF export together. Cairo is a
candidate only if the selected output path lacks a required facility. No duplicate
layout in FLTK drawing code. Gate: text extraction, embedding, links, images,
display/export agreement and profiling of page bitmap versus display-list painting.

## ADR-007: Unicode — reuse existing engine libraries

Proposed. ICU/subsets, utf8proc, libunibreak and FriBidi cover different functions;
utf8proc is not a full replacement for bidi/shaping/line breaking. Avoid adding a
second Unicode stack by default. Gate: explicit offset conversion and script corpus.

## ADR-008: Spelling — evaluate engine proofing before Hunspell

Proposed. Reuse an existing offline engine facility; use Hunspell if compatibility
or dictionary quality is inadequate. No custom spelling engine. Code and Dutch data
need separate licenses and size inventory. Gate: spelling/suggestions, language
switching and personal dictionary roundtrips with no network requirement.

## ADR-009: Hyphenation — reuse patterns/library, extend integration

Proposed. libhyphen or a validated existing Rust pattern implementation is preferable
to inventing linguistic rules. Neither engine's current build proves Dutch behavior.
Gate: licensed pinned Dutch data, compounds/exceptions, paragraph optimization and
book goldens. Add an upstream seam rather than a second paginator when possible.

## ADR-010: XML — reuse engine parser; pugixml for C++ adapters

Proposed. Engine formats already use XML parsers. Only add pugixml for actual
application adapters requiring C++ DOM manipulation. Avoid a handwritten parser.
Gate: namespace preservation, hostile input limits and deterministic serialization.

## ADR-011: ZIP — reuse engine packaging; compare libzip/miniz for gaps

Proposed. Do not duplicate DOCX packaging in the frontend. For a standalone C++
preservation tool, libzip is the fuller candidate and miniz the compact subset.
Gate: ZIP64, entry/decompression limits, relationship/part retention and measured size.

## ADR-012: Scheme — reuse an embedded runtime

Proposed. Compare s7 and Chibi first; CHICKEN/Gambit remain alternatives. No language
implementation is authorized. Chibi is a useful first standard-Scheme embedding
experiment; final selection waits for build/GC/cancellation/size measurements.
Gate: one macro transaction, clean unwind, ownership and explicit IO capabilities.

## ADR-013: Persistence — reuse application SQLite and atomic snapshots

Accepted boundary, implementation deferred for writer. Anathrion retains SQLite and
its existing encryption/IDs/schema. The generic writer exports revision-consistent
content; application services own autosave/history. No new database architecture.
Gate: crash recovery and concurrent save/edit tests without real patient data.

## ADR-014: Legacy ZC4 — implement a compact application adapter

Accepted boundary, not implemented here. Reuse actual ZC4 decoding rules/source and
existing codecs, then map supported content into the engine. Preserve raw unknown
payloads. No generic widget dependency on Qt or patient schema. Gate: synthetic old
payload fixtures, documented versions and no unproven destructive rewrite.

## ADR-015: Review and multiview — reuse engine operations, extend native seam

Proposed. Existing comments/revision models are preferable to a separate annotation
store. Share one document and undo authority; views retain independent interaction
state. Missing C access justifies an upstream bridge extension before a fork.
Gate: cross-window anchor transforms, accept/reject and undo for text/format changes.

## ADR-016: Word behavior — optional differential testing

Accepted research method. Reuse published format specifications first; minimal
synthetic behavior probes close ambiguous gaps. Word is optional and never a build
or runtime dependency. Do not copy proprietary implementation or invent an engine
from decompiler output. Gate: versioned fixture, expected behavior and independent
open source regression. See interoperability.md.

## ADR-017: VBA migration — reuse extraction/parsers, bounded translator

Proposed. Investigate oletools/ANTLR grammars rather than write OLE/parser code.
Translator is a separate optional tool with a supported subset and diagnostics.
No arbitrary COM or VBA compatibility promise. Gate: provenance/license check,
semantic test suite and explicit unsupported constructs; never run imported macros.

ADR-004/005 are superseded for the native path by ADR-021/022; ADR-006 is refined
by ADR-023. Headless integration evidence is maintained in Typelior.

ADR-007 is updated by ADR-025 (utf8proc 2.12/Unicode 18). ADR-006/023 now have
Cairo selection evidence in ADR-026. ADR-027 records the structural probe's storage
decision. These updates do not make experimental renderer/graph types public APIs.

ADR-028/029 now adopt FriBidi/libunibreak for the optional basic paragraph layout
component after independent static builds/conformance. They do not replace
utf8proc graphemes or add dependencies to ordinary core/view/shaping consumers.
