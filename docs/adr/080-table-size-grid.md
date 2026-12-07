# 080: Reusable size grid for table insertion

Status: implemented, 2026-12-05; qualification recorded in Typelior.

## Make or Reuse Open Source

FLTK supplies windows, modal ownership, menu chrome, grab, buttons and logical-DPI
drawing. Reuse OptionalNumber and ribbon SplitButton. Add one compact SizeGrid
primitive and SizeMenu composition in fltk-utils: existing galleries select an item,
not a rectangular dimension range. A widget per cell and an application-owned
custom picker would add ownership/layout costs without benefit. No new dependency
or repository is needed. Use the same modal/grab restoration pattern as the shared
color chooser; host theme and translated captions stay injected callbacks.

## Table insertion and explicit scope (2026-12-05)

Insert/Table uses a shared `fltk-utils::SizeMenu` with a 10x8 rectangle picker.
Hover previews dimensions without editing. Arrow keys/Home/End choose a rectangle;
Enter/Space commit once; Escape/outside dismissal preserve source and restore
modal/grab/focus. The menu's further action opens native OptionalNumber fields
for 1..64 integral rows/columns. Exact counts remain constrained by available
page/cell width. Both paths use the same host insertion preflight on a private
Document/TextEditor and synchronous canonical layout, then one real view command.
Cancel, readonly and preflight failure publish nothing. A changed document while
the picker is open rejects its selection rather than silently targeting new text.

FLTK-utils owns primitive input/drawing and popup lifetime; Typelior owns labels,
theme callback, current source/revision, numeric dialog and commands. Existing
ribbon SplitButton composes the standard SVG action and native menu arrow. No
engine/SQLite/CSS dependency enters the utility. Source and installed utility
contracts exercise light/dark, four FLTK screen scales and popup restoration.
These synthetic native events are not physical mouse/keyboard qualification.

Deletion menus name selected rows/columns and their count; deleting the table and
its contents is separate from clearing selected cell contents. Readonly disables
destructive ribbon controls. See [table chapter](../../../typelior/docs/ROADMAP.md#tables-table-editing-plan) for remaining professional
row/cell, full physical/DPI, floating toolbar and accessibility gates.

Qualification: utils 6/6 (four scales, light/dark) and installed consumers 3/3.
Host source/installed 33/33 each exercise insertion and private failure/Cancel/Undo
paths. Captures were inspected; this is not physical OS event injection.
