# ADR-046: Synthesize missing font styles

Date: 2026-12-01. Status: implemented Windows regression correction.
Supersedes ADR-045's strict real-face-only B/I policy, retaining its architecture.

## Problem and Make or Reuse Open Source

Selecting Century with bold active failed because that family has no separate real
bold face on the reported installation. A word processor must permit the requested
effect using a defined fallback while continuing to prefer real designs. Refusing
all missing styles was too restrictive; merely painting thicker/slanted screen
glyphs would leave metrics, bounds, previews and PDF inconsistent.

Reuse HarfBuzz synthetic metrics, FreeType/Cairo emboldening and Cairo font matrices.
Do not fork a font library, generate new font binaries ourselves or add another
framework. These libraries are already linked with recorded compatible notices.
The compact engine extension keeps FontFace's public object layout and previous
constructors, adds immutable resource flags and requires SDK 0.3.2 in consumers.
No commercial component, service, normal-build download or license change is added.

## Selection, ownership and output

FontCatalog ranks physical faces by B/I mismatch before weight/stretch distance.
True matching variants win. A family containing only an intrinsically bold/italic
design can still use that nearest actual design. DirectWrite simulation objects
are skipped: requested effects absent in the chosen physical face become portable
FontSynthesis flags, retained with copied bytes/index/axes. Original family/B/I
remain the only authored fields. Old checkpoints already contain the needed intent.

HarfBuzz uses FreeType's pinned 0x0AAA/65536 em embolden strength, with advance
adjustment, and 0x0366A/65536 oblique slant. Cairo FT synthesis supplies bold ink.
An explicit font matrix supplies italic in both paint and ink_bounds. FontFace
copies cross worker boundaries immutably; existing resource generations/history/
multi-view ownership are unchanged. Cache identities cannot mix synthetic and
unsynthesized instances because each owning face has its own byte allocation.

The initial FT-oblique-flag experiment showed a reversed slant in generated PDF
subsets during visual QA. A whole-white-page mean tolerance initially passed it.
Explicit Cairo font-matrix shear fixes that discrepancy and avoids a dependency
fork. Independent tests now inspect the italic PDF matrix and use <1/255 mean
error for fallback fixtures. PDF text remains selectable Unicode with embedded
font subsets, rather than outlines substituted for text. Generated synthetic
subsets may have CairoFont names; authored family names remain unchanged.

## Qualification and limits

Windows/MSVC Release: source/installed app suites pass 17/17 each, layout/PDF 9/9,
native editing/repaint 4/4 and engine core/full plus installed core consumer 1/1
each. No new C++ compiler warnings; old relocated-build MSB8028 warnings remain.

Typelior always tests four effects over pinned regular outlines, checks positive
synthetic-bold advance growth and separately checks that four real Arial variants
remain unsynthesized. When Century is installed, its real catalog/loading/output
and actual Home family/B/I callbacks are also exercised. Missing Century is explicitly
reported, not treated as actual Century coverage. Tests use synthetic documents
and explicit output, never Word, user recovery, patient files or OS clipboard.

Independent pypdf checks Unicode, embedded subsets, 12/14/16/18 pt perpendicular em
heights and the synthetic italic matrix. Poppler-vs-production RGB errors are
0.635/255 for pinned fallback and 0.679/255 for Century. Actual PDF and native Century
captures are visually reviewed. Real Arial/variable Bahnschrift proofs remain.

These are defined fallback policies, not exact Word-version-specific bold strength,
typography, kerning or pagination compatibility. Broader script/color-font/platform
and performance qualification remain open. No authored schema, SQLite layout or
payload version changes. Underline/color/other font effects remain separate work.

## Primary implementation references

- [HarfBuzz synthetic bold/slant contracts](https://harfbuzz.github.io/harfbuzz-hb-font.html#hb-font-set-synthetic-bold)
- [Cairo FreeType font synthesis](https://www.cairographics.org/manual/cairo-FreeType-Fonts.html)
- Installed source: FreeType 2.15.0 src/base/ftsynth.c (strength and 12-degree shear),
  Cairo 1.18.6 src/cairo-ft-font.c and cairo-truetype-subset.c (synthetic outlines and
  subset selection). Reuse is based on actual source/probes, not just API names.

See [host behavior](../../../typelior/docs/FONTS.md),
[engine API](../../../../turjan-docengine/API.md#missing-face-synthesis-sdk-032) and
[independent proof](../../../typelior/tests/fonts/verify.py.design.md).
