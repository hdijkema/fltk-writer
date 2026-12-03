# Legacy engine header forwarding

Source-compatible forwarder to turjan/layout_session.h from the independent
turjan-docengine package. The fltk_writer namespace imports the canonical turjan
API for existing consumers. No model, storage, layout or history is duplicated.
New headless consumers use the turjan header/namespace directly.

Licensing: the owner-approved project grant is now LGPL-2.0-only WITH FLTK-exception.
Only the attribution header changes; behavior and API contracts remain unchanged.
See docs/LICENSING.md for third-party boundaries.
