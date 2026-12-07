# ADR-059: Shared private Paragraph dialog before additional flow rules

Date: 2026-12-02. Status: initial dialog implemented; line-spacing/flow extension queued.

Direct Paragraph formatting used a separate five-field modal, while style editing
had its own small form. They differed in available properties and had no shared
preview or nested tab-stop workflow. This would duplicate the coming line-spacing
and text-flow authoring work.

Make or Reuse Open Source: compose existing FLTK controls, the reusable tri-state
checkbox and the existing Turjan-backed StylePreview. Reuse the style Tabs editor
inside the Paragraph dialog. No custom widget or new engine/storage dependency is
needed for properties that already exist canonically.

One private editor now serves direct selections and definitions. Native captions
and rules group alignment, side/special indents, spacing, pagination and preview.
First-line/hanging choice plus positive magnitude maps to the existing signed
first-line value. Empty/gray means keep in direct mode and inherit in style mode.
The host's paragraph carrier now includes mixed/optional tab stops and page-break
before, preserving explicit false and empty lists. Keep existing group-scoped
direct paragraph provenance; this increment does not invent per-property cascade.

Nested Tabs OK changes only a local Paragraph copy. Paragraph Cancel discards it;
style-parent Cancel also discards accepted child changes. Validated Paragraph OK
returns only the layout group. Direct host routing applies one atomic command to
the existing half-open/story-local paragraph targets. Unsupported cell page breaks
reject before publication. No checkpoint version or SQLite schema change is needed.

The live preview consumes a synthetic document with dim surrounding text and the
same canonical layout/fonts. This is illustrative, not a document screenshot;
heterogeneous direct selections may have no single representative style. The native
tests exercise real modal controls, nested Tabs, Cancel/OK/Undo and both themes;
headless tests cover mixed state, false/empty, undo and cell-break rollback.

Next: canonical single/1.5/double/multiple/at-least/exact line spacing, inheritance
and recovery, followed by keep-with-next, keep-lines and widow/orphan rules. Enable
their UI only once screen, pagination and PDF consume the same behavior. Advanced
tab alignments/leaders, units/locale/accessibility and Word parity remain open.

See [roadmap](../../../typelior/docs/ROADMAP.md#shared-implementation-roadmap--three-levels), [host flow](../../../typelior/docs/DEVELOPMENT.md)
and [capabilities](../../../typelior/docs/STYLE-CAPABILITIES.md).
