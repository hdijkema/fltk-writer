# Current editor ownership (2026-12-13)

The component includes reusable editor policy and will own document dialogs/panels
and its default ribbon; generic ribbon primitives remain fltk-ribbon. Current
migration scope is [ADR-121](adr/121-reusable-editor-and-environment.md).

- [formatting.h](../include/fltk_writer/formatting.h): public headless formatting queries/commands; [contract](../include/fltk_writer/formatting.h.design.md).
- [formatting.cpp](../src/formatting.cpp): single canonical policy implementation; [design](../src/formatting.cpp.design.md).
- [formatting consumer](../tests/formatting-consumer/main.cpp): independent source/installed second-host contract.

The older module inventory below retains historical milestones, not the current
ownership of all editor chrome or a second engine implementation.

# Module map

Current repository boundary (2026-11-29): canonical engine implementation now lives
in turjan-docengine. This repository owns native widgets and temporary engine
source-compatibility forwards. See [ADR-033](adr/033-independent-engine.md)
for the current package/ownership contract. Earlier design/milestone detail below
is retained where it describes valid legacy API or project history.

The current component has a C++ document core and an optional diagnostic FLTK view.
The older Rust probe remains independent research code. Upstream checkouts and
Cargo products live under ignored `build/research` and are unmodified.

| Maintained source | Responsibility | Design |
| --- | --- | --- |
| [document.h](../include/fltk_writer/document.h) | Public model/transaction/snapshot/observer contract | [design](../include/fltk_writer/document.h.design.md) |
| [document.cpp](../../turjan-docengine/src/document.cpp) | COW operations, atomic publication, history, revision checks | [design](../../turjan-docengine/src/document.cpp.design.md) |
| [style.h](../include/fltk_writer/style.h) | Resolved style/physical page inputs | [design](../include/fltk_writer/style.h.design.md) |
| [style.cpp](../../turjan-docengine/src/style.cpp) | Validate authored inputs before publication | [design](../../turjan-docengine/src/style.cpp.design.md) |
| [view.h](../include/fltk_writer/view.h) | Diagnostic FLTK binding/selection API | [design](../include/fltk_writer/view.h.design.md) |
| [view.cpp](../src/view.cpp) | Scoped subscription and visible paragraph drawing | [design](../src/view.cpp.design.md) |
| [CMakeLists.txt](../CMakeLists.txt) | Core/view targets, tests and install exports | [design](../CMakeLists.txt.design.md) |
| [Package config](../cmake/fltk-writer-config.cmake.in) | Separate installed core/view discovery | [design](../cmake/fltk-writer-config.cmake.in.design.md) |
| [component.cpp](../examples/component.cpp) | Host example with two views and commands | [design](../examples/component.cpp.design.md) |
| [Document tests](../../turjan-docengine/tests/document.cpp) | Atomicity/history/Unicode/AI/thread contracts | [design](../../turjan-docengine/tests/document.cpp.design.md) |
| [View tests](../tests/view.cpp) | Native shared-state/lifetime and PNG capture | [design](../tests/view.cpp.design.md) |
| [Consumer CMake](../tests/consumer/CMakeLists.txt) | Installed target/dependency verification | [design](../tests/consumer/CMakeLists.txt.design.md) |
| [Consumer](../tests/consumer/main.cpp) | External core/view API usage | [design](../tests/consumer/main.cpp.design.md) |
| [poc/main.cpp](../poc/main.cpp) | C++ ownership and static ABI integration | [design](../poc/main.cpp.design.md) |
| [poc/CMakeLists.txt](../poc/CMakeLists.txt) | Independent probe build/CTest | [design](../poc/CMakeLists.txt.design.md) |
| [poc/inspect_abi.py](../poc/inspect_abi.py) | Shared ABI behavior and exploratory timing | [design](../poc/inspect_abi.py.design.md) |

Architecture/data flow: [design.md](../design.md). Build instructions and observed
results: [poc/README.md](../poc/README.md). Source-level engine responsibilities:
[audit](research/engine-audit.md). New source, CMake, CSS or SQL files must acquire
adjacent `<filename>.design.md` documents; unmodified third-party files are exempt.

