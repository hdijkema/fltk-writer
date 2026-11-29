# Build and development

Current: canonical topology and the initial optional headless layout profile are
delivered. The optional paginated native view is also implemented; the original
diagnostic view remains separate. See [VIEWPORT.md](VIEWPORT.md), [LAYOUT.md](LAYOUT.md) and
[the roadmap](../roadmap.md) for current scope, then the commands/milestone notes below.

## Dependencies

CMake >= 3.24, C++20 compiler, utf8proc >= 2.12; FLTK >= 1.4.5 for the optional view.
Normal configuration never downloads dependencies. Point CMAKE_PREFIX_PATH or the
individual package DIR variables to your installed SDKs. Local developer hints
also find the sibling FLTK SDK and utf8proc-2.12.0/install under either the
workspace dependencies directory or the shared C:/devel/dependencies directory.

The tested utf8proc release is v2.12.0, commit
`79cdd5ab40c79afa559f689ffc13b76812dee1ac`; source is unmodified. It was built with
BUILD_SHARED_LIBS=OFF and installed from its own CMake project. Its MIT/Unicode
notices and this component's LGPLv3/GPLv3 texts are in LICENSES. The older root
LICENSE text is retained; new source grants are explicit LGPL-3.0-or-later.

## Windows commands

```bat
cmake -S . -B build/component -G "Visual Studio 17 2022" -A x64 -DFLTK_WRITER_NATIVE_TESTS=ON
cmake --build build/component --config Release
ctest --test-dir build/component -C Release --output-on-failure
build\component\Release\fltk-writer-example.exe
```

The example demonstrates document commands and two read-only diagnostic views.
It does not provide text-caret editing or pagination. --smoke closes automatically.
Native tests require a display. For a model-only build:

```bat
cmake -S . -B build/headless -DFLTK_WRITER_BUILD_VIEW=OFF
cmake --build build/headless --config Release
ctest --test-dir build/headless -C Release --output-on-failure
```

## Installed consumers

Install with `cmake --install build/component --config Release --prefix <sdk>`.
The installed dependencies must remain independently discoverable. A headless
consumer uses `find_package(fltk-writer CONFIG REQUIRED COMPONENTS core)` and
links fltk-writer::core. Request COMPONENTS view and link fltk-writer::view for FLTK.

tests/consumer is an independent CMake project. Configure with CMAKE_PREFIX_PATH
containing the installed writer and utf8proc SDKs; add FLTK and
WRITER_CONSUMER_WITH_VIEW=ON for its GUI variant. Build and run its CTest in both
variants. No source-tree headers/aliases are used, which validates export boundaries.

## Module/data flow

Host command -> Document::edit -> private Edit draft -> utf8proc validation +
changed-paragraph copy -> immutable atomic publication -> scoped view observers
-> FLTK redraw. Background snapshot consumers run independently; a proposed write
returns to the owner with a base revision. No view uses background FLTK calls.

See [API](../API.md), [module map](MODULES.md) and each adjacent source design.
The native renderer currently draws paragraph rows for diagnosis. The future
shaping/layout implementation must be headless; FLTK row font metrics are not
canonical document geometry. Root builds do not include the older Rust poc.

## Verification and limits

Current Windows/MSVC checks: document contracts, native view lifetime/shared-state
contracts, example smoke, separate headless build, and installed core/view consumers.
The captured native view was visually inspected. No Word executable, AI service,
patient database or ZC4 key is used. Linux/macOS/all-open-toolchain validation,
layout/typography, formats, recovery storage and complete editing remain pending.

## Phase 2 model validation (2026-11-28)

Implemented additions: LiveRange operation maps/exact history, stateful Unicode
navigation boundaries, resolved paragraph formatting and physical PageSetup.
See [API](../API.md), [ADR-020](adr/020-text-ranges-and-layout-inputs.md) and
[recovery boundary](RECOVERY.md). Live ranges update before Document observers;
the diagnostic view still selects paragraphs rather than text ranges.

Windows/MSVC Release validation after these changes: component CTest 3/3,
headless core CTest 1/1, installed core consumer 1/1 and installed view consumer
1/1. Both packages were reinstalled before consumer builds. The installed consumers
exercise the new style header/symbols, grapheme function and tracking API.

Six synthetic DOCX inputs were generated, ZIP/XML checked and regenerated
byte-for-byte identically on Python 3.10. This is not Word/schema/geometry validation.
All maintained sources have adjacent designs and local prose links resolve.
Subsequent phase 2 gates now pass: source/build-backed HB/FT/Cairo probes,
Unicode 18 alignment, structural research and six Word captures. See
[the current results](../../typelior/docs/PHASE2-RESULTS.md). No production storage,
import, shaping, pagination or text editor is implied by these research results.

## Typelior integration host

