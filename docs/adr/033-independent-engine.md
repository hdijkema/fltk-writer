# ADR-033: Extract Turjan++ as an independent engine

Status: Implemented; extraction qualification recorded separately, 2026-11-29.

## Make or Reuse Open Source analysis

Reuse the tested existing C++ engine unchanged in behavior. Extract its single
implementation and per-source designs into turjan-docengine rather than maintain
a widget-owned model or rewrite it for another frontend. Continue the selected
utf8proc/HarfBuzz/FriBidi/UniBreak/Cairo/FreeType facilities and their source pins.
No new toolkit, document engine dependency or language/runtime is introduced.

## Boundaries

- Turjan++ owns canonical state, history/commands, styles/topology/fields, exact font
  ownership, shaping/layout/geometry, background layout and optional RGB/PDF output.
- fltk-writer owns FLTK views, native keys/IME/clipboard, screen transforms and tile
  caching. It can build against an installed engine package without engine sources.
- Typelior owns application menus/chrome, shared windows, translation callbacks,
  SQLite encoding/recovery, document workflows and integration/reference tests.

The engine uses headers turjan/... and namespace turjan. Separate exported targets
are turjan::core, shaping, layout and renderer. Core-only discovery imports no
optional typography/GUI dependency. Native fltk-writer targets remain view and
paged-view, with independently discoverable Turjan dependencies.

## Compatibility and migration

The pre-extraction working baseline is fltk-writer fd40cc7 and Typelior cd40444,
both committed/pushed before moving files. Maintain source provenance and licenses.
fltk-writer temporarily retains engine header forwards and CMake target aliases
for existing source consumers. There is no second model/layout implementation.
New headless consumers request turjan-docengine directly. Rebuild binary consumers;
the experimental namespace/symbol ABI changes and has no old-binary guarantee.

Host checkpoint fields, version, IDs, allocator frontier and encoding are unchanged.
A synthetic full-graph SQLite checkpoint captured before extraction is reopened and
re-encoded after it; exact canonical bytes must match. No clinical database/key,
schema conversion or production recovery store is used for qualification.

## Qualification

Build/test a minimal engine with every optional dependency disabled, a full engine,
installed core from that full SDK with optional discovery disabled, independent
widgets against the installed engine, and Typelior source/installed modes. Run the
headless model/storage/shaping/layout and native screen/PDF scenarios through their
new package boundaries. Update docs/module maps and the shared roadmap with results.
Outstanding step 4.1 platform IME/clipboard/navigation qualification is not resolved
by moving repositories and must remain marked open.

Results: minimal/full engine 1/1 each; isolated full-SDK core 1/1; independent
widgets 2/2; legacy core/view consumers 1/1 each; Typelior model 3/3, shaping 1/1,
layout/PDF 5/5, native viewport 3/3 and source/installed apps 9/9 each. The captured
1,389-byte canonical recovery payload survives exactly. An immutable synthetic
fixture/manifest makes that regression reproducible after the split.
