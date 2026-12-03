# ADR-053: Reusable color selection and clearer font settings

Status: accepted, 2026-12-01.

## Make or Reuse Open Source

Use the independent LGPL-2.1-or-later fltk-colorchooser component for reusable
highlight/text palettes and Standard/Custom RGB editing. It reuses native FLTK
buttons/tabs/menu windows, RGB field callbacks/conversions and slider behavior.
Only the missing palette composition and rectangular saturation/value interaction
are new. The inspected FLTK 1.4.5 radial hue box has no public runtime geometry
switch. A global FLTK fork or another GUI framework is unnecessary. See the
[component decision](../../../fltk-colorchooser/docs/adr/001-native-color-component.md).

Color choice returns explicit RGB/automatic on confirmation; browsing/cancel keeps
host document state. Typelior applies the existing canonical character patch;
private Font settings update their draft fields and publish only on parent OK.
Document paper/ink supplies contrast context, independently of dark UI chrome.
RGB is shown as 0-255 and #RRGGBB; native 0-1 conversion values remain internal.
The free plane puts white at top-left and black along the bottom with edge snapping,
separate hue and keyboard adjustment. This is a declared interaction, not Word parity.

Ribbon 0.3.2 raises derived caption size from 80% to 90% and aligns the baseline
to the launcher's bottom stroke. Specialized menu subtypes handle Alt+Down before
ordinary native fallback. Font settings use ordinary FLTK caption/line boxes for
Typeface/Effects/Colors/Preview; no new grouping toolkit is required. The exact
font sample is centered and rendered at a useful natural size where it fits.

## Book typography scope

Tracking is a practical book-composition requirement. Expanded/condensed spacing,
horizontal scale, manual baseline and kerning thresholds need canonical properties,
inheritance/mixed/typing/undo, shaping/cluster/caret geometry, line/page/table flow,
screen/PDF and compatible recovery. Default HarfBuzz behavior alone does not model
those authored controls. Keep the explicit engine package in the roadmap; do not
present an empty Advanced tab or claim these settings are delivered by UI changes.

This delivery changes no engine SDK, canonical property, checkpoint version or
SQLite schema. Component source/installed fixtures and actual Home/private Font
captures qualify Windows behavior. Existing accessibility/platform/DOCX/style-
precedence limits and the prior intermittent UI observation remain recorded.

Licensing update (2026-12-03): original fltk-* project code now uses
LGPL-2.0-only WITH FLTK-exception by owner instruction; see ../LICENSING.md.
Independent engine/application/dependency terms remain unchanged.
