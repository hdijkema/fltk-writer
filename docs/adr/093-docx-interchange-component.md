# ADR 093: bounded headless DOCX interchange component

Date: 2026-12-07. Status: accepted for the initial strict profile; host workflows,
broad compatibility and non-Windows qualification remain open.

## Make or Reuse Open Source decision

DOCX is an OPC ZIP of WordprocessingML parts. The engine needs only two generic
facilities for it: ZIP storage and namespace-aware XML. Reuse two small MIT-licensed,
self-contained libraries, pugixml 1.15 and miniz 3.0.2, vendored at pinned commits
with notices and SHA-256 manifests so ordinary configuration needs no network.
Document semantics (styles, tables, spans, properties) are mapped by compact engine
code. Large office frameworks, the .NET Open XML SDK, LibreOffice, Java toolkits and
paid conversion engines were rejected: they would add runtimes or licensing weight
and still not define Turjan++'s canonical model. They remain useful as external
test oracles under ADR 091, never as dependencies.

The component is the separate optional target `turjan::docx` (`TURJAN_BUILD_DOCX`,
SDK 0.20). It depends only on core, not on shaping, layout, rendering or FLTK. Its
public API is `import_docx(bytes)` returning an independent validated checkpoint
and `export_docx(snapshot)` returning owned bytes. Neither touches files, a live
document or the network, and both support cancellation. The host owns paths and
atomic replacement.

## Policy

- **Strict by default.** An unsupported functional feature throws `DocxUnsupported`
  with a structured report. Explicit `allow_unsupported` permits omissions, which
  are still reported. A host must not make that its silent save default.
- **Bounded input.** 64 MiB archive and expanded size, 4096 parts, 128 XML levels,
  one million nodes and 16 nested tables. Encryption, macros, duplicate or
  case-ambiguous names, unsafe paths, external core relationships and DTDs reject.
- **Normalization is explicit.** IDs are newly allocated; Word style toggles become
  absolute overrides; unused styles and derived metadata are not content; export
  adds the empty paragraph Word requires after a nested table and reports it.

## Consequences

The first profile maps paragraphs, breaks, tabs, styles, character/paragraph
properties, one section, ordinary and nested tables with spans, borders, shading,
rows and headers, and bookmarks. Fields, numbering, comments/revisions, hyperlinks,
headers/footers, images, floating objects and multiple sections are reported, not
guessed. No canonical value layout or checkpoint version changes.

Qualification lives in Typelior `tests/docx`: semantic roundtrip, independent
ZIP/XML reading, hostile packages, 400 deterministic damaged-XML mutations (also
run once at 1200 under MSVC AddressSanitizer), three pinned external fixtures and
an optional Word 16.0.20625 open/save capture of two synthetic documents. These
show interchange of the declared profile. They are not an arbitrary-document
compatibility score, XSD validation, pagination/pixel equivalence, a security proof
or Linux/macOS evidence. Open/Save As, coverage UI and floating-object mapping are
later host and engine work; see the [floating plan](../../../typelior/docs/ROADMAP.md#floating-floating-units-shared-foundation-and-delivery-plan).

See the engine's [DOCX profile](../../../../turjan-docengine/docs/DOCX-PROFILE.md) and
[dependency provenance](../../../../turjan-docengine/third_party/README.md).

## Update 2026-12-07: opening into a live document and the information policy

SDK 0.20.1 adds `Edit::replace_document` and `DocxOptions::first_id`. A host opens a
file as one undoable edit of its live document, so views, layout sessions, recovery
and history keep working; imported identities start at the document's ID frontier, so
none is ever reused, and tracked selections collapse to the new body (Undo restores
them). Reusing the existing edit/history machinery, instead of a second "replace the
Document object" path, avoids new lifetime rules for views and observers.

The report policy gets an explicit rule: a difference is **information** when the
visible result is kept and only a behavior or link is lost, and **unsupported** when
content or visible formatting would be lost. Applied to three cases that blocked
almost every real Word document: autofit tables (the saved grid is kept), theme-relative
colors (the explicit RGB fallback is used) and character styles (flattened into direct
formatting). Fields and objects stay unsupported on purpose: `layout_document` cannot
lay them out yet, so importing them would create documents the engine cannot display.

Typelior's File menu (Open DOCX, Save, Save as DOCX) uses this API with a dialog for
unsupported content and atomic saving. The ordered plan for the rest of the format is
in [DOCX chapter](../../../typelior/docs/ROADMAP.md#docx-docx-support-plan).
