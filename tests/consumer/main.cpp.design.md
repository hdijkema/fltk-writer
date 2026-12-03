# External consumer contract

Creates a Document, commits text and undoes via installed public headers/targets.
The view variant constructs and draws a widget bound to the same shared Document.
The FLTK parent destroys the widget while the local shared document remains alive.
No source/build-tree API shortcuts, files, AI model or Word executable are used.
Failure returns nonzero. This catches packaging failures that in-tree tests cannot.

The consumer also compiles/links installed style.h types, set_style, track and
grapheme_boundaries. This detects missing public headers or new core symbols.

Installed consumers also include fields.h, create revisioned bookmark/field values
and evaluate a REF, verifying the new public header/symbols without source includes.

The installed core/view consumers now also create a table, resolve a cell story,
edit its paragraph and validate canonical structure using exported headers/symbols.
This verifies packaging without source-tree include paths or structure sidecars.

Licensing: the owner-approved project grant is now LGPL-2.0-only WITH FLTK-exception.
Only the attribution header changes; behavior and API contracts remain unchanged.
See docs/LICENSING.md for third-party boundaries.
