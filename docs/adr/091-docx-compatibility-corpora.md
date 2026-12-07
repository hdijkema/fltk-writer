# ADR 091: reuse qualified DOCX compatibility corpora

Date: 2026-12-07. Status: accepted testing boundary; fixture admission pending.

## Context

Native model/layout/PDF tests and our owned synthetic Word captures do not prove
production DOCX import/export compatibility. Existing projects provide document
regressions, package validation and paired Word PDF benchmarks. Reuse should
avoid another large test framework or a new runtime dependency.

## Make or Reuse Open Source analysis

| Source | Reuse value | Decision |
| --- | --- | --- |
| LibreOffice import/export tests | Narrow feature reproductions with explicit model/XML/layout assertions | Primary candidate for selected cases and test rationale, subject to fixture provenance |
| neurotic_docx_bench | Word DOCX/PDF pairs, hashes, review cases and page metrics | Evaluate separately; current framework is AGPL-3.0-only/Python >=3.14, and corpus NOTICE excludes individual document copyright from the database licence |
| Open XML SDK | Independent schema and relationship diagnostics | Optional development-time validator; no .NET runtime in engine/widget |
| Open XML PowerTools | Rich formatting, numbering, field and revision fixtures/assertions | Complementary semantic/review corpus with file-level provenance |
| Apache POI XWPF | Independent table/package read/write regressions | Complementary parser/semantic cases, not a visual Word renderer |
| Existing Typelior reference runner | Already bounded, owned Word capture and independent PDF checks | Reuse as the initial integration boundary; add a small manifest/adapter only when actual import/export exists |

## Decision and consequences

Prepare an initial 30-document, per-feature smoke profile. Pin origin/revision,
SHA256, applicable file rights/notices, expected schema status and semantic/visual
expectations. Keep package correctness, semantic roundtrip, Word rendering and
editing as separate results. Unsupported features and preserved opaque content
must remain explicit; do not score unimplemented DOCX paths as native passes.

Use a separate explicit fixture cache; normal CMake configuration downloads
nothing. Do not copy upstream engines or the whole benchmark into the library,
and do not redistribute a public-web corpus merely because its database has an
attribution licence. This is a source-selection policy, not a blanket legal
clearance or a change to any application/library licence.

Typelior owns corpora and reference equipment. Turjan++ owns import/export/model/
layout behavior; fltk-writer keeps its existing UI adapter responsibility. No new
GUI widget, application runtime or mandatory service is introduced.

## Evidence and limits

The host [corpus review](../../../typelior/docs/DOCX-COMPATIBILITY-CORPORA.md)
records five pinned sources, actual test/scorer inspection, directory counts,
licence boundaries and rollout. No external document binaries were vendored and
no upstream suite was executed. Production DOCX import/export, the admitted
manifest and measured compatibility results remain pending.
