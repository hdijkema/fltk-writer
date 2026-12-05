# 081: Contextual table design and native menu images

Status: implemented, 2026-12-05; host qualification recorded separately.

## Make or Reuse Open Source

Reuse existing ribbon Page/Column controls, native Fl_Choice/Fl_Check_Button, shared
SVG sources and engine appearance metadata. FLTK already supplies Fl_Multi_Label
for icon/text menu items; extend fltk-toolbar with a scoped SVG lifetime adapter
instead of writing an application menu renderer. Keep theme and command policy
with the host, generic caption/resource ownership in the reusable library.

## Contextual table design and menu images

Table layout and Table design are separate contextual pages, both hidden outside
cells. Layout keeps structure, sizing and cell alignment. Design hosts the shared
border/shading/header dialogs, five existing table presets and six appearance
flags. Native choice/check callbacks author one revision-checked property edit;
readonly is inert and Undo restores canonical and control state. These appearance
flags are independent of actual repeated-header count. No new engine property is
needed for these existing styles.

Table context SVGs use fltk-toolbar MenuIcons after complete submenu construction
and CSS application. Resolve final indices by command ID, since inserting children
into an earlier submenu shifts later numeric positions. The adapter preserves
original CSS text label type, native shortcuts/checks, and restores FLTK caption
ownership before cleanup. Use the source window screen for DPI, not monitor zero.
No application-specific ribbon CSS or custom menu painter is introduced.

Floating formatting toolbar and a live draft table preview remain open; the shared
style selector is currently a native choice, not a Word-style preview gallery.

Checkbox chrome uses the generic CSS 0.3.5 template correction: preserve native
checkbox box/down-box geometry while keeping CSS state/font/ink. This is separate
from push-button rendering; no Typelior-specific checkbox painter or CSS is added.

Qualification: toolbar source/installed 2/2 each, CSS native/source 3/3 and
installed 1/1, host source/installed 33/33 each with final targeted menubar checks.
Actual native light/dark context captures and checkbox/design pixels were inspected.
Caption and command ownership stay native; the broader accessibility gate is open.
