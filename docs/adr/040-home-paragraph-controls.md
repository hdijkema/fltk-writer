# ADR-040: Build the first usable Home controls over existing paragraph properties

Status: accepted and implemented for the whole-paragraph scope below.
Date: 2026-11-30.

## Problem

The ribbon has groups/actions but its font is a static label and no style or
paragraph-property editor exists. The model already stores resolved family/size,
bold/italic, alignment, spacing and indents. Users need functional controls while
character runs and a linked stylesheet remain separate model work.

## Make or Reuse Open Source

Reuse native FLTK Fl_Choice, Fl_Input_Choice, buttons, inputs and modal windows in
the existing independent ribbon. Its Group layout accepts these controls directly;
there is no new widget subclass, custom input renderer or framework. The inspected
[FLTK 1.4.5 input-choice source](https://github.com/fltk/fltk/blob/release-1.4.5/src/Fl_Input_Choice.cxx)
confirms native input/menu callbacks; configure typed values to commit on Enter,
preserving incomplete input while the application's status timer runs.

Reuse the existing unmodified Liberation 2.1.5 OFL release for Serif, Sans and Mono
families. Verify the pinned archive hash and per-file hashes, retain license/authors
and embed all twelve actual faces at build time. No system-font substitution,
runtime file lookup, network download or synthetic font styles. Cache face-owned
bytes once and share immutable bindings. General font discovery remains later work.

Reuse canonical Edit::set_style/history/recovery. A small headless Typelior policy
module resolves paragraph targets, optional mixed values, patches, copied presets
and units. Native controls and tests call this same module; the engine gains no
GUI/application-style policy or duplicate text model.

## Decision

Home provides three families, editable/menu size (1..200 pt), B/I and relative size,
alignment, relative indent, a spacing/indent dialog, six style presets and a small
gallery. Commands target all touched paragraphs in one story; reversed and half-open
endpoints are explicit. Mixed values remain blank/unpressed with tooltip/status
explanation. Applying one property preserves other values and references. Cancel
does not edit; Apply publishes one undo entry. Presets preserve explicit page breaks.

Names/origins and resolved values use existing stored fields. The six presets are
copies, not linked stylesheet definitions, property inheritance or next-style rules.
The current scope is stated in the interface. No underline/color/character-run
claim is made. Tables retain the existing same-story selection and layout-fit limits.
Font-family/style names without a catalog entry display blank with an availability
tooltip rather than incorrectly selecting another entry.

## Verification and next gate

Core-only policy tests cover targeting/mixed state, optional patches, presets,
Unicode/references, atomic undo, invalid/no-op changes, point parsing, cells and
checkpoint import. Actual app smoke invokes family/size/gallery/B/I/indent callbacks,
mixed state, pending input, translated captions and native modal Cancel/Apply.
It checks exact Sans bold and Mono bold-italic faces. An optional real sample PDF
is independently inspected for all three embedded families/ToUnicode and rendered
for visual QA alongside light/dark/narrow captures. Existing v1 recovery bytes remain
the compatibility gate, with additional named-family/fractional-size codec coverage.

Next model work remains mixed character runs/selection formatting, underline/colors,
typing attributes and linked style definitions/inheritance. This implementation
delivers a useful Home increment without declaring those requirements complete.
