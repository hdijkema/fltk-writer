# Architecture Decision Records

Decisions use Make or Reuse Open Source. Accepted records authorize only the stated
scope; a proposal does not mean its dependency is adopted. Source claims refer to
the [pinned audit](../research/engine-audit.md).

- [019: Native C++ component](019-native-cpp-component.md): current direction, component foundation and AI edit boundary.
- [001: Engine strategy](001-engine-strategy.md): historical research direction, superseded by 019.
- [002: Licensing](002-licensing.md): explicit LGPL-family proposal and constraints.
- [018: ONLYOFFICE/Euro-Office](018-onlyoffice-eurooffice.md): native core versus interactive JavaScript engine.
- [Per-component records 003-017](components.md): reuse/extension decisions for UI,
  shaping, fonts, rendering, Unicode, spelling, hyphenation, XML, ZIP, scripting,
  persistence, ZC4, review/multiview and Word behavior testing.

Revisit a decision when its acceptance gate fails or a dependency changes its
license/API. Record measured consequences and supersede the record explicitly.

- [ADR-020: text ranges and layout inputs](020-text-ranges-and-layout-inputs.md).

- [ADR-021: native HarfBuzz shaping](021-harfbuzz-shaping.md).
- [ADR-022: FreeType font/raster path](022-freetype-fonts.md).
- [ADR-023: PDF renderer acceptance gate](023-pdf-renderer-gate.md).

- [ADR-024: bookmarks, fields and text-box story boundary](024-bookmarks-fields-and-stories.md).

- [ADR-025: Unicode 18 alignment](025-unicode-data-profile.md).
- [ADR-026: Cairo positioned drawing/PDF](026-cairo-positioned-pdf.md).
- [ADR-027: canonical story/block topology](027-canonical-stories-and-blocks.md).

- [ADR-028: paragraph bidi through FriBidi](028-paragraph-bidi.md).
- [ADR-029: explicit Unicode 17 line profile](029-unicode-line-breaking.md).

- [ADR-030: native page viewport and shared rendering](030-native-page-viewport.md).

- [ADR-031: native editing over transactions](031-native-editing.md).
- [ADR-032: host SQLite recovery](032-sqlite-recovery.md).

- [ADR-033: independent Turjan++ engine](033-independent-engine.md).
- [ADR-034: retained pages and incremental repaint](034-incremental-repaint.md).
- [ADR-035: editable rectangular tables](035-editable-tables.md).
- [ADR-036: owned image resource foundation](036-owned-image-resources.md).
- [ADR-037: table row/column insertion](037-table-row-column-insertion.md).
- [ADR-038: nested cell tables](038-nested-cell-tables.md).
- [ADR-039: future hosted object editors](039-hosted-object-editors.md): architectural
  direction only; object exchange and editor adapters remain unimplemented.
- [ADR-040: functional Home paragraph controls](040-home-paragraph-controls.md):
  native choices/dialog, copied presets, mixed values and pinned font catalog;
  character runs and linked stylesheet remain open.

- [ADR-041: Adopt reusable native ribbon composition in Typelior](041-ribbon-foundation-adoption.md) — columns, split menus, galleries, compact panels and pinned SVG/CSS reuse.

- [ADR-042: Selected character spans and view-local typing attributes](042-selected-character-formatting.md) — canonical word/letter formatting, shaped output, SDK 0.2 and backward-readable v3 recovery.

- [043: Managed paragraph styles](043-managed-paragraph-styles.md): inherited definitions, usages/next, private manager and SDK 0.3/payload v4 boundaries.

- [044: Style Format subdialogs](044-style-format-subdialogs.md): focused native property editors and tri-state inheritance, without model/payload changes.

- [045: Installed fonts and canonical style previews](045-system-fonts-and-style-preview.md): lazy host discovery, engine resource generations/variable instances and direct draft controls.

