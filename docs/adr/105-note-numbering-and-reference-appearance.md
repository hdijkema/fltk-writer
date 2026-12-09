# ADR 105: derive note numbers from canonical order and preserve effective policy

Status: accepted. Date: 2026-12-09. Make or Reuse Open Source.

## Decision

Reuse canonical ordered stories/cells, independent note ownership, character spans,
immutable revisions and ordinary history. Add compact document-wide NoteSettings
and a core-only notes API for validation, exact managed hits and owned derived label
values. Continuous footnote/endnote counters are independent and follow reference
order, not object allocation or typed numeral prefixes. A small decimal/subtractive
Roman projector is sufficient; a new numbering framework/library would add more
maintenance/dependencies than this bounded operation requires. Existing list and
chapter numbering remain separate authored semantics.

Use Word's documented defaults: footnotes decimal, endnotes lowerRoman, start one,
continuous restart; default positions pageBottom/sectEnd. ECMA's omitted endnote
format differs. The first format profile includes decimal/lowerRoman/upperRoman
and positive unsignedShort starts. Zero, unsupported numbering formats and Word-
unqualified endnote eachPage remain explicit interchange limits.

Each-page policy needs caller-qualified primary-reference page occurrences tied to
one exact immutable revision. Incomplete contexts leave that kind unresolved;
unknown/duplicate/page errors and stale revisions reject. each_section preserves
intent within the existing single canonical section; no multi-section/page layout
is invented. Secondary-story notes are explicitly unsupported by this label pass.

New reference slots receive ordinary source superscript formatting. Derived labels
copy the actual effective CharacterStyle, retaining source range identity and the
same styling/history/recovery authority as other text. Ordinary insertion/replacement
must skip managed-reference appearance when choosing inherited typing attributes,
while explicit user typing attributes still win. Body-marker-specific import styling
and separator stories remain future note-part work.

Reuse existing pugixml/miniz for effective document/global and single-section DOCX
policy. Validate namespaces, duplicates and supported values. Export nondefault
settings before compatibility in schema order and normalize single-section overrides
to effective globals. Unused separator-template references retain their previous
unused-template policy. Footnote sectEnd normalizes to beneathText with information
per Word's documented deviation. Actual note references/parts/layout remain gated.

## Compatibility and qualification

SDK 0.29 / writer 0.11 require rebuilt DocumentState aggregate consumers and install
notes.h with the core package. Conditional checkpoint v29 appends nondefault policy
after all earlier blocks. Default documents retain earlier exact profiles; recovered
old reference formatting is not rewritten. SQLite/worker ownership are unchanged.

Host tests cover source order, independent counters, styles/typing isolation,
complete/stale/partial page contexts, history, mixed policy/reference recovery and
independent ZIP/XML settings probes. Installed consumers qualify exported headers/
ABI, while existing strict rendering/file negative controls remain active. This
increment is not physical note pagination, a native note UI, rich clipboard or a
new live Word/PDF fidelity claim. ROADMAP and QUALITY retain the remaining gates.

References: [Word endnote default](https://learn.microsoft.com/en-us/openspecs/office_standards/ms-oi29500/a910e9f7-f95f-49ad-ad23-68ea9a7922cd),
[start range](https://learn.microsoft.com/en-us/openspecs/office_standards/ms-oi29500/3d4f2605-895d-43f7-9d2a-e695b1062787),
[restart semantics](https://learn.microsoft.com/en-us/dotnet/api/documentformat.openxml.wordprocessing.numberingrestart?view=openxml-3.0.1),
[Word footnote placement](https://learn.microsoft.com/en-us/openspecs/office_standards/ms-oi29500/22bdb755-e0c9-48d2-8292-9d5fac2c9a7b).
