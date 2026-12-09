# ADR 104: source-addressable note atoms through ordinary UTF-8 editing

Status: accepted. Date: 2026-12-09. Make or Reuse Open Source.

## Decision and alternatives

Use Unicode U+FFFC as the one source scalar occupied by a managed note reference.
Append an explicit inline_reference flag to the existing note object. An exclusive
collapsed after-affinity bookmark remains the identity/anchor authority, and the
existing independently owned story retains the note body. Literal copies of U+FFFC
remain text; the character alone never manufactures note ownership.

Reuse utf8proc's existing Unicode segmentation and the canonical Edit transaction,
metadata maps, ownership closure, live ranges and Undo. No new document framework,
parallel note model, generic object manager or widget is needed. A zero-width
painted number lacks source-addressable caret sides/deletion; adding a second
virtual offset space to every Position/range/clipboard path would be substantially
more complex. The standard object scalar gives ordinary byte positions two sides.

Default Unicode grapheme boundaries can attach combining/Prepend characters to
U+FFFC. Keep the existing Unicode API/conformance unchanged. editing_boundaries
segments only *owned* note atoms and delegates the adjacent plain segments to the
same Unicode implementation. TextEditor uses those boundaries consistently.

Edit::insert_note inserts the atom and owned graph together. Source erase removes
the entire note closure and exclusive bookmark before its one original text erase.
Explicit object removal erases its parent slot after closure removal. Mixed block
selection avoids pre-removing those atoms, preserving saved source offsets. Split,
join, case maps and insertion retain the existing collapsed-anchor transformations.

## Compatibility and limits

SDK 0.28 / writer 0.10 require rebuilt aggregate consumers. Conditional checkpoint
v28 appends only the unique managed note IDs after prior blocks. Earlier profiles
remain byte-compatible and placeholders without ownership stay plain text. Full
canonical validation precedes publication; SQLite and recovery worker policy are
unchanged.

Plain UTF-8 copy retains the replacement character; pasting it copies no note body,
reference semantics or private metadata. Rich note clipboard remains a separate
future feature. Neither note rendering/numbering, note-body editing contexts nor
DOCX admission is enabled by this increment. Existing strict file/render rejection
continues until those concrete D8 gates are qualified.

The host's note-reference model scenarios cover Unicode edge cases, ordinary and
mixed/table deletion, exact Undo/live ranges, malformed recovery and immutable
readers. Installed consumers and unchanged baseline regressions qualify package
boundaries. This is not a large-document or physical multi-window benchmark.

References: [Unicode object replacement character](https://unicode.org/versions/Unicode18.0.0/core-spec/chapter-23/),
[Unicode segmentation and tailoring](https://unicode.org/reports/tr29/tr29-49.html).
