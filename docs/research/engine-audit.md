# Document-engine source audit

Historical engine-selection recommendation below is superseded by owner-directed
[ADR-019](../adr/019-native-cpp-component.md): an independent C++ component. The
source findings and actual tests remain valid evidence; no blanket engine port or
relicensing is implied. See root API.md for the implemented foundation.

Audit date: 2026-11-27. Conclusions below concern the pinned revisions, not arbitrary
future releases. Read-only checkouts are under `build/research`; no upstream edits,
commits or PRs were made. Counts include tests/generated source where tracked;
they are physical lines, not executable-code estimates or deployment sizes.
See [raw inventory](source-inventory.json) and [probe](../../poc/README.md).

| Project | Audited revision | C/C++/Rust/header lines | Tracked bytes |
| --- | --- | ---: | ---: |
| OpenDoc | `106345bc5d5f2ac370d2ad4eafa360400911b759` | 541,835 | 94,361,141 |
| CasualOffice/Core | `8a72f1b22fcb66d369a0e04c3ca72732e61a779e` | 78,281 | 17,370,162 |
| WordCraft | `72ca96a27c795d6289775f6c12954c2cdbd62908` | 370,655 | 35,948,377 |
| AbiWord | `6940426ea7fd3810f1aa5477fa93c2d4278dea7d` | 686,889 | 52,116,303 |

Whole-repository figures include facilities we would not link. WordCraft's separate
craft-libs dependency is **not** included; a smaller checkout is not proof of a
smaller engine. AbiWord's pinned mirror commit is from 2023; source age alone is
not grounds to reject it. Source size, artifact size and resident memory differ.

## OpenDoc

