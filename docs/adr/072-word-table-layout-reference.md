# ADR 072: use Word table layout as the concrete interface reference

Date: 2026-12-04. Status: implemented; supersedes the table grouping of ADR 071.

## Make or Reuse Open Source

Reuse fltk-ribbon columns/split controls, native menu dispatch, fltk-toolbar SVG
rendering/DPI/disabled images and fltk-css shared ribbon styling. Keep pinned Fluent
artwork unchanged. The existing axis-only insertion icons and rounded table family
are insufficient for the supplied thin, directional reference: author compact
original SVG command drawings under MIT, with their own license/provenance/hash and
adjacent designs. No proprietary Office vectors or new renderer/framework.

## Composition and behavior

Follow the reference hierarchy: small left-aligned Select/Properties, one large
menu-only Delete and one prominent Insert row above with three smaller directional
insertions, three small Merge/Split rows, then supported Cell size actions. Keep the
selection arrow beside its caption. Native Select/Delete primary actions open
choices; neither performs a default edit. Choosing an item uses existing commands.
Join remains in the split-table arrow and context, so there is no fourth Merge row.

Menu state is independent of primary-action state: joining a following table can
be valid when first-row splitting is disabled. A shared fltk-ribbon 0.4.1 patch
prevents Alt+Down from invoking a disabled menu and preserves the inverse case.
No host-specific ribbon CSS or engine/persistence change is needed.

## Qualification and limits

Native tests open/cancel actual menus without mutation, choose actual deletion
items, and invoke shared-window/nested joins from the real arrow item. Optional
captures inspect English/Dutch, light/dark and narrow layouts. Source and installed
component contracts cover the keyboard guard. Missing Word capabilities (drawing,
gridlines distinct from borders, row/cell sizes, alignment, margins, headers/data)
remain explicit engine milestones, not decorative disabled placeholders. Full
physical input/DPI/platform and complete Word parity are not claimed.
