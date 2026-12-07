# ADR 090: reuse row fragmentation for oversized nested bands

Date: 2026-12-07. Status: accepted, bounded native profile.

## Context and decision

The existing paginator could continue a parent row around intact nested bands,
but an individually oversized child row rejected. Reuse the same row/span planner
recursively, retaining natural child units privately and reserving enclosing
margins/header prefixes. Feed its flat fragment slices back to ordinary parent
flow. Avoid a separate nested engine or public widget/model API.

Engine SDK 0.19.2 owns this behavior; writer remains 0.1.14. Existing canonical
hit/selection, preferred visual occurrence, independent column resizing and
source_height row/corner protection consume the resulting geometry unchanged.
Typelior owns test fixtures, Word equipment and conditional v21 recovery.

## Consequences and limits

Every connected row at every split level opts in. Exact/header/rotated split
profiles and impossible header/line capacities reject safely. Preparation uses
immutable worker-local child bands and temporary flat copies; it is bounded by
16 nesting levels, not an incremental cache. Conservative packing may leave
unused space on partial pages. Source IDs/text/logical heights remain unchanged.

Owned Word 16.0.20625 probes conserve source but do not repeat inner headers on
all data pages. Native retains its existing all-level repeat policy. No exact
font/page/DOCX parity is claimed. Floating/rotated flow, independent row grids and
physical DPI/sustained OS-window/performance gates remain open.

See [host plan](../../../typelior/docs/ROADMAP.md#tables-table-editing-plan),
[qualification](../../../typelior/docs/QUALITY.md) and
[engine contract](../../../../turjan-docengine/docs/TABLE-ROW-CONTINUATIONS.md).
