# ADR-049: Theme feedback and consistent ribbon settings actions

Date: 2026-12-01. Status: implemented UI refinement.

## Make or Reuse Open Source

Reuse FLTK's native choice arrow, cursors, palette, browser scrolling/row damage
and button semantics. Extend fltk-fontchooser 0.1.1 with separate hover paint state,
copying host input properties rather than introducing a second skin. Extend
fltk-ribbon 0.2.1 with a small public DialogLauncher whose line-drawn mark avoids
font/SVG dependencies. Its native box can use the existing optional fltk-css wrapper.
The focused additions require no fork, paid service or new runtime dependency.

## Boundaries and behavior

Font-row hover uses an arrow cursor and a theme-derived background; search keeps
its insertion cursor. Only old/new rows invalidate. Hover never commits, changes
MRU or authors a document. The picker arrow follows the active FLTK scheme.
Typelior supplies canonical per-face ink and retains snapshot/font-generation
invariants. Its point-size field remains native Fl_Input_Choice.

Paragraph and Styles caption-corner buttons now use one settings mark and keep
their host callbacks/tooltips. Group captions are about 80% of their previous size;
other text sizes/geometry remain. The ribbon contains no document/dialog policy.
Writer/core gain no host dependency; SDK 0.3.2, SQLite and payloads are unchanged.

## Evidence and limits

Windows/MSVC Release: chooser native/example 2/2, installed consumer 1/1; ribbon
native and independently installed consumers 1/1 each; Typelior source/installed
17/17 each. Native cursor/glyph/hover pixel tests and actual light/dark captures
support the behavior. Home PDF retains Unicode/embedded fonts. No real recovery,
patient files or clipboard are used. Office appearance/accessibility/other-platform
parity are not claimed. Anathrion custom menu/marker hooks remain future work.

Component details: [chooser decision](../../../fltk-fontchooser/docs/adr/001-native-font-chooser.md),
[ribbon decision](../../../fltk-ribbon/docs/adr/004-dialog-launcher-and-caption-hierarchy.md),
and [Typelior progress](../../../typelior/docs/ROADMAP.md#stage4-phase-41-progress---initial-editor-and-typelior-application).
