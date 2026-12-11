# ADR 113: Equal-width text-column flow

Status: accepted and qualified within the declared Windows profile (2026-12-11).

## Decision and ownership

Retain TextColumns in PageSetup, independently from table columns. This also keeps
section formats, existing Edit::set_page/history and explicit page validation as
the authority. docx_columns maps standard count/gap/separator values; explicit
unequal widths remain coverage issues. Typelior owns conditional recovery v35.

Reuse the ordinary paragraph paginator at column width. Overflow advances a flow
area before allocating a physical page; explicit page breaks skip remaining columns.
Only the last physical page receives bounded balancing (at most sixteen height
trials). Every trial uses immutable source and existing paragraph/keep/widow rules.
Ordinary single-column documents invoke one pass. No Word-equivalence or incremental
performance claim is inferred from this bounded balancing policy.

Retained lines identify their physical text column and keep original paragraph
IDs/offsets. Pointer hits consider the column's horizontal extent; widget Up/Down
follows body reading order and translates preferred x across column origins. Standard
selection, rendering and shared history consume the same geometry. No view-local
text/model or new widget is needed.

```mermaid
flowchart LR
    DOCX[Standard section cols] --> Page[PageSetup / Edit history]
    Page --> Flow[Existing paragraph paginator]
    Balance[Bounded final-page capacity] --> Flow
    Flow --> Geometry[Retained lines / column identities / separator strokes]
    Geometry --> PDF[Native screen and PDF]
    Geometry --> Input[Pointer and reading-order keyboard input]
```

## Make or Reuse Open Source analysis

Reuse existing pugixml/miniz, HarfBuzz/FreeType paragraph shaping, the current
paginator and Cairo/FLTK stroke/input paths. A compact private coordinator supplies
a last-page capacity bound instead of importing another office engine or duplicating
paragraph, table or text-storage logic. This adds no dependency/toolchain/license
surface and keeps independent maintenance within the existing module boundaries.

## Qualification and limits

Independent OPC/model/native fixtures cover count/gap/separator roundtrips,
balanced heights, second-column source hits, keyboard boundary crossing, physical
breaks, overflow, history/recovery and repeated saves. Private original text remains
read-only and untracked; committed fixtures are independent synthetic content.
No Word PDF accompanies the current private input, so actual native PDF inspection
and exact save/reopen geometry cannot establish Word raster/balancing equivalence.
Unequal widths, manual column breaks, changing section columns and rich-object/note/
field interaction remain explicit later profiles. Results belong in shared QUALITY.

## Reference correction (SDK 0.37.1 / writer 0.19.1)

The supplied Word PDF disproved automatic balancing at an ordinary document end.
Use full-height left-to-right fill by default; only the declared continuous-tail
profile activates bounded balancing. Retain that tail's standard section metadata
through DOCX/recovery. Rule height follows occupied flow and the default stroke is
three-quarter point. Pointer/keyboard and canonical model ownership stay unchanged.
The original no-PDF qualification is historical; current reference measurements,
remaining font-metric differences and save/input evidence are in QUALITY.
The behavior distinction is also described in Microsoft's Word support discussion:
https://learn.microsoft.com/en-us/answers/questions/5298306/word-document-with-columns-auto-aligns-last-page-v
