# Implementation roadmap — three levels

Structure: **phase -> work package -> concrete action/acceptance**. Current
direction is [ADR-019](docs/adr/019-native-cpp-component.md): an independent C++
component, UTF-8 throughout, native FLTK views, Scheme and optional AI co-writing.
Make or Reuse Open Source applies to every selected facility. Word is a reference
for declared behavior; building, using and mandatory tests remain independent of it.

Product focus is writing, document structure, typography, review and publishing.
Native shape drawing, SmartArt, flowchart/diagram design, chart authoring and 3D/
presentation tools are outside the core plan, not deferred required milestones.
Keep externally produced illustrations and layout text boxes in scope. Future
import preservation/loss reporting remains an explicit compatibility obligation.
See the [scope refinement](../typelior/docs/INTERFACE-CAPABILITIES.md#product-focus).

Phases 1 and 2 are complete within their stated foundation/research scope. Phase 3
is complete for the initial basic body profile and native viewport; later phases
remain planned. [Evidence and limits](../typelior/docs/PHASE2-RESULTS.md).
Small early probes of tables/floats/notes/review prevent the simple prototype from
hardcoding assumptions that make the full processor impossible. They are not an
attempt to finish all those features before basic editing works.

## Book typography: initial package delivered (2026-12-02)

- [x] Expanded/condensed character spacing in points, with canonical inheritance,
  mixed/typing state, undo and compatible recovery.
- [x] Shared shaping/cluster advances, carets, line wrapping and screen/PDF
  geometry, with focused synthetic book-layout and existing table regressions.
- [x] Separate horizontal text scale and custom raise/lower properties; authored
  kerning/point threshold rather than assuming default shaping is the full feature.
- [ ] Font-aware OpenType ligature/figure/stylistic options after the core properties.

Tracking is required for practical book composition. These are engine capabilities,
not an empty Advanced settings tab. See [style scope](../typelior/docs/STYLE-CAPABILITIES.md).

## Progress at a glance

Last updated: **2026-12-02**. Current position: phases 1 and 2 are complete within
their stated scope; **3.1 is complete for the initial basic body-text profile**. Canonical topology,
shaping, paragraph bidi/fallback, line/page flow and geometry queries are implemented.
**3.2 is complete for the initial native body-text viewport. 4.1 is in progress:**
basic editing, selected-character fonts, managed paragraph styles, shared windows and automatic
recovery are implemented; platform
IME/system-clipboard qualification and navigation refinements remain open. [Exact scope](docs/LAYOUT.md).

This is the shared roadmap for Turjan++, fltk-writer and Typelior. The standalone
turjan-docengine repository owns the engine, fltk-writer owns native widgets, and
Typelior owns application workflows/storage and integration/reference experiments.
Detailed evidence is in [phase 2 results](../typelior/docs/PHASE2-RESULTS.md).

The first part of 6.1 is delivered: editable rectangular tables, story-local cell
commands/navigation, atomic history, equal-column whole-row pagination and matching
screen/PDF geometry. Owned image resources/history/recovery are also implemented.
Selected-range family/size/B/I formatting is delivered. Next work pairs usable
insertion controls with richer text and table properties; inline image layout/input remains a major next slice.
See the [insertion/formatting capability map](../typelior/docs/INTERFACE-CAPABILITIES.md).
This work overlaps
remaining 4.1/4.2 qualification; floating wrap, merged/split rows and advanced styles
remain later. [Evidence and limits](../typelior/docs/PHASE4-PROGRESS.md#first-editable-rectangular-tables-2026-11-29).

| Phase | Status | Delivered or next result |
| --- | --- | --- |
| 1. Component foundation | Complete | Atomic UTF-8 document, snapshots/history, diagnostic shared views and installed packages |
| 2. Model contracts/reference tests | Complete within model/research scope | Tracked ranges, resolved styles/page inputs, bookmarks/fields, qualified dependency probes and Word references |
| 3. Headless layout/paginated view | Complete for initial basic body profile | Canonical topology/layout, shared background worker, native page painting/scroll/zoom/selection and independent bitmap/PDF/screen proof |
| 4. Usable editor/interoperability | 4.1 in progress | Native basic text commands/caret, shared windows, Office chrome and SQLite recovery implemented; platform input qualification remains open; 4.2 DOCX/AI planned |
| 5. Incremental layout/book typography | Planned | Measured incremental behavior, Dutch book rules and qualified book PDF output |
| 6. Rich objects/review | 6.1 in progress | Initial editable rectangular tables and owned image resources delivered; inline image layout/input, rich tables/floats, secondary stories and review remain open |
| 7. Scheme/AI programmability | Planned; stale-write rejection implemented | Shared document commands for Scheme and optional AI providers |
| 8. Anathrion/release qualification | Planned | ZC4 adapter, preserved SQLite compatibility, portability and distribution qualification |

Completed research does not mean the corresponding production feature exists.
Initial native text-caret editing is implemented. The engine has an optional bounded
DOCX import/export component (SDK 0.20.1) and Typelior opens and saves DOCX files;
there is no Scheme runtime or AI provider yet. The native paginated viewport is implemented. Basic headless
pagination is implemented; rich-object layout is still later work. No Word parity or performance target is
claimed as achieved.

## 1. Reusable component foundation — implemented

### 1.1 Canonical C++ document

- UTF-8 validation, stable paragraph IDs, explicit paragraph split/join and LF soft
  breaks; atomic edits, shared immutable snapshots and bounded undo/redo.
- Acceptance achieved: failed batches publish nothing, old snapshots stay valid,
  undo creates a new revision and IDs are not reused after undo/rollback.

### 1.2 Views and async boundary

- Two diagnostic FLTK views share one model with independent paragraph selections.
  Version-checked proposals reject stale AI/background writes before invocation.
- Acceptance achieved: native lifetime/shared-state contracts, headless build,
  installed core/view consumers and per-source/API documentation on Windows.
  At the phase 1 milestone there was no text caret, shaping/layout adapter,
  pagination or AI generator. Later phase 3 additions are recorded below.

## 2. Model contracts and reference tests — scoped gates complete

### 2.1 Positions, styles and layout inputs

Implemented: tracked ranges, affinity, insert/delete/split/join/append maps with
exact undo/redo, utf8proc grapheme boundaries, whole-paragraph resolved formatting
with group provenance, and page setup in twips. Tests exercise combining marks,
emoji ZWJ/modifiers/flags, rollback, late registrations and physical input validation.
At that model milestone, character runs, a cascading stylesheet and a text caret
were not implemented; subsequent viewport/character deliveries are recorded below.

- [x] Implement stable live ranges with insertion affinity and transforms through edits,
  split/join and undo. Keep UTF-8 byte coordinates distinct from grapheme clusters.
- [x] Introduce the initial resolved character/paragraph style model and provenance;
  define page measures and font identity independently of FLTK screen pixels.
- [x] Add revisioned bookmark/field definitions and pure REF/PAGEREF/PAGE/NUMPAGES
  evaluation. Test anchor transforms, missing targets and stale layout contexts.
- [x] Align utf8proc/HarfBuzz data on Unicode 18; qualify utf8proc 2.12.0 and expose
  the actual data version through unicode_version() (ADR-025).
- Acceptance achieved: an edit before another view's range preserves its logical text;
  combining characters/emoji stay intact; paragraph breaks and soft breaks differ.

### 2.2 Reference corpus and reuse decisions

Implemented/evidenced: six reproducible synthetic DOCX inputs and a Word capture
protocol in Typelior; the host-owned recovery contract in docs/RECOVERY.md; pinned
HarfBuzz 15.2.0 and FreeType 2.15.0 source inspection, independent static builds and
a passing headless font/shaping probe in Typelior (ADR-021/022). These libraries
are selected for the next adapter, not linked into ordinary production targets yet.

Completed: Cairo 1.18.6 positioned image/PDF proof (ADR-026, 2/2); table/float/
linked-frame/note/review structural research (ADR-027, 1/1); Unicode 18 alignment
with utf8proc 2.12 (ADR-025, upstream 9/9); six successful Word DOCX/PDF captures
with independent checks of seven PDF pages and an offline metadata baseline.
These are bounded research results. A cascading stylesheet and mixed character
runs remain model extensions; production topology, shaping and layout follow in
phase 3. No table editor, paginator or writer DOCX roundtrip is claimed.

- [x] Create minimal synthetic fixtures for paragraph spacing, tabs, page breaks,
  styles and Unicode; record Word version/fonts/settings where used as reference.
- [x] Capture all six fixtures with Word 16.0.20625: six DOCX copies and seven PDF
  pages. Independently verify Word self-roundtrip text, page counts/dimensions and
  inspect rendered previews. Add offline source-hash-bound metadata regression.
- [x] Select/pin shaping, font and rendering/PDF libraries through source-backed ADRs
  and independent static-build proofs: HarfBuzz, FreeType and Cairo (ADR-021/022/026).
- [x] Prototype table cells, an anchored float, linked text boxes, a separate note
  and a review-like range. Demonstrate why external topology breaks undo and record
  the canonical storage decision (ADR-027).
- [x] Define the host-owned recovery/snapshot serialization contract. The actual
  storage adapter and crash-recovery tests remain phase 4 work.
- Acceptance achieved: each fixture has an expected result and a source/rationale. Selected
  libraries build independently with documented licenses and no mandatory services.

## 3. First headless layout and paginated view

Status: **3.1 basic body-text profile and 3.2 native viewport delivered; 4.1 in progress**. See
[the exact profile/limits](docs/LAYOUT.md) and [current evidence](../typelior/docs/PHASE3-PROGRESS.md).
A native read-only paginated viewport is implemented; text-caret editing and general
Word/rich-object compatibility remain later work.

### 3.1 From text to positioned lines

- [x] Integrate ordered story/block topology into canonical DocumentState and the
  same snapshot/undo authority (ADR-027). Table cells, linked text-box flows, notes
  and anchored image geometry share atomic history with text.
- [x] Test structural rollback, ownership, cascade deletion, anchors, immutable
  readers and compatibility with paragraph/field APIs in Typelior.
- [x] Qualify source/installed packages for the new public topology API: Typelior
  5/5 in each mode, standalone core scenarios 2/2, core/view consumers 1/1 each.
- [x] Add the optional installed fltk-writer::shaping adapter: owned immutable
  font bytes, directed glyph runs and physical twip metrics; pinned-font tests 1/1.
- [x] Add paragraph bidi/basic script itemization and explicit style/font bindings
  with whole-grapheme fallback. Reuse FriBidi 1.0.18 (Unicode 18) and libunibreak
  8.0.1 (Unicode 17 line profile), qualified through ADR-028/029.
- [x] Implement greedy line flow, grapheme emergency breaks, LTR tabs/soft breaks,
  indents/alignment/spacing, word-space justification and basic automatic/explicit
  page flow. Unsupported rich layout/RTL or justified tabs reject explicitly.
- [x] Emit renderer-neutral line/page/glyph geometry, grapheme caret/hit/selection
  queries and GDEF ligature positions with marked approximate fallback.
- [x] Verify one actual LayoutResult drives bitmap and PDF without reflow: four
  pages with 55/55/51/1 independently extracted lines, preserved text/fonts and
  two-pixel ink-envelope agreement in 55 first-page line regions.
- Acceptance achieved for [basic-flow-v1](docs/LAYOUT.md). Installed layout suite
  passes 5/5 including upstream bidi conformance. Complex-font/script expansion,
  rich-object layout, exact line spacing and incremental/book rules remain later
  qualification/features; no Word equivalence or performance target is declared met.

### 3.2 Native document viewport

- [x] Add optional reusable paged-view/renderer targets with separate installed
  exports; preserve independent core, layout and diagnostic-view use (ADR-030).
- [x] Share one background LayoutSession across native views/windows. Coalesce and
  cooperatively cancel obsolete jobs; reject stale results/hits and join workers.
- [x] Paint canonical glyph geometry as pages with native scrollbars, zoom/fit,
  monitor-density sampling and a bounded LRU of visible-page tiles.
- [x] Support independent tracked mouse/drag selection and page hit transforms;
  show workspace light/dark without changing authored paper or pagination.
- [x] Demonstrate text/style/page commands in Typelior with actual regular/bold
  font faces and current shared page results; retain the diagnostic mode separately.
- [x] Qualify installed viewport scenarios and actual screen/PDF output: 2/2,
  55 first-page line regions within three device pixels, embedded fonts/Unicode;
  retain the four-page canonical bitmap/PDF proof, 5/5 layout suite.
- Acceptance achieved for [the initial viewport](docs/VIEWPORT.md). Source and
  installed Typelior suites pass 5/5 each. Zoom retains the exact LayoutResult;
  geometry maps back to intended UTF-8 carets. Only Windows is qualified.
  This is read-only page interaction plus host command buttons. Typing/IME,
  autoscroll dragging, recovery, general font discovery and long-document latency
  remain open; raster sampling currently runs on the GUI thread.

## 4. Usable editor and early interoperability

### 4.1 Input, editing and recovery - in progress

- [x] Add headless body-text replacement, hard/soft breaks, whole-grapheme deletion,
  tracked selection and typing groups over the canonical transaction/history API.
- [x] Connect native keys, UTF-8 composition replacement, plain clipboard, caret,
  basic navigation and read-only mode. Reject stale composition after another view edits.
- [x] Share document/layout/history across actual editing windows, including a
  Typelior New window command and scoped/deferred window lifetime.
- [x] Keep published pages visible during pending layout; repaint changed glyph
  regions and overlays only, reuse unaffected tiles, and verify partial/full pixel
  equivalence. Background pagination is still complete; phase 5 remains open.
- [x] Provide a first usable Typelior shell: one central page view, reused toolbar,
  undo/redo/cut/copy/paste, selected-character font controls, paragraph alignment,
  zoom and status.
- [x] Reuse fltk-css for Office light/dark chrome and preserve authored layout.
  Copy host-translated labels/menu items at runtime; gettext can supply the callback.
- [x] Render filled, theme-dependent selections with contrasting glyphs; align all
  selected body paragraphs (left/center/right/justify) in one undoable operation.
- [x] Add logical Ctrl+Left/Right word movement and Ctrl+Shift selection using the
  pinned Unicode categories, with grapheme safety, paragraph skipping/table barriers
  and native/headless tests. No dictionary/UAX29 or visual-bidi claim is made.
- [x] Add Ctrl+Backspace/Delete with exact selection deletion, paragraph-clamped
  word spans, one-separator edge joins, atomic undo/redo/reference restoration and
  no-op table/document barriers; qualify headless/native command paths.
- [x] Add coherent checkpoint/frontier import and host-owned versioned SQLite
  recovery: background coalescing, durable publication, recent history, corruption
  fallback and stale-process protection. Normal app startup restores its local document.
- [x] Verify headless/native command paths, cross-window undo, complete graph codec,
  retention and actual application restart after an abruptly abandoned SQLite transaction.
- [ ] Qualify real Windows IME/dead-key/candidate UI, cancellation/CJK font coverage
  and external system clipboard. Current tests cover the FLTK event adapter and
  in-process clipboard only; other platforms remain unqualified.
- [ ] Refine dictionary/visual-bidi navigation, pending-layout vertical keys and drag
  autoscroll. Bundle/select actual translation catalogs and qualify the full input flow.
- Acceptance is **partly achieved** for [the initial editing profile](docs/EDITING.md).
  Automated basic editing and recovery are implemented; the open qualification
  tasks above prevent marking 4.1 complete. [Host recovery details](../typelior/docs/RECOVERY.md).

### 4.2 Basic DOCX roundtrip and AI proposal proof

- [ ] Add semantic hyperlinks: targets/ranges, editing and activation, undo and
  DOCX relationship preservation; define host policy for automatic URL detection.
- Read/write a declared initial DOCX profile: paragraphs, styles, breaks, tabs and
  page setup. Introduce loss/preservation reports before advanced objects arrive.
  Engine-level import/export with reports is delivered in SDK 0.20 (ADR 093);
  Typelior Open/Save As exists since 2026-12-07; the remaining objects are open (see DOCX-PLAN).
- Connect one optional host-selected AI provider to snapshot-based proposals and
  ordinary commands; add preview/apply/cancel without inventing a second model.
- Acceptance: basic DOCX survives an independent-reader roundtrip; unsupported
  constructs are reported and originals retained. Stale AI proposals cannot replace
  intervening typing; an applied compound proposal undoes as one action.

## 5. Incremental layout and professional typography

### 5.1 Incremental correctness and responsiveness

- Track changed nodes/style/font/section inputs, cache shaped paragraphs and resume
  pagination from the earliest affected boundary until continuation state stabilizes.
- Measure a 300-page synthetic document on documented hardware. Revisit the current
  flat state-vector/index storage if measured copy/lookup costs require it.
- Acceptance: incremental and fresh layouts match across edit/undo cases. Initial
  proposed target: warm local-edit p95 <= 30 ms; publish measured results rather
  than imply the target has passed. Do not block the GUI for long layout work.

### 5.2 Book profile and reliable PDF

- Add Dutch hyphenation, paragraph-wide optimal breaking, justification, mirrored
  margins, baseline rules and section constraints. Separate compatibility/book profiles.
- Validate the 138 x 221 mm EB Garamond fixture, 11 pt text/14.2 pt advance and the
  agreed first/last-baseline rule; explain the 36-baseline versus line-box geometry.
- Acceptance: fonts are embedded with selectable text; line/page results are
  reproducible with pinned inputs. Record deliberate differences from Word.

## 6. Rich objects, advanced structure and review

### 6.1 Tables, images and secondary stories

The first table/inline-image slice is in progress alongside remaining 4.1/4.2
and advanced typography work. Initial acceptance:

- [x] Edit text in cell stories and navigate/select within cells while preserving
  story ownership, stable IDs, range transforms and shared history.
- [x] Lay out and paint basic rectangular tables with cell text, widths, row
  heights and borders from one canonical result; verify screen/PDF geometry.
- [x] Own decoded RGBA8 image resources in snapshots/history and persist/recover them
  with bounded conditional payload v2; prior image-free v1 bytes remain unchanged.
- [ ] Lay out/paint inline images at authored dimensions before enabling image
  input/paste. Resource ownership alone does not deliver inline image editing.
- [x] Verify synthetic table insert/edit/undo through the actual app and isolated
  recovery roundtrip. Image integration/recovery is still pending below.

- [ ] Add image clipboard negotiation/insertion with owned image resources,
  history/recovery and native-paste tests once image layout is available.
- Complete tables/spans/repeating headers/page splits; inline/floating images,
  anchors, contours/wrap sides, z-order and editable text boxes.
- Add lists, columns, headers/footers, notes, fields, bookmarks, cross-references,
  TOCs/indexes and style inspection with effective values/provenance.
- Acceptance: interacting objects survive edits, pagination and undo; visual and
  semantic regression fixtures cover combinations as well as isolated features.

### 6.2 Reviews, attribution and format profiles

- Implement anchored comments/replies and tracked text/format changes with author
  metadata, accept/reject and document comparison. Support AI attribution through
  the same revision machinery when host policy requests it.
- Extend DOCX/ODT profiles and package preservation, with explicit degradation reports.
- Acceptance: reviews/anchors survive save/reopen, cross-window edits and undo;
  unrelated source constructs are preserved where promised or loss is reported.

## 7. Programmability and mature AI co-writing

### 7.1 Scheme and Word-like document objects

- Select/embed a Scheme runtime; expose Document/Range/Paragraph/Table/Style/Comment
  through the existing command authority, including headless generation and analysis.
- Add macro grouping, conditions, cancellation, diagnostics and documented access
  capabilities. Keep the language/runtime implementation external and open source.
- Acceptance: UI, Scheme and AI commands obey the same validation/undo rules;
  failed/interrupted macros leave a defined consistent state and ownership is tested.

### 7.2 Streaming and context-aware AI edits

- Add selected-range context, proposal lifecycle, cancellation and optional streaming.
  Specify history grouping and range-aware conflict handling before live chunk commits.
- Provide provider-independent host hooks without making a service/account mandatory.
  Bounded VBA migration remains a separate optional extraction/parser/translation tool.
- Acceptance: generation concurrent with user edits cannot silently lose text;
  attribution/review and undo work consistently. Declared migration subsets have tests.

## 8. Anathrion integration and release qualification

### 8.1 Application adapters and workflows

- Embed the reusable editor for anamneses/forms; isolate ZC4 decoding and preserve
  original bytes, IDs, encryption and SQLite compatibility. Validate synthetic fixtures.
- Connect patient/case workflows and application classifications/flower views without
  putting clinical schema logic in writer. Complete Anathrion's tr(...) separately.
- Acceptance: legacy data is not rewritten destructively; loading, editing, history
  and recovery work through the application's storage/permission boundaries.

### 8.2 Portability, packaging and maintainability

- Exercise Windows/Linux/macOS progressively from early phases; finish the release
  matrix, all-open-source toolchain build, installed consumers and offline rebuild.
- Inventory source/data/font licenses, source archives, distribution size, startup
  and memory. Update architecture/API/per-source documents and ADRs in every phase.
- Acceptance: documented clean-machine build/use without proprietary SDKs or required
  services; reproducible test/benchmark evidence and a maintainable dependency set.

## Delivery rule for every phase

Each work package ends with working code or a clearly labeled research result,
relevant synthetic tests, updated source/API/architecture documents, and an explicit
list of remaining limits. No phase is completed by changing a status label alone.
Keep dependency decisions scoped; repeat earlier tests when changes invalidate
their assumptions. Word is optional reference equipment, never an installed runtime
requirement or a reason to copy proprietary implementation into this component.

Update this roadmap in the same change as each meaningful implementation or
qualification result: refresh the date/current position, completed checkboxes,
remaining limits and evidence links. Use explicit Complete, In progress, Next,
Planned or Blocked status; describe any blocker concretely. Do not infer completion
from a prototype, a proposed API or an unmeasured percentage. Record milestone
changes below; detailed test logs stay with their owning module or results document.

## Milestone record

| Date | Milestone | Evidence and scope |
| --- | --- | --- |
| 2026-11-28 | Phase 1 foundation complete | Core/view API, headless build and installed-consumer checks; diagnostic views only |
| 2026-11-28 | Phase 2 model/research gates complete | [Results and test matrix](../typelior/docs/PHASE2-RESULTS.md); production structure/layout and writer DOCX roundtrip remain open |
| 2026-11-28 | Phase 3.1 canonical topology delivered | Snapshot-owned stories/tables/frames/notes, atomic deletion/undo and story-aware REF; source/installed qualification passes |
| 2026-11-28 | Phase 3.1 basic headless flow delivered | Installed layout 5/5, actual four-page bitmap/PDF proof, caret/fallback/bidi/conformance tests; exact profile limits in docs/LAYOUT.md |
| 2026-11-28 | Workspace relocation verified | [New paths and per-project results](docs/RELOCATION.md); shared SDK roots unchanged |
| 2026-11-28 | Phase 3.2 native body viewport delivered | [Architecture/API](docs/VIEWPORT.md), installed native/screen-PDF 2/2, canonical output/layout 5/5 and source/installed app 5/5 each; input/recovery remains 4.1 |
| 2026-11-29 | Phase 4.1 initial editing/recovery and Typelior shell | [Editing contract](docs/EDITING.md), shared native windows and [SQLite recovery](../typelior/docs/RECOVERY.md); platform qualification remains open |
| 2026-11-29 | Independent Turjan++ engine extracted | [ADR-033](docs/adr/033-independent-engine.md); minimal/full/isolated engine builds, independent widgets and source/installed app 9/9; byte-identical pre-extraction checkpoint |
| 2026-11-29 | Typing flicker and excessive repaint fixed | [ADR-034](docs/adr/034-incremental-repaint.md); retained pending pages, dirty glyph regions/tiles and local caret damage; native partial/full pixel comparison |
| 2026-11-29 | Themed filled selection and selected-paragraph alignment | Actual light/dark/pale selection pixel checks; left/center/right/justify across selected paragraphs, boundary/reversal/atomic undo and centered layout verified in source/installed app smoke |
| 2026-11-29 | Neutral light/dark scrollbars and logical word navigation | Native theme captures inspected; Ctrl word movement/selection qualified with installed headless 3/3, native 4/4 and source/installed Typelior 9/9 each; dictionary/visual navigation remains open |
| 2026-11-29 | First editable rectangular tables delivered | [ADR-035](docs/adr/035-editable-tables.md); headless 5/5, layout/PDF 7/7, native 4/4, source/installed app 11/11 each; v1 recovery unchanged. Inline images and rich tables remain open |
| 2026-11-29 | Image resource foundation delivered | [ADR-036](docs/adr/036-owned-image-resources.md); owned RGBA8, shared immutable snapshots/history, deep import and conditional v2 recovery. Inline layout, paint and native input remain open |
| 2026-11-29 | Reusable native ribbon introduced | fltk-ribbon source/installed 1/1 each; Typelior source/installed 12/12 each; Home/Insert/View/Table tools, context, collapse/focus, light/dark and narrow overflow verified |
| 2026-11-30 | Table row/column insertion | [ADR-037](docs/adr/037-table-row-column-insertion.md); four ribbon/menu commands, stable existing IDs, exact undo and grown-table recovery; model 6/6, layout/PDF 7/7, native 4/4, app source/installed 12/12 each |
| 2026-11-30 | Nested tables delivered | [ADR-038](docs/adr/038-nested-cell-tables.md); inner-owner commands, parent caret/Tab exits, recursive whole-row layout, deepest hits and independent nested PDF proof; model 6/6, layout 7/7, native 4/4, app source/installed 12/12 each |
| 2026-11-30 | Functional Home paragraph controls | [ADR-040](docs/adr/040-home-paragraph-controls.md); three families/twelve faces, editable size, six presets/gallery, mixed values and paragraph dialog; character runs and linked styles remain open |
| 2026-11-29 | Atomic word deletion delivered | Ctrl+Backspace/Delete, exact range/caret/reference undo, conservative paragraph joins and no-op barriers; headless 4/4, native 4/4, source/installed app 10/10 each. First tables/inline images are the next larger priority |

## Application test ownership

Typelior is the standalone word processor and integration/reference host. The
engine and FLTK widgets stay in this repository as independent targets; headless
unit contracts and minimal component/package checks remain here. The Word corpus
and end-to-end scenarios live in Typelior. Word parity or better is its qualification
target, measured separately for compatibility, typography, editing and performance.
Phase 2 evidence is consolidated in [Typelior's results](../typelior/docs/PHASE2-RESULTS.md).
Production core dependencies are C++20 and utf8proc 2.12; optional views use FLTK.
The optional shaping component now links HarfBuzz; core/view-only
targets do not. The optional renderer/paged-view targets use the qualified FreeType/Cairo adapter. Field contexts and explicit PDF pages are synthetic;
basic headless pagination and structure edits are implemented; rich layout/editor
interaction remain later work.

Current phase 3 evidence: [Typelior progress](../typelior/docs/PHASE3-PROGRESS.md).
The initial 3.1 body-text profile and 3.2 native painting/scroll/zoom are delivered;
4.1 input/editing/recovery is in progress; its remaining qualification is listed above. The profile/advanced-feature limits are explicit in docs/LAYOUT.md.

## Native ribbon delivery (2026-11-29)

- [x] Build independent fltk-ribbon Group/Page/Ribbon with FLTK-only dependencies,
  native keyboard/mnemonics, tab overflow, scrollable groups and contextual ownership.
- [x] Qualify native construction/destruction, callbacks, focus, resize/collapse and
  independently installed consumption (1/1 source and installed contracts each).
- [x] Introduce Home/Insert/View/Table tools in Typelior, sharing existing commands,
  active-view state, translation and light/dark themes; inspect narrow overflow.
- [ ] Add remaining table row/column deletion, structural selection and table properties.
- [ ] Add key-tip overlays, full accessibility qualification, style/font galleries
  and the additional controls as their actual engine commands become available.

Nested table insertion/layout is now implemented within the documented 16-level,
whole-outer-row profile. It reuses existing canonical topology; richer table behavior
and Word fidelity qualification remain open.
See [component API](../fltk-ribbon/API.md) and
[application evidence](../typelior/docs/PHASE4-PROGRESS.md).

## Table operations delivered (2026-11-30)

- [x] Insert rows above/below and columns left/right through canonical commands,
  native Table tools/menu, stable existing IDs and atomic caret/selection undo.
- [x] Qualify late-caret maps, read-only/cross-window commands, canonical width
  recomputation, partial/full grid paint, ribbon callbacks and grown-table recovery.
- [ ] Delete rows/columns with complete nested ownership/history restoration.
- [x] Nested interactive table insertion and recursive cell layout/hit-testing,
  bounded to 16 levels with whole outer-row pagination and independent output proof.
- [ ] Custom column widths, merged cells, repeated headers and split-row pagination.

The first primitive/editor insert operations cap resulting dimensions at 64 each;
actual layout still enforces available page width and whole-row height. Existing
format fields/SQLite compatibility remain unchanged. [ADR-037](docs/adr/037-table-row-column-insertion.md).

## Nested table delivery (2026-11-30)

- [x] Insert tables inside cells with parent-caret undo, inner-owner commands and
  first/last-cell Tab exits into the parent story.
- [x] Recursively measure nested content width/height, grow and paginate whole outer
  rows, and resolve hits to the deepest canonical cell (maximum 16 table levels).
- [x] Verify actual nested app editing/history, partial/full native paint, isolated
  recovery and independent nested PDF/raster text/cell geometry.
- [ ] Split oversized outer rows, support merged/custom-width cells and rich
  selections across nested tables; qualify Word compatibility on a declared corpus.

No new persisted fields or dependencies. [ADR-038](docs/adr/038-nested-cell-tables.md).

## Insertion and formatting interface direction (2026-11-30)

The owner's Insert/Table Design/Table Layout references define broader command and
property scope. The [capability map](../typelior/docs/INTERFACE-CAPABILITIES.md)
records actual model support, reusable controls and four next work packages.

- [ ] Add a reusable table dimension-grid popup and coherent SVG command assets;
  commit once, cancel without edits and qualify keyboard/theme behavior.
- [x] Add canonical mixed character runs, selected-range formatting and typing
  attributes, then font/size controls with effective/mixed selection state (ADR-042).
- [ ] Add structural table selection/deletion and authored size/margin/alignment/
  border/shading/span/style properties with canonical output and history.
- [ ] Expand insertion to images, links/fields, sections/header/footer/text boxes
  and review through qualified model/layout/command/UI slices.

Unchecked entries remain planned. Fine Word-like ribbon painting follows functional
interaction; a button/gallery is not evidence that its authored model exists.

## Future specialized object editors (2026-11-30)

Optional independent programs/components may edit future typed objects, activated
by explicit double-click/Edit object. Retain owned native data and a renderable
representation so display/PDF do not require an installed provider. An external
window and a compatible component subwindow use the same canonical command/history
boundary. This remains outside the core diagram/chart-authoring scope.

- [ ] Select one actual open-source provider and qualify its exchange/component
  contract before adding generic plugin infrastructure.
- [ ] Define typed native payload and render-representation ownership/encoding,
  activation adapters, cancellation/conflict handling and atomic result application.
- [ ] Verify undo/recovery, absent providers, concurrent text edits and deleted/
  replaced object targets with synthetic data.

[ADR-039](docs/adr/039-hosted-object-editors.md) records the future direction and
limits. No hosted editor or Word/OLE interoperability is implemented yet; ordinary
image insertion, formatting and document usability retain priority.

## Functional Home ribbon delivered (2026-11-30)

- [x] Add actual Serif/Sans/Mono family choice with twelve pinned bundled font faces
  and editable/menu point sizes (including decimal input) over persisted properties.
- [x] Add six copied paragraph-style presets and a small gallery, selected-paragraph
  B/I/alignment, indent commands and a native before/after/indent dialog.
- [x] Resolve common/mixed property state, preserve pending input while polling,
  refresh translated captions/tooltips and verify actual callbacks/Cancel/Apply/undo.
- [x] Check real styled RGB/PDF output and embedded faces from all three families.
- [x] Add character runs/word-only formatting and view-local typing attributes
  (ADR-042 below).
- [x] Add managed paragraph definitions/inheritance and next-style on Enter (ADR-043).
- [x] Add initial underline/color/highlight (ADR-051).
- [ ] Add named character/list styles.
- [x] Add installed font discovery/browsing and pinned font icons (ADR-045/048/051).
- [ ] Extend coverage and galleries toward the full declared profile.

This is a usable whole-paragraph Home slice, not completion of the mixed-run model.
Existing stored fields/version are unchanged. [ADR-040](docs/adr/040-home-paragraph-controls.md).

## Reusable ribbon foundation delivered (2026-11-30)

- [x] Replace manual Home group placement with measured large/small columns,
  a native split action/menu, gallery and settings launcher.
- [x] Add priority-based compact groups with the same native controls in bounded
  panels; restore values, owner and focus through Close/Escape and expansion.
- [x] Add fourteen pinned MIT SVG command assets, local hashes/license/notice and
  reused DPI-aware toolbar/CSS hover/checked/active rendering.
- [x] Qualify ribbon source/installed contracts (1/1 each), actual app compact-panel
  command/undo and source/installed Typelior suites (13/13 each), plus visual/PDF QA.
- [ ] Add modeless outside-click panel dismissal, key tips, richer gallery previews
  and broader accessibility/DPI/platform qualification.
- [x] Add installed-font selection (ADR-045/048); character runs are in ADR-042.
- [ ] Add authored table column widths/resizing; UI composition alone does not
  implement those document operations.

[ADR-041](docs/adr/041-ribbon-foundation-adoption.md) links application integration
to the reusable component's decisions. fltk-cell is not a ribbon layout dependency;
its actual data-table rendering/editing role was inspected and recorded.

## Style preview gallery delivered (2026-11-30)

- [x] Replace ordinary style-button painting with flat formatted samples/captions,
  themed hover/selection frames and a fixed paging/expand column.
- [x] Replace the separate style dropdown with the same six presets in a bounded
  grid, with native keyboard focus, Enter/Space and outside/Escape cancellation.
- [x] Reuse actual item/command state, preserve host dispatch/ownership, and qualify
  grid use inside compact panels plus canonical Quote application/undo.
- [x] Add managed paragraph definitions/editing and linked usages through the manager.
- [ ] Add custom gallery membership and document hover preview; samples remain
  illustrative native typography.

[fltk-ribbon ADR-003](../fltk-ribbon/docs/adr/003-preview-gallery.md) records reuse,
API 0.2 migration and scope. No engine/schema/payload fields change.

## Ribbon spacing and next formatting scope (2026-11-30)

- [x] Remove unused bottom ribbon space: fit 150 logical pixels, reserving native
  scrollbar height only for actual horizontal overflow; retain captions/collapse.
- [x] Deliver canonical character runs/selected-letter and word formatting, typing
  attributes, mixed-property UI, edit/history/recovery and shaped RGB/PDF (ADR-042).

Paragraph alignment/indents remain paragraph properties; family/size/B/I now have
true character scope. Current presets are copied values, not linked definitions.

## Selected characters and typing delivered (2026-11-30)

- [x] Store sparse resolved family/size/B/I spans over paragraph defaults, with
  immutable snapshots, atomic commands/history and insert/erase/split/join maps.
- [x] Make font/size/B/I target selected letters/words; a caret chooses view-local
  typing style. Keep paragraph alignment/indents/preset scope separate.
- [x] Resolve mixed values, preserve independent windows and native undo behavior,
  and reset direct spans when applying a paragraph preset.
- [x] Shape and paint actual mixed faces/sizes in body/cells, retain hits/selection
  and partial repaint, and verify production PDF/fonts/Unicode independently.
- [x] Preserve legacy v1/v2 reads and exact frozen v1 bytes; encode v3 for new spans
  inside the same SQLite schema, including any owned image resources.
- [x] Add system-font browsing, initial underline/color/highlight and linked
  paragraph definitions (ADR-043/045/048/051).
- [ ] Add paragraph-mark formatting, joining-script context and advanced typing geometry.

[ADR-042](docs/adr/042-selected-character-formatting.md) records the resolved-span
model, reuse, static SDK 0.2 rebuild and persistence boundary. Old readers do not
support v3. Phase 4.1 still has platform input/navigation work; DOCX, image layout,
rich tables, review and Scheme/AI remain open. No Word/performance parity is claimed.

Qualification for selected-character delivery: source/installed Typelior **14/14
each**, headless model **8/8**, layout/independent PDF **9/9**, native viewport/
input/repaint **4/4**, engine core/full and installed core contracts **1/1 each**.
Actual Home embedded-font/Unicode PDF and selected-word/light/dark visual proofs
pass on Windows/MSVC Release. See
[progress and limits](../typelior/docs/PHASE4-PROGRESS.md#selected-wordletter-formatting-and-typing-attributes-2026-11-30).

## Managed paragraph styles delivered (2026-11-30)

- [x] Add document-owned stable ID/key/name definitions with optional font/layout
  properties and validated base/next references; reject cycles and missing targets.
- [x] Propagate inherited edits to descendants and linked non-direct paragraph
  groups, preserving direct text spans, explicit boundaries, snapshots and history.
- [x] Follow next style on Enter, retain links on splits/new cells and detach usages
  preserving appearance when an unreferenced definition is removed.
- [x] Add native manager create/rename/edit/delete/save/apply, inherited choices and
  private illustrative preview. Keep default ribbon identity stable across rename.
- [x] Persist definitions/links through conditional v4; retain old payload reads and
  exact v1-v3 writer behavior without definitions. Rebuild static SDK 0.3 consumers.
- [ ] Add named character/list styles and full per-property direct precedence;
  custom gallery membership, templates/defaults and shortcuts follow.
- [ ] Add the remaining real engine properties from the owner's examples:
  decorations/color/language/proofing, line/keep/widow rules, advanced tabs/leaders,
  paragraph borders/shading and semantic list definitions. Frame flow is separate.

[ADR-043](docs/adr/043-managed-paragraph-styles.md) and the
[style capability map](../typelior/docs/STYLE-CAPABILITIES.md) document boundaries.
This initial paragraph manager does not complete Word style semantics or phase 4.1.

Managed style qualification passes on Windows/MSVC Release: source/installed app
15/15 each, model 9/9, layout/PDF 9/9, native 4/4, engine core/full and installed
core consumer 1/1 each. Actual manager light/dark and production PDF checks pass.
[Progress and limits](../typelior/docs/PHASE4-PROGRESS.md#managed-paragraph-styles-2026-11-30).

## Style Format menu and inherited checkboxes delivered (2026-12-01)

- [x] Compact the main manager around identity/base/next, summaries and a larger
  illustrative paper preview; place Format at bottom-left.
- [x] Add real Font, Paragraph and Tabs child dialogs over the private style draft,
  with nested OK/Cancel and no publication until main Save/Apply.
- [x] Replace boolean dropdowns with native three-state checkboxes: on/off/gray
  inherit, including keyboard/mouse handling and translated tooltip/legend.
- [x] Package the generic checkbox as an installed standalone fltk-css header and
  qualify source/installed app workflows, component input and installed consumer.
- [x] Use list/Set/Delete/Clear all for left tab stops and preserve inherited versus
  explicitly empty values.
- [ ] Implement the remaining font/paragraph properties, borders/shading, language,
  frames, numbering and shortcut windows with actual engine/host semantics first.

[ADR-044](docs/adr/044-style-format-subdialogs.md). Existing engine SDK 0.3 and
payload v4 remain unchanged. Windows: app source/installed 15/15 each, CSS native
3/3 and installed header consumer 1/1; actual light/dark and production PDF checks.

## Installed fonts and canonical style preview delivered (2026-12-01)

- [x] Offer installed Windows font families in Home and style editors, load exact
  real faces lazily and retain collection/variable-instance coordinates.
- [x] Refresh engine resources without replacing document/views/history; publish
  background results only for the current snapshot and resource generation.
- [x] Add direct Modify-style formatting controls, resolved description and real
  apply choice; use canonical contextual and Font-child previews.
- [x] Qualify four actual OS font variants, variable output and independent PDF
  embedding/Unicode/point-size/raster agreement through Typelior-owned tests.
- [x] Add initial underline/color/strike/script properties (ADR-051).
- [ ] Add remaining effects, rich paragraph rules, named character styles and
  remaining style/template/gallery semantics.

[ADR-045](docs/adr/045-system-fonts-and-style-preview.md),
[font architecture](../typelior/docs/FONTS.md) and
[current progress](../typelior/docs/PHASE4-PROGRESS.md) record the exact SDK 0.3.1,
Windows coverage and limitations. Source/installed app 17/17 each, model 9/9,
layout/PDF 9/9, native 4/4 and core/full/installed core 1/1 each pass. Phase 4.1
remains in progress; the font effects in the reference are not implemented yet.

## Missing bold/italic variants corrected (2026-12-01)

- [x] Prefer real styles, synthesize missing B/I explicitly and let Century format.
- [x] Share canonical shaping/bounds/RGB/PDF and retain searchable embedded text.
- [x] Fix reversed synthetic-italic PDF slant and independently check the matrix,
  point sizes, actual Home callbacks and strict fallback raster agreement.

SDK 0.3.2 adds resource flags only; no file/SQLite/payload changes.
[ADR-046](docs/adr/046-missing-font-style-synthesis.md) supersedes the prior strict
real-face policy. Word-version-specific synthetic metrics remain unqualified.

## Anathrion extension contract and reusable font chooser (2026-12-01)

- [x] Record Anathrion as a first-class embedding host: clinical semantics/actions/
  storage stay outside the editor, with no Typelior chrome or recovery dependency.
- [x] Specify default/augment/fully replace/suppress context-menu policy, mouse and
  keyboard context, stale-revision/read-only rules and scoped lifetime requirements.
- [x] Specify custom marker painting, hit/hover/tooltips/cursors, clicks/drags/
  capture/cancellation, zoom/DPI/current-layout mapping and targeted invalidation.
- [ ] Implement scoped widget hooks and the two-view/two-host integration fixture
  before claiming Anathrion marker/menu support. Persistent/exportable annotations
  need explicit model/storage semantics; view overlays must not become PDF content.
- [x] Build standalone fltk-fontchooser and adopt it in Home/Modify style/Font,
  with editable filtering, per-face previews, shared session MRU and cancellation.
- [x] Keep chooser FLTK-only; let Typelior supply canonical bounded row previews
  without advancing the document's font generation or relaying out its content.

[Host contract](docs/HOST-EXTENSIONS.md),
[ADR-047](docs/adr/047-host-menus-and-interactive-markers.md) and
[ADR-048](docs/adr/048-font-chooser-host-adoption.md) distinguish accepted future
extension work from implemented chooser behavior. Engine SDK 0.3.2 and all stored
formats remain unchanged. Theme-font grouping, accessibility and platform coverage
remain later qualification; no full Word font-menu parity is claimed.

## Theme-consistent picker and ribbon feedback (2026-12-01)

- [x] Restore the font arrow through native FLTK choice drawing and scheme colors.
- [x] Add arrow/list versus insertion/search cursors and independent theme-derived
  per-font hover, damaging only previous/new rows without a document command.
- [x] Reuse one DialogLauncher in Paragraph/Styles and shrink section captions by
  about 20%, preserving command text sizes and geometry.
- [x] Verify source/installed components, both app suites and light/dark output.

[ADR-049](docs/adr/049-theme-feedback-and-dialog-launchers.md) records decisions and
Windows evidence: app 17/17 each; chooser 2/2 plus installed 1/1; ribbon 1/1 each.
This is phase 4.1 interface refinement, not completion of the remaining model,
styles or Anathrion host-extension work. Stored formats/engine SDK are unchanged.

## Flat native chrome and functional Font group (2026-12-01)

- [x] Optional flat native CSS scheme; compact content/group/expanded sizes
  64/88/130, smaller controls and aligned caption baselines.
- [x] Functional SVG B/I/U, underline style, strike, sub/super, colors/highlight,
  custom chooser/last-color swatches and shared Font settings.
- [x] Canonical properties, mixed/inherited/typing state, clear/case undo, exact
  decoration metrics, script geometry and common RGB/PDF/complete ink bounds.
- [x] Contrasted selection independent of authored ink/highlight.
- [x] Private Font dialogs for direct selection/styles and preview; explicit
  automatic/none versus keep-existing/inherit.
- [x] Bounded v5 appearance recovery, v1-v4 reads/exact legacy writes and unchanged
  SQLite schema; require consistently rebuilt engine 0.4 consumers.
- [ ] Complete advanced Word effects/menus, full Unicode/locale case, cross-color
  kerning/ligatures, font-specific scripts, shortcuts/accessibility. Full Word
  parity and the rest of phase 4.1 are not complete.

[ADR-050](docs/adr/050-flat-native-font-chrome.md),
[ADR-051](docs/adr/051-character-appearance-font-group.md) and
[capability detail](../typelior/docs/STYLE-CAPABILITIES.md) distinguish real controls
from remaining work. Anathrion extension hooks remain a separate open package.

- [x] Include paint-only properties/script shifts in raster invalidation; verify
  actual RGB changes/clear and exact partial/full redraw.
- [x] Correct fractional-DPI caret fringe without whole-widget refresh. Windows
  viewport tests 4/4, model 9/9, layout/PDF 9/9 and app source/installed 17/17 each.
  [Evidence and limitations](../typelior/docs/QUALITY.md).

- [x] Preserve internal bookmarks/fields/styles and old/late tracked ranges during
  simple case conversion, including inverse UTF-8 growth/shrink mapping and undo/redo.

- [ ] Isolate the earlier intermittent paragraph-selection UI smoke failure;
  subsequent focused/source/installed/ASAN runs pass, but its precise cause remains
  unproven. See [quality evidence](../typelior/docs/QUALITY.md).

## Native dropdown consistency (2026-12-01)

- [x] Reuse native FLTK input/menu behavior with one compound field frame and
  matching font/size arrow geometry and press timing.
- [x] Let SplitButton adopt an actual styled native menu; share action/menu CSS
  and clear its transient press after native cancellation.
- [x] Give Aa separate text/arrow space and center group captions without a
  duplicate outside label. Existing 64/88/130 geometry remains.

See [ADR-052](docs/adr/052-consistent-native-dropdown-composition.md). These changes
do not alter the engine SDK, authored document, checkpoint or SQLite format.

## Color palettes and Font hierarchy (2026-12-01)

- [x] Separate reusable FLTK colorchooser repo with visual text/highlight palettes,
  document-reference contrast and Standard/Custom byte-RGB/hex editing.
- [x] Put white at the free plane's top-left and black along its bottom, with
  edge snapping, hue slider and exact keyboard/numeric input.
- [x] Group native Font settings and center an exact natural-size sample; nested
  color choices remain private until parent OK.
- [x] Use 90% section captions aligned to the launcher's lower stroke.

No engine/checkpoint/SQLite format changes. Book tracking/scale/kerning authoring
remains the explicit next typography package above. See
[ADR-053](docs/adr/053-color-palettes-font-dialog-and-book-typography.md).

## Modal dropdown correction (2026-12-01)

- [x] Keep reusable font/color popups above an active modal using FLTK's native
  modal-menu mechanism; verify Windows owner/stacking after raising the parent.
- [x] Restore editable native font-size dropdowns in Modify style and Font/Style
  font, sharing Home's list while retaining empty/inherit and decimal-comma input.

This corrects phase 4.1 UI behavior; book-typography and the other open engine/input
requirements remain open. No authored document/checkpoint/SQLite format changes.
See [integration design](../typelior/docs/DEVELOPMENT.md#dropdowns-inside-modal-dialogs-2026-12-01).

## Word-style Font tab and effects (2026-12-01)

- [x] Expanded family/face/point lists, color/underline row, three-column effects,
  canonical preview and private reset/OK/Cancel; marker remains on the ribbon.
- [x] 18 underline modes and own color; shadow/outline/opposing relief, synthetic
  small capitals, simple display capitals and default hidden-text omission.
- [x] Canonical inherited/mixed/typing/history, conditional v6 recovery with old
  readers/encodings retained, and synthetic glyph/PDF/RGB/native validation.
- [ ] Font-designed small caps, richer hidden visibility/structure, locale casing,
  advanced OpenType and Word-equivalent typography/paint remain later work.

See [ADR-054](docs/adr/054-word-font-tab-and-canonical-effects.md). Phase 4.1 remains
in progress and the separate book-spacing package remains open.

## Style navigation and screen text (2026-12-02)

- [x] Reuse fltk-dock for the Styles launcher's dockable/floating pane and native rows.
- [x] Share stable-key context/dropdown actions, actual-name previews, gallery
  membership, custom-style edits and Undo; retain inherit/on/off semantics.
- [x] Keep preview resources private and bounded to visible rows.
- [x] Enable raster-only light hinting, automatic black ink and Windows ClearType
  RGB/BGR sampling while retaining canonical glyph positions and vector PDF.
- [x] Compare complete character paint state for partial repaint invalidation.
- [ ] Persist pane/gallery preferences; implement character/linked styles and
  disjoint style-use selection when their canonical engine semantics exist.
- [ ] Continue book typography (tracking/scale/kerning/OpenType), remaining style
  subdialogs and Word reference qualification. Phase 4.1 remains in progress.

See [ADR-055](docs/adr/055-style-pane-and-context-actions.md),
[ADR-056](docs/adr/056-screen-font-sampling.md) and
[Typelior qualification](../typelior/docs/QUALITY.md). No checkpoint/SQLite schema
change or full Word-equivalence claim accompanies this UI/rendering increment.

## Style-list interaction correction and window placement (2026-12-02)

- [x] Reproduce idle scroll-origin drift and partial-damage loss before correcting.
- [x] Replace per-row widgets with Fl_Table plus fltk-cell name/image/menu cells.
- [x] Fix generic dock child-only damage without whole-document repaint.
- [x] Test native hits/menus/hover/wheel/drag cancel, resize/move/float/redock,
  themes and previews at 100/125/150/200 percent; constant widgets at 1000 styles.
- [x] Keep Escape from closing editing windows; retain dialog/menu cancellation.
- [x] Remember the main window rectangle/maximization per monitor/DPI profile via
  standalone fltk-utils, with isolated source/installed preference tests.

This corrects the phase 4.1 UI increment; remaining typography/style/Word targets
stay open. See [ADR-057](docs/adr/057-style-table-and-window-utilities.md).

## Next ordered package: book character typography, then Paragraph (2026-12-02)

1. **Canonical character typography (delivered initial profile).**
   - [x] Add tracking, horizontal scale, explicit baseline position and kerning
     policy/size threshold to inherited, mixed and direct character formatting.
   - [x] Reuse HarfBuzz/FreeType/Cairo for common wrap/caret/selection/ink/PDF
     geometry. Keep UTF-8/IDs/history and unchanged-property rendering stable.
2. **Recovery and the Advanced Font page.**
   - [x] Preserve old checkpoint reads/exact old writes when new properties are
     absent, retaining SQLite and reversible character/style/typing edits.
   - [x] Compose native Advanced controls and exact preview for direct selection
     and style definitions, including inherit/keep, Reset and private Cancel/OK.
3. **Qualification and delivery.**
   - [x] Cover geometry, line breaks, Unicode clusters, inherited/mixed state,
     undo/recovery, native UI, PDF and Word reference observations where available.
   - [x] Update designs/API/ADRs and source/installed consumers; commit/push the
     completed increment. Record limitations rather than claiming Word parity.
4. **Paragraph formatting dialog (active; first slice delivered).**
   - [x] Share direct/style drafts, native grouping, alignment, side/special
     indents, before/after spacing, page-break and live preview.
   - [x] Reuse nested Tabs; preserve private child/parent Cancel, mixed state,
     explicit false/empty and one reversible paragraph command.
   - [x] Add canonical line-spacing mode/value: single, 1.5/double/multiple,
     at-least/exact; include inheritance, typing/split rules, recovery and PDF.
   - [x] Match the two-page reference structure: Indents and spacing / Text flow,
     centimeter indents, point spacing, native spinners and shared preview/Tabs.
   - [x] Add text-flow rules: keep-with-next, keep-lines and widow/orphan policy
     in pagination with working native controls and synthetic engine/PDF fixtures.
   - [x] Qualify seven initial pagination cases against captured Word output.
   - [ ] Qualify combined paragraph/table/page behavior, units/accessibility,
     Word parity and remaining tab alignments/leaders.
   - [ ] Add outline level/collapsed headings, mirrored indents and contextual
     same-style spacing with their navigation/page semantics. Keep line-number
     suppression and no-hyphenation tied to implemented numbering/hyphenation.
   - [ ] Add context-specific text-box wrapping and template defaults only when
     those engine/template workflows exist; do not imply document-level behavior.

Book typography uses Turjan SDK 0.6 and conditional host payload v7; SQLite schema
remains unchanged. The new Word typography reference capture is still pending
because Word was already open; the existing Word baseline remains qualified. See
[ADR-058](docs/adr/058-book-character-typography.md) and
[actual verification](../typelior/docs/QUALITY.md).

The shared Paragraph first slice reuses existing canonical properties and keeps
SQLite/checkpoint format unchanged. See [ADR-059](docs/adr/059-shared-paragraph-dialog.md).

## Paragraph line spacing and architecture cleanup (2026-12-02)

- [x] SDK 0.7 canonical rule/value, exact clipping and shared body/cell/page output.
- [x] Conditional host v8 recovery, with exact v1-v7 compatibility and unchanged SQLite schema.
- [x] fltk-utils OptionalNumber: native repeat controls, blank/zero, comma input and exact unedited values.
- [x] Dedicated Paragraph/Tabs module and shared concrete native dialog helpers.
- [x] Private Application ownership header; move UI/recovery fixture bodies under tests/.
- [x] Central current architecture overview with API/ownership/edit-flow links.
- [x] Implement actual keep-with-next, keep-lines and widow/orphan pagination, then expose their controls.
- [ ] Qualify full Word paragraph behavior and plan paragraph/pagination caches for large books.

See [ADR-060](docs/adr/060-canonical-line-spacing.md),
[ADR-061](docs/adr/061-native-optional-number.md),
[ADR-062](docs/adr/062-application-and-fixture-source-boundaries.md) and
[current host architecture](../typelior/docs/ARCHITECTURE.md). These completed initial
profiles do not mark the remaining full phase 4.1/Word/performance requirements done.

## Formatting dialog follow-up (2026-12-02)

The [detailed three-part sub-plan](../typelior/docs/FORMATTING-PLAN.md) now tracks
individual dialog and engine requirements.

- [x] Compact native Font/Paragraph composition and neutral inactive tabs.
- [x] Native browser CSS text projection and preserved preview frames.
- [x] Built-in Dutch chrome with reversible en/nl selection and saved host preference.
- [x] Actual translated modal Cancel/light-dark checks without authored changes.
- [x] Delivered: canonical keep-with-next, keep-lines and widow/orphan rules, conditional
  persistence, layout/PDF fixtures, then working Text flow controls.
- [ ] Remaining: contextual/mirrored/outline/tab behavior, OpenType, defaults and
  full Word/visual/DPI/accessibility qualification, itemized in the sub-plan.

See [ADR-063](docs/adr/063-native-formatting-and-dutch-chrome.md).

## Paragraph pagination (2026-12-03)

- [x] SDK 0.8 keep-with-next, keep-lines and two-line widow/orphan flow over shared line boxes.
- [x] Optional style inheritance, mixed selection, explicit false and atomic history.
- [x] Conditional host v9 recovery preserving legacy-only v1-v8 bytes and SQLite schema.
- [x] Working Text flow tri-state controls and Dutch captions.
- [x] Synthetic page/chain/table/caret/selection and independent PDF checks.
- [x] Dedicated Word reference cases: seven matching cases across fifteen pages, retained as an offline baseline.
- [ ] Full paragraph/table-row/glyph parity and large-book incremental/performance gates.

See [ADR-064](docs/adr/064-paragraph-pagination.md),
[engine policy](../../turjan-docengine/docs/PARAGRAPH-PAGINATION.md) and
[remaining detailed tasks](../typelior/docs/FORMATTING-PLAN.md).

## Practical table editing and ribbon previews (2026-12-03)

- [x] Typelior ribbon previews use the styles-table canonical renderer, resolved
  styles and captions; invalidate on inheritance/history/size/density changes.
- [x] Keep unchanged preview images during ordinary typing; cover actual RGB output.
- [x] SDK 0.8.1 current-cell/indexed row and column deletion, nested ownership cleanup,
  independent neighbor carets, atomic rollback and exact Undo/Redo.
- [x] fltk-writer 0.1.1 read-only checked deletion/reveal commands; Typelior table
  tools/native menu and Dutch labels. No new persisted model fields.
- [x] Preferred column widths and draggable separators (see completed width profile below).
- [ ] Complete spanning/merged topology, cell formatting and professional pagination.

Follow the [three-part table plan](../typelior/docs/TABLE-EDITING-PLAN.md).
Paragraph/OpenType/Word/performance requirements above remain open. See
[ADR-065](docs/adr/065-table-band-deletion-and-ribbon-previews.md).

## Complete table scope and preferred columns (2026-12-04)

The [full table plan](../typelior/docs/TABLE-EDITING-PLAN.md) now explicitly includes
cell/table split and merge, structural selections, row/table resizing, repeated
headers, scoped properties, per-edge borders, cell fill/patterns, floating/in-flow
placement, numbered captions/cross-references, accessibility and interoperability.

- [x] SDK 0.9 preferred physical column widths, no-op/validation, band preservation,
  nested structural constraints and common layout/hit/raster/PDF cell geometry.
- [x] Reusable canvas internal-column dragging, logical hit tolerance/resize cursor,
  guide-only feedback, release-only Undo entry and Escape/revision/viewport cancellation.
- [x] Conditional host v10 recovery, exact v1-v9 compatibility and SQLite reopen.
- [x] Automatic-width reset in contextual Table tools, with Dutch caption.
- [x] Exact numeric width/distribution controls and structural selection (see next increment).
- [ ] Expanded nested/DPI/physical-input qualification and merge/split support.

Current implementation uses fltk-writer 0.1.2 and Turjan SDK 0.9.0. See
[ADR-066](docs/adr/066-preferred-table-columns.md) and
[engine contract](../../turjan-docengine/docs/TABLE-WIDTHS.md).

## Structural selections and first properties (2026-12-04)

- [x] SDK 0.10 tracked rectangular/row/column/table selection, independent views,
  quoted TSV, atomic content clear/replacement and selected multi-band deletion.
- [x] Recursive selection formatting, theme-aware overlays, row/column/corner
  gutters, Ctrl/Shift/cross-cell drag and keyboard context entry.
- [x] fltk-writer 0.1.3 entirely replaceable table context callback; Typelior native
  menu/ribbon commands and Dutch labels.
- [x] Exact numeric/distribution controls, in-flow alignment/indent and metadata;
  private native Table/Column/Alternative-text pages with one-command OK/Cancel.
- [x] Conditional host v11 persistence; preserve earlier byte profiles and schema.
- [x] Canonical span/coverage model, merge/split/refinement, retained content/references
  and tracked selections through edits/history (B.1; see ADR-069).
- [ ] Remaining property pages, row heights/headers, borders/shading, floating wrap,
  captions and full physical-input/DPI/Word/DOCX/performance qualification.

See [ADR-067](docs/adr/067-structural-table-selection.md) and the
[detailed table plan](../typelior/docs/TABLE-EDITING-PLAN.md).

## Ordered Word-level table delivery

The [table plan](../typelior/docs/TABLE-EDITING-PLAN.md) is the authoritative current
checklist: A basic editing; B merge/split (delivered); C full properties (active); D borders/
shading/styles; E pagination/floating/captions; F interoperability/production gates.
B.1 starts with common engine cell addressing, then explicit coverage and atomic
content/history semantics. Native commands follow working model/layout/recovery.
See [ADR-068](docs/adr/068-table-grid-query-boundary.md). Pure query preparation
uses SDK 0.10.1, without a new payload or existing value-layout change.

## B.1 delivered (2026-12-04)

- [x] SDK 0.11 unique owners/explicit coverage, rectangle closure and validation.
- [x] Atomic merge/split/shared-grid refinement, spanning band operations, nested
  content/references/attachments and exact snapshot/history semantics.
- [x] Span-aware layout/hits/selection/grid/PDF and unit-width separator geometry.
- [x] Writer 0.1.4 readonly commands; Typelior native ribbon/context/split dialog.
- [x] Conditional v12 SQLite payload, installed consumers and Word-backed limited
  ownership/content/physical-width reference proof.
- [x] B.2 table split/join, preserving stable owners and multi-window history.
- [ ] Remaining property/style/pagination/interop gates.

See [ADR-069](docs/adr/069-cell-spans-merge-and-split.md) and the
[authoritative checklist](../typelior/docs/TABLE-EDITING-PLAN.md).

## C.1: Vertical cell alignment (2026-12-04)

- [x] Engine 0.12 owns top/center/bottom per stable cell Story, structural scope,
  nested/span geometry, history and inheritance without paragraph rewriting.
- [x] Writer 0.1.6 readonly command; translated native ribbon/context and Cell
  property draft; conditional host v13 persistence with old byte profiles intact.
- [x] Synthetic model/recovery/layout/PDF/native behavior and installed consumers.
- [ ] Remaining C: row heights/resizing, custom margins, direction and width modes.

See [ADR-073](docs/adr/073-vertical-cell-alignment.md) and the
[authoritative table plan](../typelior/docs/TABLE-EDITING-PLAN.md).

## C.2: Logical row heights (2026-12-04)

- [x] Engine 0.13 row rules/history/structural inheritance and final ancestor clips.
- [x] Writer 0.1.7 reusable readonly row command and shared visible paint/input bounds.
- [x] Typelior native Row page/ribbon/context with private drafts and v14 recovery.
- [ ] Remaining C: row/whole-table drag, distribution, margins, direction and auto-fit.

See [ADR-074](docs/adr/074-row-heights-and-clipped-cell-flow.md) and the
[authoritative table plan](../typelior/docs/TABLE-EDITING-PLAN.md).

## Repeated table headers (2026-12-05)

Row properties now offers Header rows (zero disables repetition), also reachable
from the table ribbon/context size controls. It edits a private Table draft,
validates merged-boundary compatibility, preflights canonical layout and commits
one expected-revision edit. Cancel/error leaves source/history unchanged.
The engine owns prefix membership and pagination; writer owns caret occurrence;
Typelior owns controls, translations and conditional v18 persistence. See engine
TABLE-HEADERS.md and writer ADR-078. No new reusable widget or dependency is added.
The icon is original MIT SVG and shares existing theme/DPI/disabled treatment.

Full row splitting, floating tables and broad physical-input/DPI qualification
remain open. Text-to-table conversion is not yet implemented.

See [the table plan](../typelior/docs/TABLE-EDITING-PLAN.md) for checked delivered items and explicit remaining gates.

## Contextual table design and menu images

Table layout and Table design are separate contextual pages, both hidden outside
cells. Layout keeps structure, sizing and cell alignment. Design hosts the shared
border/shading/header dialogs, five existing table presets and six appearance
flags. Native choice/check callbacks author one revision-checked property edit;
readonly is inert and Undo restores canonical and control state. These appearance
flags are independent of actual repeated-header count. No new engine property is
needed for these existing styles.

Table context SVGs use fltk-toolbar MenuIcons after complete submenu construction
and CSS application. Resolve final indices by command ID, since inserting children
into an earlier submenu shifts later numeric positions. The adapter preserves
original CSS text label type, native shortcuts/checks, and restores FLTK caption
ownership before cleanup. Use the source window screen for DPI, not monitor zero.
No application-specific ribbon CSS or custom menu painter is introduced.

Floating formatting toolbar and a live draft table preview remain open; the shared
style selector is currently a native choice, not a Word-style preview gallery.

Keep fitting tables and the insertion/control increments are recorded in the
Typelior table plan; original 1.2/1.3 completion and broader 2.2 gates remain open.

## Architecture and Word cell-policy snapshot (2026-12-07)

- [x] Document the actual engine/widget/host separation and its graphical data flow.
- [x] Capture eight synthetic Word 16.0.20625 cell-option probes; retain hashes,
  source preservation and reviewed offline policy observations.
- [x] Correct short-fit expansion to natural glyph widths plus cluster spacing
  in SDK 0.19.1, retaining writer 0.1.14 API and checkpoint v21.
- [ ] Qualify noWrap/autofit width rules, exact font/layout agreement and general DOCX roundtrip.

The [interim report](../typelior/docs/ARCHITECTURE-STATUS-2026-12-07.md) separates
native editing/layout capability from file compatibility. General DOCX read/write,
complete review/Scheme/AI and public interactive marking/custom paint embedding
contracts are not delivered by these observations. Full incremental pagination,
rotated/floating table flow and physical-input stress remain open.

## Recursive nested rows (2026-12-07)

- [x] Reuse SDK 0.19.2 row/span fragmentation for oversized opted-in nested rows.
- [x] Preserve canonical text/IDs, all-level native headers, logical heights and existing writer input API.
- [ ] Rotated/floating flow, general DOCX interoperability and full physical stress.

See [ADR 090](docs/adr/090-recursive-nested-row-fragments.md) and the host table plan for qualified scope. Writer remains 0.1.14; checkpoint remains v21.

## External DOCX reference corpus research (2026-12-07)

- [x] Inspect pinned LibreOffice, neurotic_docx_bench, Open XML SDK/PowerTools and POI inventories and actual test/scorer code.
- [x] Record Make or Reuse Open Source boundary and fixture licensing/provenance distinction in [ADR 091](docs/adr/091-docx-compatibility-corpora.md).
- [ ] Admit an initial 30-document manifest, implement the declared DOCX import/export profile and run schema/semantic/Word-rendering tests.

See [the host review](../typelior/docs/DOCX-COMPATIBILITY-CORPORA.md). Research is complete; external-corpus execution and a Typelior DOCX compatibility score are not yet delivered.

## Floating units and first external fixtures (2026-12-07)

- [x] SDK 0.19.3 atomic reanchor/move/resize/wrap/z-order command for existing image/text/table-containing frames, with model/history/recovery and installed-core evidence.
- [x] Opt-in offline qualification of three pinned external DOCX fixtures and cache corruption/path/expectation guards.
- [ ] Common physical placement/exclusion, floating-table layout, native selection/dragging and Word import/export mapping.

See [ADR 092](docs/adr/092-shared-floating-placement.md) and [the ordered host plan](../typelior/docs/FLOATING-OBJECTS-PLAN.md). Current rendering still rejects anchored objects; fixture qualification is not a DOCX compatibility score.

## Initial DOCX import/export (SDK 0.20, 2026-12-07)

- [x] Optional headless `turjan::docx`: bounded OPC/ZIP/XML import and export of the declared strict profile (text, styles, character/paragraph properties, one section, ordinary/nested/merged tables, bookmarks), with structured unsupported/normalization reports. See [ADR 093](docs/adr/093-docx-interchange-component.md) and the [engine profile](../../turjan-docengine/docs/DOCX-PROFILE.md).
- [x] Semantic roundtrip, independent ZIP/XML, hostile-package, 400 deterministic damaged-XML mutation and pinned-fixture tests; 1200 mutations also clean under MSVC AddressSanitizer.
- [x] Word 16.0.20625 opened, saved and PDF-exported two synthetic exports; the strict importer reads Word's resaved copies with equal semantics.
- [ ] Typelior Open/Save As with coverage UI and atomic destination handling; fields, numbering, hyperlinks, comments/revisions, headers/footers, images and floating objects; the 30-document external corpus and a compatibility score; non-Windows qualification.

Completes the engine half of 4.2's initial profile; it is not general Word compatibility. See [QUALITY.md](../typelior/docs/QUALITY.md) for evidence and limits.

## DOCX Open/Save As in Typelior and the step plan (2026-12-07)

- [x] SDK 0.20.1: `Edit::replace_document` (atomic, undoable, ID-frontier safe) and `DocxOptions::first_id`; installed-consumer symbol check.
- [x] Typelior File menu: Open DOCX, Save, Save as DOCX with native choosers, replacement confirmation, omission dialog, atomic save, title/status, Dutch and English; headless workflow test and native smoke stage.
- [x] Normalizations that keep the visible result are information: autofit tables, theme colors, character styles (flattened).
- [x] [DOCX-PLAN.md](../typelior/docs/DOCX-PLAN.md): ordered steps D2-D14 with gates; table interchange status in the table plan, section F.
- [ ] D2 remainder (readable report, missing-font notice, settings, background I/O, 30-document manifest), then hyperlinks, lists, fields (blocked by inline field layout), headers/footers, images, notes, styles, review, preservation of unknown parts.

Typelior's DOCX path is not remembered across sessions and import/export run on the GUI thread; both are listed in the plan.
