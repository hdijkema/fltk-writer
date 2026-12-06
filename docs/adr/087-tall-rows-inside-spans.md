# ADR 087: Tall logical rows inside connected spans

Status: accepted, 2026-12-06. Make or Reuse Open Source decision.

## Context and decision

SDK 0.18.4 supported connected spans only at complete logical-row boundaries.
An individually taller row in such a band could not flow, even though its direct
horizontal text had legal break points. Reuse and extend the existing Turjan++
planner, source-unit cursors and writer 0.1.13 geometry contract. No external
pagination framework, new widget, rewrite or extra runtime dependency is needed.

The private span planner now tracks partial logical-row height and independent
owner cursors. Physical parts keep source_height and row continuation flags;
cell slots are intersections with the current page pieces. Measurement exhaustion
must not end a row while terminal source units remain. Blank authored minimum
height is conserved across pages. Exact/opt-out/rotated outer rows and oversized
atomic child bands retain their explicit guards. Public ABI/model/v20 recovery
remain unchanged. Rebuild static consumers against SDK 0.18.5.

## Consequences and verification

Writer reuses its fragment hit/caret/selection/paint and protected row-resize
paths; independent columns still resize against the logical table extent. Host
layout tests cover 50/600 lines, nested headers, source conservation and minimum
height; independent PDF extraction checks text once. Native shared views edit a
continued tall-row source and Undo. No new Word experiment or full physical/DPI,
long-duration multi-window, accessibility or global pagination parity is claimed.
