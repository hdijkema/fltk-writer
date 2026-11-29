# ADR-023: retain the positioned-output gate before choosing PDF rendering

Status: accepted boundary. The subsequent [ADR-026](026-cairo-positioned-pdf.md)
selects Cairo after the positioned-output proof; the original gate below explains
why outline-only output was insufficient.

## Make or Reuse Open Source analysis

Reuse an existing PDF/font-embedding implementation rather than invent PDF, font
subsetting or text extraction. Compare a bounded Cairo glyph/font pipeline with
smaller PDF alternatives using the same canonical positioned glyphs. Do not adopt
a whole document engine merely to export its separate interpretation of layout.

Source inspection of pinned HarfBuzz 15.2.0 found optional raster/vector/GPU
libraries, including PDF output. hb-vector.cc describes outline/color-paint
conversion; hb-vector-draw.cc builds a single-page path PDF, and the inspected
hb-vector-paint-pdf.cc builds paint resources. These inspected output paths do not
supply our required selectable text, embedded font subsets and Unicode extraction
mapping. Their current presence is insufficient grounds to adopt them as the
word-processor PDF exporter. They remain disabled/unbuilt in the shaping experiment.

## Acceptance before adoption

A rendering experiment must use pinned font bytes and the exact shaped glyph IDs,
advances and offsets that screen drawing consumes. Check selectable/extracted text,
combining/ligature/bidi Unicode association, font embedding, images/vectors, multiple
pages, physical dimensions, licenses and runtime dependencies. Verify using an
independent PDF reader/parser and rendered pages. Keep glyph/line/page generation
in the engine: PDF and FLTK may not independently reflow the document.

No PDF library or PDF correctness result is adopted by the current typography
probe. Book typography, tagged accessibility output and full Word fidelity require
separate fixtures/qualification; outline similarity cannot stand in for them.