- [046: Missing font-style synthesis](046-missing-font-style-synthesis.md): real-face preference with explicit bold/italic fallback shared by shaping, ink and PDF.

- [047: Host menu/interactive-marker contract](047-host-menus-and-interactive-markers.md): accepted Anathrion integration requirements; public hooks remain to be implemented.
- [048: Reusable font chooser adoption](048-font-chooser-host-adoption.md): independent native widget and Typelior exact-preview adapter.

- [049: Theme feedback and dialog launchers](049-theme-feedback-and-dialog-launchers.md): native choice glyph/cursors, separate row hover, uniform settings marks and smaller section captions.

- [050: Flat native font chrome](050-flat-native-font-chrome.md): explicit CSS flat scheme, compact ribbon and pinned SVG reuse.
- [051: Character appearance and Font group](051-character-appearance-font-group.md): SDK 0.4 properties/paint, direct/style dialogs, clear/case and bounded v5 recovery.

- [052: Consistent native dropdown composition](052-consistent-native-dropdown-composition.md): one compound-field frame, supplied native menus and coherent ribbon CSS.

- [053: Color palettes, font hierarchy and book typography](053-color-palettes-font-dialog-and-book-typography.md): reusable palettes/editor, byte RGB, rectangular plane and explicit next engine requirements.

- [054: Word-style Font tab and canonical effects](054-word-font-tab-and-canonical-effects.md): native lists, effect checkboxes, SDK 0.5 output and compatible v6 recovery.

- [ADR-055: Native styles pane and shared style actions](055-style-pane-and-context-actions.md).

- [ADR-056: Crisp physical-DPI screen text](056-screen-font-sampling.md).

- [ADR-057: Stable native style cells and window utilities](057-style-table-and-window-utilities.md).

- [ADR-058: Canonical book character typography and native Advanced controls](058-book-character-typography.md).

- [ADR-059: Shared private Paragraph dialog before additional flow rules](059-shared-paragraph-dialog.md).

- [ADR-060: Canonical paragraph line spacing](060-canonical-line-spacing.md).

- [ADR-061: Reusable optional numeric spinner](061-native-optional-number.md).

- [ADR-062: Private application ownership and fixture implementation boundaries](062-application-and-fixture-source-boundaries.md).

- [ADR-063: Native formatting composition and Dutch chrome](063-native-formatting-and-dutch-chrome.md).

- [ADR-064: Paragraph pagination](064-paragraph-pagination.md).
- [ADR-065: Band deletion and ribbon previews](065-table-band-deletion-and-ribbon-previews.md).
- [ADR-066: Preferred table columns](066-preferred-table-columns.md).
- [ADR-067: Structural table selections and first properties](067-structural-table-selection.md).
- [ADR-068: Logical table grid query boundary](068-table-grid-query-boundary.md).
- [ADR-069: Cell spans, merge and split](069-cell-spans-merge-and-split.md).

- [070: table split/join](070-table-split-and-join.md): conservative neighbors, stable owners and one shared history path.
- [ADR-071: Compact table ribbon](071-compact-table-ribbon.md): reuse columns, split controls, shared themes and pinned SVGs.

- [ADR-072: Word table layout reference](072-word-table-layout-reference.md): original thin SVGs, reference hierarchy and independent menu state.

- [ADR-073: Vertical cell alignment](073-vertical-cell-alignment.md): canonical cell ownership, complete-flow offsets and native private drafts.

- [ADR-074: Row heights and clipped cell flow](074-row-heights-and-clipped-cell-flow.md): logical height rules, preserved content and shared ancestor clipping.

- [ADR-082: Simple row continuations](082-simple-row-continuations.md): independent
  cell cursors, stable source geometry, guarded recursive profiles and safe resize.

- [ADR-083: Cell paragraph keep chains](083-cell-paragraph-keep-chains.md): feasible
  successor starts/tails, bounded chain relaxation and unchanged source identity.

