# Risks and open evidence

Current direction: ADR-019 selects a new C++ core. We therefore own the model,
layout/incremental correctness and interoperability work. Its first flat paragraph
vector copies on publication and is not yet a large-document performance solution.
Tracked text ranges, resolved styles and semantic fields are implemented. Actual
interactive carets, advanced/incremental layout, cascading styles, formats, recovery
and AI/review integration remain future work. Basic headless flow and geometry
now pass their bounded profile tests; see [current layout](docs/LAYOUT.md). Phase 2 independent HB/FT/Cairo and structure
experiments have passed; see [results](../typelior/docs/ROADMAP.md#stage2-phase-2-results-and-phase-3-entry-gate). Existing-engine risks below document research and
possible adapter/fallback choices rather than a dependency already adopted.

| Risk | Evidence / consequence | Mitigation / gate |
| --- | --- | --- |
| Treating SDK as complete editor | OpenDoc C facade omits interactive and incremental seams | Native editor-session hit-test/caret/dirty-layout probe before frontend implementation |
| Rust becomes second primary language | Book typography may need deep internal changes | Price library-consumer and engine-maintainer routes separately; bounded patch/upstream plan |
| Partial reuse creates two models | WordCraft has an existing app/shared format model bridge | Adopt one canonical model; benchmark conversion; no synchronized writable C++ mirror |
| Full relayout hurts large docs | OpenDoc SDK and WordCraft whole flow passes | Measure both; compare lower incremental OpenDoc path; profile actual stalls |
| DOCX silently loses constructs | Unknown markup and edited package preservation differ | Loss reports, source retention, package-diff corpus and guarded export behavior |
| Dutch book typography absent | No passed Dutch/EB Garamond book experiment | Register pinned font; real Dutch patterns; compare paragraph algorithms |
| Font API missing | OpenDoc Rust accepts font bytes; C wrapper does not expose them | Small upstreamable ABI addition before book qualification |
| Platform-dependent layout | System fonts, fallback and data differ | Pin layout inputs; compare all three platforms; separate logical/pixel determinism |
| WordCraft proof/font data missing | Optional external inputs skip/disable functionality | Archive data+licenses; release build requires selected data; inspect actual test coverage |
| Dependency/vendor concentration | WordCraft uses multiple storytold repositories | Archive all pinned Git deps, build offline, evaluate fork burden and shared maintenance |
| ABI/allocator errors | Multiple languages and owners | Opaque handles, upstream frees, revision checks, serial handle calls, native stress tests |
| Unsafe macro execution | Interpreter IO/FFI can escape document API | Trusted macros initially; explicit isolation/cancellation for untrusted code |
| GPL extraction changes distribution | AbiWord core GPL-2.0-or-later | Do not copy into LGPL-only component; retain as reference unless licensing direction changes |
| Independent license obligations | Writer has the explicit LGPL-2.0-only WITH FLTK-exception grant; engine/dependencies keep separate terms | Retain exact dependency grants/notices; do not extend the widget exception to third-party code |
| Scope becomes a full office suite | Broad Word-like requirements | Gate editor, typography and formats separately; no promise of arbitrary VBA or DOCX fidelity |
| Autosave races or corrupts source | Parallel persistence and old formats | Immutable revision snapshots, atomic replace, recovery history and original-byte retention |

Unresolved: whole-engine native editor ABI quality, WordCraft layout/PDF/DOCX
end-to-end results, clean-machine distributable/memory, Scheme runtime choice,
all-platform determinism and a tested ZC4 editor-payload adapter. These are explicit
next gates, not reasons to declare either engine unsuitable before testing.
