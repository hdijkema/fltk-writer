# ADR 098: one mixed block selection for document input

Status: accepted. Make or Reuse Open Source.

## Problem

Whole-document Ctrl+A used the text-only editor range, which rejects intervening
tables. Dragging from one table to another across an ordinary paragraph was ignored.
A set of independently selected grids would not describe the user's contiguous
range and would make formatting, clipboard and destructive commands disagree.

## Decision

Reuse canonical story/block ownership and stable collapsed LiveRange anchors.
BlockSelection describes the nearest common owning-story interval; boundary
paragraph bytes remain exact and boundary tables close over complete owned cells.
Plain text/grid selections retain their established representation. Core selection
commands, text/paragraph projection, character operations and replacement all use
that authority. insert_paragraph supplies the concrete table-only replacement
boundary through the existing mutation/history mechanism.

Reuse existing layout grapheme/bidi/clip projection through one selected_line
helper. Mixed geometry visits retained lines/cells once; the widget consumes these
boxes and keeps cached document paint. It routes Ctrl+A to select_document and
permits cross-story pointer/Shift endpoints; the host requests engine paragraph
targets for formatting and suppresses a misleading single-table ribbon context.
No new toolkit widget, document copy, persistent schema or dependency is required.
Engine 0.22/writer 0.3 make the grown C++ consumer boundary explicit.

## Consequences and limits

Selection includes paragraphs between tables and nested owned content. Plain-text
copy uses TAB/LF separators; rich clipboard/DOCX selection export is separate.
Table boundaries are structurally closed; arbitrary partial rows/cells across
multiple tables are not Word-complete selection fidelity. Typing/Delete is one
atomic Edit with outside prefix/suffix preservation and complete content/ID Undo.
Selection metadata is transient; no recovery migration. Header/note stories are
excluded from main-body Ctrl+A. Long-document/platform/physical-input qualification
remains explicit. Typelior QUALITY records controlled failures and actual tests.
