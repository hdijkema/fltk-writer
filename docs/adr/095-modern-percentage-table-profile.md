# ADR 095: explicit modern percentage-table measurement

Date: 2026-12-07. Status: implemented modern basis in SDK 0.20.3; border refinement open.

## Make or Reuse Open Source decision

Extend the existing native table measurement and pugixml/miniz DOCX paths. A private
shared table_width_budget is sufficient; no new framework, library, public model,
checkpoint or widget API is needed. Writer 0.1.15 consumes this compatible patch.

## Evidence and decision

The initial Word comparison used default compatibility mode 12. Seven synthetic
control probes distinguish legacy margin overhang from modern mode 15. Export now
writes the settings part, relationship and content type explicitly. The modern
percentage basis is the full containing text extent, before table indent and
without cell margins. Nested tables use the parent cell content extent. Physical
and automatic fitting keep their existing behavior.

Legacy/default/unknown-mode percent tables are unsupported in strict import;
approved partial import keeps the report and converts to the modern model. No
second legacy layout model is introduced or falsely described as preservation.
Only compatibilityMode is read; general settings support remains open.

Eleven actual engine DOCX/native PDF fixtures were opened and saved in a fresh,
bounded Word instance. A retained independent baseline explicitly records smaller
outer-border grid-width and text-origin differences. No calibration constant is
added to hide them; exact border geometry and broader legacy layout remain open.

See [the shared roadmap](../../../typelior/docs/ROADMAP.md#shared-current-execution-order)
and [qualification](../../../typelior/docs/QUALITY.md). Microsoft defines mode 12
as default and mode 15 as modern in
[MS-DOCX](https://learn.microsoft.com/en-us/openspecs/office_standards/ms-docx/90138c4d-eb18-4edc-aa6c-dfb799cb1d0d).
