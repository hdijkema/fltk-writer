# ADR-028: reuse FriBidi for paragraph levels and line order

Status: accepted for the optional basic layout component, 2026-11-28.

## Make or Reuse Open Source analysis

Reuse FriBidi's standalone C implementation instead of writing Unicode bidi rules,
using first-character heuristics, or importing an entire text/GUI framework. Its
paragraph-level and per-line APIs let HarfBuzz remain the single glyph shaper.
The [source screening](../research/text-boundary-candidates.md) records inspected
entrypoints and the difference from the high-level legacy Arabic-shaping path.

Pin 1.0.18, commit `15393e4937aa95bcf865d92143735746aeb654fa`, with bundled Unicode
18 data. Build static from upstream Meson without docs/CLI/tests; then compile the
unmodified upstream BidiTest and BidiCharacterTest against that installed library
in Typelior. Both Unicode 18 conformance fixtures pass. The library is unchanged.
FindFriBidi.cmake only bridges the absent CMake package; source notices and the
LGPL-2.1-or-later text are retained in LICENSES/layout.

## Integration and limits

layout.cpp uses bracket-aware paragraph embedding levels and a fresh per-line
level/map copy after selecting each line. It does not call the legacy shaping
routine or independently reverse shaped glyphs. Scalar, original UTF-8 byte,
grapheme and visual-run coordinates stay distinct. Mutable buffers belong to the
layout invocation, permitting immutable snapshot/font input on a worker.

Typelior exercises mixed Latin/Hebrew/numbers with real font fallback and visual
run ordering. Passing the library conformance suite does not qualify every font,
complex-script itemizer, PDF extraction or platform integration. The first profile
explicitly rejects RTL tabs. Rich shaping and interaction fixtures must extend
qualification before broader compatibility claims. Core/view targets do not link
FriBidi unless the optional layout component is requested.
