# ADR 115: Margin-relative editable sidebars

Status: implemented and qualified on Windows (2026-12-12); Word line/page-break
equivalence remains incomplete.

## Decision and component ownership

Retain margin-relative coordinates and symmetric rectangular reflection in the
canonical FrameGeometry. Page and margin origins are mutually exclusive. Imported
frames keep their own editable stories and fixed physical extents/insets; neither
Word's VML fallback nor a reference-PDF image becomes duplicated source content.
DocumentState retains automatic-hyphenation policy independently from current
layout support; standard DOCX saves must not silently disable the setting.

A frame attached to a later paragraph may wrap earlier text on that page. Reuse
the existing immutable paginator in a bounded fixed-point loop: an initial trial
finds the anchor page, then subsequent trials seed that page's exclusions before
flow begins. Both page-field values and margin-anchor page assignments must be
stable, with at most eight trials. Failure is explicit; never move the authored
anchor, inject synthetic paragraphs or save derived page numbers into the model.

Private frame_layout centralizes physical origins and source-page assignments.
page_stories consumes the same origins for frame ink, clips and pointer geometry.
Existing footnote reservation, paragraph breaking, history and retained rendering
remain the authorities. The current slice admits body margin anchors with stable
section vertical margins and a single viable wrap band. Two simultaneously usable
sides, arbitrary anchor-origin combinations and visible effects remain outside it.

## Make or Reuse Open Source analysis

Reuse existing Turjan story/flow/raster/PDF code, pugixml package parsing and Cairo
frame painting. Existing HarfBuzz/DirectWrite font resource policy remains unchanged.
No external office engine, drawing framework, fork or new dependency is required.
A compact private DrawingML helper resolves package theme RGB and bounded HSL
luminance transforms; storing explicit RGB appearance matches the existing engine
model. This reports normalization and does not promise live-theme editing.

Reuse fixed-extent frame policy for explicit noAutofit. Empty effect lists and
inactive hidden effects normalize with information; actual visible effects and
unknown extensions reject. Upright horizontal reflection of a symmetric rectangle
is retained as authored metadata while text remains readable. Generic automatic
hyphenation dictionaries are not implemented or downloaded by this change.

## Persistence and qualification

SDK 0.39 / writer 0.21 require matching static rebuilds. Typelior owns conditional
checkpoint v37: automatic-hyphenation setting plus identity-checked margin and
reflection flags. Older documents keep v1..36 bytes and decoding semantics.

Independent synthetic ZIP/XML covers theme resolution, reflection/fixed extent,
notes/footer, three saves and explicit negative inputs. Headless complete-document
checks cover source-byte conservation, nonoverlap, source anchors, no hidden frame
text loss, story edits/Undo, object movement, recovery and page raster stability.
Serial native owned-window checks exercise pointer/keyboard editing separately.
Private originals and Word PDFs remain read-only and untracked. Actual Word layout
differences and final executed evidence belong in the shared ROADMAP/QUALITY.
