# ADR-031: Native editing over canonical transactions

Status: Accepted for the initial step 4.1 body editing profile, 2026-11-29.

## Make or Reuse Open Source analysis

Reuse existing writer transactions, UTF-8/grapheme maps, live ranges and layout
geometry. Reuse FLTK key/composition, clipboard, focus and IME-position facilities.
Source inspection covered Fl_compose.cxx, Fl_Input.cxx and the WinAPI driver,
including AltGr handling, byte replacement counts and in-process clipboard 0.
No new input framework or platform-specific replacement for FLTK is introduced.

A small headless TextEditor supplies the missing host-independent commands. It
calls existing erase/join/split/insert primitives and rejects intervening tables.
Using Fl_Text_Editor as another canonical buffer would duplicate rich topology,
history and anchor authority, so it is not used as the document model.

Add transient Document undo tokens so typing can undo together while each keystroke
still publishes an immutable revision to other windows and recovery. A Document
checkpoint/import boundary separately validates a host's full recovered state and
allocator frontier; no database/file schema enters the generic component.

## Consequences

Native and headless editing use the same command/history authority. Views have
independent tracked carets/selections; other windows and background readers see
committed state. Clipboard format is currently plain UTF-8 text. UI themes reuse
fltk-css; copied translated labels accept a host callback that can wrap gettext.

Windows native event tests and headless workflow tests qualify the implemented
profile. Actual OS candidate UI/dead-key delivery, CJK fallback coverage, full
marked-text cancellation, external system clipboard, visual bidi/word navigation
and queued vertical motion during pending layout remain open. Do not mark step
4.1 fully qualified from synthetic event payloads alone. See EDITING.md.
