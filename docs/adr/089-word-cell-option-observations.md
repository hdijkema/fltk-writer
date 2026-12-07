# ADR 089: Word-observed cell fitting and explicit compatibility gaps

Status: accepted, 7 December 2026. Make or Reuse Open Source decision.

Eight final deterministic synthetic DOCX probes were opened read-only in a new
bounded Word 16.0.20625 instance, resaved to owned copies and exported to PDF.
Named source hashes remained unchanged and table source text survived resaving.
Independent Poppler word boxes show short fitting preserves natural glyph widths
and increases spacing, while long fitting compresses. SDK 0.19.1 therefore reuses
existing shaping-cluster advance/geometry paths for short expansion rather than
stretching outlines. No external document engine or new runtime dependency is
needed. Writer 0.1.14 already compares advances/outline scale for paint invalidation.

Explicit LF and relative margin ownership also match these probes. Fixed-width
Word noWrap still wraps; native no-wrap remains a strict clipped unbroken line.
The offline verifier records that mismatch. Input/PDF hashes, Word build and
source preservation are in the host reviewed baseline. Family requests do not
certify font binaries, exact coordinates, rounding or general page equivalence.

This policy test constructs the native model directly. It does not exercise a
production DOCX importer/exporter. Tab/single-cluster expansion, general autofit,
recursive/floating flow and full DOCX roundtrips remain separate gates. See the
[dated architecture report](../../../typelior/docs/ARCHITECTURE-STATUS-2026-12-07.md).
