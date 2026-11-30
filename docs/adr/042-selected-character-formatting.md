# ADR-042: Selected character spans and view-local typing attributes

Status: accepted and implemented for the basic font profile. Date: 2026-11-30.

## Problem and Make or Reuse Open Source

A whole-paragraph font command cannot format a selected word or letter. Reuse the
existing canonical Document/Edit/COW/history/LiveRange, TextEditor range validation,
utf8proc segmentation, explicit font binding and HarfBuzz/FriBidi shaping. Reuse the
actual per-run glyph renderer, native partial invalidation and versioned host
recovery. No new document engine, GUI framework, commercial component or duplicate
editor buffer is justified. Add a compact domain span/map module to Turjan core.

## Model and command decision

Paragraph::characters stores sorted nonoverlapping half-open UTF-8 intervals with
full resolved family/size/B/I values; paragraph defaults cover gaps. Equal adjacent
values coalesce and default-equal values disappear. This is intentionally a resolved
profile, not per-property direct masks, linked style definitions or inheritance.
Sparse queries binary-search starts. Format commands preserve unmentioned values,
bytes, identities and anchors. Insert/erase/split/join map spans atomically; right
paragraph defaults survive joins as overrides under the left owner.

TextEditor formats selected graphemes in one story atomically. At a caret it stores
view-local pending attributes without a revision; insertion authors them in the
same typing transaction. Selection/structural movement, preset choice and host
undo/redo clear obsolete pending state. Shared windows keep independent pending
choices and see the same authored result. Plain paste/composition inherit insertion
style. Paragraph alignment/indents stay paragraph properties. Presets reset direct
spans and update defaults in one transaction.

Layout resolves whole graphemes by first-scalar style and separates runs by binding/
size as well as script/direction. Actual face bytes and font metrics govern body/
cell placement, glyph output, hit/selection and painting. Tabs and trailing
collapsed spaces retain metrics. The renderer and native same_ink comparison already consume run
font/size/glyph data, so no alternate display/export interpretation is introduced.

## Package and persistence boundaries

Public Paragraph/TextEditor C++ layouts change: engine SDK 0.2 requires rebuilding
all static consumers. Writer package discovery and Typelior tests require 0.2 so
old libraries cannot be selected accidentally. No dependency or license change.

Typelior retains SQLite schema and exact unstyled v1/image-only v2 encoding. Only
snapshots with character spans use v3: base graph, image resources and per-paragraph
span records. Import validates the complete graph/UTF-8/canonical ranges. The frozen
1389-byte v1 fixture remains an exact compatibility gate; image and span data coexist
in v3. This guarantees new-reader backward reading, not old-reader forward reading.
Old binaries cannot safely edit newly styled recovery payloads and may fall back
under their older recovery policy. Pending local typing state is not persisted.

## Qualification and limits

Typelior owns core-consumer tests, actual B/I/font/size callbacks, mixed state,
selected-word/letter undo, compact-panel typing, native shared-window key input,
partial/full selected paint and synthetic recovery. A new production body/cell
fixture checks actual faces/sizes/metrics/hits; independent pypdf font/text matrix
inspection verifies word sizes and Unicode, and Poppler compares raster ink.

System-font selection, underline/color/highlight, linked stylesheet definitions,
paragraph-mark formatting, joining-script context across style boundaries and a
pending-font-specific caret height remain later work. Mixed A+/A- use a common or
first-selected size and unify the selection within the UI range. Mandatory tests
use no patient/user recovery data, system clipboard or Word session. Windows Release
qualification does not prove Word, other-platform, accessibility or performance parity.

## Measured qualification

Windows/MSVC Release: Typelior source/installed 14/14 each, core-only model 8/8,
layout/independent PDF 9/9 and native viewport/input/repaint 4/4 pass. Turjan core
and full contracts pass 1/1 each; the separately installed core consumer passes
1/1. Actual Home command capture/PDF proof passes with three embedded families,
Unicode and selected-word/light/dark captures. The independent mixed-font raster
mean RGB error is 0.852/255 and ink bounds differ by at most two pixels. Separate
checks retain large tab/trailing-space metrics. No new C++ compiler warnings;
existing relocation-related MSB8028 build warnings remain. See Typelior's progress
log for scope and artifacts; no user data, OS clipboard or Word was accessed.
