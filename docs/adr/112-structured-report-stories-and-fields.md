# ADR 112: Structured report stories, controls and contents fields

Status: accepted and qualified within the declared Windows profile (2026-12-11).

## Decision and ownership

SectionProperties retain resolved independent header bindings/distances. The
section that began a physical page owns that page's header; continuous boundaries
change later page formats without rewriting existing ink. The current bounded
profile permits vertical-margin changes on a common paper/horizontal extent.
Legacy document-wide headers and old recovery encodings retain their contract.

ContentControl is typed local metadata over an ordinary cached scalar Field or a
whole cell Story. External data bindings are explicitly detached with an import
information report. The resulting document is self-contained; no server or XPath
service is implied. Local values can change through Edit::set_control_value without
deleting source atoms, IDs, choices or formatting. The host owns the value dialog,
translations and context menu; the reusable view keeps ordinary source interaction.

ContentsIndex owns a tracked ordinary bookmark range spanning editable result
paragraphs. Nested PAGEREF values retain semantic bookmark targets. A bounded
pagination loop projects their final page values without changing source caches
or history. Heading-list regeneration and a full contents-options UI are separate.
Standalone scalar display can wrap in a narrow cell while remaining one source
atom; virtual display text never becomes stored document content.

```mermaid
flowchart LR
  OPC[DOCX sections / SDT / TOC] --> Convert[Private section, control and index modules]
  Convert --> State[Typed immutable model and tracked ranges]
  State --> Flow[Body/table flow and header occurrences]
  Flow --> Refs[Bounded PAGEREF projection]
  Refs --> Flow
  Flow --> Ink[Shared retained screen/PDF/input geometry]
  State --> Host[Typelior local value dialog and recovery v34]
  Host --> State
```

## Make or Reuse Open Source analysis

Reuse existing pugixml/miniz, field/bookmark/history commands, shared paragraph
shaping and Cairo/FLTK rendering. Compact private modules select supported Word
table-condition layers and normalize them to ordinary editable cell/run appearance.
This avoids a second office framework, text model or rendering authority. Applied
unsupported properties remain explicit, and direct source overrides retain priority.
Standard Word complex fields and local SDTs are exported rather than private blobs.

## Qualification and limits

Independent relocated OPC fixtures and model/native tests cover section
inheritance, continuous transitions, wrapped control cells, dropdown/date value
changes and rejection, index ranges, actual page-reference changes, history,
recovery and repeated saves. Private whole-file/PDF evidence remains ignored.
Full live external bindings, named conditional-style editing, heading-list
regeneration, arbitrary manual condition masks, mixed paper/horizontal margins,
general Word typography and non-Windows qualification remain separate gates.
Results belong in Typelior QUALITY and the one shared ROADMAP.
