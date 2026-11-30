# ADR-041: Adopt reusable native ribbon composition in Typelior

Status: accepted and implemented. Date: 2026-11-30.

## Make or Reuse Open Source

Reuse the independent fltk-ribbon foundation: measured Column/Group placement,
SplitButton with native action/menu, Gallery and priority-based compact panels.
[Component ADR-002](../../../fltk-ribbon/docs/adr/002-ribbon-foundation.md) records
actual FLTK/toolbar/cell source/API inspection. fltk-cell draws/edits data-table
cells and supplies no ribbon widget layout; it is not added here.

Reuse existing fltk-toolbar::SvgButton and fltk-css Fl_Css_Widget adapters for
image ownership, DPI refresh and hover/checked/active states. This introduces no
new GUI toolkit, renderer or application-specific widget library. Presentation
explicitly outlives borrowing native controls. UI code remains independent of the
canonical engine/layout model; engine and writer gain no ribbon dependency.

Reuse a small regular 24-pixel SVG subset from Microsoft Fluent UI System Icons,
MIT licensed, pinned to a3de63245b4fa49c30e20d9838593a105affe774. Typelior retains
original artwork, upstream paths/hashes/license/notice under resources/icons.
Normal CMake verifies/embeds local markup. Runtime copies change only foreground
color for contrast; there are no icon downloads or external asset lookup at use.
This licensed system-icon set is distinct from proprietary Office artwork.

## Behavior and boundaries

Home's main/menu Paste paths both call the existing plain-text command. Font and
paragraph commands retain current whole-paragraph policy. Galleries retain host
selected state and six copied presets. Narrow groups open the same real controls;
commands publish canonical edits immediately and use existing undo/recovery.
Close/Escape dismiss presentation only. First group panels are modal and block
outside clicks; modeless dismissal, key tips, richer previews and accessibility
qualification remain future work. No installed-font enumeration, character runs,
linked style definitions or table column widths/resizing are implemented here.

## Evidence

Ribbon native source/installed consumer contracts each pass 1/1. Typelior source/
installed suites pass 13/13 each, including a real compact-panel font change/undo.
Actual wide/light/dark/narrow/panel captures were inspected, and production PDF
checks retain all three embedded families/Unicode. Existing synthetic recovery
compatibility tests remain unchanged. Tests use isolated data and no system
clipboard, user recovery, patient data or Word session. Windows Release is the
qualified target; these results do not prove other OS, screen reader or Word parity.
