# Next 3.1 boundary candidates: source screening, not adoption

Initial screening on 2026-11-28. The screening alone did not adopt dependencies.
Subsequent source builds/conformance and integration now qualify the basic profile:
see [ADR-028](../adr/028-paragraph-bidi.md), [ADR-029](../adr/029-unicode-line-breaking.md)
and [LAYOUT.md](../LAYOUT.md). The original boundary observations follow below.
Make or Reuse Open Source applies: Unicode bidi/line-breaking algorithms should
come from an existing library, not ad hoc whitespace or direction heuristics.

## FriBidi 1.0.18

Pinned source: `15393e4937aa95bcf865d92143735746aeb654fa`, tag v1.0.18,
[upstream](https://github.com/fribidi/fribidi). Inspected meson.build, lib/meson.build,
gen.tab/meson.build, lib/fribidi-bidi.h, lib/fribidi-bidi.c, lib/fribidi.c and the
bundled gen.tab/unidata/ReadMe.txt (Unicode 18). LGPL-2.1-or-later C library, no GUI.

The lower-level API resolves bracket-aware paragraph levels, then reorders each
chosen line with L1 trailing-space resets and L2/L3. Logical/visual maps remain
separate from UTF-8 byte coordinates and glyph clusters. The high-level log2vis
path assumes one line and can also perform legacy Arabic shaping when a visual
string is requested. Do not duplicate HarfBuzz shaping by treating that path as
the production paragraph solution. Error returns and worker-owned buffers need
explicit handling. Independent build, conformance and integration remain gates.

## libunibreak 8.0.1

Pinned source: `ff24f284a567a006c183b3507b6c650d6ec68b94`, tag libunibreak_8_0_1,
[upstream](https://github.com/adah1972/libunibreak). Inspected src/linebreak.c/.h,
src/unibreakbase.h, src/Makefile.am, LICENCE and release notes. Small C library
under zlib/libpng-style terms plus Unicode data; no GUI/framework. The release
includes corrections absent from 8.0; do not select 8.0 merely from an older query.

set_linebreaks_utf8 delegates to the shared UAX14 state/lookahead pass with per-code-
unit outputs. Break opportunity flags are associated with the end of UTF-8 code
units; convert them to byte boundaries before combining with grapheme/shaping
constraints. The internal deferred fixups mean pairwise is_line_breakable calls
are not a replacement for full-context paragraph analysis.

Its qualified upstream data/rules are Unicode 17, while current core/shaper data
are Unicode 18. Do not silently label that a Unicode 18 layout profile. Adoption
requires a stated version/profile decision and actual conformance tests, or a
justified upstream extension/data upgrade with corresponding tests. The project
provides autotools and a native MSVC makefile rather than a CMake package; any
standalone CMake integration must be small, reproducible and separately documented.

These original observations identify integration boundaries, not a performance
comparison. The subsequent ADRs above record actual adoption/build/test evidence
and the explicit mixed data-version profile; ordinary core/view targets are unchanged.
