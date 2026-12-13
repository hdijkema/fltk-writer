# ADR 118: Table affordances and selection-aware design commands

Date: 2026-12-13. Status: accepted.

## Context

The engine already owns closed cell/band ranges, shared logical borders, shading
and atomic history. Word reference images show discoverable corner/edge selection
and insertion affordances; isolated property dialogs do not provide that workflow.
The same widget must remain usable by Typelior and Anathrion.

## Make or Reuse Open Source decision

Reuse existing TextEditor selection and engine edit operations. Reuse FLTK/CSS,
fltk-ribbon split buttons/launchers and fltk-colorchooser palettes for the host.
Extend the existing paged canvas with small private page-local geometry helpers
and cursor artwork; add no per-document-cell FLTK child widgets or parallel model.
The host owns transient pen choices and command presentation. The widget owns
transient input/paint and private candidate preflight for seam insertion.

## Behavior and ownership

Corner and inner-gutter selection changes only view metadata. Outer-gutter plus
authors one expected-revision insertion after full private preflight. Nested
frames/visible seams map to canonical owner IDs, including RTL coordinates.
Source changes cancel obsolete raw drag anchors, while live ranges retain normal
engine transforms. Actual text/rounded caret positions take precedence over a
cell's inside selection gutter. Read-only and stale geometry cannot mutate.

Border actions author only the selected logical range; explicit removal is
BorderLine::none. Fill changes preserve each owner's pattern/foreground. Pen
configuration creates no history. Detailed style/pattern choices keep the existing
private draft/Cancel/OK dialog. No public SDK type or file format changes.

## Alternatives and limits

A child widget for every document cell would duplicate layout and event ownership
and scale with document size. A host-specific overlay would duplicate behavior in
other consumers. Both are rejected. The top-left handle selects; source table
movement/reordering and a floating formatting toolbar remain separate roadmap work.
Arbitrary physical input/device campaigns and other OS targets are not qualified.

## Evidence

The installed native table-controls fixture exercises handles, all selection
scopes/drag, resize of the owned window, seam insertion/Undo, nested/RTL ownership,
hidden merged seams and source changes during drag. Existing repeated-header,
fragmented/nested/rotated input and pixel repaint tests stay authoritative. The
actual host drives real border/color callbacks, exact canonical values, unselected
cells, Undo and read-only rejection. See the shared Typelior ROADMAP and QUALITY.
