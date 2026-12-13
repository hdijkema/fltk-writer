# Reusable formatting component (0.24.1)

Export/install fltk-writer::formatting and its public header independently of native
view components. It links only turjan::core and is included for COMPONENTS formatting
without FLTK discovery. Source mode exposes the same target. BUILD_TESTS adds the
headless formatting consumer even when native tests/views are disabled. The prior
widget/component history below remains historical; exports now include formatting.

# Native widget build and compatibility

Build only view.cpp/paged_view.cpp, diagnostic example and native contracts.
Acquire turjan-docengine from its checkout or installed package. Legacy feature
flags map to engine requests and aliases, without a second core archive. INTERFACE compatibility targets add wrapper headers and link canonical engine
targets without creating another archive. Installed engine imports are global so
parent source consumers can use the same dependency targets.

Widgets own their include directory and link turjan dependencies. FLTK/Objective-C++
discovery is restricted to GUI requests. Exports contain widgets only; compatibility
headers forward to independently installed engine headers. No application storage,
engine implementation or network provisioning is added here.

## Character-format SDK boundary

The engine API is now 0.2.0 because Paragraph/TextEditor native layouts gained
character spans and view-local typing state. Consumers explicitly request 0.2,
preventing an old SDK from being selected under the same minor version. Rebuild
all static consumers. Core remains independent of GUI/shaping/renderer discovery;
no new dependency, normal-build download or persistent schema is introduced.

## Style definition SDK boundary

Managed styles change native document/paragraph layout. Consumers require Turjan SDK 0.3 and rebuild statically. Normal configuration remains offline. Typelior owns the new core-only style feature contract; source/installed consumers use the same authority.

## Font-resource SDK update

Static engine consumers now require turjan-docengine 0.3.1 for immutable font
resource replacement/variation inputs. Rebuild consumers consistently; no normal
configuration download or authored/persistent format change is introduced.

## Synthesis resource SDK

Require SDK 0.3.2 for immutable FontSynthesis inputs and rebuild static consumers.
Existing dependency/component discovery stays unchanged; no file format or
normal-build network/download dependency is added.

## SDK 0.4 integration

Appended engine character/shaping/layout/palette structures require consistently
rebuilt 0.4 consumers. Explicit package requirements reject older 0.3 archives.
Typelior's local CSS target includes the flat-scheme source; its installed ribbon
path requires compact-profile 0.3. Normal dependency discovery remains offline.

## Font tab and effect delivery (2026-12-01)

Require rebuilt Turjan SDK 0.5 for appended public character/shaping structures.
Core-only discovery remains independent of GUI, shaping and rendering dependencies; the
optional component requirements of this consumer remain explicit. Normal builds stay
offline.

## Screen sampling (2026-12-02)

Require installed/source engine 0.5.1 for the per-renderer screen sampling API. No new toolkit or rendering library is added.

## Book typography SDK boundary

Require Turjan 0.6.0 so source and installed consumers rebuild the enlarged public character/shaping structures together. The adapter adds no second shaping or model authority; core-only discovery remains optional with respect to layout/render libraries.

## Paragraph/architecture increment (2026-12-02)

Require SDK 0.7 source/installed engine to keep grown paragraph/line structures coherent.

## Paragraph pagination (2026-12-03)

Require Turjan SDK 0.8 for installed-engine mode. Source mode rebuilds the same canonical engine. No document properties or pagination algorithms are duplicated in widgets.

## Additive deletion API

fltk-writer 0.1.1 requires Turjan SDK 0.8.1 in source/installed discovery. New
paged-view removal methods resolve against rebuilt engine archives. Canonical
value layouts and persisted formats do not change; core-only discovery remains
independent of optional GUI/layout dependencies.

## Preferred table widths (2026-12-04)

fltk-writer 0.1.2 consumes SDK 0.9.0 for the appended Table member and pure layout
minimum query. Rebuild all static adapters/consumers; source and installed discovery
have the same minimum without implicit downloads.

## Structural tables, 0.1.3 (2026-12-04)

Widget version 0.1.3 compiles against Turjan SDK 0.10, whose public Table/TextEditor layouts changed. Rebuild consumers; no new dependency or target is introduced.

## Spanning cell integration, 0.1.4

Widget 0.1.4 requires Turjan SDK 0.11, matching revised Table/address/LayoutCell value layouts. No new GUI or renderer dependency is introduced.

## B.2 (2026-12-04)

Version 0.1.5 requires engine 0.11.1 for additive split/join commands. Source and installed consumers retain explicit dependencies.

## Vertical cell alignment (2026-12-04)

Writer 0.1.6 requires engine 0.12.0 for Story alignment metadata/API. Reinstall bundled SDK headers/archives as well as the writer to avoid mixing ABI generations.

## Row heights (2026-12-04)

Writer 0.1.7 requires SDK 0.13 for row properties/clip geometry. Rebuild and reinstall bundled engine headers/archives with the writer.

## Table sections 1.2/1.3: sizing and cell geometry

