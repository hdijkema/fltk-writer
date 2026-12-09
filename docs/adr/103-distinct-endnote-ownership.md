# ADR 103: reuse canonical note ownership before file/render admission

Status: accepted. Date: 2026-12-09. Make or Reuse Open Source.

## Decision

Reuse Turjan's existing collapsed-bookmark attachment, independently owned note
story, immutable snapshot/history and ownership-closure deletion. Append endnote
to the existing object/story enum roles. Footnotes and endnotes cannot accidentally
share the wrong story kind or use floating-object placement. Do not copy note text
into body paragraphs or introduce a parallel note registry/history framework.

The model editing claim covers Edit's existing primitives. TextEditor still rejects
note story selections; enabling its typing/selection command surface belongs with
the explicit note editing-context milestone, not this ownership-only increment.

No outside document library is needed for this small ownership distinction. The
existing C++ structure/edit validation is the smallest maintainable solution.
For subsequent shaping/XML/output work, retain the established open-source
HarfBuzz, pugixml/miniz and Cairo facilities; this decision does not choose a new
engine. No runtime dependency or new widget is added.

Checkpoint v27 gates the new enum values in existing structural records; earlier
blocks retain their exact order and ordinary/footnote-only states retain old
versions. Complete decode validation precedes publication. SDK 0.27 / writer 0.9
make the public capability baseline explicit; SQLite remains unchanged.

## Limits and sequence

This delivery is only the model/recovery prerequisite. The actual Word note uses
an endnoteReference in the body and an endnoteRef in its separately related part.
Word's omitted endnote numFmt means lowerRoman (a documented interoperability
variation); numbering must be implemented explicitly before admission. Preserve
reference appearance, note settings and separator behavior along with text.

A collapsed attachment alone does not provide two source-addressable caret sides
or normal atomic Backspace/Delete behavior. Define that inline-reference contract
before adding generated number geometry; avoid merely painting a zero-width number.

Next implement generated inline reference geometry and note flow, editing contexts,
then DOCX mapping/relationships and strict preservation evidence. Existing strict
DOCX unsupported and renderer rejection remain in force; model availability must
not turn an invisible or missing note into an admitted document. Synthetic owned
story tests qualify reference maps, independent edits, Undo, deletion closure,
recovery and invalid roles/cycles. Real-input/PDF acceptance remains open in ROADMAP.

References: [Endnote properties](https://learn.microsoft.com/en-us/dotnet/api/documentformat.openxml.wordprocessing.endnotedocumentwideproperties?view=openxml-3.0.1),
[Word endnote default](https://learn.microsoft.com/en-us/openspecs/office_standards/ms-oi29500/a910e9f7-f95f-49ad-ad23-68ea9a7922cd),
[note types](https://learn.microsoft.com/en-us/dotnet/api/documentformat.openxml.wordprocessing.footnoteendnotetype.type?view=openxml-3.0.1).
