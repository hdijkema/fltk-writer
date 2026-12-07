# ADR 096: explicit placement and synthetic navigation events

Date: 2026-12-07. Status: implemented in writer 0.1.16 and Typelior tests.

## Make or Reuse Open Source decision

Correct the existing writer selection method and extend the existing host-only
NativeEvents test helper. No new widget, input framework, external dependency,
engine API, authored property or persistence format is needed.

## Evidence and decision

The intermittent rotated cross-line smoke failure also invalidated its layout.
A controlled stale printable event payload reproduces that source mutation
without timing dependence: FLTK Windows compose inspects the text before key
bindings. The test only changed the key code. NativeEvents::key now supplies a
complete empty non-text event and restores all fields/composition on success or
exception. The smoke asserts source identity; its null-safe diagnostic cannot
crash when current geometry is absent. Production text/IME dispatch is unchanged.

After correcting injection, stronger reverse navigation exposed a second issue:
explicit select() retained a previous physical goal, notably across rotations.
The existing view-local goal is now reset on explicit placement, matching a new
caret intention. No engine/navigation geometry or authored history is changed.

Two real test-owned windows share the model and qualify source-invariant arrows,
both rotations, reverse/Shift and zoom through the installed component. Sustained
and complete source/installed campaigns are recorded in
[QUALITY](../../../typelior/docs/QUALITY.md). Physical keyboard/IME, per-monitor DPI
and broader stress qualification remain separate gates in the
[shared roadmap](../../../typelior/docs/ROADMAP.md).
