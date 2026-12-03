# ADR-048: Adopt the independent native font chooser in Typelior

Date: 2026-12-01. Status: implemented first reusable chooser/host adapter profile.

## Make or Reuse Open Source

Reuse the new independent fltk-fontchooser library, which extends existing FLTK
input/button/browser/menu infrastructure. It depends only on FLTK/C++17 and retains
the new repository's LGPL-2.1-or-later license. Typelior's LGPL-3 host adapter supplies
actual Turjan previews; neither fltk-writer nor the chooser acquires clinical,
database or application workflow dependencies. No engine/schema/payload changes.

An ordinary Fl_Choice has no editable filtering, per-face row rendering or recent
sections. A larger GUI/font framework would duplicate existing native facilities.
Compact independent source/install contracts preserve standalone maintenance;
normal configuration never downloads dependencies. Native default previews remain
available to hosts without a document engine, including a standalone example.

## Behavior and boundaries

Original catalog indexes remain stable; dropdown matches are sorted by folded
UTF-8 names. Search/hover/navigation are private candidates. Only click/Enter calls
the host, preserving selected-character/style commands and atomic undo. Escape,
outside and nested-style cancellation preserve document state. Recent families
share an explicit in-memory session history, with independent widget selections.
Translations/current palette are host supplied; no hidden disk state is created.

Typelior loads preview-only owning bindings through FontCatalog.load without
advancing its document resource generation. Its row renderer uses exact canonical
font bytes/index/axes/synthesis and retains a bounded RGB/alpha-mask cache (48 rows,
estimated 16 MiB pixels, one current row retained). Colors resolve to actual RGB so
theme palette-index changes recolor correctly. Hover does not relayout the document.
Rendering failure falls back to native name display; command validation remains.

The chooser is used by Home, Modify style and nested Font. Small result sets shrink,
large catalogs scroll and only visible rows paint. Native lifetime code restores
focus/grab and supports host teardown/nested event loops. Public picker types never
enter Turjan. See [component API](../../../fltk-fontchooser/API.md) and
[host adapter](../../../typelior/src/font_chooser.cpp.design.md).

This work leaves [Anathrion's menu/marker contract](../HOST-EXTENSIONS.md) explicitly
required and unimplemented. It neither adds Typelior chrome to fltk-writer nor
pretends host drawing/menu hooks exist. Font-theme grouping, cloud fonts, physical
IME/accessibility, other platforms and representative performance remain unqualified.

## Qualification

Windows/MSVC Release source/installed Typelior suites pass 17/17 each. Independent
chooser native contracts/example pass 2/2 and installed consumer 1/1. The native
timer-close regression passes five consecutive focused runs after correcting an
unbounded wait that depended on another native input message. Actual bundled/OS
light/dark dropdowns and production Home PDF are reviewed. No new C++ warnings;
existing relocated-build MSB8028 warnings remain.

The component's native contracts cover literal/UTF-8 filtering, callback boundaries,
shared history versus independent selection, cancel/outside, themes, visible rows
and owner teardown; an independent installed consumer compiles/runs that contract.
Typelior additionally opens actual Home/style pickers, checks nested modal recovery,
selection-command behavior and unchanged snapshot/font generation on browsing.
Actual light/dark dropdowns and production embedded-font PDF are reviewed using
synthetic isolated documents. No Word, user recovery, patient data or OS clipboard.

Licensing update (2026-12-03): original fltk-* project code now uses
LGPL-2.0-only WITH FLTK-exception by owner instruction; see ../LICENSING.md.
Independent engine/application/dependency terms remain unchanged.
