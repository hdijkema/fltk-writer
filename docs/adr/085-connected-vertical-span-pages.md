# ADR 085: Continue connected vertical spans between whole logical rows

Status: accepted bounded implementation, 2026-12-06.

## Problem and Make or Reuse Open Source analysis

A vertically merged owner made its entire connected row band indivisible. Reuse
Turjan's measured unit slices, keep/header rules, immutable source and existing
writer hit/selection/edit paths. Another engine or copied source cells would add
translation/history problems. The compact span planner adds no dependency/widget.

## Decision and architecture

SDK 0.18.3 keeps source cell cursors across pages of consecutive complete logical
rows. Every connected row must opt in, use auto/minimum height and fit fresh;
outer flows remain horizontal/top-aligned. Candidate planning is pure: terminal
owners must fit their slot, with growth allowed only in the candidate's final row.
A shorter candidate can move an earlier terminal owner to that position. Remaining
owners consume fitting prefixes or defer a kept unit until a later row group.

Each canonical owner occurs once on a page; original row/rows and continuation
flags identify it. Child bands/headers reuse existing emission and parent caret
ownership. Logical rows occur once, without row-fragment flags; source_height
retains original measurement despite physical tail growth. Writer 0.1.13 disables
row/corner resizing of flowed geometry to protect authored heights, while column
resizing and numeric properties remain available. Closed continuation top borders
respect repeated-header junctions. No public ABI/model/checkpoint change is needed.

## Limits and verification

A single oversized logical row inside a span, recursive child-band fragmentation,
other outer alignments/directions, floating placement and globally optimal/Word
pagination remain future profiles. Failure/cancellation publishes no partial result
and edits nothing. Typelior owns synthetic source/PDF/native/recovery qualification;
see its QUALITY.md for actual evidence. Native events are injected FLTK fields,
not real OS/DPI or sustained multi-window certification.

Nonfinal span pages fill available space through the last flexible row; final
pages grow only for terminal tails. First-group reservation remains minimal.
For column dragging on a continued spanning owner, the visible logical row under
the pointer resolves the full width. Using the off-page owner-start row would omit
neighboring columns and author an incorrect reduced extent. Native tests require
the full total width after each release, not merely nonempty preferences.
