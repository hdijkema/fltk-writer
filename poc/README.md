# Native engine integration probe

Purpose: prove that C++ can use the real OpenDoc Rust engine through its existing
C ABI and static linking. This is headless and independent of FLTK. It is not an
editor implementation or proof of general DOCX compatibility.

Inputs are synthetic only. Checkouts/build products/output stay under ignored
`build/`; no database, ZC4 key or user document is touched. Upstream checkouts are
unmodified. The C++ and Python source each have adjacent design documents.

## Reproduce on Windows

Use an x64 Visual Studio Native Tools command prompt, CMake >= 3.24 and Rust/MSVC.
The locally tested compiler is MSVC 19.44.35214.0. OpenDoc pins Rust 1.96.0 in its
toolchain file; WordCraft was tested with installed stable Rust 1.100.1. These are
research toolchains, not a required end-user installation.

Clone upstream repositories under `build/research` and fetch/check out the exact
revisions in [the inventory](../docs/research/source-inventory.json). Do not silently
use current HEAD when reproducing results. Keep the upstream Cargo.lock unchanged.
Then, from the OpenDoc checkout:

```bat
cargo build --locked --release -p opendoc-ffi -j 4
```

From this repository root:

```bat
cmake -S poc -B build/poc -G "Visual Studio 17 2022" -A x64
cmake --build build/poc --config Release
ctest --test-dir build/poc -C Release --output-on-failure
py -3.10 poc/inspect_abi.py build/research/opendoc/target/release/opendoc_ffi.dll build/poc/abi-output
```

If Rust is installed in the isolated location used here, set process-local
`CARGO_HOME=C:\devel\dependencies\rust\cargo`,
`RUSTUP_HOME=C:\devel\dependencies\rust\rustup` and prepend `%CARGO_HOME%\bin`
to PATH. No global PATH change is needed. Normal CMake configuration never downloads
Rust or the engine. `OPENDOC_SOURCE` and `OPENDOC_LIBRARY` override explicit paths.

The static executable links `opendoc_ffi.lib`, **not** `opendoc_ffi.dll.lib`.
It must run without the engine DLL beside it or on PATH. OS/C runtime DLLs remain
normal dependencies. Native link libraries are specified in the probe CMake file.

Additional independently tested subsets:

```bat
rem From the pinned Core checkout:
cargo build --locked --release -p s1engine-c -j 4
rem From the pinned WordCraft checkout:
cargo test --locked --release -p wordcraft-doc --lib -j 2
cargo test --locked --release -p wordcraft-layout --lib -j 2
```

WordCraft font/language-data build inputs are separate from Cargo.lock; lack of
those data can disable features or cause tests to skip/fail. Record that fact
instead of describing an incomplete-data build as full typography validation.

For the layout qualification clone `storytold/craft-i18n`, check out
`e56d26244bbac099bfd42e23fb12f78a4be418a7` (the audited WordCraft
`craft-i18n.rev`), and include `language-data`. Before Cargo set `CRAFT_I18N_DIR`
to its absolute path and `CRAFT_I18N_REQUIRED=1`. No source patch is needed.
The first no-data run failed three hyphenation-dependent tests; see results.

The two normally ignored layout performance checks were also run with the same
data environment and `cargo test --locked --release -p wordcraft-layout --lib -j 2
-- --ignored --nocapture` (one command line). Both passed.

## What the probes check

`main.cpp`: ABI version, owner/deleter lifetime, synthetic create and replaceAll,
semantic DOCX export, reopen and text equality, PNG and PDF export. Reports/files
are written to `build/poc/output`; a failed assertion exits nonzero.

`inspect_abi.py`: insert/inverse/redo, rollback after a later command fails,
comment and insertion-revision DOCX reopen, exact unchanged-source save. It also
measures three insert-plus-pageCount operations at 10/100/1000 paragraphs. The
public SDK relayouts globally; this does not benchmark its lower incremental path.
Raw samples and medians are written to `abi-output/abi-results.json`.

For the extended approximately 300-page run append `--sizes 10 100 1000 3000`.
Windows memory counters describe the whole Python process, including the engine.

Observe actual results in [results.md](results.md). No result implies the book
fixture, all review types, arbitrary DOCX preservation, multiview anchor rebasing,
Scheme or all-platform rendering has passed. Those are separate roadmap gates.
