# Reusable paragraph formatting API

Public header for `fltk-writer::formatting` (0.24.1). Uses canonical Turjan types;
no FLTK, storage, network, scripting runtime or Typelior dependency is required.
The caller owns Document and supplies current ranges or explicit paragraph IDs.
Snapshot queries do not mutate; commands run on the Document owner thread.
Read-only editor policy remains the caller's responsibility, as for engine edits.

ParagraphFormat reports independent common paragraph properties; empty means mixed.
Character members describe whole-paragraph policy, not selected-run aggregation.
ParagraphFormatPatch preserves absent properties, including explicit false values.
Range targeting validates UTF-8 endpoints, follows same-story authored blocks,
normalizes reversal and excludes a terminal paragraph at offset zero. Intervening
tables/cross-story ranges reject; explicit ID targets support structural selection.

Commands use canonical atomic edits/history. Validation failure publishes nothing;
empty or already equal patches preserve the revision. Presets register/reuse named
styles by stable untranslated key; subsequent user edits remain authoritative.
Point parsing accepts dot/comma decimals and rejects invalid/nonfinite/overflow
values. Font enumeration and presentation/translation are outside this module.
See [implementation](../../src/formatting.cpp.design.md) and
[ownership decision](../../docs/adr/121-reusable-editor-and-environment.md).

Character-query scope: paragraph_format_for currently aggregates family, size,
bold/italic and character spacing/kerning/ligatures, plus paragraph layout/style
properties. Its remaining character effect/color fields are not aggregated here;
the editor must merge TextEditor::character_format() for selection-aware effects,
colors and run formatting (as Typelior currently does). Extracting that combined
selection-aware state/action layer is the next migration step, not part of this
behavior-preserving move.
