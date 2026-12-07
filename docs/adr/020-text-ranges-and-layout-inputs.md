# ADR-020: native tracked ranges and initial layout inputs

Status: accepted for the experimental C++ model. Phase 2 scoped gates are complete;
see the follow-up below for the current Unicode pin and evidence.

## Context and Make or Reuse Open Source analysis

The selected native model needs ranges which retain logical attachment through
edits, including exact undo of deleted endpoints. Its immutable paragraph IDs and
single-owner publication contract already exist. Reusing a complete external
editor model would reintroduce the engine decision superseded by ADR-019.
Unicode segmentation is a separate generic facility and must not be reinvented.

## Decision

Reuse the already pinned utf8proc 2.11.0 stateful extended-grapheme implementation.
Keep primitive edit coordinates at valid UTF-8 codepoint boundaries; expose byte
grapheme boundaries for future user navigation. Preserve authored bytes unchanged.
No new dependency/license/toolchain is introduced by this decision.

Implement compact model-specific insert/delete/split/join/append maps, with
before/after insertion affinity. Document weakly registers LiveRange state and
updates it before notifications. Undo bookmarks exact endpoints weakly; ranges
registered later use inverse maps and gain exact bookmarks for later redo. Range
registration is transient metadata, not a content edit. A range retains no Document.

Add integer-twip page inputs and whole-paragraph resolved formatting with explicit
character/layout group provenance. Split copies formatting; join keeps the first
paragraph's formatting. Named values are copies, not stylesheet links. A cascading
stylesheet and character runs must be designed separately; no full Word semantics
are claimed. These document-specific values do not warrant an external framework.

## Evidence and consequences

Tests cover combining marks, ZWJ/modifiers, regional indicators, affinity, deletion
undo, structural changes, late registrations, rollback, thread checks, snapshot
independence and physical input validation. New headers/symbols are exercised by
installed core/view consumers on Windows. The native view remains diagnostic.

State-vector copies remain O(paragraph count). Range preparation is linear over
tracked handles and operation count, with linear saved-bookmark matching (potential
quadratic matching in handle count). History retains metadata proportional to the
number of live handles when recorded. Benchmark before scaling to very many
annotations; persistent comments/review data need revisioned model storage rather
than transient handles. No shaping/font/PDF library has been newly adopted here.

Follow-up: [ADR-025](025-unicode-data-profile.md) upgrades the current qualified
Unicode dependency to utf8proc 2.12.0/data 18. The original pin above describes the
first implementation. Phase 2 foundation/research gates are now complete within
scope; see [current results](../../../typelior/docs/ROADMAP.md#stage2-phase-2-results-and-phase-3-entry-gate).
