# Canonical-source formatting-mark geometry

Private, header-only geometry used by paged_view.cpp. FormattingMark owns a kind,
projected point coordinates, nominal em size/angle and clipped damage bounds; it
retains no source pointers, fonts, widgets or authored state. Vector equality
compares actual marker paint inputs rather than paragraph IDs/byte offsets.

formatting_marks reads one immutable LineBox with its matching DocumentState.
Clusters locate ordinary/nonbreaking spaces and tabs. A consumed LF gets a return
arrow; paragraph EOF gets a pilcrow, or a cell-end glyph for the last paragraph
in a cell story. Empty paragraphs and repeated header occurrences remain visible.
Collapsed trailing spaces receive spaced gutter dots; their actual carets and
printed advances stay unchanged. Logical end/start carets choose RTL gutter side.
Quarter-turn line_point/line_rectangle and physical line/cell clips are reused.

The caller paints text glyphs/arrow/dot vectors and chooses theme/selection ink.
No font shaping, wrapping, document mutation, serialization or export occurs here.
The helper requires canonical line/source identity on the GUI thread; malformed
inputs follow engine lookup errors. Missing optional display preferences do not
affect it. Native installed-view tests qualify screen pixels, clipping/rotation
examples and whitespace damage. Hidden-text revealing, authored mark formatting,
section/page-break banners and full bidi/control-character parity remain open.
