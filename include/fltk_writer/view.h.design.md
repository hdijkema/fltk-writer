# view.h — initial FLTK component

Fl_Writer_View is an experimental **read-only diagnostic paragraph viewport**.
It is not the future rich-text/page editor. Its concrete job is to demonstrate
binding multiple FLTK widgets to one canonical C++ Document with independent
paragraph selection and scrolling.

The parent owns the widget; it shares its Document and immutable Snapshot. Its
Connection is declared last so it disconnects before other fields are destroyed.
All widget/document commands use the FLTK owner thread. document() supplies shared
host access. select_paragraph accepts an existing stable ID, scrolls it into view
and leaves document/history unchanged; bad IDs throw unchanged. User navigation
calls the normal FLTK callback; programmatic selection does not.

The observer swaps snapshots and schedules redraw without mutating content.
Selection keeps its paragraph ID if present. If that ID disappears through join or
undo, it selects the first remaining paragraph; this is a defined diagnostic-view
fallback, not logical text-anchor rebasing. Full caret/range transforms are future
engine work. FLTK font/color properties control the view's diagnostic appearance.

Licensing: the owner-approved project grant is now LGPL-2.0-only WITH FLTK-exception.
Only the attribution header changes; behavior and API contracts remain unchanged.
See docs/LICENSING.md for third-party boundaries.
