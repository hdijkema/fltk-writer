# ADR 070: table split/join without a second topology model

Date: 2026-12-04. Status: implemented; qualification recorded by Typelior.

## Make or Reuse Open Source

Reuse Turjan stable owners, shared grid queries, immutable history and existing
layout; use existing fltk-writer readonly/notification paths and native FLTK
ribbon/menu composition. Compact new topology editing extends the existing engine.
No external dependency, new widget, generic command framework or persisted sidecar.

## Decision and behavior

Split before the selected/caret row, leaving upper table ID intact, allocating a
lower ID, copying widths/properties and inserting an empty parent paragraph. Reject
crossing vertical spans. Join only next sibling tables with identical columns,
preferred widths and all current properties, directly adjacent or across one
empty unreferenced expendable paragraph. The first table ID survives. Unique cell
stories reparent and spans rebase; text/nested/object/reference IDs remain stable.
Separator caret maps and immutable history restore exact Undo/Redo, including
independent view selections. Detailed engine contract: turjan-docengine/docs/TABLE-SPANS.md.

Queries and edits share eligibility. Hosts preflight layout privately, then invoke
one reusable readonly-checked view command. Ribbon/context actions share dispatch,
Dutch labels and common fltk-css themes. No application CSS or database policy
enters the component. Payload v12 and earlier profiles already express topology;
no schema/format extension is needed.

## Qualification and limits

Typelior owns headless topology/reference/nested/resource/history cases, sustained
240-edit model and two-window native campaigns, rejection/readonly, SQLite reopen,
installed SDK consumers and independent split/join PDF checks. Full physical input/
DPI/platform/performance qualification and general DOCX/Word parity remain open.
Future header/row properties must extend compatibility and ownership rules before
being exposed. This delivery does not implement row properties or split-row flow.
