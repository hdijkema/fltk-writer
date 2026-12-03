# Component example

The executable is a consumer of the reusable libraries, not the product architecture.
It constructs one shared Document and two diagnostic views; the FLTK window owns
its child widgets. Example state is declared before the window, so callback context
and its document remain alive until all widgets disconnect during destruction.

Host buttons add a paragraph, insert at the selected left paragraph's start, undo
or redo. Text is UTF-8 validated by the core, and command exceptions are shown at
the UI boundary. The right selection and both scroll positions are independent.
Synthetic seed content is created as one transaction, then its history is cleared.

--smoke exercises two commands/undo/redo and closes after an FLTK timeout. The title
and heading explicitly identify a foundation/diagnostic view. No page editor,
storage, DOCX, clinical integration, Scheme or AI service is implied. An eventual
full word-processing demo will use the document layout/interaction engine instead
of this diagnostic row drawing.

Licensing: the owner-approved project grant is now LGPL-2.0-only WITH FLTK-exception.
Only the attribution header changes; behavior and API contracts remain unchanged.
See docs/LICENSING.md for third-party boundaries.
