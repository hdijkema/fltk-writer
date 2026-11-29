# ONLYOFFICE and Euro-Office: source screening

Date: 2026-11-27. Scope: selected pinned source/build/license files, not a complete
build, performance benchmark or transitive-license audit. Raw unmodified excerpts
are cached under ignored `build/research/office-source-audit`; no upstream code is
copied into maintained widget implementation. No whole office suite was built.

Euro-Office here means the GitHub organization `Euro-Office`, which describes its
project as an ONLYOFFICE fork. The similarly named independent Codeberg project
`euro_Office` is not the subject of this screening. GitHub's `fork` metadata alone
does not establish provenance; repository owners' source/attribution statements do.

## Inspected revisions

| Repository | Revision |
| --- | --- |
| ONLYOFFICE/core | `ed63e94de814ff1d4ea28cddfaba6939bc9df9ed` |
| ONLYOFFICE/sdkjs | `9d2138866d929be32f1d107e8b5bfae36156e097` |
| Euro-Office/core | `e697bb6d67a3bbdd195ece920696174db61fec18` |
| Euro-Office/sdkjs | `5b66ce7860fe98afd0c8be1405707bd3331e87e8` |
| Euro-Office/DesktopEditors | `129cc4dd34a165779e32d273eb79cd9c7b83c93a` |

## Architectural findings

1. **C++ core is not the whole interactive document engine.** ONLYOFFICE/core
   contains native conversion, packaging, fonts, graphics and other facilities.
   In both inspected sdkjs repositories, `word/Editor/Document.js` defines CDocument,
   document/page recalculation and cursor movement. Euro's
   `word/Editor/Paragraph_Recalculate.js` implements paragraph/line/range layout.
   `word/Drawing/DrawingDocument.js` connects coordinate conversion, drawing and
   editor interaction. The editor's JavaScript is substantially more than menus.
2. **A C++ automation API exists, but delegates to JavaScript.** In
   ONLYOFFICE/core `DesktopEditor/doctrenderer/docbuilder.h`, ExecuteCommand explicitly
   accepts JavaScript. In the Euro core implementation, CV8RealTimeWorker owns a
   CJSContext and executes scripts, including Asc.editor commands. Wrapping this API
   does not turn the underlying document behavior into C++.
3. **A browserless native seam exists.** Euro sdkjs `common/Native/native.js`
   establishes a reduced window/document environment and native-engine flags.
   `native_graphics.js` creates CGraphicsEmbed and forwards graphics operations to
   native objects. This makes a JS-runtime/native-host integration plausible without
   requiring Chromium rendering. It does not prove a complete reusable FLTK input,
   accessibility, clipboard, multiview or incremental viewport API. No such bridge
   was built in this screening. A standalone JS engine is not a browser engine.
4. **The default desktop stack remains broader than our target.** Euro's pinned
   build/README describes a super-repository consuming shared JS/WASM editor output,
   with Qt, CEF and V8 in the Windows desktop toolchain. That stack conflicts with
   the required FLTK-only native GUI. A custom browserless host is a separate path,
   not a small change to the existing desktop shell.
5. **Euro has concrete build-system work.** Its core CMakeLists defines converter,
   font, rendering/docbuilder and test targets; vcpkg.json declares a small visible
   manifest subset. The desktop guide explains per-platform builds and caching.
   This is useful maintenance evidence, but the small manifest does not describe
   every vendored/native dependency, and no clean-machine build was verified here.
6. **DocxRenderer is a different operation.** Its readme describes collecting
   positioned letters/shapes, reconstructing lines/paragraphs, then writing XML.
   Its CDocxRenderer implements IRenderer and converts an IOfficeDrawingFile to a
   destination. The name alone is not evidence of an interactive DOCX editor kernel.

## Make or Reuse Open Source options