Nested row-band continuation: see [ADR 084](084-nested-row-band-continuations.md). SDK 0.18.2 reuses writer 0.1.12 geometry/input paths; rebuild static consumers.

- [ADR 085: Connected vertical-span pages](085-connected-vertical-span-pages.md): whole logical rows, canonical owner cursors and safe physical handles.

Per-fragment vertical cell alignment: see [ADR 086](086-fragment-cell-vertical-alignment.md). SDK 0.18.4 reuses writer 0.1.13 geometry/input paths.

[ADR 087: Tall rows inside spans](087-tall-rows-inside-spans.md): reuse the existing fragment contract with SDK 0.18.5.

[ADR 088: Cell options and default margins](088-cell-options-and-default-margins.md): SDK 0.19.0, writer 0.1.14 and conditional host checkpoint v21.

[ADR 089: Word cell option observations](089-word-cell-option-observations.md): bounded Word evidence, corrected short-fit spacing and recorded noWrap mismatch.

## Recursive nested rows (2026-12-07)

- [x] Reuse SDK 0.19.2 row/span fragmentation for oversized opted-in nested rows.
- [x] Preserve canonical text/IDs, all-level native headers, logical heights and existing writer input API.
- [ ] Rotated/floating flow, general DOCX interoperability and full physical stress.

See [ADR 090](090-recursive-nested-row-fragments.md) and the host table plan for qualified scope. Writer remains 0.1.14; checkpoint remains v21.

[ADR 091: DOCX compatibility corpora](091-docx-compatibility-corpora.md): reuse pinned, provenance-qualified cases with separate schema, semantic, visual and editing measurements.

[ADR 092: shared floating placement](092-shared-floating-placement.md): reuse canonical frames, atomic model edits, explicit layout/UI boundary and table-specific Word mapping.

[ADR 093: bounded headless DOCX interchange](093-docx-interchange-component.md): optional `turjan::docx` reusing pinned MIT pugixml/miniz, strict-by-default coverage reports, bounded packages and host-owned file policy.

- [097: DOCX outline and private preservation](097-docx-outline-and-private-preservation.md).

- [098: Mixed block selection](098-mixed-block-selection.md).

- [ADR-099: contextual paragraph spacing](099-contextual-paragraph-spacing.md).

- [ADR-100: semantic hyperlink spans and host-owned navigation](100-semantic-hyperlink-spans.md).

- [101: Single-level numbering before chapter hierarchy](101-single-level-numbering.md)

- [102: Explicit optional ligatures through reused shaping](102-optional-ligature-policy.md).

- [103: Reuse canonical endnote ownership before file/render admission](103-distinct-endnote-ownership.md).

- [104: Source-addressable note references through UTF-8 editing](104-source-addressable-note-references.md).

- [105: Note policy, derived numbering and reference appearance](105-note-numbering-and-reference-appearance.md).

- [106: shared endnote geometry](106-shared-endnote-geometry.md) — accepted; reuse canonical paragraph flow and source atoms.
- [107: shared footnote allocation](107-shared-footnote-allocation.md) — accepted; reserve footers over shared canonical text and glyphs.
- [108: owned DOCX note parts](108-owned-docx-note-parts.md) — accepted; reuse stories, source atoms and the existing OPC converter.

- [114: Structured scientific formulas and offline linked pictures](114-scientific-math-and-linked-pictures.md).

- [115: Margin-relative editable sidebars](115-margin-relative-sidebars.md).
- [116: Shared resources and bounded paragraph measurements](116-large-document-measurement-reuse.md).


[ADR 117: Immediate canonical text and local layout publication](117-immediate-visible-typing.md):
COW registers, fixed text commands, existing paginator checkpoints and retained tile strips.

- [119: Real floating tables and modeless formatting](119-real-floating-tables-and-modeless-formatting.md).

- [ADR-121: reusable editor and environment boundary](121-reusable-editor-and-environment.md).
