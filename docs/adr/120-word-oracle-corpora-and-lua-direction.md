# ADR 120: Word-authoritative OOXML targets and native Lua direction

Date: 2026-12-13. Status: accepted direction; import harness implemented,
DOCM/runtime/translation work planned.

## Context and decision

Word is the behavior authority for DOCX and DOCM. Reuse LibreOffice's regression
inputs and inspected source assertions as investigative material, not as our
functional ceiling. A Word-readable input rejected by our reader remains an open
compatibility target. Unknown Word behavior remains unverified. Existing negative
parser/approved-omission contract tests are useful but cannot count as passing
Word compatibility for the same original document.

## Make or Reuse Open Source analysis

Reuse pinned public fixture inputs, existing stdlib Python hash/ZIP/XML harness,
installed headless DOCX consumer and bounded owned Word capture equipment. Extend
the corpus loader only to share inventory/byte guards. Add a compact direct strict
campaign rather than importing LibreOffice's GUI/test framework or C++ test code.
No runtime dependency or downloaded binary enters engine/widget/build targets.
Pinned repository notices and case provenance are retained; binary redistribution
requires its own rights review. All normal builds/tests remain offline.

Word captures are optional development references, never a build/use requirement.
The ordinary product remains buildable/distributable with open-source components.
The separate 164-case campaign contains actual failures, no WILL_FAIL/xfail/lossy
compatibility fallback. Pipeline/model roundtrip and exact Word main-story text
are separate measurements; full semantics/layout/edit parity remains unqualified.

## First corrections and ownership

Engine 0.42.1 fixes valid OPC extension Default fallback with Override precedence
and Word's w:t xml:space policy before canonical offsets. Typelior owns corpus
inventory, test orchestration, receipts and the direct Cell-tab margin workflow.
Writer has no corpus, Word automation or scripting runtime dependency. Existing
engine margin commands freeze effective untouched sides and publish one history
step. The host exposes their existing inheritance option without another model.

## DOCM and binding direction

Follow the user-owned fltk-office-object-model/design.md v0.3: Lua first, Scheme
optional, native C++ objects directly, optional writer/application layers and a
headless engine binding. No universal dispatcher, reflection VM or parallel Office
model is justified. Reuse Lua's small open-source C API when runtime implementation
starts; record dependency/licence/maintenance tradeoffs at that component boundary.

DOCM byte-preserving import/save precedes optional macro execution/migration.
Preserve VBA, evaluate reusable CFB/MS-OVBA/parser components, then translate
syntax and Word object semantics incrementally to Lua. Retain originals and
explicit unresolved-behavior diagnostics. The recorder observes semantic user
actions separately from generic document change notifications. No runtime or
translator is implemented here. Acceptance and order remain in Typelior ROADMAP
phase 7.1; do not create a competing DOCM plan.

## Verification

Four real owned read-only Word opens/saves/PDF exports bind narrow receipts to
exact fixture hashes. Main-story text uses actual Word-saved XML: COM table-row
end markers are virtual paragraphs, not document XML paragraphs. Synthetic harness
guards reject unsupported/crash/timeout, stale receipts, missing output and Word
text mismatch as passes. Actual counts and native margin/Undo/Cancel results are
recorded in Typelior QUALITY, with remaining 141 import gaps visible.
