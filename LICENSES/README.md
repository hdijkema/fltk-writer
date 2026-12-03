# License inventory for the component foundation

Original maintained writer code is now licensed under
**LGPL-2.0-only WITH FLTK-exception**, as approved by the project owner on
2026-12-03. The root LICENSE contains the full grant and FLTK terms; source
headers agree. See [licensing scope](../docs/LICENSING.md).

The GPLv3/LGPLv3 texts retained in this folder remain relevant to the independent
Turjan engine/dependencies; they no longer describe the writer's own source grant.
This change does not relicense that engine, external libraries, fonts or data.

utf8proc v2.12.0 is an independently built dependency. Its complete upstream
LICENSE.md is copied unmodified to utf8proc.txt, including original copyrights and
Unicode data terms. No utf8proc source was modified or vendored into writer source.
The linked FLTK SDK has its own license/exception and dependency notices; a full
application distribution must include the notices for the exact SDK it ships.

Earlier OpenDoc/WordCraft research checkouts remain separate under ignored build/.
Their source/binaries are not included in the core or view targets. The LGPL
component does not change those projects' licenses or grant rights to Word code.
Static-library shipping still requires the applicable LGPL source/relinking terms.

The optional shaping target uses independently built HarfBuzz 15.2.0. Its complete
upstream Old MIT notice is retained in harfbuzz.txt. It is not linked by ordinary
core/view-only targets. Font files are caller supplied and not bundled here.

Optional layout additionally uses FriBidi 1.0.18 (LGPL-2.1-or-later) and libunibreak
8.0.1 (zlib/libpng-style plus Unicode data terms). Main notices are retained in
layout/. Archive the selected source/data and full applicable notices for release;
normal core/view/shaping-only targets do not link these additional libraries.

The optional renderer/paged view promotes the qualified Cairo/FreeType bridge.
Unmodified Cairo license choices, FreeType FTL, pixman and zlib notices are retained
in rendering/. Selected upstream versions are Cairo 1.18.6, FreeType 2.15.0,
pixman 0.44.2 and zlib 1.3.1. This software uses FreeType, copyright its respective
authors, under the FreeType License. Preserve applicable notices, source/relinking
materials and the recorded Windows Cairo build repair when preparing releases.
Typelior separately bundles its preview fonts under SIL-OFL-1.1; the generic writer
component continues to accept caller-owned font plans without bundling fonts.
