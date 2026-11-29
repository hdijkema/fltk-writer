# Historical initial screening

This earlier screening is superseded by the
[pinned source comparison](research/engine-audit.md),
[Make or Reuse Open Source analysis](../dependencies.md),
[ADR-001](adr/001-engine-strategy.md) and [probe](../poc/README.md).
The formerly open dependency preference has been answered: open source only,
Rust reuse allowed, native FLTK, no required browser/server or paid SDK.
References below record the initial exploration, not the current shortlist.

Status: initial research, not a settled dependency choice. The owner requested
more detail before choosing between size and a complete existing engine.

| Direction | Strength | Open issue |
| --- | --- | --- |
| Native FLTK custom document/layout engine | Direct integration and potentially small incremental footprint | Full DOCX, pagination, drawings and review behavior require substantial implementation and validation |
| LibreOffice Writer / LibreOfficeKit | Existing document model, format and layout machinery | Windows distribution/API availability, native embedding, multi-view operations, deployable subset size and responsiveness must be proven |
| ONLYOFFICE Docs | Existing embedded document/review/collaboration functionality | Documented web/document-server architecture is less direct for an offline FLTK desktop; deployment and licensing need evaluation |
| Document-processing SDK without editor UI | Existing DOCX model/import/export may help | Model manipulation/rendering alone does not supply interactive editing, selection, reviewing and multi-view behavior |

The existing LibreOffice 26.2.7.3 installation on the development machine contains
about 770.6 MiB of files. This is the whole installed suite, not a measurement
or prediction of a minimal deployable Writer runtime. No engine's memory or
latency has yet been benchmarked for this component.

## Primary references

- [FLTK text display](https://www.fltk.org/doc-1.4/classFl__Text__Display.html)
  describes styled text, not the full document model required here.
- [LibreOfficeKit](https://docs.libreoffice.org/libreofficekit.html) describes C/C++
  access and tiled rendering; native Windows capability needs a local proof.
- [LibreOffice TextDocument API](https://api.libreoffice.org/docs/idl/ref/servicecom_1_1sun_1_1star_1_1text_1_1TextDocument.html)
  provides the document-model inventory to compare against requirements.
- [ONLYOFFICE integration](https://api.onlyoffice.com/docs/docs-api/get-started/how-it-works)
  and [developer product](https://www.onlyoffice.com/for-developers) describe its
  editor/document-server arrangement and review functionality.
- [s7 overview](https://sources.debian.org/data/main/s/snd/21.1-1/s7.html) describes
  an embeddable Scheme interpreter; a maintained version, license and Windows
  build must be checked before adopting it.

## Decision gate

The initial preference question is now resolved. Before committing
to an engine, collect a feature matrix, native integration result, synthetic DOCX
round-trip comparison, multi-view/review test, performance measurements and
deployment/license inventory. Keep facts, proposals and measured results distinct.
