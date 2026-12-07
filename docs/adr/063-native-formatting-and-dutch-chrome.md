# ADR-063: Native formatting composition and Dutch chrome

Status: accepted, 2026-12-02.

## Context

The Font/Paragraph pages were too loose, inactive native tabs were blue, browser
text did not follow dialog CSS, and only an injected translation example existed.
User-supplied Word screenshots establish a clearer composition/interaction reference.
Pagination and OpenType functions remain distinct engine work.

## Make or Reuse Open Source analysis

Reuse existing Fl_Tabs, native browser/menu/input/spinner and independent chooser/
tri-state components. Extend the existing small fltk-css adapter for real FLTK tab
painting and browser text; do not introduce a custom tab widget/framework or replace
native event behavior. Keep the compact dialog CSS scoped to application property pages.

Reuse the current tr/translator boundary for a compact immutable Dutch message table.
No configured gettext runtime/tooling exists in the current Windows SDK. Adding one
solely for the first bundled language would introduce extra distribution/toolchain
work. The injected callback remains suitable for gettext; plural/external catalog
tooling is explicitly pending. This is a limited built-in catalog, not a new general
translation framework. No new external dependency or license requirement is added.

## Decision and consequences

Typelior owns native dialog placement, compact sizes and en/nl presentation preference.
fltk-css owns tab-page/browser native property mapping. Engine state and persistence
payloads remain unchanged. The application stores original GUI message IDs and copies
translations, preserving callbacks/menu indexes and reversible runtime switching.
Ordinary first startup defaults to nl; synthetic tests stay isolated and start English.

[Sub-plan](../../../typelior/docs/ROADMAP.md#formatting-formatting-dialogs-delivery-plan) orders pagination/typography work
and records full visual/DPI/Word/accessibility qualification as open. No inactive
checkboxes are presented as implementation of keep/widow/orphan rules.

## Validation

Native CSS contracts use actual tab pages/browser properties and reapplication.
Application smoke opens both property pages in en/nl and both palettes, validates
accented UTF-8/catalog fallback and modal cancellation with unchanged document,
selection and current layout. Captures inspect compact composition. This does not
constitute Word behavioral parity or a full accessibility/DPI matrix.
