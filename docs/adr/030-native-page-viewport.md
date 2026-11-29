# ADR-030: Reuse Cairo for native pages over shared background layout

Status: Accepted for the initial step 3.2 body-text viewport, 2026-11-28.

## Make or Reuse Open Source analysis

The component already qualifies HarfBuzz/FreeType/Cairo in ADR-021/022/026 and has
canonical layout geometry. FLTK's ordinary text drawing does not accept that exact
glyph/font/cluster contract. Building a second rasterizer or reflowing strings in
the widget would duplicate mature work and introduce screen/PDF disagreement.

Reuse the independently built Cairo 1.18.6 and FreeType 2.15.0 stack. Promote the
tested glyph bridge into the optional renderer target instead of retaining two
copies. Cairo handles positioned glyph rasterization, PDF subset embedding and
Unicode associations. The wrapper owns fonts with Cairo user data, uses bounded
image regions and exposes no Cairo types in the public engine API. It needs no
cloud, commercial feature, browser runtime or upstream fork. The already recorded
small Windows SDK repair remains an explicit external build patch (ADR-026).

Reuse FLTK groups/scrollbars/images/event dispatch for native interaction. Develop
the compact page transform/tile cache/hit bridge because these depend on our
existing geometry model; no general widget framework is introduced. The reusable
widget belongs to fltk-writer, independently of Typelior application commands.

Use one concrete shared LayoutSession, a joinable C++20 worker and immutable
snapshots. Avoid an unbounded job queue, detached lifetime or worker GUI calls.
Cancellation/revision guards qualify correctness; incremental caching remains
phase 5 work. Each view owns its own transient navigation and bounded RGB cache.

## Dependencies, licenses and maintenance

Targets remain separate: core -> shaping -> layout -> renderer -> paged-view;
diagnostic view stays separate. The renderer privately links the selected static
Cairo/pixman/zlib/FreeType SDK; paged-view adds FLTK. Installed core requests never
discover these optional dependencies. Their source pins/build proof remain in
Typelior; this repository now retains the full upstream rendering notices.
Cairo is used under its LGPL option; FreeType under FTL with attribution; pixman
and zlib retain their notices. No font is bundled into the generic component.

Typelior separately reuses unmodified Liberation Serif 2.1.5 faces under SIL-OFL-1.1
for deterministic preview resources. Their hashes/license/authors are checked in;
embedding happens locally during CMake configuration, without a system-font or
network dependency. Preview resource policy does not enter the engine.

## Consequences and qualification

Actual native screen geometry can be compared to an independently rasterized PDF
from the same LayoutResult. The installed viewport suite exercises two windows,
stale jobs, cancellation/error recovery, selection transforms, zoom/hits and cache
bounds. The existing four-page text/font/bitmap/PDF proof now uses this renderer.
Windows is qualified; no Linux/macOS, universal-script, clean-machine distribution,
Word parity or 300-page latency result follows from these tests. Visible raster
painting still runs on the GUI thread. Full text input/recovery is step 4.1.
