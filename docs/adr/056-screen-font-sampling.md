# ADR-056: Crisp physical-DPI screen text

Date: 2026-12-02. Status: implemented; qualification in Typelior QUALITY.

The user reported softer Times New Roman 12pt at 100 percent than Word. Source
inspection found FT_LOAD_NO_HINTING, CAIRO_HINT_STYLE_NONE and dark blue-gray
automatic ink. Make or Reuse Open Source: use existing FreeType/Cairo hinting and
LCD facilities, rather than a separate native text renderer that could reshape or
position glyphs differently from canonical output. No new dependency or font copy.

PageRenderer 0.5.1 keeps hint metrics off and canonical HarfBuzz advances unchanged.
Raster surfaces are opaque RGB24; light outline hinting and explicit hinted-gray/RGB/BGR
screen sampling affect only their coverage. Default portable grayscale keeps unhinted
design outlines, retaining independent image/PDF comparison without loosening its tolerance. Automatic ink is black on white paper; explicit
authored colors remain unchanged. PDF/recording bounds stay unhinted. Renderer
default is grayscale and invalid mode changes reject without altering state.

fltk-writer chooses LCD order from Windows ClearType settings for opaque screen
tiles, preserving physical DPI and invalidating tiles when the preference changes.
Export and private previews stay portable unhinted grayscale. The renderer is thread-local;
OS discovery remains in the native adapter. Complete CharacterStyle comparison
also fixes missed repaint of newer paint-only effects/underline color.

Synthetic pinned-font and installed Times artifacts at four DPI scales, native
partial/full repaint and independent PDF checks qualify this change. LCD assumes
an appropriate opaque pixel-aligned display; this is not DirectWrite equivalence,
Word pixel parity, calibrated gamma, per-monitor subpixel geometry, rotated-panel
qualification or a new font/layout algorithm. Non-Windows remains unqualified.
