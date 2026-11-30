# ADR-044: Focused style property dialogs and tri-state inheritance

Date: 2026-12-01. Status: implemented and qualified initial three-dialog profile.

## Problem and Make or Reuse Open Source

The flat manager exposed every property at once and used Off/On/Inherit dropdowns
for booleans. Reuse Word's useful metadata/Format-menu organization, existing FLTK
menus/dialogs/browser/buttons and Turjan optional values. Reuse native checkbox
handling with a compact generic three-state extension in fltk-css; no duplicate
engine, GUI framework or new persistence fields are justified. The widget is an
independent installed header; its own decision lives in fltk-css.

## Behavior and ownership

The main window retains identity/base/next, resolved summaries and a larger paper
preview. Bottom-left Format opens Font, Paragraph and Tabs. Font B/I and paragraph
page-break are three-state checkboxes: off/on/gray dash map to false/true/absence.
A translated legend/tooltip explains inheritance independently of color. Family,
size and paragraph numeric values retain their own inherited/explicit semantics.
Tabs uses a browser and Set/Delete/Clear all with a separate native inheritance
checkbox, preserving absent versus explicitly empty stops.

Child OK changes only its group in the private main draft. Child Cancel preserves
it; main Cancel discards every accepted child change too. Save/Apply remains one
revision-checked engine command. Dialog controls own no Document or persistent
state; FLTK parents own widgets. Native callbacks and private contexts live on the
modal stack. Unsupported menu entries stay disabled, with their engine requirements
recorded in the capability map. No empty dialogs imply unsupported features.

Preview typography remains illustrative native UI; canonical layout/PDF still use
Turjan's exact supplied fonts. All existing IDs, engine SDK 0.3 and payload v4
behavior remain unchanged. No schema migration, new runtime or network dependency.

## Qualification

Source/installed Typelior suites pass 15/15 each. Actual menu entries/child controls
exercise nested Cancel, apply/save, optional false versus inherited booleans,
spacing and tab Set/Delete/Clear all. CSS native contracts pass 3/3 and its installed
consumer 1/1. Production Home PDF/embedded fonts/Unicode and actual main/child light/
dark captures are checked. Synthetic Windows tests do not prove accessibility,
physical IME input, other platforms or complete Word dialog/property parity.
