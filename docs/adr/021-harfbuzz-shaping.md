# ADR-021: HarfBuzz for the native shaping path

Status: accepted; the optional fltk-writer::shaping directed-run adapter is now
implemented and installed-consumer tested. Paragraph layout integration is still
open. Supersedes ADR-004's older
whole-engine preference for the independent C++ path selected by ADR-019.

## Make or Reuse Open Source analysis

Reuse HarfBuzz rather than implement OpenType shaping, port a Rust engine or add a
whole GUI/text framework. It provides a compact C API for directed script runs;
native font functions read cmap/horizontal metrics independently of FreeType's
pixel size. Pango/Qt-style higher layers would introduce additional text/toolkit
policy beyond the needed primitive. Existing Rust shaping remains a valid option
for a separately justified adapter, not a reason to translate its source to C++.

Pin 15.2.0, commit `ed51d202cfd0c29372d3ee056eb0dc715688a410`, with Old MIT notices.
The selected build enables the shaping core, with no GLib/ICU/Graphite/platform
shaper/FreeType/Cairo dependencies. It disables subset/raster/vector/GPU/utilities.
No essential facility in this selected path needs a paid component/service.
The unmodified source can be archived and maintained independently. Production
support cost includes upstream updates, font cases and our small owning adapter,
not reimplementing HarfBuzz internals. No fork is justified by this experiment.

## Evidence and boundaries

The [Typelior experiment](../../../typelior/poc/typography/README.md) records source
hashes, build options, exact font identity and installed-package tests. Source
inspection traced hb_shape_full -> shape-plan execution and hb_ot_font_set_funcs
-> cmap/hmtx functions. These are inspected implementation paths, not README-only
claims. The probe is headless and uses writer::core without requesting FLTK.

HarfBuzz supplies shaping, not paragraph bidi/itemization/fallback, line breaking,
pagination, a document model or editor. UTF-8 clusters need explicit conversion to
logical caret geometry. Complex scripts, variable fonts, additional font fixtures,
large-document performance, Linux/macOS and an open-toolchain build remain gates.
The chosen HB and current utf8proc UCD are aligned on Unicode 18 (ADR-025);
this does not establish a complete latest-script/fallback claim.

Upstream's primary build is Meson; its CMake file warns that CMake support is
community-maintained. Keep the exact working setup and add a Meson qualification
path before release. Do not add implicit downloads to normal application builds.

Windows/MSVC Release evidence: both libraries built/installed from pinned unmodified
sources; the separate installed-package probe passes 1/1 headlessly. It verifies
Liberation Serif 2.1.5 (UPEM 2048), A nominal metrics, AV kerning, combining attachment,
explicit Hebrew RTL clusters, missing glyph detection and 16/32-pixel raster-scale
independence. Results and artifact sizes are recorded in Typelior's results.json.
These limited fixtures are not full complex-script/font/layout qualification.
