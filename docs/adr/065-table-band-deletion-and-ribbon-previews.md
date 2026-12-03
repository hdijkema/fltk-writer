# ADR 065: canonical ribbon previews and table band deletion

Date: 2026-12-03. Status: accepted initial profile.

## Problem

Changing Heading 2 updated document/dock output but the ribbon still approximated
its sample with generic native fonts and a restricted size range. Table editing
could insert bands or remove an entire table but could not delete a row/column.

## Make or Reuse Open Source decision

Reuse Typelior's existing canonical StylePreview and fltk-ribbon's image/list-row
API. No new gallery renderer/widget dependency is justified. Cache retained RGB
resources by resolved formatting, caption, tile size and density; detach borrowed
images before replacing/deleting their owners. UI-only rendering never edits text.

Extend the existing open-source Turjan engine rather than add a second table
model. Shared ownership closure removes whole tables/objects and deleted cell
stories. Each removed cell has its own corresponding next-band (else previous)
neighbor fallback; existing live-range history restores original byte selections.
The final band removes that table through the established whole-table command.
One Document transaction publishes the complete valid graph, including nested
content, linked flows, fields/bookmarks and image resource lifetimes.

Expose indexed Edit and current-cell TextEditor methods in SDK 0.8.1 and matching
read-only checked paged-view wrappers in fltk-writer 0.1.1. Typelior owns native
menu/ribbon presentation and Dutch text. No serialized field or SQLite change.

## Qualification and limits

Actual ribbon RGB tests cover authored color/typography, cache stability during
typing, base-style edits, Undo/Redo and tile resize. Core scenarios cover each
edge/middle band, independent view mappings, nested attachments/resources,
rollback, final-band parent exit and checkpoint import. Native smoke checks real
callbacks, shared cell geometry, Undo and read-only rejection. Installed SDK
consumers resolve the additive public methods.

Widths/dragging, multi-cell structural selections, merges, cell formatting, split
rows, repeating headers, full Word/DOCX parity and large-table performance are
still open. The next ordered slice is canonical widths plus shared geometry and
one-history-entry separator dragging; see Typelior's table plan.