- [Workspace](https://github.com/CasualOffice/opendoc/blob/106345bc5d5f2ac370d2ad4eafa360400911b759/Cargo.toml): Apache-2.0, Rust, separate model/edit/layout/render/import/export crates.
- [Native facade](https://github.com/CasualOffice/opendoc/blob/106345bc5d5f2ac370d2ad4eafa360400911b759/crates/opendoc/Cargo.toml): browser-free dependency graph; WASM is optional. It does not require the web frontend.
- [C header](https://github.com/CasualOffice/opendoc/blob/106345bc5d5f2ac370d2ad4eafa360400911b759/crates/opendoc-ffi/include/opendoc.h): ABI version 1, opaque document/buffer owners, explicit free functions, JSON calls. `extern "C"` supports direct C++ consumers. No separate C++ implementation/wrapper was found among tracked C/C++ source files.
- [FFI implementation](https://github.com/CasualOffice/opendoc/blob/106345bc5d5f2ac370d2ad4eafa360400911b759/crates/opendoc-ffi/src/lib.rs): catch-unwind boundary, thread-local coded diagnostics, live handle registries. Inputs are borrowed for each call; outputs require engine frees. Valid pointers/lengths remain a caller obligation; same-handle concurrent calls are forbidden. A registry does not make arbitrary pointers or races safe.
- [FFI build](https://github.com/CasualOffice/opendoc/blob/106345bc5d5f2ac370d2ad4eafa360400911b759/crates/opendoc-ffi/Cargo.toml): staticlib and cdylib. It unconditionally enables PDF import, bringing hayro and image/codec work even for hosts primarily editing DOCX. Consider an upstream feature switch after measuring.
- [Model v1](https://github.com/CasualOffice/opendoc/blob/106345bc5d5f2ac370d2ad4eafa360400911b759/crates/casual-doc-model/src/v1/document.rs): validated semantic document, block tree and definitions. The simpler root schema-v0 file must not be mistaken for the complete current model.
- [SDK edit path](https://github.com/CasualOffice/opendoc/blob/106345bc5d5f2ac370d2ad4eafa360400911b759/crates/opendoc/src/edit.rs): batches lower to engine operations, collect inverses, rollback in reverse order; no whole-model copy is required for batch rollback. Public character offsets are Unicode scalars converted to UTF-8 bytes.
- [Incremental layout](https://github.com/CasualOffice/opendoc/blob/106345bc5d5f2ac370d2ad4eafa360400911b759/crates/casual-doc-layout/src/incremental.rs): actual dirty tracking, galley cache, repagination/stabilization and viewport APIs. Complete dirty reports enable cheaper reuse; incomplete hints can cause document-wide hash work.
- [SDK layout](https://github.com/CasualOffice/opendoc/blob/106345bc5d5f2ac370d2ad4eafa360400911b759/crates/opendoc/src/document.rs): `layout()` clones the model/resource map into a cached ViewerDocument; `page_count()` explicitly documents O(document) after edits. [Viewer](https://github.com/CasualOffice/opendoc/blob/106345bc5d5f2ac370d2ad4eafa360400911b759/crates/opendoc-viewer/src/lib.rs) excludes caret, selection, hit testing and incremental relayout by design. The editor bridge is a real missing native integration task.
- [Shaping](https://github.com/CasualOffice/opendoc/blob/106345bc5d5f2ac370d2ad4eafa360400911b759/crates/casual-doc-layout/src/shape.rs) uses Parley, bidi and positioned glyphs; calls `break_all_lines` or a float-aware loop. No verified book-level optimal-break or Dutch automatic-hyphenation result yet.
- [Save reports](https://github.com/CasualOffice/opendoc/blob/106345bc5d5f2ac370d2ad4eafa360400911b759/crates/opendoc/src/report.rs) distinguish mapped/degraded/omitted and preserved/blocked/rejected. Exact unchanged save, preserve-when-safe and semantic save are different contracts, not unconditional lossless roundtripping.
- [Font code](https://github.com/CasualOffice/opendoc/blob/106345bc5d5f2ac370d2ad4eafa360400911b759/crates/casual-doc-layout/src/fonts.rs) embeds multiple font families with separate Apache/OFL assets. Native bundles remain enabled even with WASM-only font-size features. Rust RenderOptions accepts font bytes, but the current C `open` sets `fonts: Vec::new()` and exposes no font registration call. EB Garamond therefore needs a bridge extension; system-font fallback is not the deterministic substitute.
- [PDF embedding](https://github.com/CasualOffice/opendoc/blob/106345bc5d5f2ac370d2ad4eafa360400911b759/crates/casual-doc-pdf/src/font.rs) and glyph mapping exist in source; synthetic exported PDF inspection is separate from comprehensive book/PDF acceptance.

The existing C dispatcher reaches text, paragraphs/tables, styles, comments,
revisions, edit batches/undo, page count, rendering and save reports. It does not
reach interactive editor state, viewport damage or custom fonts. Scheme can call
the C API through our command bridge without exposing Rust types or GC ownership.

## WordCraft

- [Workspace](https://github.com/storytold/wordcraft/blob/72ca96a27c795d6289775f6c12954c2cdbd62908/Cargo.toml): MIT OR Apache-2.0; Rust workspace with separate doc, fonts, layout, engine, DOCX and PDF crates. Several functions moved into pinned [craft-libs](https://github.com/storytold/craft-libs/tree/0b8bbaf4c842da2d47de7b3fddd7170ba6115541). That dependency must be archived and maintained too.
- [Model](https://github.com/storytold/wordcraft/blob/72ca96a27c795d6289775f6c12954c2cdbd62908/crates/doc/src/lib.rs): paragraphs/tables and secondary stories, styles, media, notes, comments/revisions. Blocks/styles/numbering use Arc sharing and copy-on-write, useful for undo/snapshots. Positions use structural paths plus byte offsets; stable live ranges still need operation-driven rebasing.
- [Engine](https://github.com/storytold/wordcraft/blob/72ca96a27c795d6289775f6c12954c2cdbd62908/crates/engine/src/lib.rs): Session and command registry separate from egui, including parameter descriptions and mutation flags. It includes application services/preferences/IO, so reuse of the whole Session is broader than importing a minimal model/layout crate. No exported C ABI was found in the inspected engine/model/layout sources.
- [Paragraph cache](https://github.com/storytold/wordcraft/blob/72ca96a27c795d6289775f6c12954c2cdbd62908/crates/layout/src/cache.rs): keys incorporate paragraph revision, width, fields, tables, notes, exclusions, proofing and other layout inputs; Arc-shared layouts and hit/miss counters are concrete reusable facilities.
- [Whole layout](https://github.com/storytold/wordcraft/blob/72ca96a27c795d6289775f6c12954c2cdbd62908/crates/layout/src/lib.rs): whole-document flow passes with bounded retries for totals, note numbering and float wrapping. Paragraph caching is not proof of localized incremental pagination.
- [DOCX facade](https://github.com/storytold/wordcraft/blob/72ca96a27c795d6289775f6c12954c2cdbd62908/crates/docx/src/lib.rs) delegates to craft-docx and maps between craft-wordmodel and WordCraft's app model. There is already a conversion seam; inspect its fidelity/copy cost before placing another canonical model above it.
- [Actual DOCX parser](https://github.com/storytold/craft-libs/blob/0b8bbaf4c842da2d47de7b3fddd7170ba6115541/crates/docx/src/lib.rs) has bounded parsing and explicitly describes skipped unknown markup. [Kept XML](https://github.com/storytold/wordcraft/blob/72ca96a27c795d6289775f6c12954c2cdbd62908/crates/doc/src/kept.rs) provides fingerprint-based preservation, especially for format paths using it. Its presence does not prove arbitrary DOCX preservation after edits. Require actual package-diff tests.
- [PDF crate](https://github.com/storytold/wordcraft/blob/72ca96a27c795d6289775f6c12954c2cdbd62908/crates/pdf/Cargo.toml) uses craft-pdf/Krilla and layout/font data. Embedded subsets/selectable text are intended facilities; no equivalent exported-PDF comparison has yet been completed for WordCraft in this audit.
- [Proofing data build](https://github.com/storytold/craft-libs/blob/0b8bbaf4c842da2d47de7b3fddd7170ba6115541/crates/proof/build.rs) uses CRAFT_I18N_DIR. Dutch hyphenation depends on obtaining/versioning the data and licenses; an absent-data build must not be treated as a proof of working Dutch typography.

Measured here: the model crate built without the GUI and **329 upstream unit tests
passed** on Windows/MSVC. With pinned language data the separate headless layout
suite passed **827 tests, zero failures, 2 ignored**. The initial data-free build
failed three hyphenation-dependent tests; those disappeared with the project's
specified data. This is unit/regression evidence, not full DOCX/book qualification.
Both ignored text-box-warp performance tests were then run explicitly and passed.
Cargo nevertheless fetched egui/winit/other workspace Git sources during locked
resolution; build-time fetching and linked runtime dependencies are different.
No FLTK/Scheme C bridge has been built for WordCraft yet.

### Additional WordCraft source findings

Additional WordCraft findings: [multiple views](https://github.com/storytold/wordcraft/blob/72ca96a27c795d6289775f6c12954c2cdbd62908/crates/engine/src/session/views.rs)
have take/put/copy APIs and share document/undo. When a revision changed, `put_view`
clamps positions and drops stale derived interaction state. This is not evidence
of operation-transformed anchors staying attached to the same text. Test insertion
before another window's caret explicitly.

[Line breaking](https://github.com/storytold/wordcraft/blob/72ca96a27c795d6289775f6c12954c2cdbd62908/crates/layout/src/para/lines.rs)
scans clusters until a line fills, then wraps at available opportunities;
[hyphenation](https://github.com/storytold/wordcraft/blob/72ca96a27c795d6289775f6c12954c2cdbd62908/crates/layout/src/para/justify.rs)
uses per-run language/proofing data. These paths do not establish paragraph-wide
Knuth-Plass optimization. The audited default proof-data list has no Dutch entry;
Dutch data/integration needs an explicit test or extension.

## CasualOffice/Core

The [C API source](https://github.com/CasualOffice/core/blob/8a72f1b22fcb66d369a0e04c3ca72732e61a779e/ffi/c/src/lib.rs)
explicitly lists transactions, edit operations and selection/cursor as TODOs and
disclaims cross-version ABI stability. It exposes open/create/export/basic reads.
Its C static/shared library built successfully with the lockfile on Windows.
[Layout](https://github.com/CasualOffice/core/blob/8a72f1b22fcb66d369a0e04c3ca72732e61a779e/crates/s1-layout/src/engine.rs)
has block caching but explicitly advisory dirty-page support and full pagination.
The text crate uses rustybuzz, fontdb, bidi/linebreak libraries and hyphenation
with US-English data enabled; that is not Dutch-hyphenation acceptance.
Apache-2.0 and modular crates permit reuse in the proposed licensing configuration.
It is smaller but requires more binding/editor work than OpenDoc.

## AbiWord: C++ extraction investigation

The [piece table](https://github.com/AbiWord/abiword/blob/6940426ea7fd3810f1aa5477fa93c2d4278dea7d/src/text/ptbl/xp/pt_PieceTable.h)
has real undo/redo and atomic groups. [PD_Document](https://github.com/AbiWord/abiword/blob/6940426ea7fd3810f1aa5477fa93c2d4278dea7d/src/text/ptbl/xp/pd_Document.h)
and [FL_DocLayout](https://github.com/AbiWord/abiword/blob/6940426ea7fd3810f1aa5477fa93c2d4278dea7d/src/text/fmt/xp/fl_DocLayout.h)
are concrete reusable-looking boundaries. However, [layout implementation](https://github.com/AbiWord/abiword/blob/6940426ea7fd3810f1aa5477fa93c2d4278dea7d/src/text/fmt/xp/fl_DocLayout.cpp)
uses FV_View, XAP_App preferences/embedding managers and frame data. GR_Graphics
also owns shaping/metrics/platform-font responsibilities, not merely drawing.

[libabiword.h](https://github.com/AbiWord/abiword/blob/6940426ea7fd3810f1aa5477fa93c2d4278dea7d/src/wp/main/gtk/libabiword.h)
includes abiwidget and Unix table widgets: the existing library API is GTK-facing,
not a clean headless/FLTK document SDK. [configure.ac](https://github.com/AbiWord/abiword/blob/6940426ea7fd3810f1aa5477fa93c2d4278dea7d/configure.ac)
selects platform toolkits and includes GLib, libgsf, FriBidi, wv and XSLT, plus
toolkit-specific Cairo/Pango/GTK dependencies. A Win32 port exists; that alone
does not establish matching cross-platform typography. DOCX is a separate plugin.

The inspected core headers are GPL-2.0-or-later. They cannot simply be copied into
an LGPL-only engine. A GPL combination or different permission would be a separate
licensing decision. No extraction was built: evidence supports **possible but
substantial fork**, not a ready small C++ library. C++ is a preference at comparable
quality, not a reason to ignore these concrete costs.

## Direct comparison and recommendation

Additional candidates: [ONLYOFFICE and Euro-Office source screening](onlyoffice-eurooffice.md).
Their native core does not contain the entire interactive editor: significant
model/layout behavior remains in sdkjs; an existing browserless JS/native seam
is a distinct possible integration route.

### Provenance qualification: OpenDoc and ONLYOFFICE

OpenDoc explicitly studies ONLYOFFICE behavior and source structure. Its pinned
[source findings](https://github.com/CasualOffice/opendoc/blob/106345bc5d5f2ac370d2ad4eafa360400911b759/docs/157-ONLYOFFICE-LARGE-DOCUMENT-AND-FOLDING-SOURCE-FINDINGS.md)
identify SDK/UI revisions and state that no code was taken. Its
[interaction comparison](https://github.com/CasualOffice/opendoc/blob/106345bc5d5f2ac370d2ad4eafa360400911b759/docs/174-ONLYOFFICE-UX-BEHAVIOUR-COMPARISON.md)
also describes direct source/behavior study. Rust command code cites ONLYOFFICE
identifiers and expected behavior. This establishes significant reference influence;
it does not by itself establish a code fork or prove absence of derived code.

The project's own organization profile describes OpenDoc as a new Rust successor
to Casual Docs. The older CasualOffice/docs repository instead identifies its
editor as a fork of eigenpal/docx-editor. These are distinct repositories.
The Apache-2.0 declaration and NOTICE are upstream licensing statements, not an
independent code-provenance audit. Our architecture/build tests do not establish
legal provenance. Before copying/porting implementation, trace the selected modules'
history and sources; do not infer independence merely from Rust or a root LICENSE.

### Architecture and scenarios

| Criterion | OpenDoc | WordCraft |
| --- | --- | --- |
| GUI independence | Native SDK graph independent of web UI | Model/layout independent of egui; Session includes app services |
| Immediate C++ use | Existing C ABI, static linking supported | Must write a small Rust C-ABI crate |
| Interactive geometry | Lower editor/layout facilities require native exposure | Layout crate separates hit testing, caret geometry, navigation and selection rectangles; C exposure still needed |
| Semantic model | Validated v1 tree, IDs, definitions, operations | Story/block model, Arc snapshots, broad object types |
| Incremental work | Real lower-level repagination; public SDK bypasses it | Paragraph caching; whole-document pagination passes |
| Professional typography | Shaping exists; book optimizer/Dutch tests unproven | Shaping/proofing paths; book/Dutch quality unproven |
| Review | Comments/revisions and edit commands exposed in C dispatcher | Review model/commands exist; native bridge absent |
| DOCX preservation | Distinct save modes plus loss reports | Shared parser/model bridge; preservation needs direct tests |
| Fonts/PDF | Native bundled fonts; C custom-font seam missing | Separate fonts/PDF crates; language/font data packaging needed |
| Maintenance | Apache-2.0, many internal crates; bridge extension needed | MIT/Apache, external craft-libs graph; bridge and versioning needed |
| What ran locally | C++ static ABI, edit/review roundtrip, PDF/PNG and timing probe | 329 model + 827 active layout tests; pinned language data required |

The existing C ABI is an integration head start, **not** proof that OpenDoc is the
better interactive editor engine. WordCraft's `layout::hit` and per-window Session
facilities deserve an equivalent native editor probe. Its clamp-on-revision behavior
is a specific range-tracking gap to test, rather than grounds to discard the engine.

| Scenario | Main benefit | Main cost/risk | Recommendation |
| --- | --- | --- | --- |
| Whole existing engine | Reuses model, IO, review and layout invariants together | Missing native editor seams; layout quality still must pass corpus | First candidate path; OpenDoc quickest integration experiment |
| Partial Rust reuse | Select formats/model/shaping without full application | Models may not match; extra conversions/duplicated invariants | Keep as fallback, especially WordCraft craft-* crates |
| Engine fork | Can expose incremental editing and add typography | Rust becomes a primary maintenance language; merge/CI burden | Only after a measured native editor/typography gap and bounded patch plan |
| Own C++ engine | Homogeneous app/core language, complete control | Rebuilds pagination, formats, review, anchors and rendering correctness | Do not choose before existing-engine editor/book probes fail |

Recommendation: retain **OpenDoc and WordCraft** on the shortlist. Use OpenDoc's
existing C ABI to validate integration now; compare WordCraft with the same corpus
before selecting a production engine. For OpenDoc, ask whether we can upstream a
small editor-session/custom-font ABI rather than maintain a perpetual fork. If
typographic work requires pervasive internals changes in either Rust engine, price
that as Rust engine development, not as merely consuming a library. AbiWord is a
valuable architectural/reference implementation, but the source does not support
calling its extraction cheaper or more LGPL-compatible than the Rust routes.

No measured evidence yet establishes equivalent overall quality between these
engines. Therefore the C++ tie-break preference does not currently choose a winner.
See [roadmap](../../../typelior/docs/ROADMAP.md#shared-implementation-roadmap--three-levels) for the remaining decision gates.

All ten requested root design documents and the component ADRs are present. This
delivery is source research and a working small proof; it does not select a
production engine or claim a completed native editor.
