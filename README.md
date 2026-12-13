# fltk-writer

Reusable FLTK word-processing component over the independent
**[Turjan++ document engine](../turjan-docengine/README.md)**.

This repository owns the diagnostic Fl_Writer_View and paginated
Fl_Paged_Writer_View: native input/composition/clipboard, focus/caret/selection,
scroll/zoom, screen transforms and visible raster caching. Canonical document
state, commands/history, shaping/layout and RGB/PDF rendering live once in
Turjan++. The component also owns reusable editor actions and, as they are extracted,
document dialogs/panels and the document-specific ribbon. Generic ribbon widgets
remain in fltk-ribbon. [Typelior](../typelior/README.md) composes the standard editor,
application windows, environment adapters and automatic SQLite recovery.

Writer 0.24.1 adds the independently usable headless `formatting` component.
See [current ownership and migration](docs/adr/121-reusable-editor-and-environment.md)
and [API/build usage](docs/DEVELOPMENT.md). Dialog/ribbon/print extraction is pending.

```cmake
find_package(fltk-writer 0.24.1 CONFIG REQUIRED COMPONENTS paged-view)
target_link_libraries(my_application PRIVATE fltk-writer::paged-view)
```

```cpp
#include <turjan/layout_session.h>
#include <fltk_writer/paged_view.h>
auto session = std::make_shared<turjan::LayoutSession>(document, fonts);
auto* view = new fltk_writer::Fl_Paged_Writer_View(0, 0, 800, 700, session);
```

The FLTK parent owns the widget. The session/document are shared; each view keeps
independent state. Widget/model commands stay on the GUI owner thread. Native
views consume exact immutable engine geometry.

- [Shared roadmap and progress](../typelior/docs/ROADMAP.md#shared-progress-at-a-glance)
- [Native editing and open qualification](docs/EDITING.md)
- [Viewport contract](docs/VIEWPORT.md)
- [Engine extraction decision](docs/adr/033-independent-engine.md)
- [Build development](docs/DEVELOPMENT.md)
- [Module map](docs/MODULES.md)

Source mode finds ../turjan-docengine; override FLTK_WRITER_ENGINE_SOURCE or
use FLTK_WRITER_USE_INSTALLED_ENGINE=ON. Independently provision SDKs; normal
configuration downloads nothing. Installed widgets discover the separate engine.

Temporary engine header forwards and fltk-writer::core/shaping/layout/renderer
aliases preserve existing source consumers. New headless code uses turjan headers
and targets directly. Rebuild binaries: the C++ ABI remains experimental.
Persisted checkpoint bytes are unchanged by the repository/namespace split.

Step 4.1 remains in progress: basic editing/recovery works, while real platform
IME/clipboard and navigation refinements remain open. Selected-character font
spans and typing attributes are implemented with Turjan SDK 0.2; rich-object layout,
DOCX/ODT, Scheme and AI remain later work. Only Windows is qualified so far; no
Word parity or performance target is claimed. Maintained project sources use LGPL-2.0-only WITH FLTK-exception;
[license inventory](LICENSES/README.md) records root/dependency scope. Earlier
engine research remains archival in this repository.

## Project license

Original project code is licensed under **LGPL-2.0-only WITH FLTK-exception**, matching
FLTK's LGPL version 2 plus its exception. See [LICENSE](LICENSE) for the full
grant and [licensing scope](docs/LICENSING.md) for third-party boundaries.

fltk-writer is based in part on the work of the
[FLTK project](https://www.fltk.org/).

## Current table interaction increment

Tracked cell/row/column/table selections, plain TSV copying, selected-content clearing
and selected-band operations now share canonical history. First properties cover
physical widths/distribution, in-flow alignment/indent and title/description.
The engine is SDK 0.11.1; fltk-writer is 0.1.5. Rebuild static consumers.
See [contracts, progress and remaining scope](docs/adr/067-structural-table-selection.md). Merge/split and spanning coverage are delivered in B.1. B.2 also delivers table split/join. Row/Cell
properties, headers, borders/shading, floating wrap and captions remain open.

## B.2 table split/join (0.1.5)

Paged views forward `split_table()` (returns lower ID) and `join_table()` to the
canonical TextEditor after readonly checking, reset horizontal navigation goals
and invalidate through the existing moved path. Engine 0.11.1 supplies queries,
owner movement and history. No widget-specific topology or host menu policy is
introduced. Current row selection/caret determines the split; host controls can
use table_split_allowed/table_join_candidate for consistent enabled state.
See [ADR 070](docs/adr/070-table-split-and-join.md).

Writer 0.1.15 aligns source and installed-package discovery with engine SDK 0.20.2. The widget API is unchanged; update both installed packages together.

## Rotated navigation and native-test correction (writer 0.1.16)

Explicit view selection clears its previous physical arrow-navigation goal.
The host's synthetic non-text keys now carry an empty text payload/reset compose
state and restore all FLTK globals; native Windows polling could otherwise leave
printable bytes behind even when dispatch was suppressed. Normal application
compose/key behavior and canonical state are unchanged. A source-invariant,
installed two-window regression covers both rotations, reverse/Shift arrows and
zoom. Source designs and Typelior ROADMAP/QUALITY retain scope and evidence.

Writer 0.2.0 requires Turjan++ 0.21.0 for the public outline-level style extension. Rebuild all static consumers; no new widget authority or layout policy is introduced.

Writer 0.3 requires Turjan++ 0.22. Ctrl+A/public select_all means the whole main
document, including nested tables. Mixed pointer ranges retain intervening
paragraphs; engine block_selection is the source of command and paint scope.
The editor's explicitly scoped select_all remains available for cell-only hosts.

Writer 0.4 adds optional screen-only formatting_marks(true) on the paged view:
paragraph/LF, space/nonbreaking-space, tab and cell-end diagnostics. The flag is
view-local and does not change document/history, layout, normal raster/PDF or DOCX.

Writer 0.24 requires SDK 0.42. Corner clicks establish a whole-table selection and request an optional host modeless toolbar through table_toolbar(callback); deliberate drags preflight/commit real body-table movement. The existing opposite square resizes, including fitting floating tables. Lower-corner cell selection does not depend on authored padding. Hosts may replace/disable toolbar and context callbacks independently. See docs/adr/119-real-floating-tables-and-modeless-formatting.md for profile limits and ownership.
