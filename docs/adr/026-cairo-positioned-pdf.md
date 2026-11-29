# ADR-026: reuse Cairo for positioned drawing and PDF

Status: selected for the next rendering adapter after an independent technical
proof, 2026-11-28. Refines ADR-006/023. Ordinary production targets do not link
Cairo yet.

## Make or Reuse Open Source analysis

Reuse Cairo's glyph drawing, font subsetting and PDF objects rather than maintain
a new PDF implementation. Its native C API can consume HarfBuzz glyph IDs and
positions directly and draw through the same path to an image or PDF surface.
HarfBuzz's inspected vector output is insufficient evidence for selectable text
and Unicode extraction (ADR-023). A second whole document engine would introduce
another model and layout authority. Smaller PDF libraries remain possible export
alternatives if a demonstrated Cairo requirement fails; no equal-feature size
comparison with those libraries has been performed.

## Source, build and licensing

Select **Cairo 1.18.6**, official archive SHA256
`1c767308174337a74694da0f3ec069c271452163a1ef4540964c50c301f157d4`.
The inspected FT, PDF surface/operators, Windows build and wrap files are recorded
by hash in [Typelior's manifest](../../../typelior/poc/rendering/source-manifest.json).
Static Windows/MSVC builds use FreeType 2.15, pixman 0.44.2 and zlib 1.3.1.
Fontconfig, DWrite, PNG and GLib are disabled. Upstream's Windows configuration
also builds Win32 and script/PS paths; this is not a claim of a PDF-only archive.

A small [local repair](../../../typelior/poc/rendering/cairo-win32-no-dwrite.patch)
fixes compilation with DWrite disabled and the selected Windows target. Preserve
the upstream notices and patch separately; no permanent fork or upstream submission
has occurred. Provision Meson/Ninja/pkgconf explicitly; normal consumer builds
download nothing. Use Cairo's LGPL 2.1 alternative and retain pixman/zlib notices.
Source/relinking delivery and font licenses still need release qualification.

## Actual proof and limits

[The headless probe](../../../typelior/poc/rendering/README.md) passes **2/2**:
one producer and an independent pypdf/Poppler/Pillow verifier. One positioned glyph
list drives both bitmap and PDF; neither backend reshapes or reflows. Two explicit
pages use the engine's twip page dimensions. Embedded font subsets/ToUnicode,
unchanged combining text, Hebrew character association, vector geometry, image
colors and line ink bounds within two pixels at 150 dpi are checked. Outputs were
visually inspected. Cairo-retained font objects own their font bytes and FT state
through user data, avoiding stale borrowed faces in Cairo caches.

This qualifies a bounded adapter path, not automatic pagination, arbitrary complex
script extraction, tagged PDF, a production viewport or Word fidelity. Exact RTL
copy/paste, links, accessibility, long-document memory/latency and other platforms
remain separate gates. No representative performance improvement is claimed.

## Production boundary

Keep glyph/cluster/line/page geometry renderer-neutral and revision-bound. Cairo
types do not belong in DocumentState or public document APIs. Worker-owned mutable
font/raster state retains immutable font inputs. FLTK paints canonical output;
viewport zoom must not change authored metrics or page breaks.
