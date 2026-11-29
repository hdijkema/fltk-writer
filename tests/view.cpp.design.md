# Native view contracts

Requires a display and runs only with FLTK_WRITER_NATIVE_TESTS. A real FLTK window
owns two widgets sharing a synthetic document. The test selects different paragraph
IDs, edits/undoes, then deletes one widget and redoes to catch stale subscriptions.
FLTK destroys the surviving child; shared Document ownership remains unambiguous.

An optional first CLI argument names a PNG capture before one view is deleted.
The test uses fl_capture_window and fl_write_png and checks return values. This
dependency belongs to the test only. The capture checks visible diagnostic rows,
not a paginated editor or high-quality typography. Caret/IME/clipboard behavior is
not implemented and cannot be inferred from this test.