| Route | Assessment |
| --- | --- |
| Embed existing desktop product | Mature product facilities, but Qt/CEF/web payload conflict with our GUI constraints |
| FLTK + embedded JS runtime + existing engine | Technically plausible native-host route; needs a real interactive prototype, dependency and license inventory |
| Extract native format/graphics components | Potential targeted reuse; select concrete standalone facilities and measure build/dependency cost |
| Port interactive sdkjs engine to C++ | Major port of model, edits, layout and host assumptions; not merely extracting an already-C++ engine |
| Behavior/reference research | Immediately useful for mature office semantics and tricky layout cases, with careful source provenance |

## Licensing boundary

The inspected Euro core LICENSE.txt and sdkjs LICENSE.txt contain AGPLv3. Source
headers retain Ascensio attribution and notice provisions. ONLYOFFICE/core LICENSE
contains AGPLv3 plus additional notice/attribution/trademark/content terms. Inspect
the selected source and assets rather than relying on a GitHub license badge.

These are open-source candidates, but not LGPL libraries. A source translation,
thin C interface or C++ wrapper does not remove the original code's license.
An AGPL-combined distribution is a separate decision from the desired LGPL
component. No claim about disputed additional terms or their enforceability is made
here, and no commercial-license route is proposed. Any extracted subsystem needs
its own source/license/dependency assessment before inclusion.

## Recommendation

Retain both as behavior references and candidates for selected native subsystems.
Euro's build cleanup is worth examining when evaluating those subsystems. Do not
replace the OpenDoc/WordCraft shortlist with the assumption that `core` provides
a ready standalone C++ interactive engine. If a JS-backed native engine is acceptable,
the existing native seam merits a bounded prototype; otherwise a C++ port would be
a substantially larger undertaking than adding C-ABI access to a Rust engine.

## Primary source links

- [Euro project statement](https://github.com/Euro-Office)
- [ONLYOFFICE C++ Document Builder](https://github.com/ONLYOFFICE/core/blob/ed63e94de814ff1d4ea28cddfaba6939bc9df9ed/DesktopEditor/doctrenderer/docbuilder.h)
- [Euro builder implementation](https://github.com/Euro-Office/core/blob/e697bb6d67a3bbdd195ece920696174db61fec18/DesktopEditor/doctrenderer/docbuilder_p.cpp)
- [ONLYOFFICE document engine](https://github.com/ONLYOFFICE/sdkjs/blob/9d2138866d929be32f1d107e8b5bfae36156e097/word/Editor/Document.js)
- [Euro document engine](https://github.com/Euro-Office/sdkjs/blob/5b66ce7860fe98afd0c8be1405707bd3331e87e8/word/Editor/Document.js)
- [Euro paragraph layout](https://github.com/Euro-Office/sdkjs/blob/5b66ce7860fe98afd0c8be1405707bd3331e87e8/word/Editor/Paragraph_Recalculate.js)
- [Native environment](https://github.com/Euro-Office/sdkjs/blob/5b66ce7860fe98afd0c8be1405707bd3331e87e8/common/Native/native.js)
- [Native graphics bridge](https://github.com/Euro-Office/sdkjs/blob/5b66ce7860fe98afd0c8be1405707bd3331e87e8/common/Native/native_graphics.js)
- [Euro desktop build](https://github.com/Euro-Office/DesktopEditors/blob/129cc4dd34a165779e32d273eb79cd9c7b83c93a/build/README.md)
- [Euro core build](https://github.com/Euro-Office/core/blob/e697bb6d67a3bbdd195ece920696174db61fec18/CMakeLists.txt)
- [Euro DocxRenderer](https://github.com/Euro-Office/core/blob/e697bb6d67a3bbdd195ece920696174db61fec18/DocxRenderer/readme.md)
- [Euro core license](https://github.com/Euro-Office/core/blob/e697bb6d67a3bbdd195ece920696174db61fec18/LICENSE.txt)
- [ONLYOFFICE core license](https://github.com/ONLYOFFICE/core/blob/ed63e94de814ff1d4ea28cddfaba6939bc9df9ed/LICENSE)
