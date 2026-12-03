# ADR-061: Reusable optional numeric spinner

Date: 2026-12-02. Status: implemented in fltk-utils 0.1.1.

Paragraph values need native repeat buttons, decimal comma/dot editing and absence
distinct from zero. FLTK's Fl_Spinner owns suitable native controls/arrow drawing,
but its atof-based value handling coerces empty/invalid input and has no optional
value contract. Make or Reuse Open Source: extend Fl_Spinner in the existing small
fltk-utils library. Do not copy its drawing/resize/input machinery or introduce
a second widget framework or application-specific property control.

OptionalNumber retains the base input/repeat controls and replaces only numeric
meaning/notification. Invalid edits remain visible and reject through value();
arrows retain invalid text and clamp valid values. Setters do not notify. An exact
programmatic number survives presentation rounding until an actual edit. Host
code chooses units, bounds, precision, inheritance/mixed meaning and error UI.

The component depends on FLTK/C++17 only and remains LGPL-2.1-or-later. Source and
installed consumers exercise actual child callbacks, empty/zero, comma parsing,
clamping, invalid edits and precision preservation. Typelior supplies real dialog
captures/themes. No document engine, database or unit convention enters the widget.

See [public contract](../../../fltk-utils/include/fltk_utils/optional_number.h.design.md)
and [component architecture](../../../fltk-utils/docs/DEVELOPMENT.md).

Licensing update (2026-12-03): original fltk-* project code now uses
LGPL-2.0-only WITH FLTK-exception by owner instruction; see ../LICENSING.md.
Independent engine/application/dependency terms remain unchanged.