- [fields.h](../include/fltk_writer/fields.h): pure semantic-field/context API,
  [design](../include/fltk_writer/fields.h.design.md).
- [fields.cpp](../../turjan-docengine/src/fields.cpp): ID lookup, bookmark extraction and page-value
  projection, [design](../../turjan-docengine/src/fields.cpp.design.md).


- [structure.h](../include/fltk_writer/structure.h): authored story/block topology,
  [design](../include/fltk_writer/structure.h.design.md).
- [structure.cpp](../../turjan-docengine/src/structure.cpp): immutable lookup and graph validation,
  [design](../../turjan-docengine/src/structure.cpp.design.md).
- [structure_edit.cpp](../../turjan-docengine/src/structure_edit.cpp): atomic graph operations/deletion,
  [design](../../turjan-docengine/src/structure_edit.cpp.design.md).
- [shaping.h](../include/fltk_writer/shaping.h): optional directed-run/font API,
  [design](../include/fltk_writer/shaping.h.design.md).
- [shaping.cpp](../../turjan-docengine/src/shaping.cpp): worker-local HB adapter over immutable bytes,
  [design](../../turjan-docengine/src/shaping.cpp.design.md).

- [layout.h](../include/fltk_writer/layout.h): optional headless page/geometry API,
  [design](../include/fltk_writer/layout.h.design.md).
- [layout.cpp](../../turjan-docengine/src/layout.cpp): paragraph analysis, full flow and queries,
  [design](../../turjan-docengine/src/layout.cpp.design.md).
- [FindFriBidi.cmake](../../turjan-docengine/cmake/FindFriBidi.cmake): static SDK discovery,
  [design](../../turjan-docengine/cmake/FindFriBidi.cmake.design.md).
- [libunibreak packaging](../../turjan-docengine/cmake/libunibreak/CMakeLists.txt): explicit standalone
  source build/test/install, [design](../../turjan-docengine/cmake/libunibreak/CMakeLists.txt.design.md).

- [layout_session.h](../include/fltk_writer/layout_session.h) and
  [implementation](../../turjan-docengine/src/layout_session.cpp): shared worker/current-revision
  publication, [API design](../include/fltk_writer/layout_session.h.design.md),
  [implementation design](../../turjan-docengine/src/layout_session.cpp.design.md).
- [render.h](../include/fltk_writer/render.h) and [render.cpp](../../turjan-docengine/src/render.cpp):
  bounded RGB and positioned PDF, [API design](../include/fltk_writer/render.h.design.md),
  [implementation design](../../turjan-docengine/src/render.cpp.design.md).
- [paged_view.h](../include/fltk_writer/paged_view.h) and
  [paged_view.cpp](../src/paged_view.cpp): reusable page widget,
  [API design](../include/fltk_writer/paged_view.h.design.md),
  [implementation design](../src/paged_view.cpp.design.md).
- [FindWriterCairo.cmake](../../turjan-docengine/cmake/FindTurjanCairo.cmake): explicit static SDK,
  [design](../../turjan-docengine/cmake/FindTurjanCairo.cmake.design.md).

[Viewport architecture](VIEWPORT.md) traces commands through snapshots/workers and
independent windows. [Relocation evidence](RELOCATION.md) records the moved workspace.

- [text_editor.h](../include/fltk_writer/text_editor.h),
  [API design](../include/fltk_writer/text_editor.h.design.md),
  [implementation](../../turjan-docengine/src/text_editor.cpp), [design](../../turjan-docengine/src/text_editor.cpp.design.md):
  canonical body commands and view-local selection/grouping.
- [Editing architecture and qualification](EDITING.md) traces native events through
  transactions, other windows, layout and host recovery.

## Host composition and future extensions

[Host extensions](HOST-EXTENSIONS.md) assigns menus/interactive overlays to scoped
widget hooks, semantic markers/actions/storage to the host and range/snapshot
authority to Turjan. Public hooks still require implementation/acceptance tests.
The standalone [font chooser](../../fltk-fontchooser/README.md) is composed by
Typelior; no chooser, ribbon or recovery dependency enters fltk-writer.

## Native screen sampling (2026-12-02)

