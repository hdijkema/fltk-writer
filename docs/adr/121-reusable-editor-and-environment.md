# ADR-121: Complete reusable editor and environment boundary

Accepted direction, 2026-12-13. First delivered slice: formatting component 0.24.1.
Supersedes earlier ownership statements assigning all editor chrome to Typelior.
The single execution plan remains [Typelior ROADMAP](../../../typelior/docs/ROADMAP.md).

## Decision

fltk-writer is the reusable word-processing component: native canvas, selection-aware
editing actions, document formatting dialogs/panels, default context actions and
the document-specific ribbon. Generic ribbon layout/widgets remain in fltk-ribbon;
generic CSS/choosers/cells/docking/utilities retain their own repositories. Writer
composes those libraries rather than copying their implementation. Keep the canvas
independently usable and the full editor UI optional. Anathrion must not copy the
Typelior Application to embed a complete word processor.

| Owner | Responsibility |
| --- | --- |
| turjan-docengine | Canonical document, transactions/history, pagination, shaping/rendering, DOCX byte import/export |
| fltk-writer | Reusable editor actions/state, canvas and document UI/ribbon; reusable print/preview workflow |
| Environment/host adapters | Local files or HTTP(S)/database transport, credentials, access policy, native printer service/spooling |
| Typelior | Compose the standard editor/adapters, app windows, recent documents, preferences and recovery policy |
| fltk-office-object-model | Optional bindings to actual engine/editor objects; no second model or script runtime dependency in writer |

```mermaid
flowchart TD
  Host[Typelior / Anathrion] --> Writer[fltk-writer editor and document ribbon]
  Writer --> Engine[Turjan document / history / layout / rendering]
  Host --> IO[File / HTTP / database adapters]
  Host --> Printer[Printer adapter]
  Writer -. host hooks .-> IO
  Writer -. print service .-> Printer
  Script[Optional office object model] --> Engine
  Script --> Writer
```

Dashed edges describe intended integration hooks, not an already shipped interface.
Use small concrete callbacks at real IO/workflow boundaries during extraction.
Do not introduce a speculative universal Environment, command bus or service
framework. The host can replace context UI and environment services; document
commands still act on the same canonical engine objects and history. Borrowed
services/presentation must outlive their users; UI callbacks run on the GUI owner
thread. Async transport must return completion to that thread before editing.
Cancellation or failed IO must not publish half a document or discard dirty edits.

## File access and HTTP(S)

Import/export semantics belong to the engine, which already accepts DOCX bytes.
Choosing a destination, reading/writing streams/bytes, atomic local replacement,
HTTP authentication/retries and host access policy belong to environment adapters.
Writer owns the reusable Open/Save user workflow, with host-supplied operations;
Typelior installs standard local behavior and Anathrion supplies its own storage.
Existing Typelior path-based IO/recovery code stays in place until those concrete
operations are extracted and tested. No HTTP dependency is introduced now.

## Printing

The engine remains the single pagination/rendering authority. Writer should own
reusable preview, page range, scale and print command state. Printer enumeration,
native print dialogs and the OS spool job belong to an optional replaceable native
adapter, not the engine and not mandatory application code. Typelior installs the
standard adapter; an embedding host may replace it or offer export only. Screen
raster caches must not become the print-quality authority. Native vector rendering,
platform dialogs and cancel/error behavior require separate implementation/tests;
this decision does not claim that a print workflow is delivered.

## Office object model

Follow the user's [design](../../../fltk-office-object-model/design.md): bind real
C++ document/editor objects, use semantic actions for automation/recording and keep
Lua optional. Headless document bindings can target the engine alone; editor/ribbon
bindings target writer APIs, and app-specific windows/storage remain host bindings.
The document-oriented menus/dialogs/ribbon described there now belong to writer.
No Lua dependency, VBA translation or DOCM execution is implemented by this slice.

## First implementation and qualification boundary

`fltk-writer::formatting` exports common/mixed paragraph queries, canonical format,
preset/indent commands and point conversion through fltk_writer/formatting.h. It
links only turjan::core and is independently installable/consumable without FLTK.
Typelior's old namespace is temporarily forwarded with using declarations; only
its OS font catalog adapter remains in src/formatting.cpp. There is one formatting
implementation and no second history/model. Existing host tests use the exported
component. The independent consumer checks mixed state, another editor selection,
atomic Undo/Redo, invalid-later-target rollback and stable preset binding.

Dialogs, presentation/font services, full ribbon, environment hooks and printing
are still migration work. Continue with concrete editor selection/action context,
then dialogs/panels and ribbon; qualify a second native host and custom replacements
before calling the whole component embeddable at this level.
