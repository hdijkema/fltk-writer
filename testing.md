# Verification and acceptance

Implemented C++ component checks now cover atomic Unicode edits/rollback, paragraph
identity and sharing, bounded undo/redo, scoped observer lifetimes/reentrancy,
version-checked AI proposals, snapshot readers, native view selection/lifetime,
example smoke, a separate headless build and installed core/view consumers.
See DEVELOPMENT.md. The rows drawn by the diagnostic view are not page-layout
goldens. Earlier engine research results below remain separately scoped.

## What is exercised now

See [probe instructions/results](poc/README.md). The C++ executable uses upstream's
real C header and static library. The Python companion independently tests the
same shared ABI with proper pointer declarations and JSON parsing. WordCraft's
model has 329 passing upstream tests locally; the separate layout suite has 827
active passes with pinned language data, plus 2 ignored performance checks tested
separately. Do not extrapolate these to complete DOCX/book compatibility. No patient
files are opened.

## Test layers

- Model invariants: edits/inverses, atomic rollback, IDs, styles/cycles, review anchors.
- Text: UTF-8/scalar/grapheme/UTF-16 conversions, combining marks, ZWJ, bidi, IME.
- Layout: fresh vs incremental equality after every edit class; dirty/style/font changes.
- Rendering/PDF: pinned fonts, vector/text structure, embedded subsets and ToUnicode.
- Formats: semantic and package-part roundtrips, reported losses, hostile size/depth limits.
- Native boundary: errors, ownership, cancellation, repeated open/close, invalid/null inputs.
- UI: two windows sharing one document with independent carets/scroll/zoom, undo visible in both.
- Recovery: interrupted save, process termination, bounded cleanable history, stale revision prevention.
- Scheme: same commands/undo as UI; exceptions and interruption leave consistent state.

Fixtures cover letters, forms, a large table, notes, multi-column sections, floats,
text boxes, comments/revisions and a 300-page Dutch book. Keep minimal fixtures for
one feature and interaction fixtures that combine them. Record source/provenance,
font hashes, data versions and layout profile alongside every golden.

The book geometry and 36-baseline/line-box distinction are in [layout-engine.md](layout-engine.md).
No book golden is approved until EB Garamond is supplied through a real font API,
Dutch hyphenation works and screen/PDF logical layout agrees. Test deterministic
line/page results on Windows, Linux and macOS; currently only Windows was exercised.

## Proposed performance budgets, not measured promises

On a documented midrange machine: warm local edit-to-visible response p95 <= 30 ms
for a 300-page text document; no typing callback blocked > 100 ms; cold empty-editor
startup <= 1 s; incremental edit work should depend on affected content rather than
whole-document length when layout stabilizes. Initial aspirational distributions:
<= 50 MiB compressed basic app including Latin fonts, idle working set <= 100 MiB,
300-page text working set <= 250 MiB. Image-heavy documents get separately specified
budgets. Revisit these targets using measured features, not arbitrary trimming.

Report raw samples, median/p95, cache warm/cold status, CPU/OS/build settings, font
and document sizes. The current three-sample ABI experiment cannot estimate p95;
it measures insert-plus-pageCount including full SDK relayout. Build times on this
busy machine are not runtime-latency measurements. Profile before introducing
concurrency or replacing data structures.

## Differential compatibility

Compare exported PDFs/XML with LibreOffice and optionally licensed Word, recording
version and compatibility settings. A reference product is an oracle, not the
definition of our book profile. Explicit expected differences stay documented.
Use property/operation-count tests where elapsed timings would be noisy. Freeze
regressions before upgrading the engine; archive a reproducible offline build.

## Phase 2 reference inputs

See [reference corpus](../typelior/tests/reference/README.md) for six synthetic DOCX cases,
semantic expectations and the Word capture/geometry/roundtrip protocol. Generated
packages have now been captured in Word 16.0.20625, resaved and PDF-exported.
Six DOCX self-roundtrips, seven PDF page dimensions and reviewed metadata pass
independent checks. An offline Python test binds observations to exact input hashes.
This is Word reference evidence, not writer import/export or layout equivalence.
See [phase 2 results](../typelior/docs/ROADMAP.md#stage2-phase-2-results-and-phase-3-entry-gate) for all current suites.

## Phase 3.1 current checks

Canonical structure/history scenarios run in Typelior through public APIs. Source
and installed suites pass 5/5; the standalone installed-core project passes 2/2.
An installed optional shaping consumer passes 1/1 with pinned font bytes and no
FLTK/Cairo/Word. See [phase 3 progress](../typelior/docs/ROADMAP.md#stage3-phase-3-progress-basic-layout-and-native-viewport-delivered).
These do not qualify paragraph layout, pagination, object painting or performance.

## Rotated navigation and native-test correction (writer 0.1.16)

Explicit view selection clears its previous physical arrow-navigation goal.
The host's synthetic non-text keys now carry an empty text payload/reset compose
state and restore all FLTK globals; native Windows polling could otherwise leave
printable bytes behind even when dispatch was suppressed. Normal application
compose/key behavior and canonical state are unchanged. A source-invariant,
installed two-window regression covers both rotations, reverse/Shift arrows and
zoom. Source designs and Typelior ROADMAP/QUALITY retain scope and evidence.
