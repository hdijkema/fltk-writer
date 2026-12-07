# ADR 094: replacement notifications and DOCX preservation guards

Date: 2026-12-07. Status: implemented in SDK 0.20.2 and the Typelior development host.

## Make or Reuse Open Source decision

Extend the existing Turjan++ transaction/observer/history implementation with one
generic `Change::document_replaced` flag. Reuse Typelior's existing file workflow
and independent pugixml/miniz conversion layer. No new framework, document model,
dependency, widget or persistence format is needed.

## Problem and decision

Open replaces the complete working document as one undoable edit. Its filename
belongs to the application, so content Undo previously retained the newly opened
file's path. A subsequent Save could overwrite that file with another document's
content. History labels or guessed paragraph identities are not a reliable event
contract, particularly for keyboard commands and grouped edits.

The engine now reports successful replacement and Undo/Redo crossing a replacement
history entry. Grouped history retains the flag if any contained edit replaced the
document. The replacement marker lives in the existing mutation log; grouped
logs retain it by concatenation and range transforms ignore it. No extra History
field or second history mechanism is introduced. Ordinary adjacent edits and
their Undo/Redo report false. Failed edits do not notify. This is transient history metadata, not authored content.

Typelior clears the file association on that event and requires Save As after
replacement Undo/Redo. Successful Open associates the selected path after its
publication. This deliberately chooses an explicit destination over building a
second filename/history mechanism. The document observer covers menu and direct
widget/keyboard history routes. Source state, selection restoration and recovery
remain under the existing canonical authority.

Save also checks its immutable snapshot after a modal omission approval, before
writing: a nested callback that changes the document causes RevisionConflict.
It cannot overwrite a destination using older data and mark newer data saved.

## DOCX preservation scope

Autofit grids retain their saved physical widths even when columns are equal.
Only fixed, automatic-width columns that exactly fill their parent may use the
canonical equal-width shorthand. Narrow fixed grids remain explicit too.

Theme colors are informational only with a real explicit RGB fallback. Missing
or automatic fallbacks remain unsupported in strict import and remain reported
after approved partial import. Ink, underline, borders and shading share this
policy; actual theme palette/tint/shade resolution remains future work.

## Consequences and qualification

Rebuild consumers against SDK 0.20.2 for the updated Change declaration. Writer's
widget API is unchanged; writer package 0.1.15 corrects the stale 0.19 SDK
dependency to 0.20.2. Authored model/checkpoint formats are unchanged. Engine
contracts and an installed-core consumer exercise grouped replacement events.
Typelior owns narrow/nested-grid and theme-fallback XML regressions, stale modal
Save tests and a dedicated serial native DOCX/history smoke stage. The wider smoke
campaign remains registered with unchanged assertions and time limits.

See [the shared roadmap](../../../typelior/docs/ROADMAP.md#docx-d2-real-document-usability-in-progress)
and [actual test evidence](../../../typelior/docs/QUALITY.md). This does not close
percentage-width agreement, general Word fidelity, background I/O or the known
intermittent rotated-cell navigation failure.
