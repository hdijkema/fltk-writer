# fltk-writer

The first reusable C++ component is implemented: a headless document core and an
optional FLTK diagnostic view. It supports atomic UTF-8 paragraph edits, immutable
shared snapshots, split/join, undo/redo and version-checked asynchronous proposals.
Two views share one document while retaining independent paragraph selections.
Phase 2 adds tracked text ranges with affinity/exact undo, Unicode grapheme
boundaries and resolved paragraph styles/physical page inputs. The diagnostic view
has no text caret or style renderer yet. The [reference corpus](../typelior/tests/reference/README.md)
now includes reviewed Word 16.0.20625 metadata, DOCX self-roundtrips and PDF captures.
Phase 2 model/research gates are complete; see [results](../typelior/docs/PHASE2-RESULTS.md).
Pinned shaping/font and positioned PDF probes pass independently of the app.

The optional native paginated view now provides page painting, independent
scroll/zoom, mouse selection and hit testing over shared background layout.
[Viewport API and architecture](docs/VIEWPORT.md) describes the implemented scope.
This remains an early component; basic shaping/paragraph/page flow and output are
available in optional targets. Initial text-caret editing and host SQLite recovery are now implemented in step
4.1. [Editing scope](docs/EDITING.md) records the remaining platform qualification.
Mixed styled runs, DOCX/ODT, Scheme and AI generation follow later.
The current direction is [ADR-019](docs/adr/019-native-cpp-component.md): a new C++
engine with Word as a behavioral reference and targeted open source reuse.
See [API.md](API.md), [build instructions](docs/DEVELOPMENT.md),
[design.md](design.md), [source audit](docs/research/engine-audit.md) and the earlier
[OpenDoc integration experiment](poc/README.md).

The component must remain native, offline, small and independently maintainable.
All essential dependencies must be open source; commercial SDKs, paid extensions
and required services are excluded. Use Make or Reuse Open Source: reuse, extend
upstream, fork when justified, then implement a compact missing facility.
The native model and engine use C++. Reuse existing facilities rather than porting
whole engines solely to change their language. Rust adapters remain possible.

Requested design set:

- [Architecture](design.md)
- [Document model](document-model.md)
- [Layout engine](layout-engine.md)
- [Dependencies and licensing](dependencies.md)
- [Interoperability](interoperability.md)
- [Scheme and VBA migration](scripting.md)
- [Tests and performance criteria](testing.md)
- [Risks](risks.md)
- [Roadmap](roadmap.md)
- [Architecture Decision Records](docs/adr/README.md)
- [Source module map](docs/MODULES.md)

A full word-processing component for FLTK is the target, with a familiar document
object API, Scheme automation and optional AI co-writing. The implemented module
is the initial document/transaction foundation. It is not a finished Word-compatible
editor. Actual writer layout/DOCX comparison with Word remains future work.

Required capabilities include paragraph/character styles, tables, inline and
floating images, text frames, pagination, comments, review/track changes and
multiple independent views of one document. DOCX is the preferred interchange
format. Legacy ZC4 import belongs to a separate application adapter.

- [Requirements and acceptance matrix](docs/REQUIREMENTS.md)
- [Proposed architecture and API boundaries](docs/ARCHITECTURE.md)
- [Engine comparison and feasibility](docs/ENGINE-EVALUATION.md)

Default targets: `fltk-writer::core` (C++20 + utf8proc) and `fltk-writer::view`
(optional FLTK 1.4.5). `fltk-writer-example` demonstrates two diagnostic views and
host commands. Build/install/core-only and installed-consumer checks are described
in DEVELOPMENT.md. All patient-data tests must use synthetic input.

The repository's existing [LICENSE](LICENSE) contains LGPL 2.1. New probe source
explicitly uses LGPL-3.0-or-later for the proposed Apache-2.0 combination. Existing
and upstream files are not relicensed. See [ADR-002](docs/adr/002-licensing.md).

Typelior is now the standalone application and integration/reference test host.
See its sibling repository for interactive engine scenarios and Word captures;
component contract tests remain here. Engine and widgets remain separate CMake
targets in this repository, without an additional engine repository.

The initial model now includes revisioned bookmarks and anchored semantic fields
(plain REF, PAGEREF, PAGE and NUMPAGES). Evaluation needs explicit layout context for
page values and does not rewrite authored text. This is not yet full inline field
editing, actual pagination, rich field results or DOCX field roundtripping. See
[fields and structured objects](docs/FIELDS-AND-OBJECTS.md), including the required
text-box/linked-frame/story boundaries.

Step 3.1 is delivered for the initial [basic body-text profile](docs/LAYOUT.md):
canonical stories/blocks/history, optional directed-run shaping and headless
paragraph/page flow with bidi/fallback and caret/selection queries. Installed
targets are fltk-writer::shaping and fltk-writer::layout; core/view remain separate.
See [structural API](docs/STORIES.md) and [evidence](../typelior/docs/PHASE3-PROGRESS.md).
Step 3.2's native paginated viewport and advanced typography remain future work.
