# ADR-052: Keep native dropdowns and unify their presentation

Status: accepted, 2026-12-01.

## Problem

Home mixed three native compositions without reconciling their chrome. The size
Fl_Input_Choice showed a second button frame inside its outer field, the font
chooser had a separately sized/framed arrow, and native command menus did not
receive the action buttons' CSS. Aa was narrower than its label plus native arrow.
Group captions were offset to reserve launcher space and could also paint outside
their parent because their alignment did not identify the custom caption owner.

## Make or Reuse Open Source decision

Reuse FLTK input, menu and button behavior. Extend the existing open source
fltk-css, fltk-fontchooser and fltk-ribbon components rather than replacing FLTK's
widget/event/menu system or adding an application-specific toolkit.

fltk-css recognizes native Fl_Input_Choice as input and makes its internal arrow
flat with the editable field's fill/ink. The searchable font chooser retains its
font-specific popup while following the native compound field's insets, 20-pixel
arrow and press timing. Both use native choice-glyph drawing.

fltk-ribbon accepts a supplied native Fl_Menu_Button alongside an action, preserving
its subclass, callbacks and ownership. Typelior supplies existing CSS wrappers with
ribbon button rules and compact insets. Their native popup consumes release inside
a nested loop, so the wrapper clears its pressed state on return and tracks widget
deletion. Aa receives enough independent label/arrow space. Group owns one inside,
horizontally centered caption; the 64/88/130 layout profile remains.

Composed group painters retain FLTK's child-damage convention, so an input-only
refresh cannot erase its undamaged arrow or neighboring ribbon controls.

## Consequences and boundaries

CSS 0.1.3, fontchooser 0.1.2 and ribbon 0.3.1 supply the changes. No engine SDK,
canonical property, checkpoint or SQLite format changes. Native keyboard/menu
cancellation remains authoritative; font previews/search/MRU remain chooser-specific.
Different controls need not share item content or editable-text semantics to share
coherent dropdown presentation. No new framework, icon dependency or license change.

Windows native tests cover preserved compound values, native menu cancellation/
pressed state, arrow press/cancel/release and supplied menu ownership. Source and
installed consumers plus actual Home light/dark captures qualify integration.
Non-Windows/accessibility equivalence and the existing intermittent UI observation
in [quality evidence](../../../typelior/docs/QUALITY.md) remain unqualified/open.
