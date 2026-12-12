# ADR 114: Structured scientific formulas and offline linked pictures

Status: accepted and qualified within the declared Windows profile (2026-12-12).

## Problem and decision

Scientific DOCX content needs fractions, scripts, indexed roots, arrays and display
equations. Flattening it into text or an image would lose editable semantics and
make subsequent Word saves unreliable. Append typed MathKind values to the existing
bounded AST; preserve the one-atom source/bookmark/history contract and standard
OMML on export. Typelior owns conditional checkpoint v36, file IO and acceptance.
Turjan owns parsing, validation, exact font resources, formula geometry and PDF.
fltk-writer consumes retained lines with no document-specific widget or XML logic.

## Make or Reuse Open Source analysis

Reuse the already linked HarfBuzz OpenType MATH API for constants, glyph metrics
and real vertical glyph variants. It is independently buildable, compact in this
existing dependency set, platform independent and requires no proprietary engine,
service, new runtime or additional language. The library's existing license and
pinned version remain unchanged. A complete third-party office engine would add
substantial unrelated ownership/build complexity for this bounded extension.

Implement the compact semantic-box composition that HarfBuzz intentionally does
not provide: source AST to baseline shifts, fraction rules, script placement and
row stacks. The implementation uses existing retained PlacedRun/InlineRule values;
screen and PDF consume identical outlines. This is targeted layout code, not a
fork of HarfBuzz and not a translation of another engine. Full mathematical glyph
assemblies, alignment points and an interactive visual equation editor remain
explicit future capabilities.

Reuse existing image relationship/geometry and Cairo rendering. An external image
without embedded pixels remains an inert URI, with a neutral physical placeholder.
Never fetch it automatically, derive invented content from the reference PDF, or
serialize a placeholder as if it were the original image. Part-local External image
relationships and square/largest wrapping survive saves without a media part.
General floating-text-box/column/table interactions are not qualified by this slice.

## Validation and maintainability

Bound AST count/depth/text, operand arity and array rows before publishing history.
Reject unsupported properties/relationships rather than silently deleting them.
Preserve paragraph hyphen-suppression policy; inactive form protection normalizes
informationally while active protection remains unsupported.

Synthetic independently generated ZIP/XML exercises positive and negative admission,
three saves, font-independent semantic checks, recovery, Undo/Redo, atom deletion,
page-spanning wrap source coverage and raster identity. Native fixture-owned views
cover keyboard/pointer operations without preferences or system clipboard. Private
originals and Word PDFs remain read-only and untracked; measured visual differences
belong in Typelior QUALITY, independently of exact retained roundtrip evidence.


Standard fontTable/altName is also canonical document metadata. The host resolves
it only when the requested family is absent; the binding retains the requested
family and the chosen immutable face bytes. This reuses the existing DirectWrite
and bundled-font catalog rather than adding a second font engine or rewriting run
fonts. Chains are bounded and acyclic. The original source and every saved DOCX
retain the alternative declaration independently from machine availability.

The actual Word reference also exposed generic rendering defects: character styles must toggle inherited booleans before direct run properties, ordinary adjacent paragraph distances collapse to their maximum, and empty equation-array rows reserve natural face metrics. These derived corrections leave authored text/styles/amounts unchanged and have independent synthetic regression controls.

Final evidence: 151 current source/installed contracts pass, as do the complete private original/edited three-generation and native-input gates. Word argument sizing/operator spacing and remaining line/page-break differences stay explicit open work in the consolidated ROADMAP and QUALITY.
