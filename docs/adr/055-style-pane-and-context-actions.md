# ADR-055: Native styles pane and shared style actions

Date: 2026-12-02. Status: implemented; qualification in Typelior QUALITY.

The ribbon launcher previously opened the modal manager. Users need a persistent,
floatable style list, preview names and context actions without accidental Apply.
Make or Reuse Open Source: reuse the existing LGPL-2.1-or-later fltk-dock Host/Panel,
native FLTK controls and fltk-ribbon items. A small dock resize hook and generic
ribbon context/list-row/membership API are maintained upstream in those repos.
No additional framework, duplicate docking engine or model is introduced.

Typelior StylePane is a workflow controller over these controls. Application owns
stable-key queued commands and revision-checked edits; the engine stays GUI-free.
Preview font bytes are privately loaded for visible rows and never change the
live font plan. Right-click/Menu/Shift+F10 is separate from primary activation,
including the mouse release after a right-click. Native popup lifetimes finish
before structural edits. Host hides floating windows when its owner closes.

Use the existing sparse inherit/on/off model, as confirmed by the user. Equal
effective values do not prove inheritance: an explicit off must remain off after
its base becomes on. Direct mixed-text selection also needs the third state.

Only paragraph-style actions supported today are shown. Session gallery/dock
state is not persisted; character/linked styles, disjoint selection, template
policies, accessibility and full Word parity remain explicit later work.

Licensing update (2026-12-03): original fltk-* project code now uses
LGPL-2.0-only WITH FLTK-exception by owner instruction; see ../LICENSING.md.
Independent engine/application/dependency terms remain unchanged.
