# Legacy engine header forwarding

Source-compatible forwarder to turjan/layout_session.h from the independent
turjan-docengine package. The fltk_writer namespace imports the canonical turjan
API for existing consumers. No model, storage, layout or history is duplicated.
New headless consumers use the turjan header/namespace directly.
