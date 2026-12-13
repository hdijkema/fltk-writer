# ADR 119: Real floating tables and modeless table formatting

Date: 2026-12-13. Status: accepted; bounded Windows profile qualified.

## Context and Make or Reuse Open Source decision

Word's table corner is a click selection/mini-toolbar and a deliberate move gesture. Its opposite square resizes; cell lower corners select/extend cell ranges. Reuse the engine's immutable tables, recursive table-row measurement, square exclusions, anchor-page convergence, DOCX table converter and history. Extend those facilities with optional numeric margin placement and real body-block movement. Do not wrap a table in a text box or paint a detached imitation. Reuse FLTK nonmodal windows and native/shared font/size/palette/SVG controls. Add only generic owner/dismissal behavior in the existing fltk-utils repository, not a document-aware widget toolkit.

## Source and gesture flow

Corner press selects the whole table. Under four logical pixels remains a click; release invokes the optional replaceable writer table_toolbar callback. Right click establishes scope, requests that toolbar, then calls the independent context-menu hook at the cursor. An intentional move retains an immutable original picture, previews a bounded outline and resolves a direct body paragraph. Release privately preflights a candidate, freezes measured column widths and commits one expected-revision source move. Escape/read-only/stale geometry cannot publish. Source cell IDs and live ranges remain authoritative. Lower-corner selection is independent of authored margins, while actual text/caret hits win.

```mermaid
flowchart LR
    A[Writer corner gesture] --> B[Private candidate and full layout preflight]
    B --> C[Engine body block move and TablePlacement]
    C --> D[Same table rows/cells/lines plus body exclusions]
    C --> E[DOCX tblpPr and recovery v39]
    F[Corner click or right click] --> G[Host commands in fltk-utils ModelessPopup]
```

The host tracks source widget, revision and structural range; all mini-toolbar actions recheck that target. The utility has no document dependency. Outside press dismisses and continues to its original target, Escape dismisses, nested native menus keep input. FLTK Windows deliberately hide/shows owned nonmodal windows when their owner closes; show() refuses resurrection without the tracked shown owner. A scoped liveness timer covers other owner disappearance paths. Dispatcher restoration must not overwrite a newer native-menu hook.

## Supported profile and consequences

Top-level body tables fitting one page, numeric margin-relative square wrap, natural measured height, normal nested content and current border/shading/edit operations. The source block anchors to the next direct paragraph, or preceding paragraph at story end. Reject non-body floating ownership, overlapping floats, out-of-body/tall tables, footnote allocation, multiple columns, mirrored margins and section page changes. Ordinary layout/typing retains its existing immediate path; floating dependencies use full pagination until their dependency graph is separately qualified. DOCX unsupported anchor modes report a diagnostic instead of silently claiming fidelity. No cross-platform or Word pixel-equivalence claim follows from Windows source/native contracts.

## Verification

Installed headless fixture checks wrapping, identities, cell editing, full-width displacement, anchor pages, strict DOCX and exact recovery roundtrip, Undo and rejection. Installed native table-control campaign checks threshold/drag/Escape/read-only and lower-corner cell selection. Reusable popup contracts and actual host toolbar action/capture supplement the existing regressions. Final counts and artifacts belong in Typelior QUALITY.md.
