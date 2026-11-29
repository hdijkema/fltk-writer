# Interoperability and persistence

DOCX is the preferred exchange format. ODT is a second profile. Neither should
dictate page objects as the primary semantic model. Retain original package bytes
and preservation metadata separately from normalized content and calculated layout.

## Profiles and roundtripping

1. Basic clinical/office: paragraphs, styles, tabs, lists, simple tables, inline images.
2. Advanced office: sections, headers, notes, floats/text boxes, fields and reviews.
3. Book: mirrored margins, pinned fonts, hyphenation, baseline rules and indexes.

Each feature has import/model/edit/layout/export/preservation status. A mapped
property may still render differently. An unchanged byte-for-byte save does not
prove edited preservation; a semantic export intentionally rewrites structures.
Record degraded, omitted, blocked and preserved constructs. Never silently overwrite
the only source when the chosen export profile loses content. Preserve an original
and allow an explicit export/report instead.

OpenDoc already separates exact-unchanged, preserve-when-safe and semantic saves,
with machine-readable reports. Tests must add unknown namespace elements, drawing
parts, comments, relationships and unsupported constructs, then edit both related
and unrelated paragraphs. Compare ZIP parts/XML semantically and inspect rendering.
WordCraft's app/shared-model bridge needs the same corpus. Do not infer arbitrary
DOCX preservation from its kept-XML support for another format.

## Native format

Do not invent a new format during the engine experiment. Versioned engine snapshots
plus resource blobs/history are candidates for recovery, not yet a stable public
file standard. DOCX remains the portable user-facing exchange target. A future native
package needs versioning, migration, limits, independent documentation and recovery.
Engine upgrades must not silently rewrite existing user documents or SQLite schemas.

## ZC4 and Anathrion

An application adapter decodes legacy ZC4 representations into commands/import data.
The generic writer does not know patient IDs, encryption keys or database paths.
Use the existing ZC4 source to identify actual payload versions and Qt text/HTML
semantics. Preserve original bytes, nulls and unknown fields and report unsupported
constructs. First synthetic old->new imports are one-way; reverse compatibility
must be proven before replacing original payloads. SQLite remains Anathrion's store.
This research has not implemented that editor-payload conversion.

## Studying Word behavior

Use the public [ECMA-376 standard](https://ecma-international.org/publications-and-standards/standards/ecma-376/),
[MS-DOCX extensions](https://learn.microsoft.com/en-us/openspecs/office_standards/ms-docx/)
and [MS-OE376 implementation notes](https://learn.microsoft.com/en-us/openspecs/office_standards/ms-oe376/)
first. Where behavior remains unclear, create minimal synthetic fixtures and compare
Word's saved XML, page breaks, object placement and PDF against engine output.
Record Word version, fonts, printer/layout settings and compatibility mode.

This is differential behavior testing, not copying Word's implementation. Word can
be an optional reference instrument on a licensed test machine; neither builds,
runtime nor mandatory tests may require it. Use LibreOffice and engine-independent
assertions as open source oracles too. AI/decompiler tools do not supply a reusable
layout engine or eliminate provenance/license obligations. No Word binaries were
decompiled and no proprietary source was used in this work.
