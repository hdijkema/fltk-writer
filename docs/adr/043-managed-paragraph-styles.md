# ADR-043: Managed paragraph styles and inherited definitions

Date: 2026-11-30. Status: accepted and implemented for the qualified initial paragraph profile.

## Make or Reuse Open Source

Reuse Turjan's UTF-8 validation, immutable state, shared ID allocator, COW commands,
exact history and effective paragraph/character layout. Reuse Typelior's native
FLTK controls, CSS Presentation, ribbon launcher/gallery, parser and bounded versioned
checkpoint codec. No external framework/new document engine/new widget is needed.
A compact definition/resolution module supplies the missing domain behavior.

## Decision and ownership

DocumentState owns NamedStyle definitions. Stable ID/key distinguish a style from
its editable unique display name. Optional character/layout properties inherit
from an acyclic based_on chain (at most 64); next references another existing style
or zero to retain the current style. Paragraphs carry a definition link and resolved
cache. Cache consistency and global identity/reference validation precede publication.
Updates resolve all descendants and linked non-direct groups atomically. Text/IDs,
tracked positions and full resolved direct font spans survive updates. Explicit
paragraph page-break overrides are independent of inherited page breaks.

Enter applies next-style only during text paragraph creation; ordinary low-level
split/table insertion does not. Surviving direct spans stay intact. Inserted cells
and rows preserve the originating paragraph definition. Removal detaches usages
preserving their appearance; external definition base/next references reject removal.
Applying a style explicitly clears direct text formatting. Per-property direct
paragraph/text precedence remains a later extension: current manual paragraph
origins are group-scoped and text spans remain fully resolved, as documented.

Typelior owns a private modal draft with inherited/explicit font and paragraph
properties, base/next, rename/new/delete/save/apply and an illustrative native preview.
Cancel creates no definition or revision. Save/Delete and optional apply form one
revision-checked engine command. Existing default ribbon commands register styles
on use and thereafter respect edited/renamed definitions by stable key. Legacy copied
style values stay unlinked until explicitly applied; opening a document/dialog
never silently changes or reclassifies its authored paragraphs.

## Package and persistence

SDK 0.3 changes native Paragraph/DocumentState layouts; all static consumers rebuild
and exported dependencies require 0.3. Typelior keeps SQLite schema unchanged and
uses payload v4 only when definitions exist: v1 graph, v2 resources, v3 spans, then
optional-property definitions and explicit paragraph links/page-break overrides.
v1-v3 encoding remains unchanged without definitions and remains readable. Old
binaries cannot read v4. No default/user recovery store participates in tests.

## Qualification and remaining scope

Typelior owns core-only style and native/output/recovery feature tests. Engine
core retains its compact contract suite and installed discovery remains independent
of GUI/rendering components. See [capability map](../../../typelior/docs/STYLE-CAPABILITIES.md)
for the supplied Word options and the exact boundary. Named character/list styles,
full direct-property inheritance, typography decorations, language/proofing, advanced
paragraph pagination, tabs/leaders, borders/shading, templates and shortcuts remain
explicit later packages. No Word/platform/performance parity is inferred.

## Qualification results

Windows/MSVC Release: Typelior source/installed **15/15 each**, headless model
**9/9**, layout/independent PDF **9/9**, native viewport/input/repaint **4/4**,
engine core/full and installed core consumer **1/1 each**. Installed application
qualification uses a clean rebuild for SDK 0.3, followed by final current-binary
suites. Actual manager actions/cancellation/history and light/dark screenshots are
qualified; the production PDF independently contains 22-point updated body/cell
text. v4 combined metadata/spans/pixels roundtrip exactly, legacy bytes stay exact
and actual isolated restart succeeds. No new C++ compiler warnings; old relocated
build MSB8028 warnings remain. This accepted implementation remains bounded by the
listed precedence/property/platform limitations.
