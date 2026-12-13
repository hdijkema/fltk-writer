# Paragraph formatting policy implementation

Extracted from Typelior src/formatting.cpp on 2026-12-13 without changing command
behavior. The owner-approved writer source grant applies to this original project
code; the separately linked engine retains its own license.

append_body traverses authored story/table blocks. paragraph_targets validates
scalar-aligned endpoints and same-story topology before resolving half-open target
ranges. common collects each property independently; paragraph_format_for reports
resolved paragraph state without inventing a default for mixed values.

apply_format_to captures one source snapshot, constructs styles with only present
patch fields, sets the overridden property-group origins and submits one canonical
Document edit. An invalid later target cannot publish partial earlier changes.
apply_preset_to registers/reuses editable definitions through ensure_preset in the
same edit; change_indent_to uses widened arithmetic and preserves existing signed
outdents/out-of-range values. parse_points/point_text handle invariant UI decimals.

No duplicate document/history, selection owner, font catalog or Application exists
here. Read-only guards, selected-character commands and GUI callbacks remain at the
editor boundary. Existing host formatting/styles/line-spacing/pagination contracts
exercise preserved behavior; tests/formatting-consumer additionally verifies the
public target without application or FLTK discovery. This extraction does not yet
move property dialogs or construct the reusable ribbon.
