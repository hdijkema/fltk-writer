# ADR 084: Continue outer rows between intact nested bands

Status: accepted bounded implementation, 2026-12-06.

## Problem and Make or Reuse Open Source analysis

An opted-in outer row containing a long nested table previously rejected even when
its individual child rows fit. Reuse Turjan's existing recursive measurement,
HarfBuzz shaping, Cairo rendering and writer hit/edit paths. A second layout engine,
clipped screenshot fragments or duplicated authored stories would break shared
geometry, searchable output or canonical editing. No new library/widget is needed.

## Decision and architecture

SDK 0.18.2 measures source-local CellUnit ranges for direct lines and intact
immediate-child row bands. The private cell planner places prefixes, copies nested
headers when continuing inside a child and shares first-prefix constraints with
outer header/lookahead. Ancestor-before-child cell ordering is retained. Parent-only
caret geometry covers blank margins and exhausted siblings. Public continuation
fields belong to the outer row; child logical heights remain intact. Writer 0.1.12
uses the same paint/hit/selection/edit/resize implementation without new state.

Fitting child keep-together groups and paragraph links to a child start are honored.
Each child band with its repeat headers/margins must fit fresh; rotated/exact/span
contents may travel inside such an intact band. Outer vertical spans, other outer
alignment/direction profiles and recursively breaking an individual child band
remain later work. No ABI/model/recovery-format change accompanies this patch.

## Consequences and verification

Typelior owns synthetic nested layout/PDF/native/recovery scenarios. They check
text once, both header levels, logical heights, source/hit/selection, atomic complex
child bands, guarded overflow, child separator edits and two-view history.
PDF extraction treats wrapped rotated text as canonical characters. GUI events are
injected FLTK fields; full OS/DPI, sustained stress and live Word comparison remain
unqualified. See Typelior QUALITY.md for actual run results and artifacts.
