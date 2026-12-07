# ADR-064: Canonical paragraph pagination

Status: accepted, 2026-12-03.

## Context and Make or Reuse Open Source

The existing Turjan C++ engine already supplies immutable paragraph styles,
HarfBuzz line measurement, shared caret/selection geometry and Cairo PDF output.
Adding a second pagination library/model would duplicate authored state and font
measurement. Extend this existing opensource engine and reuse its line boxes;
no additional dependency, GUI-specific layout or cloud service is introduced.

## Decision

Add three canonical resolved/optional paragraph properties in SDK 0.8 and perform
keep/widow decisions over measured lines. Explicit page breaks win; oversized
chains/minima relax deterministically so content progresses. Preserve intact
outer table rows and the existing explicit oversized-row rejection. Widgets use
engine output unchanged. Typelior exposes existing tri-state controls only after
engine behavior, atomic formatting and recovery are implemented.

The host conditionally stores v9 payloads, retaining exact v1-v8 writing for
legacy-only documents and the existing SQLite schema. No serialization or native
widget enters the engine. Source and installed static consumers must rebuild.
Typelior installed discovery also follows the shared fltk-dock 0.3 fixes already
used by source builds.

## Consequences

Synthetic engine/host/native/PDF tests qualify the stated initial policy. Full
Word parity, DOCX mappings, accessibility, large-book incremental layout, row
splitting and remaining paragraph controls are separate gates. See the
[engine policy](../../../../turjan-docengine/docs/PARAGRAPH-PAGINATION.md) and
[delivery plan](../../../typelior/docs/ROADMAP.md#formatting-formatting-dialogs-delivery-plan).

## Word reference evidence (2026-12-03)

The dedicated seven-case Word 16.0.20625 campaign now matches the engine
paragraph page boundaries across fifteen produced PDF pages. Typelior retains
a reviewed baseline and an offline regression check. This completes the initial
reference capture gate; exact glyph geometry, broader paragraph/table behavior
and general DOCX/Word equivalence remain open. See Typelior tests/reference/README.md.
