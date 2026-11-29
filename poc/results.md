# Probe results

Environment: Windows x64, MSVC 19.44.35214.0, source revisions in
[source-inventory.json](../docs/research/source-inventory.json). Builds were run on
a working development machine; clean-machine distribution is not validated.

- CasualOffice/Core: locked release C static/shared library build succeeded.
- WordCraft: locked release `wordcraft-doc --lib` build and 329 unit tests passed,
  zero failed/ignored, 5.02 s test execution. This is the model subset only.

## OpenDoc native result

Locked release `opendoc-ffi` build succeeded. CMake built the C++ executable
against the static archive and CTest passed 1/1 in 0.18 s. The engine DLL is not
in the executable's import table: only Windows and MSVC/UCRT dependencies appear.
This verifies static integration, not a clean-machine package.

The native probe passed create/replaceAll, semantic DOCX save/reopen/text equality,
PNG and PDF. The independent shared-ABI test passed undo/redo, rollback after a
later batch failure, one comment and insertion-revision roundtrip, and byte-exact
unchanged DOCX save. The synthetic review DOCX SHA-256 was
`0eeb121e262912cbbae508c6da6adfa9c7e6c916732e98a989b9ca3d81d4485e`.

Poppler `pdffonts` found Carlito-Regular and LiberationSerif-Bold, both embedded,
subset and with Unicode maps. `pdftotext` recovered the expected two paragraphs.
The PDF was A4, one page, PDF 1.7, 21,935 bytes, untagged. Both the native PNG and
the rasterized PDF were visually inspected: both lines are legible, correctly
positioned and the second is bold. This is a Latin sample, not a mixed-script,
accessibility or book-typography qualification.

Artifact sizes from this build:

| Artifact | Bytes | Meaning |
| --- | ---: | --- |
| Static archive | 308,655,272 | Build input, not shipped footprint |
| Shared engine DLL | 53,000,704 | Alternative deployment, not needed by static probe |
| Static C++ executable | 52,312,064 | About 49.9 MiB, includes engine and its bundled assets |
| ZIP of that executable | 23,163,640 | About 22.1 MiB, not a complete app installer |

FLTK UI, Scheme, extra fonts/dictionaries, licenses and any redistributed C runtime
are not included in that ZIP. The upstream C crate currently includes PDF import.
No feature-trimmed or independently optimized build was measured.

## Exploratory runtime samples

Second run, three insert-plus-pageCount samples per size, serialized shared C ABI
through Python. Same synthetic paragraph construction, default engine fonts.
These are medians, not p95 and not comparable WordCraft timings.

| Paragraphs | Pages | First layout ms | Edit + layout median ms |
| ---: | ---: | ---: | ---: |
| 10 | 1 | 7.53 | 4.44 |
| 100 | 10 | 11.78 | 12.07 |
| 1000 | 96 | 89.85 | 109.33 |
| 3000 | 286 | 288.07 | 307.95 |

Raw values and process memory are in [abi-results.json](abi-results.json). Earlier
run at 96 pages measured 121.81 ms median; workstation load affects these samples.
At 286 pages the Python host working set was 80,654,336 bytes and peak working set
109,166,592 bytes (about 104.1 MiB peak), against 18,305,024 bytes before loading.
These are process counters including Python, native library and earlier allocations,
not engine-only memory or the C++ executable's working set.

Conclusion: static C++ integration is viable; full SDK relayout is too costly for
the proposed 30 ms local-edit target at this size. This does **not** disqualify the
underlying incremental engine. Exposing/testing that path is the next native gate.

## Remaining qualifications

WordCraft DOCX/PDF, a comparable benchmark, Scheme, real FLTK input, multiview anchor rebasing,
unknown-format preservation, Dutch/EB Garamond and other platforms remain separate
tests. This delivery does not pretend those gates have passed.

## WordCraft layout qualification

The initial no-language-data run: 824 passed, 3 failed, 2 ignored. All three
failures asserted nonempty automatic hyphenation results, including the fragmented
hidden-text fixture. Source `craft-proof/build.rs` explicitly disables data-dependent
hyphenation without its language inputs.

Repeated with the exact `craft-i18n.rev` dependency
`e56d26244bbac099bfd42e23fb12f78a4be418a7`, `CRAFT_I18N_DIR` set and
`CRAFT_I18N_REQUIRED=1`: **827 passed, zero failed, 2 ignored**, 18.32 s test
execution. No WordCraft or craft-libs source was changed. Test fonts are the
repository's fixed bundled set through `FontDb::init_test_fonts`, with system
fallback disabled. Optional external craft-fonts were not supplied.

This establishes a real headless layout build/test subset, including many object,
table, note, geometry and hit-testing fixtures. It does not establish Dutch support,
book-quality output or a C ABI. The two ignored text-box warp performance tests
were exercised separately and **both passed**, 0.03 s test execution. Warp discovery
scaled 8.80x for 8x boxes (500 -> 4000), below its 24x bound. The long-suffix test
reported 0.000530 -> 0.000522 s for 1000 calls with a million trailing bytes.
These microbenchmarks are narrowly scoped regression checks, not whole-editor
performance evidence. They are not counted in the 827 active-suite passes.
