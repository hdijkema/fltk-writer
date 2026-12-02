# ADR-060: Canonical paragraph line spacing

Date: 2026-12-02. Status: implemented initial profile; evidence in Typelior QUALITY.

The Word-style Paragraph dialog needs single/1.5/double/multiple/minimum/exact line
spacing. A widget-only approximation would make page flow, tables, selections and
PDF disagree. Make or Reuse Open Source: extend the existing compact Turjan model
and reuse the existing HarfBuzz/FreeType metrics and Cairo paint pipeline.

Store one inherited LineSpacing rule/value property. Multiples use 1/240 natural
lines; minimum/exact use twips. A positive bounded value is validated before
publication. Default multiple/240 bypasses recalculation to retain old geometry.
Extra leading is distributed around the natural box; an undersized exact box is
bottom-aligned/clipped. LineBox stores clipping as canonical geometry, and raster,
PDF, conservative ink bounds and viewport cache comparisons consume that policy.

SDK 0.7 rebuilds public-structure consumers. Typelior conditionally appends v8
checkpoint data with explicit optional/default semantics, retaining exact legacy
v1-v7 writing/readback and unchanged SQLite schema. Paragraph UI is isolated from
Font in its own host module and uses native tabs, private drafts and shared preview.

Real-font tests cover six rules, independent PDF word coordinates/raster, cell
height, pagination and clipping-only native cache invalidation/Undo. The initial
policy is not Word metric parity. Widow/keep rules and other paragraph capabilities
remain independently open in the roadmap.

See [engine contract](../../../../turjan-docengine/docs/PARAGRAPH-FORMATTING.md),
[Microsoft's OOXML reference](https://learn.microsoft.com/en-us/dotnet/api/documentformat.openxml.wordprocessing.spacingbetweenlines.line)
and [host architecture](../../../typelior/docs/ARCHITECTURE.md).
