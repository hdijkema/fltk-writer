# view.cpp — diagnostic rendering

Construction validates/binds the Document, selects its first paragraph and installs
a scoped notification. changed swaps the shared state, checks selection identity,
clamps scrolling and calls redraw. It allocates no new model or format representation.

draw clips to the inner box and paints only visible fixed-height rows. Paragraph
LFs appear as spaces in this deliberately lossy display projection; the model is
unchanged. Long rows clip horizontally. FLTK's native font drawing is used solely
for this model inspector. It is **not** the document shaping/pagination engine and
cannot establish cross-platform document layout. That engine will use dedicated
font/shaping libraries and its own geometry.

handle supports focus, mouse row selection, wheel scrolling and up/down paragraph
navigation. It performs no document commands or clipboard/text editing. Both views
receive shared edits immediately while retaining local selection. GUI contracts
cover two views, undo/redo and deleting one recipient before the next edit; optional
PNG capture verifies the actual widget drawing with a display.

Licensing: the owner-approved project grant is now LGPL-2.0-only WITH FLTK-exception.
Only the attribution header changes; behavior and API contracts remain unchanged.
See docs/LICENSING.md for third-party boundaries.