The paged adapter requires Turjan 0.5.1 and chooses LCD RGB/BGR from Windows
ClearType preferences for opaque physical-DPI tiles. Preference changes invalidate
tiles, not layout/history. Other screen paths use hinted gray. Export uses portable unhinted gray. same_ink compares complete character
paint state, including new effects and underline color. PDF/export remains portable.
See [ADR-056](adr/056-screen-font-sampling.md).

## Structural table interaction, 0.1.3

The paged view exposes tracked cell/row/column/table selections, themed overlays,
gutter gestures and a replaceable GUI-thread table-context callback. Turjan 0.10
owns clear/format/history and aligned/indented geometry; hosts own menus/dialogs.
Rebuild static consumers. See [contracts, workflow and remaining scope](adr/067-structural-table-selection.md).

## Merge/split and spanning geometry, 0.1.4

Reuse canonical SDK 0.11 coverage/edits/history and shared cell geometry. The view
adds readonly-checked merge/split forwarding and span-aware separator widths; the
host supplies native commands/drafts. Rebuild static consumers. See
[ownership, compatibility and qualification limits](adr/069-cell-spans-merge-and-split.md).

## B.2 table split/join (0.1.5)

Paged views forward `split_table()` (returns lower ID) and `join_table()` to the
canonical TextEditor after readonly checking, reset horizontal navigation goals
and invalidate through the existing moved path. Engine 0.11.1 supplies queries,
owner movement and history. No widget-specific topology or host menu policy is
introduced. Current row selection/caret determines the split; host controls can
use table_split_allowed/table_join_candidate for consistent enabled state.
See [ADR 070](adr/070-table-split-and-join.md).

## Repeated source occurrences (0.1.10 / SDK 0.16)

Repeated table headers share canonical paragraph/story IDs with their original
source. PagedView retains a preferred caret page before invalidating an exact hit
on editing, selection or relayout. Fallback caret resolution chooses the nearest
valid occurrence, so continuation editing does not jump to the primary header.
All shared views render fresh immutable layout; no duplicate text is authored.
Repeated rows do not expose row/corner resize selectors. Original geometry and
ordinary column/property edits retain existing behavior. Native two-view editing,
Undo and readonly qualification belongs to Typelior's viewport suite. Public engine
struct changes require rebuilding static consumers. See engine TABLE-HEADERS.md.

## Recursive nested rows (2026-12-07)

- [x] Reuse SDK 0.19.2 row/span fragmentation for oversized opted-in nested rows.
- [x] Preserve canonical text/IDs, all-level native headers, logical heights and existing writer input API.
- [ ] Rotated/floating flow, general DOCX interoperability and full physical stress.

See [ADR 090](adr/090-recursive-nested-row-fragments.md) and the host table plan for qualified scope. Writer remains 0.1.14; checkpoint remains v21.

Formatting-mark ownership: paged_view.h owns the small view-local display API;
[src/formatting_marks.h](../src/formatting_marks.h.design.md) derives immutable
source/line-based mark geometry; paged_view.cpp paints it as a screen overlay and
includes it in local damage. Engine model/render/export are not modified by the
view setting. Typelior owns its ribbon/menu/shortcut and preference.

## Table interaction module (2026-12-13)

[paged_view.cpp](../src/paged_view.cpp.design.md) owns current-page hover/drag,
selection cursors, handle/guide paint and preflight/commit. Private
[table_handles](../src/table_handles.h.design.md) derives frames and visible source
seam indices and supplies immutable cursor artwork. TextEditor/Document remain
the only source selection/edit authorities. Typelior owns the selection-aware
design ribbon through existing CSS/ribbon/color components; neither widget
geometry nor pen choices enter document persistence. See ADR 118.

## Word corner/table movement
The paged canvas separates corner click from deliberate drag, retaining source-neutral outline state until one preflighted expected-revision move. `table_toolbar` is an optional replaceable host hook, composed before the existing right-click context menu; it introduces no Typelior commands in writer. Lower-corner cell selection preserves text/caret priority. See [ADR 119](adr/119-real-floating-tables-and-modeless-formatting.md) for engine/UI/serialization boundaries and profile limits.
