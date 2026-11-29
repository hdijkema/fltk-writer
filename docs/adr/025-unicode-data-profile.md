# ADR-025: align Unicode data on version 18

Status: accepted and tested on Windows/MSVC, 2026-11-28. Updates the utf8proc
version in ADR-019/020 and the adopted subset of ADR-007.

## Make or Reuse Open Source analysis

Reuse utf8proc rather than implement UTF-8 validation or extended grapheme rules.
The original utf8proc 2.11 used Unicode 17 while the selected HarfBuzz 15.2 uses
Unicode 18. Keep these data versions aligned before implementing caret/layout
contracts. Upgrade the small existing dependency instead of adding ICU for this
purpose. Bidi, script itemization and line breaking still need separate decisions.

## Decision and evidence

Pin utf8proc **2.12.0**, commit
`79cdd5ab40c79afa559f689ffc13b76812dee1ac`, with Unicode **18.0.0**. Source is
unmodified; build a static library from its standalone CMake project. Its MIT and
Unicode notices are retained in LICENSES/utf8proc.txt.

The upstream test build passes **9/9**, including the downloaded Unicode 18
GraphemeBreakTest.txt and NormalizationTest.txt data. This provisioning step is
explicit: ordinary writer configuration never downloads Unicode data or libraries.
Writer tests check the actual runtime data version through the small read-only
`unicode_version()` API. Component/headless suites, reinstalled core/view consumers,
and Typelior source/installed suites pass against the new SDK.

The engine retains original UTF-8 bytes and does not normalize authored text.
Normalization conformance in the upstream suite is dependency evidence, not a new
document transformation. Existing byte coordinates, paragraph IDs and history
contracts are unchanged. Old research results remain labeled with their old pins.

## Consequences and revisit gate

The CMake package now requires utf8proc 2.12 or newer. The qualified profile is
specifically 2.12.0/data 18, not every future version accepted by CMake. Record
runtime data versions with layout goldens and requalify grapheme/shaping fixtures
on upgrades. A matching Unicode version alone does not establish mixed-script,
fallback, bidi or IME correctness.
