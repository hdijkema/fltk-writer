# ADR 097: DOCX outline preservation and explicit local qualification

Status: accepted, 2026-12-07. Make or Reuse Open Source.

## Context

Supplied real DOCX files expose unsupported heading metadata and legal constructs
outside the current engine profile. A small supported-body document additionally
exposes unbounded rotated-cell measurement inside an intact nested row. Approval
to inspect omitted content must not implicitly authorize replacing its source.

## Decision and reuse

Reuse Turjan's existing paragraph/style inheritance and validated snapshot model;
append outline_level 0..9 rather than introducing a second document tree. Reuse
existing pugixml/miniz DOCX conversion, native shaping/layout/Cairo rendering and
the host codec/file workflow. The public style-value extension increments engine
to 0.21 and writer to 0.2; rebuild all static consumers. Conditional codec v22
preserves outline inheritance while retaining old bytes for unaffected documents.

Cap auto-height rotated inline advance by the cell's usable width, retaining exact
row/minimum policies and common render/hit geometry. Keep exact Word optimization
as a separately qualified goal. Legal fixed negative margins and omitted-grid
rows remain explicit unsupported failures, not fabricated positive margins/cells.
Partial Open clears Save's original destination until explicit Save As.

Reuse existing public test IO plus a compact renderer and Python/pypdf harness
for explicitly supplied local DOCX/PDF copies. Source documents and private reports
are not shipped or public fixtures. Minimized synthetic regressions are mandatory.
No new framework, format engine, runtime dependency or Word automation is needed.

## Consequences

Outline roles survive DOCX, inheritance, Undo and automatic recovery; a TOC/outline
navigator is not implemented. Strict semantic roundtrip, native geometry, PDF
rendering and Word fidelity have separate outcomes. Unsupported real documents
continue to identify the next profile gaps. Local campaigns cannot establish a
general compatibility percentage. Native/source/installed qualification and
specific remaining limits are recorded in Typelior QUALITY and the sole ROADMAP.
