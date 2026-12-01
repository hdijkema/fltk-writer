# ADR-047: Host-owned menus and interactive drawing extensions

Date: 2026-12-01. Status: accepted design requirement; hooks not implemented yet.

Anathrion must embed fltk-writer without inheriting Typelior workflows. Its clinical
markers require interactive hit/drawing/tooltip behavior and complete menu
replacement, beyond appending commands to an editor-owned menu.

## Make or Reuse Open Source

Reuse Turjan stable ranges/snapshots/history and existing FLTK native menu/event/
drawing infrastructure. Add compact scoped host hooks at the widget boundary when
implementing the two-host fixture; do not fork the editor, introduce another GUI
framework or store clinical metadata in fonts/styles/selection paint. No new
dependency or license decision is required by this contract.

The host controls semantics/actions/persistence. The view owns coordinate mapping,
clipping, z-order, pointer capture and damage. Menu policy must distinguish default,
augment, replace and suppress. Markers support custom paint and hit routing, with
current layout only, safe lifetimes, keyboard access and no mutation during drawing.
Persistent versus view-only markers and export semantics must be explicit.

[The concrete contract](../HOST-EXTENSIONS.md) records invocation context, event
handling, stale revisions, read-only behavior, detach and acceptance fixtures.
Existing APIs expose selection/hit/layout foundations; no new public hook/API is
claimed delivered by this decision. Anathrion integration and its persistence remain
future implementation work in the shared roadmap.
