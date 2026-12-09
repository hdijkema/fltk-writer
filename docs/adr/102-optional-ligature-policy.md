# ADR 102: explicit optional ligatures through existing shaping

Status: accepted. Date: 2026-12-09. Make or Reuse Open Source.

## Decision and alternatives

Reuse HarfBuzz's liga/clig/hlig/dlig feature API, existing canonical character
inheritance, source-to-glyph geometry and Cairo output. Reuse pugixml/miniz for
the Word 2010 extension. No new framework, fork or proprietary dependency is
necessary. A compact four-bit value is sufficient; a replacement text renderer
or precomposed source-text substitution would duplicate mature shaping and break
editing. Features missing from a font simply make no substitution.

Retain the legacy unspecified shaping policy as font_default=16. Values 0..15
mean explicit feature combinations, including None=0. Optional style values retain
inheritance; mixed selection is not a fifth feature bit. Existing tracking
suppression wins over optional ligatures, while required script features and
contextual alternates keep HarfBuzz's existing rules. No source bytes change.

Read all 16 specified MS-DOCX values only in the exact extension namespace. Export
adds namespace/markup-compatibility declarations only when needed. Unsupported
values/attributes remain reported, malformed missing/duplicate values reject.
Legacy font_default cannot reset an explicitly authored base in OOXML: strict
export reports this, including empty paragraphs. The UI offers inheritance and
portable explicit combinations. Recovery v26 preserves both authored and resolved
policy without modifying SQLite schema; rebuilt aggregate consumers are required.

## Verification and limits

Typelior owns inheritance/edit/history/recovery, independent ZIP/XML, native Font
selector and installed shaping/layout/PDF tests. Optional open-source FontTools
creates a renamed, isolated GSUB fixture with four distinguishable substitutions;
no font binary or additional runtime dependency is distributed. Compare its
unchanged source hash and retain upstream license records. The original font is a
no-feature control. Retained glyph geometry supplies caret/hit/selection unchanged.

This completes the target ligature slice, not all OpenType options or full Word
fidelity. The supplied document still needs endnote and header/image support.
Evidence and outstanding gates remain in the consolidated ROADMAP and QUALITY.

References: [MS-DOCX ligature values](https://learn.microsoft.com/en-us/openspecs/office_standards/ms-docx/9704b59f-bc49-4618-ac66-41beb82a0d7f),
[HarfBuzz features](https://harfbuzz.github.io/shaping-opentype-features.html).
