# Native page editing, transforms and raster cache

Data creates Canvas and two scrollbars as FLTK-owned children, and owns a shared
session, TextEditor, renderer and LRU tile cache. The destructor removes its GUI
timeout before Data and child lifetime ends. resize positions children explicitly.
LayoutSession performs background full layout; all widget/input/paint operations
stay on the owner thread.

refresh polls the latest current result and clears stale tile content when a new
result arrives. TextEditor normalizes transformed grapheme endpoints only when
needed, preserving the tracked identity for exact undo. Pending work retains old
scroll extents but exposes no current geometry/hits; it may display a pending
message. caret_hint disambiguates clicked bidi/wrap stops while valid. The timer
handles current caret reveal and independent blinking.

The shared forward/inverse transform uses zoom*96/1440 twips-to-logical-pixels,
fixed page gaps and borders. Paper origins round within half a logical pixel.
Only visible pages and 256-logical-pixel tiles are sampled at monitor density.
An LRU caps owned RGB data at 16 MiB, excluding temporary/native/font resources.
Cairo uses the retained exact glyph/font geometry; selection/caret overlays do not
enter the canonical bitmap/PDF document output. Raster sampling is still on GUI.

Canvas routes FLTK compose before shortcuts to preserve AltGr text and passes UTF-8
replacement byte counts to TextEditor. Focus/navigation reset composition and IME
spot; drawing supplies fl_set_spot. Plain clipboard delivery, hard/soft breaks,
grapheme deletion, basic movement and history use canonical commands. Mouse drag
uses current hits; page gaps retain its last valid endpoint. Read-only blocks
mutation. UI exceptions become observable diagnostics rather than escaping callbacks.

Up/Down retain a preferred physical x; logical horizontal motion remains available
during pending layout. Vertical/line navigation currently has no effect while
current geometry is unavailable; deferred navigation is still open. Real OS IME
candidate/cancellation, external clipboard, full visual-bidi/word movement and
other platforms remain unqualified. Native/headless Typelior scenarios test the
implemented paths and screen/PDF geometry independently.