Writer 0.1.8 requires SDK 0.14 and reinstall of bundled SDK headers/archives.


## Cell text orientation (SDK 0.15 / writer 0.1.9)

Direct cell paragraph flows retain horizontal glyph/cluster shaping and a canonical
quarter-turn frame. Projection drives ink, hit/selection/caret, navigation and PDF;
nested tables keep independent direction. Host Cell properties uses private drafts
and conditional v17 complete ID records. See engine CELL-TEXT-DIRECTION.md for
exact/auto measurement, inheritance, clipping and current qualification limits.

## Repeated header increment (2026-12-05)

Writer 0.1.10 requires SDK 0.16 and rebuilt static clients.

See engine docs/TABLE-HEADERS.md and Typelior [table chapter](../typelior/docs/ROADMAP.md#tables-table-editing-plan) for contracts, qualification and open flow limits.

## Table flow and insertion increment (2026-12-05)

Writer 0.1.11 requires SDK 0.17.

## Simple row continuations (2026-12-05)

Writer 0.1.12 requires SDK 0.18.0. Page pieces retain canonical paragraph/story/byte
identity and use the existing preferred-page caret mechanism. Row handles on
fragments and whole-table scaling on fragmented tables are suppressed to avoid
writing physical piece sizes into source rows. Intact resize edits preserve split
permission. See ADR 082 and engine TABLE-ROW-CONTINUATIONS.md; nested flow remains open.

## Connected span compatibility (writer 0.1.13)

SDK 0.18.3 supplies whole-row span pages. source_height marks flowed row geometry
whose physical height must not become an authored row size through row/corner
handles. Existing canonical source hit/edit and independent column resize remain
shared. No new widget, ABI or checkpoint is introduced. See ADR 085.

## Cell options increment (2026-12-07)

Writer 0.1.14 requires SDK 0.19.0 after its public model/layout extension. All
static consumers rebuild. same_ink compares derived PlacedRun.inline_scale as a
paint input, so fit-only changes invalidate retained tiles. Existing cell source,
selection/context APIs and FLTK widget/theme ownership remain unchanged.
See ADR 088 for native fit semantics and interoperability limits.

## Package alignment: writer 0.1.15 / SDK 0.20.2

Source installed-engine discovery and exported find_dependency now consistently require SDK 0.20.2. The former 0.19.0 requirement rejected the new 0.20 SDK under its SameMinorVersion policy. This is a package/dependency correction, not a second engine or widget API change; normal source and installed consumers retain the same targets.

Writer 0.1.16 fixes the existing explicit-selection navigation contract. Public declarations/value layouts and engine SDK dependency remain unchanged; static consumers must relink to receive the behavior fix.

## Consistent outline SDK consumers

The public style-value extension requires engine 0.21.0 and writer 0.2.0. All static source/installed consumers must rebuild together. The host also requires fontchooser 0.2.1 for reliable native mouse acceptance. Normal configuration remains offline. Native test builds additionally provide typelior-docx-render using existing codec/font/layout/render modules; it does not add a production document engine.

## Mixed selection SDK boundary

Engine 0.22 adds canonical mixed-block selection commands and ordered paragraph
insertion. Writer 0.3 routes document selection/geometry to that authority. All
static consumers rebuild together; recovery/DOCX wire formats are unchanged.
The host adds core-only block-selection contracts and a serial native Ctrl+A/
physical-drag regression without private document fixtures.

## Fractional-DPI patch package

Writer 0.3.1 fixes private physical tile image sizing and Windows placement phases.
Public types and the engine 0.22 boundary are unchanged. Static applications must
relink to receive the correction; normal configuration remains offline.

Writer 0.4.0 adds the paged-view formatting_marks getter/setter. Its private
formatting_marks.h is part of the target for build dependency/IDE discovery, not
an installed/public header. No engine feature or dependency is added. Rebuild
and reinstall/relink paged-view consumers to use the new API.

## Engine aggregate compatibility (2026-12-09)

Writer 0.5.0 requires engine 0.23.0 in installed mode. The writer API is unchanged; the version bump identifies static binaries rebuilt for the enlarged engine ParagraphLayout/Patch aggregates. Never mix older writer object code with new engine headers.

## Engine 0.24 static rebuild (2026-12-09)

Writer 0.6 requires engine 0.24 public Paragraph layout. Native context/activation APIs add no dependency; source and installed targets are rebuilt together.


## Hyperlink ABI baseline (2026-12-09)

Installed consumers require engine 0.24 and rebuilt writer 0.6 where used. Source mode uses matching sibling targets. New model/input executables qualify semantic link ranges and native host callback routing. No dependency download or application database enters these consumers.


## Numbering SDK baseline

Engine 0.25/writer 0.7 require rebuilt document/layout aggregate consumers. New host model/native/installed layout tests cover single-level lists. Existing source/installed dependency boundaries remain unchanged.


## Ligature SDK baseline

Engine 0.26/writer 0.8 require rebuilt character/shaping aggregates. Host model/native and installed layout/DOCX consumers qualify explicit OpenType policy. The optional layout verification Python additionally supplies FontTools for a renamed generated GSUB test fixture; normal builds never download dependencies.

## Endnote ownership increment (2026-12-09)

SDK 0.27 / writer 0.9 append distinct endnote object/story roles while retaining
all historical enum values. Existing collapsed-bookmark ownership, text editing,
structure deletion, live ranges and Undo remain authoritative. Validation requires
a matching note role and forbids floating placement. Typelior selects checkpoint
v27 only for endnotes, widening enum admission only at that version; v1-v26 bytes
and note-free documents keep their previous profile. DOCX, numbering, layout and
native note navigation remain explicit later gates; no file admission is added.
See ADR 103 and the synthetic typelior-endnote-model regression.

## SDK 0.28 / writer 0.10 baseline

The enlarged AnchoredObject carries managed inline note ownership. Require rebuilt
matching static packages. The host model suite adds typelior-note-reference-model,
covering ordinary and mixed/table selection, Unicode tailoring, history, immutable
readers and conditional v28 recovery. No runtime library/download/widget is added.

## Note policy/appearance increment (2026-12-09)

Writer 0.11 requires SDK 0.29 for the enlarged DocumentState/NoteSettings ABI.
Core/optional target ownership is unchanged; notes.h remains engine-owned.
Source and installed discovery use the same minimum without new downloads.

## Managed endnote profile (2026-12-10)

Writer 0.12 requires SDK 0.30 for the bounded endnote geometry and independent text contexts. Source and installed consumers retain the same existing targets and dependencies.

## Managed footnote profile (2026-12-10)

Writer 0.13 requires SDK 0.31 for footer reservation/continuation. The same existing
targets and input implementation serve footnotes and endnotes; no dependency is added.


## DOCX note parts and authored markers (2026-12-10, SDK 0.32)

Writer 0.14 requires SDK 0.32 for enlarged AnchoredObject/NoteMarker values and canonical navigation. Existing targets and input implementation are reused; no new dependency.


## Header/image integration

Writer 0.15 requires SDK 0.33 for header/image line geometry. No new widget, host persistence or runtime GUI dependency is introduced.


## Editable memo stories (qualified Windows profile)

Writer 0.16 requires engine SDK 0.34 for first/default headers, page-relative text stories, typed fields and mathematical line rules. FLTK dependencies and widget/application ownership are unchanged.


## Book page stories (Windows profile qualified)

Writer 0.17 consumes the SDK 0.35 story/geometry ABI. Optional core/view/paged-view packaging boundaries remain unchanged.


## Structured-report compatibility (implementation in qualification)

Writer 0.18 requires rebuilt SDK 0.36 for typed local controls, section headers, contents ranges and retained page labels. Native ownership and optional dependency separation remain unchanged.

## Equal-width column delivery

SDK 0.37 / writer 0.19 require rebuilt consumers for authored column metadata and retained input geometry. Column conversion/layout modules remain in the headless engine; independent synthetic model/native/OPC tests remain in Typelior. Normal configuration adds no downloads or dependencies.

SDK 0.37.1 / writer 0.19.1 pin the Word-reference column-flow correction; rebuilt source and installed consumers must use the corrected paginator.


## Scientific document delivery

Writer 0.20.0 requires SDK 0.38.0 for the extended formula/image/style ABI. No new UI dependency is introduced; all static consumers must rebuild.


## Margin-relative sidebar increment

Writer 0.21.0 requires SDK 0.39.0 and a consistent rebuild of the new frame/policy model. The widget continues consuming retained engine geometry; no application-specific sidebar widget is added.


## SDK 0.40 / writer 0.22

Matching static rebuilds are required for new paragraph fill/spacing and derived publication/measurement data. Engine core owns document_index; layout owns paragraph_cache. Host CTest adds independent repeated-image/paragraph fixtures, cold-versus-cached phase measurement and serial owned native event-to-flush checks. Installed consumers require the same SDK generation; normal configuration adds no downloads.


## Immediate input ABI (SDK 0.41 / writer 0.23)

Matching static consumer rebuilds are required for shared registry/page storage
and private derived flow checkpoints. The installed engine includes shared_vector.h;
local paragraph patching and flow checkpoints remain private implementation modules.
The host adds cold-versus-incremental inline-flow qualification and a test-only
actual-application typing probe with explicit isolated recovery. No new dependency
or normal-build download is introduced.

Table affordance hit/geometry calculations live in private table_handles.h/.cpp,
compiled only into paged-view. They add no public header, dependency or download.
The existing installed public view API is sufficient for the native host tests.

Writer 0.24 requires SDK 0.42 in both source and installed discovery. Rebuild static consumers together. The writer exposes host toolbar callbacks; it does not depend on host commands or fltk-utils.

## Engine sibling relocation
FLTK_WRITER_ENGINE_SOURCE defaults to ../turjan-docengine, next to this checkout
under FLTK. Explicit overrides and installed-package mode remain independent.
Existing caches retain their earlier value; reconfigure them explicitly after
moving the checkout. No engine/widget API, library version or dependency changes.
