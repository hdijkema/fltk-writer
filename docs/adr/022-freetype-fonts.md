# ADR-022: FreeType for font access and initial glyph rasterization

Status: accepted for the next native font adapter after the pinned Typelior
source/build experiment passed. Production integration is deferred. Supersedes
ADR-005's older whole-engine font preference for the selected native C++ path.

## Make or Reuse Open Source analysis

Reuse FreeType for font access, metrics cross-checks and initial unhinted glyph
rasterization. Avoid a custom font parser/rasterizer. Platform APIs may later help
discover installed fonts, but canonical layout needs explicit resolved bytes and
physical geometry rather than operating-system or FLTK screen-font substitution.
HarfBuzz's newer raster/vector modules are alternatives worth investigating, but
their presence alone does not establish the broader font/editor/export contract.

Pin FreeType 2.15.0, commit `37515cf56ba3349656049edbed89ffc6f6466f2d`. Select the
FreeType License path and retain its credit/notice terms. The local experiment
build disables external zlib, bzip2, PNG, Brotli, HarfBuzz and Apple HVF. This avoids
a dependency cycle; unhinted raster testing does not require FT's auto-hint HB path.
It intentionally does not qualify optional compressed/color/SVG/HVF font formats.
Retain the additional module notices identified by the root LICENSE.TXT before
distribution; font/data licensing is independent. No paid extension/service or
vendor-specific document SDK is required for the selected path.

## Evidence and consequences

The [Typelior probe](../../../typelior/poc/typography/README.md) uses an HB blob's
exact bytes in FT_New_Memory_Face and independently verifies nominal glyph advance.
Source inspection covers ftobjs.c's face/glyph/render entry points, CMake dependency
switches and license choice. Installed public package targets are used; upstream
sources are unmodified. There is no need for a fork or a second font model.

FT_Face sizing/raster state is mutable: use worker-owned contexts, keep bytes alive
until faces are destroyed and never let a pixel-size choice redefine canonical
HB advances. Font-file hashes, face indices, variation coordinates, actual fallback
and embedding permissions belong to resolved layout inputs. See [font boundary](../FONTS.md).

The initial font is explicitly supplied and not redistributed. Full fallback,
color/variable/complex-script fonts, raster quality, hinted display policy,
font-embedding export, portability, performance and release license inventory
remain qualification work. Ordinary core/app builds do not link FT yet.

Windows/MSVC Release evidence: both libraries built/installed from pinned unmodified
sources; the separate installed-package probe passes 1/1 headlessly. It verifies
Liberation Serif 2.1.5 (UPEM 2048), A nominal metrics, AV kerning, combining attachment,
explicit Hebrew RTL clusters, missing glyph detection and 16/32-pixel raster-scale
independence. Results and artifact sizes are recorded in Typelior's results.json.
These limited fixtures are not full complex-script/font/layout qualification.
