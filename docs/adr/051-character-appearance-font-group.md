# ADR-051: Character appearance and functional Font group

Date: 2026-12-01. Status: implemented SDK 0.4 initial profile, not full Word parity.

## Make or Reuse Open Source

Reuse the immutable C++ engine, canonical spans/patches/inheritance, HarfBuzz OpenType
font metrics, Cairo RGB/PDF, UTF8proc Unicode mapping and native FLTK menus/color
chooser. Extend these compact facilities; no second engine, paid library, service
or new document format dependency. Existing licenses remain unchanged.

| Component | Decision |
| --- | --- |
| Core | Independent underline/strike/color/highlight/script, validated complete patches and mixed state; reuse canonical history/typing. Clear resolves paragraph bases; simple case preserves styled UTF-8 pieces. |
| Shaping/layout | Retain exact decoration metrics, split effective styles and store scaled script runs/canonical shifts. |
| Renderer/view | Paint all line highlights before ink, then common glyph/decorations in RGB/PDF. Union complete ink for damage. Selection overrides paint without editing data. |
| Typelior | Reuse compact ribbon/SVG controls and private Font draft for selection/styles. Confirm authors; Cancel retains snapshot. |
| Recovery | Append bounded v5 records, retain legacy-only v1-v4 encoding and SQLite schema. Older apps reject v5 rather than losing properties. |

## Qualification and limits

Typelior owns model/history/Unicode/recovery, actual callback/dialog and output tests.
Actual PDF retains 14/9.1 pt, opposing script baselines, embedded searchable text,
red ink/yellow highlight and about 0.197/255 mean RGB error. Legacy bytes stay exact.
New public structures require consistently rebuilt 0.4 static SDK consumers.

Initial scripts use 65% size and -35% super/+20% sub offset. Casing is selected-text
Unicode simple mapping, without locale expansions/title/sentence or caps-as-display.
Appearance also segments shaping; cross-color kerning/ligatures need a separate
policy. Colored tabs/collapsed trailing spaces, advanced underline/own-color,
shadow/outline/relief/hidden/caps, rich color dialogs, named character styles and
Word precedence/accessibility/shortcuts remain open. No inert advanced effects are
presented. Anathrion menu/marker hooks remain a separate future contract.

See [engine](../../../../turjan-docengine/docs/CHARACTER-APPEARANCE.md),
[style limits](../../../typelior/docs/STYLE-CAPABILITIES.md) and
[progress](../../../typelior/docs/ROADMAP.md#stage4-phase-41-progress---initial-editor-and-typelior-application).

## Cache and fractional-DPI correction

Paint-only fields, line height/top and script shifts now participate in cached-ink
comparison. Native tests verify actual color/highlight changes and clearing, beyond
partial/full equality with a potentially shared stale cache. A bounded filled caret
and small logical damage fringe fix one observed black device pixel left after
blinking at 125% scale. Native viewport 4/4, core-only model 9/9 and app source/
installed 17/17 qualify the initial profile without introducing full redraws.

## Case metadata contract

Case is a canonical text transformation, not erase/reinsert. Edit retains an
immutable sparse UTF-8 length map and remaps span/metadata/live endpoints before
publication. Inverse keys preserve newly tracked ranges on undo. ASCII maps remain
constant-size. Tests cover interior bookmark/field anchors, both affinities, shrink/
growth, undo and redo. These history maps do not enter checkpoint payloads.
