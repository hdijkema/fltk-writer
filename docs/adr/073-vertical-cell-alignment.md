# 073: Canonical vertical cell alignment

Status: accepted, 2026-12-04. Engine 0.12.0, writer 0.1.6.

## Decision and component boundary

Reuse stable cell Story ownership and immutable snapshot history. Append a
validated default-top alignment value to Story instead of introducing a duplicate
cell-index property map. Apply selected root cells once; nested properties remain
independent. Existing SvgButton, native groups/radio controls, toolbar layout and
shared CSS supply host presentation; no new FLTK widget or dependency is required.

Layout measures the full flow, resolves span-constrained row heights, then offsets
lines/baselines and nested rectangles by zero/half/all free space. Retain the outer
cell rectangle. This reuses the common ink/hit/caret/selection/PDF geometry.

The writer command guards read-only state and forwards to TextEditor. Typelior
owns translated ribbon/context actions and a private Cell property draft combined
with table/width edits in one revision-checked transaction. Mixed scope stays
unchanged until an explicit choice. Cancel has no model side effects.

## Compatibility

Story's public layout changes: all static consumers must rebuild against SDK 0.12.
New split/band owners inherit neighbor alignment; merge retains upper-left;
reparenting through table split/join preserves each owner. Conditional host payload
v13 records the complete unique cell set, validates values/owners and retains old
all-top byte profiles. SQLite schema remains unchanged; older readers reject v13.

## Verification and limits

Typelior owns synthetic headless ownership/history/inheritance tests, isolated
codec/SQLite reopening, independent PDF baseline order/midpoint, nested/span layout,
and native ribbon/property/readonly/history checks. Installed consumers qualify
public packaging. These do not establish full Word parity, physical-input/DPI or
other-platform qualification. Row height controls, custom padding, text direction,
DOCX import/export and split-row pagination remain separate milestones.

Visual QA also exposed missing checked-state mapping for CSS-wrapped native
radio buttons. fltk-css 0.3.4 fixes that shared mapping/theme behavior, qualified
with actual wrapped radio/toggle values in all four themes; no host CSS is added.
