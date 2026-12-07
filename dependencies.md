# Make or Reuse Open Source analysis

Current adopted component dependencies: C++20/platform threads + utf8proc 2.12.0
for the core, and FLTK 1.4.5 for the optional diagnostic view. The core does not
link Rust or FLTK. See ADR-019 and DEVELOPMENT.md. Other engine candidates below
are research/reference or possible adapter choices, not the selected core.

Research status: the four engine repositories were inspected in source; OpenDoc
and Core native builds and the WordCraft model tests are exercised by the research
workflow. Other libraries below have an initial upstream documentation/license
assessment, not a completed local portability/performance audit. No commercial SDK,
paid extension, account or required cloud service is an admissible fallback.

Evaluate function, architecture, code size, transitive dependencies, performance,
memory, portability, buildability, license and independent maintenance separately.
Repository size is not installed size. A stable low-activity library can be better
than a fast-changing framework. Pin versions only when selected; archive source,
build instructions, data/fonts, licenses and tests for a future offline build.

| Facility/candidate | Suitability and integration | License and source | Footprint/maintenance decision |
| --- | --- | --- | --- |
| FLTK + fltk-css | Required native C++ controls; engine stays independent | Existing component repositories and their licenses | Reuse; preserve CSS behavior; no second GUI framework |
| OpenDoc | Full model/IO/review plus existing static C ABI; editor/font API gaps | Apache-2.0; [source audit](docs/research/engine-audit.md) | Completed integration experiment; reference/possible bounded adapter, not current core |
| WordCraft/craft-libs | Separate model/layout/commands; needs C ABI and dependent-repo archive | MIT OR Apache-2.0; same audit | Keep shortlisted; partial reuse is feasible but model conversions have costs |
| Core | Smaller engine, native C API lacks edit/selection | Apache-2.0 | Built; less immediate editor fit than OpenDoc |
| HarfBuzz | Native shaping/OpenType, compact C API; not a line/page layout engine | [Old MIT license](https://github.com/harfbuzz/harfbuzz/blob/main/COPYING), [project](https://github.com/harfbuzz/harfbuzz) | Selected 15.2.0 for the next native adapter; ADR-021, passing independent static probe |
| FreeType | Font parsing/metrics/rasterization, broad platform use | [FTL or GPLv2](https://freetype.org/license.html) | Selected 2.15.0 under FTL for next adapter; ADR-022, passing independent static probe |
| Cairo | Native vectors and PDF surface; requires font/shaping integration | [Project](https://cairographics.org/), LGPL/MPL alternatives, exact selected release terms must be checked | Selected 1.18.6 for next adapter; ADR-026, passing image/PDF proof and independent verification |
| ICU | Broad Unicode, bidi/breaking and locale data; considerable data scope | [Unicode license/source](https://github.com/unicode-org/icu) | Use engine's ICU subset where present; do not add whole ICU automatically |
| utf8proc | Small C Unicode library; actual core uses iterate for UTF-8 validation | [MIT plus Unicode data terms](https://github.com/JuliaStrings/utf8proc/blob/master/LICENSE.md) | Adopted v2.12.0, 79cdd5ab40c79afa559f689ffc13b76812dee1ac; built static, notices in LICENSES; not a bidi/shaping/line-breaking replacement |
| libunibreak/FriBidi | Targeted line breaking/bidi alternatives | [libunibreak](https://github.com/adah1972/libunibreak), [FriBidi](https://github.com/fribidi/fribidi); exact release/terms pending | Candidates for missing functions, not an excuse to handwrite Unicode algorithms |
| Hunspell | Offline spelling, .aff/.dic ecosystem, C/C++ | [Source/license](https://github.com/hunspell/hunspell) (GPL/LGPL/MPL options; dictionaries separately licensed) | Reuse if chosen engine proofing is insufficient; data size may dominate code |
| libhyphen | Offline pattern hyphenation; can supply Dutch data independently | [Source/license](https://github.com/hunspell/hyphen/blob/master/COPYING) (LGPL/MPL alternatives) | Candidate for book typography; pin and test Dutch pattern licensing/correctness separately |
| pugixml | Small standalone C++ XML DOM, simple build/API | [MIT](https://github.com/zeux/pugixml/blob/master/LICENSE.md) | Preferred C++ XML candidate for real adapter needs; no custom parser |
| libzip | ZIP editing, mature C API, feature-rich container work | [BSD-3-Clause](https://libzip.org/license/) | Strong package-preservation candidate if outside engine; optional codecs/crypto affect dependencies |
| miniz | Compact C compression/ZIP facilities | [MIT license](https://raw.githubusercontent.com/richgel999/miniz/master/LICENSE); verify the chosen release too | Smaller alternative for narrow ZIP needs; verify ZIP64/limits/preservation before choosing over libzip |
| s7/Chibi/CHICKEN/Gambit | Embedded macro runtime alternatives | [Detailed assessment](scripting.md) | Prefer an embedding experiment, no new language implementation |

Rust engines already use shaping, XML, ZIP and PDF libraries. Do not add C++ versions
of every listed facility just because the host uses C++. That duplicates binaries,
font policy and behavior. Select at the owning boundary and record the choice in
[component ADRs](docs/adr/components.md).

## Other engines and typography references

| Candidate | Reuse implication |
| --- | --- |
| AbiWord | Real C++ piece table/layout, but app/view/graphics coupling and GPL core; source audit includes extraction evidence |
| LibreOffice/LibreOfficeKit | Mature model/import/layout reference; large toolkit/runtime and native Windows embedding must be proven. Installed whole suite measured earlier at 770.6 MiB, not a minimal runtime estimate. [Official API](https://docs.libreoffice.org/libreofficekit.html) |
| ONLYOFFICE | Existing office behavior, but web/server editor architecture conflicts with the required native FLTK frontend; no commercial edition or paid SDK route. [Source](https://github.com/ONLYOFFICE/DocumentServer) |
| Calligra | Useful office model/layout reference; Qt dependency conflicts with required runtime. [Source](https://invent.kde.org/office/calligra) |
| TeX/LuaTeX | Paragraph optimization and book typography reference; compiling output is different from an interactive Word-like object/editor engine. [Source](https://gitlab.lisn.upsaclay.fr/texlive/luatex) |
| Typst | Modern layout/typesetting reference; markup/typesetting semantics differ from DOCX interactive editing. [Source](https://github.com/typst/typst) |
| Scribus | Desktop-publishing typography/object-flow reference; Qt and page-centric workflows do not directly meet component constraints. [Source](https://github.com/scribusproject/scribus) |
| Microsoft Word / SoftMaker | Behavioral references only; proprietary implementations cannot be bundled or reused under this requirement |

These are architectural screening conclusions, not claims of completed source
audits or benchmarks for every project. The selected engine audit is deliberately
deeper than this initial screening. No project is rejected merely for commit age.

Follow-up: selected ONLYOFFICE/Euro-Office source files, native bridge and build
definitions were inspected. See [the detailed screening](docs/research/onlyoffice-eurooffice.md).
A native JS-runtime host is distinct from embedding the default Qt/CEF product;
the native C++ core alone is not the complete interactive document engine.

## Sustainable delivery

Keep engine revisions, Cargo.lock, CMake/compiler settings and source archives.
Inventory linked runtime dependencies separately from build tools and test data.
Measure stripped/optimized executable, compressed distributable, fonts, dictionaries,
cold startup and peak working set on a clean machine. A Rust static archive's size
does not predict executable size because archive members can be discarded.
Static linking Rust avoids shipping a Rust runtime; it does not remove OS/C runtime
dependencies or license/relinking obligations for an LGPL wrapper.

Captured `cargo tree --locked --edges normal --prefix none --format '{p} | {l}'`
outputs: [OpenDoc FFI](docs/research/opendoc-dependencies.txt),
[WordCraft layout](docs/research/wordcraft-dependencies.txt),
[Core C API](docs/research/core-dependencies.txt). These are different entry-point
scopes, not an equal-feature footprint comparison. They include declared licenses,
not a verified asset/license bill of materials, and proc-macro crates are build tools.

Final licensing must cover every transitive crate and embedded asset, not just the
root Cargo license. See [ADR-002](docs/adr/002-licensing.md). No public distribution
is approved by this research alone.

The current proof used the existing Windows/MSVC toolchain. An all-open-source
compiler/toolchain build (GCC/Clang and the appropriate Windows GNU target, plus
Linux/macOS builds) is still a release gate; using MSVC for this experiment does
not establish that requirement. No proprietary document SDK was introduced.

## Native shaping/font selection, 2026-11-28

[ADR-021](docs/adr/021-harfbuzz-shaping.md) selects HarfBuzz 15.2.0 and
[ADR-022](docs/adr/022-freetype-fonts.md) selects FreeType 2.15.0 for the next native
adapter. Both have pinned source inspection, static installed builds and a passing
headless public-package probe in [Typelior](../typelior/poc/typography/README.md).
They are not yet ordinary core/widget/application dependencies. Existing targets
and their installed consumers remain unchanged. No upstream source was modified.

The font hash, exact source files and artifact sizes are recorded there. The HB
CMake package required an explicit install include directory and lacks version
config metadata; runtime pin checks replace the versioned package request. The
primary Meson path and open-toolchain/multi-platform builds remain unqualified.
Rendering/PDF selection now has a passing positioned-glyph proof: [ADR-026](docs/adr/026-cairo-positioned-pdf.md)
selects Cairo 1.18.6 for the next adapter, with static pixman/zlib and retained
LGPL/MIT/zlib notices. It is not linked into ordinary production targets yet.
[ADR-025](docs/adr/025-unicode-data-profile.md) aligns core/shaper Unicode data on
18.0.0 through utf8proc 2.12.0; upstream conformance tests pass 9/9.
See [the consolidated evidence](../typelior/docs/ROADMAP.md#stage2-phase-2-results-and-phase-3-entry-gate) for scope.

## Phase 3.1 adoption update

The optional fltk-writer::shaping target now integrates HarfBuzz 15.2.0, without
changing core/view dependencies. It copies immutable font input and exposes
renderer-neutral directed-run geometry; the installed consumer passes 1/1.
FreeType/Cairo are still future drawing adapters. Core topology needs no new
external library. [Boundary candidate screening](docs/research/text-boundary-candidates.md)
records the initial FriBidi/libunibreak source observations. Subsequent standalone
builds/conformance now support [ADR-028](docs/adr/028-paragraph-bidi.md) and
[ADR-029](docs/adr/029-unicode-line-breaking.md): both are adopted only by optional
fltk-writer::layout. FriBidi data are Unicode 18; the explicitly named initial
line-break profile uses Unicode 17. Core/view/shaping-only consumers are unchanged.