Typelior now consumes this component from its sibling checkout or an installed
package. Its native integration scenarios and application smoke each pass on
Windows/MSVC. Word corpus generation/capture and end-to-end qualification are
maintained there; this repository retains unit/component/installed-consumer checks.
The old tests/reference location contains only a relocation pointer.

## Revisioned bookmarks and semantic fields

The core now exports fields.h for read-only REF/PAGEREF/PAGE/NUMPAGES projection.
DocumentState owns bookmark/field values and Edit transforms their anchors with
text in one transaction. See [API](../API.md) and [field/object contract](FIELDS-AND-OBJECTS.md). Windows validation:
component CTest 3/3, headless core 1/1, refreshed installed core/view consumers each
1/1. Typelior's source/installed suites pass 3/3; its standalone headless model
project passes 1/1 against the installed core. No real paginator or field UI is
claimed by the synthetic page-context tests. Bookmarks/fields add no dependency.

## Current qualified Unicode and research profile

The core's `unicode_version()` reports utf8proc data 18.0.0; upstream 2.12 passes
9/9 with actual Unicode 18 grapheme/normalization data. Writer component 3/3,
headless 1/1 and refreshed installed consumers 1/1 each pass after this upgrade.
At the phase 2 milestone, Typelior source/installed suites passed 4/4 with offline Python
reference check enabled. Separate typography/structure/PDF projects passed
1/1, 1/1 and 2/2. They are not ordinary application dependencies.

The optional Word reference campaign is maintained by Typelior, separate from this
component's tests. Its six completed captures do not prove writer layout equivalence.
Canonical story/block topology (ADR-027) was the first phase 3 implementation
gate; its completed first increment is described below.

## Phase 3.1: current build and API additions

The [canonical topology](STORIES.md) is now part of core, with no new dependency.
It replaces registry order with story blocks and shares atomic publication/history.
Typelior source/installed suites pass 5/5; standalone installed-core scenarios 2/2.
Installed core/view consumers exercise the new structure header/symbols and pass.

For the separate headless run adapter, enable FLTK_WRITER_BUILD_SHAPING=ON and
provide harfbuzz_DIR/CMAKE_PREFIX_PATH for the pinned HB SDK. This builds/installs
fltk-writer::shaping; ordinary core/view targets retain their existing dependencies.
Request COMPONENTS shaping from an installed package. [Typelior instructions](../../typelior/tests/shaping/README.md)
include the exact SDK/consumer commands; that consumer passes 1/1 headlessly.
The directed-run API now feeds the delivered basic layout component below.
Advanced typography and native page interaction remain separate work.

## Delivered initial 3.1 body profile

The later part of this increment now adds optional fltk-writer::layout and its
basic paragraph/page/geometry APIs. [LAYOUT.md](LAYOUT.md) defines the exact profile;
[Typelior setup](../../typelior/tests/layout/README.md) records reproducible explicit
source/SDK/consumer commands. Its full installed suite passes 5/5; libunibreak's
independent suite passes 6/6. Native 3.2 remains unstarted. Earlier in-progress notes
above describe intermediate milestones, not the final current state.

An additional core-only consumer was configured against the layout-capable SDK with
HarfBuzz/FriBidi/UniBreak/FLTK discovery explicitly disabled. It builds and passes
1/1, confirming optional exports do not introduce these dependencies into core use.

## Step 3.2 and workspace update (2026-11-28)

The native paginated widget is now available separately from the retained
row-diagnostic example. See [VIEWPORT.md](VIEWPORT.md) for targets, transforms,
thread ownership and limits, and [RELOCATION.md](RELOCATION.md) for the new
`C:/devel/zc5/FLTK` workspace and actual relocation verification matrix.

Enable FLTK_WRITER_BUILD_PAGED_VIEW=ON for renderer/layout/shaping plus native
pages; provision all SDKs explicitly. CAIRO_ROOT selects the qualified static
Cairo SDK and FriBidi_ROOT selects the paragraph bidi SDK. Other packages use
CMAKE_PREFIX_PATH. Installed consumers request COMPONENTS paged-view (or renderer
for headless output); core-only consumers do not acquire these dependencies.

Integration, cancellation, page painting, bitmap/PDF and screen/PDF scenarios live
in Typelior's tests/layout and tests/viewport. No ordinary build needs Word or a
network download. Only Windows/MSVC has been exercised; full editor/recovery,
other platforms and performance targets remain open.

## Step 4.1 current increment

TextEditor and Document undo groups/checkpoint import are now part of headless core.
The paged widget supports basic native editing; Typelior provides its first central
page/toolbar shell and host-owned SQLite recovery. [EDITING.md](EDITING.md) records
exact support and open IME/clipboard/navigation qualification. The shared roadmap
therefore keeps 4.1 In progress. A future engine repository split is proposed; the
current independently buildable targets remain unchanged until that step is executed.
