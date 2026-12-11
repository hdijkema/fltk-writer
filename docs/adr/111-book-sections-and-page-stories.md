# ADR 111: Book sections, footer stories and anchored rectangles

Status: accepted for the bounded Windows book profile (2026-12-11).

## Decision and ownership

A section boundary is attached to its terminating body paragraph; the final section
belongs to the document tail. Splitting moves a boundary to the trailing paragraph;
joining removes the intervening boundary and retains the trailing format. Footer
variants refer to independent ordinary stories, including explicit empty stories.
Page fields are projected after body pagination, never stored as rewritten text.

DOCX conversion lives in docx_sections and docx_frames. The existing paragraph
shaper is shared internally with page_stories, which owns final header/footer/frame
occurrences. Body flow alone chooses anchor pages and excludes wide wrapped frames.
The writer handles native story-local interaction and invalidation; Typelior owns
file destinations, conditional checkpoint v33 and acceptance tests. No book-specific
source text or permissive per-file mode enters the engine.

```mermaid
flowchart LR
    DOCX[DOCX sections and DrawingML/VML] --> Model[Canonical paragraphs, sections and stories]
    Model --> Flow[Body/table pagination and source anchors]
    Flow --> Stories[Final page stories and field values]
    Stories --> Ink[Shared glyphs, rectangles and RGBA]
    Ink --> View[FLTK viewport / Cairo PDF]
    Model --> History[Undo and host recovery v33]
    Model --> Save[Standard DOCX writer]
```

## Make or Reuse Open Source analysis

Reuse pugixml/miniz, HarfBuzz/FriBidi/libunibreak, Cairo and existing immutable image,
story and transaction facilities. Add only compact typed section conversion and
page-story composition. A second office framework or rendering model is unnecessary
for these facilities and would complicate independent maintenance. VML rectangles
are normalized to the same modern editable model and exported as standard DrawingML;
opaque XML, screenshots and vendor services are unnecessary.

## Qualification and limits

Independent OPC fixtures and source/installed/native regressions cover strict
save/reopen, editable footer/frame stories, hard breaks, page fields and recovery.
The private complete book passes three original and three edited strict save
generations, exact retained geometry within each route, independent source/pixel
preservation checks and native burst typing/selection/Undo in two shared views.
All 309 Word/native page pairs were visually inspected. Equal physical page counts
do not establish equal line/page boundaries: part-title and blank-page placement
still differ. Private evidence and the single runtime/memory observation stay in
ignored build output. Narrow wrapping, mixed page geometries, full frame chaining,
general Word layout equality and sustained editing performance remain explicit
limits. Detailed results belong in Typelior QUALITY and the single ROADMAP.
