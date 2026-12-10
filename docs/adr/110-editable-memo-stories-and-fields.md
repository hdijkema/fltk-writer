# ADR 110: Editable page frames, hierarchy, fields and horizontal mathematics

Status: accepted for the bounded horizontal memo profile (2026-12-11).

## Problem and decision

Corporate DOCX documents can place most first-page branding, sidebar metadata
and page counters in header-owned page-relative text boxes. Moving that content
into the body, duplicating AlternateContent fallbacks or retaining a screenshot
would lose editing behavior and corrupt save/reopen semantics.

Keep one canonical independent engine graph: first/default header bindings own
ordinary paragraphs, page frames own text-box stories, fields and equations own
atomic source slots. Paragraph lists refer to family/level definitions, optionally
inherited through named styles. Custom string properties and static date-control
metadata remain authored values. Generated labels/page counters never rewrite text.

```mermaid
flowchart LR
    OPC[DOCX parts and scoped relationships] --> Model[Turjan immutable stories and objects]
    Model --> Layout[Paragraph/table flow and final page occurrences]
    Layout --> Ink[HarfBuzz glyphs, mathematical rules and RGBA images]
    Ink --> Cairo[Shared screen and PDF painter]
    Model --> Edit[TextEditor and atomic Edit history]
    Edit --> FLTK[fltk-writer native widget]
    Model --> Recovery[Typelior conditional v32 checkpoint]
    Model --> Save[Standard DOCX and OMML writer]
```

## Make or Reuse Open Source analysis

Reuse pugixml/miniz for scoped OPC/XML and the existing UTF-8/HarfBuzz/Cairo/font
pipeline. Existing canonical stories, bookmarks, immutable resources and Undo
already supply ownership and source coordinates. Reuse that machinery instead
of adding a separate document framework, Rust runtime or external office process.

For this small horizontal OMML subset, add a compact semantic tree and recursive
boxes. They preserve square radicals, default delimiters and function arguments.
This introduces no new dependency or vendor coupling and remains independently
buildable in the C++ engine. It does **not** substitute for a future full OpenType
MATH assembly/equation-editor implementation. Unsupported structures remain
explicit. The engine sources retain LGPL-3.0-or-later; reused dependency notices
and the widget's existing license grants remain unchanged.

## Contracts and boundaries

- Select supported modern AlternateContent exactly once; never parse fallback too.
- Frame coordinates are physical page twips. The initial renderer admits bound
  header anchors, zero insets, top alignment, no fill/outline/rotation and no wrap.
- PAGE/NUMPAGES are projected after body pagination for each repeated occurrence.
  Flowing body page fields require a later fixed-point pagination profile.
- DOCPROPERTY uses owned custom string properties; date controls preserve their
  selected value/ISO/format/language/calendar, never the current clock.
- Inline equations/fields use managed U+FFFC ownership and atomic deletion/carets.
  Equation semantics are standard OMML on save, never opaque private XML.
- Conditional checkpoint v32 appends bounded, unique-owner records. Versions
  1 through 31 retain their exact prior encodings for unaffected documents.
- The application continues to own file destinations, dialogs and recovery stores;
  the engine owns no FLTK widget, native clipboard, preference or filesystem path.

## Qualification

Independent synthetic OPC fixtures, model/layout source commands, field
recomputation, frame hit testing, history/recovery and two save/reopen cycles are
required. Private read-only DOCX/PDF comparison is separate evidence; no private
content or resources enter this repository. Results and unresolved limits belong
in Typelior QUALITY and the one consolidated ROADMAP.

Windows qualification passes 135 CTest entries across source, installed and
standalone consumers. A separate read-only seven-page reference preserves all
visible source content, 11 tables, 12 frames, three decoded image resources and
one structured equation through two further save/reopen cycles, including an
edited route. Native frame pointer/selection/edit/Undo and shared-view tests pass.
Small typographic differences and a full formula-editing dialog remain outside
this acceptance. See Typelior QUALITY for exact evidence and limits.
