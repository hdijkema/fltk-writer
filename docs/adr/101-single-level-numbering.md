# ADR 101: independent simple lists before chapter numbering

Status: accepted. Date: 2026-12-09. Make or Reuse Open Source.

## Decision

Implement the user's simple-list milestone first: positive decimal counters and
Unicode bullets. Chapter/heading numbering, multiple levels and style-linked list
definitions remain separate later gates. The actual evaluation document uses only
level zero, although Word stores unused hybrid-gallery levels in numbering.xml.

Reuse the existing immutable paragraph graph, global identities, transactions and
text-editor primitives. A small ListDefinition plus Paragraph.list is sufficient;
numbers are derived from authored reading order, never stored as text prefixes.
Ordinary paragraph layout continues to own indents. Splitting inherits a counter,
joining keeps the first, empty-item Enter exits and Backspace at item start unbinds.
Host toggle/restart/continue commands share one Edit boundary and the recovery
codec adds conditional v25. Separate counters may share the same visible pattern.

Reuse HarfBuzz/FriBidi shaping and the existing placed-run/Cairo ink, raster and PDF
paths. A generated paint run has no authored byte positions/clusters/carets. Labels
are attached to the first actual line after pagination; repeated headers retain
the same source label rather than advancing the counter. This avoids a parallel
widget-side renderer. RTL lists and advanced label geometry remain explicit limits.

Reuse the existing pugixml/miniz DOCX component. Only applied level-zero definitions
are resolved; instances, starts, direct paragraph overrides and semantic numPr
survive export. A known Symbol round bullet is normalized to Unicode U+2022 with
an information report. Unsupported levels/fonts/formats/style links and suffixes
remain losses; missing/duplicate structural references reject. No full document
framework or new dependency is needed for this bounded counter/ownership behavior.

## Tradeoffs and qualification

This is a compact purpose-built semantic layer over reused open-source shaping,
rendering and XML facilities, not a second document engine. The model deliberately
does not speculate about chapter-level inheritance APIs. There is no new FLTK
widget: translated host commands and themed SVG buttons use the existing ribbon.

Engine 0.25 and writer 0.7 require rebuilt document/layout aggregate consumers.
Model, native host, installed layout/PDF and independent ZIP/XML probes belong to
Typelior. The consolidated ROADMAP and QUALITY retain actual results and limits;
private evaluation text/media/URLs are never committed. Full Word chapter behavior
and a new live Word visual comparison are not implied by strict DOCX roundtrip.

References: Microsoft [numbering properties](https://learn.microsoft.com/en-us/dotnet/api/documentformat.openxml.wordprocessing.numberingproperties?view=openxml-3.0.1),
[level text](https://learn.microsoft.com/en-us/dotnet/api/documentformat.openxml.wordprocessing.leveltext?view=openxml-3.0.1)
and [numbering instance](https://learn.microsoft.com/en-us/dotnet/api/documentformat.openxml.wordprocessing.numberinginstance?view=openxml-3.0.1).
