# Reusable formatting component (0.24.1)

Export/install fltk-writer::formatting and its public header independently of native
view components. It links only turjan::core and is included for COMPONENTS formatting
without FLTK discovery. Source mode exposes the same target. BUILD_TESTS adds the
headless formatting consumer even when native tests/views are disabled. The prior
widget/component history below remains historical; exports now include formatting.

# Installed widget/dependency boundary

Derive required engine components from widget/legacy requests and find the separate
turjan-docengine package. Expose legacy INTERFACE forwards with canonical links and the widget SDK include
directory. Save PACKAGE_PREFIX_DIR before resolving dependency packages. Discover
FLTK/import widget exports only for GUI requests. Core compatibility remains
headless. No engine archive/export is copied into this widget package. Existing
source compatibility does not promise an old C++ binary ABI.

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

Exported discovery requires Turjan 0.5.1 with the same requested components, so installed native consumers receive the sampling API and remain core/layout optional.

## Book typography SDK boundary

Require Turjan 0.6.0 so source and installed consumers rebuild the enlarged public character/shaping structures together. The adapter adds no second shaping or model authority; core-only discovery remains optional with respect to layout/render libraries.

## Paragraph/architecture increment (2026-12-02)

Exported discovery requires SDK 0.7, propagating only the requested optional engine components.

## Paragraph pagination (2026-12-03)

Exported consumers require Turjan SDK 0.8; static widget packages must be rebuilt with matching engine headers/libraries.

## Additive deletion API

fltk-writer 0.1.1 requires Turjan SDK 0.8.1 in source/installed discovery. New
paged-view removal methods resolve against rebuilt engine archives. Canonical
value layouts and persisted formats do not change; core-only discovery remains
independent of optional GUI/layout dependencies.

## Preferred table widths (2026-12-04)

Exported consumers require Turjan SDK 0.9.0. Preferred table widths change the
public Table layout; mismatched old headers/archives must not satisfy this package.

## Structural tables, 0.1.3 (2026-12-04)

Installed paged-view consumers require Turjan 0.10 to match structural selection and appended Table properties. Core/view separation and offline dependency discovery remain unchanged.

## Spanning cell integration, 0.1.4

Installed paged-view consumers require engine 0.11. Rebuild static clients for new canonical span values and LayoutCell stride.

## B.2 (2026-12-04)

Installed dependency discovery requires engine 0.11.1; older same-minor SDKs lack the new split/join symbols.

## Vertical cell alignment (2026-12-04)

Installed discovery requires engine 0.12.0; static consumers must rebuild for the Story layout and link the coherent installed SDK.

## Row heights (2026-12-04)

Installed discovery requires SDK 0.13 for coherent public layouts and new symbols; no extra framework or runtime dependency.

## Table sections 1.2/1.3: sizing and cell geometry

Discover coherent SDK 0.14 for the new model/layout API.


## Cell text orientation (SDK 0.15 / writer 0.1.9)

Direct cell paragraph flows retain horizontal glyph/cluster shaping and a canonical
quarter-turn frame. Projection drives ink, hit/selection/caret, navigation and PDF;
nested tables keep independent direction. Host Cell properties uses private drafts
and conditional v17 complete ID records. See engine CELL-TEXT-DIRECTION.md for
exact/auto measurement, inheritance, clipping and current qualification limits.

## Repeated header increment (2026-12-05)

Installed discovery requires SDK 0.16 for the source occurrence ABI.

See engine docs/TABLE-HEADERS.md and Typelior [table chapter](../../typelior/docs/ROADMAP.md#tables-table-editing-plan) for contracts, qualification and open flow limits.

## Table flow and insertion increment (2026-12-05)

Discover the current engine ABI in installed consumers.

## Simple row continuations (2026-12-05)

Writer 0.1.12 requires SDK 0.18.0. Page pieces retain canonical paragraph/story/byte
identity and use the existing preferred-page caret mechanism. Row handles on
fragments and whole-table scaling on fragmented tables are suppressed to avoid
writing physical piece sizes into source rows. Intact resize edits preserve split
permission. See ADR 082 and engine TABLE-ROW-CONTINUATIONS.md; nested flow remains open.

## Cell options increment (2026-12-07)

Writer 0.1.14 requires SDK 0.19.0 after its public model/layout extension. All
static consumers rebuild. same_ink compares derived PlacedRun.inline_scale as a
paint input, so fit-only changes invalidate retained tiles. Existing cell source,
selection/context APIs and FLTK widget/theme ownership remain unchanged.
See ADR 088 for native fit semantics and interoperability limits.

## Package alignment: writer 0.1.15 / SDK 0.20.2

Source installed-engine discovery and exported find_dependency now consistently require SDK 0.20.2. The former 0.19.0 requirement rejected the new 0.20 SDK under its SameMinorVersion policy. This is a package/dependency correction, not a second engine or widget API change; normal source and installed consumers retain the same targets.

## Consistent outline SDK consumers

The public style-value extension requires engine 0.21.0 and writer 0.2.0. All static source/installed consumers must rebuild together. The host also requires fontchooser 0.2.1 for reliable native mouse acceptance. Normal configuration remains offline. Native test builds additionally provide typelior-docx-render using existing codec/font/layout/render modules; it does not add a production document engine.

## Mixed selection SDK boundary

Engine 0.22 adds canonical mixed-block selection commands and ordered paragraph
insertion. Writer 0.3 routes document selection/geometry to that authority. All
static consumers rebuild together; recovery/DOCX wire formats are unchanged.
The host adds core-only block-selection contracts and a serial native Ctrl+A/
physical-drag regression without private document fixtures.

## Contextual spacing qualification (2026-12-09)

Installed find_dependency now consistently requires engine 0.23.0, matching source discovery and the aggregate ABI of writer 0.5.0. This prevents a different-minor engine SDK from satisfying widget discovery accidentally.

## Installed hyperlink ABI (2026-12-09)

Exported dependency discovery requires engine 0.24.0, matching source discovery and writer 0.6 static object code. Older paragraph aggregates must not satisfy this package.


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

Installed discovery now requires turjan-docengine 0.29, matching writer 0.11 and
DocumentState.notes. Component forwarding and target aliases remain unchanged.
A stale installed SDK must fail discovery instead of mixing static ABI versions.

## Managed endnote profile (2026-12-10)

Package discovery forwards the existing requested components to SDK 0.30, matching writer 0.12 endnote behavior. No new target/dependency or public wrapper is introduced.

## Managed footnote profile (2026-12-10)

Installed discovery requires SDK 0.31, matching writer 0.13 footer behavior. Component
forwarding and exported targets remain unchanged; stale SDK discovery must fail.


## DOCX note parts and authored markers (2026-12-10, SDK 0.32)

Installed discovery requires SDK 0.32, matching writer 0.14 static values. Component forwarding/exported targets remain unchanged.


## Header/image integration

Installed consumers require SDK 0.33 so they cannot compile header/image-aware adapters against older struct layouts.


Writer 0.16 exports an explicit SDK 0.34 dependency, matching its public/retained geometry ABI. Source and installed consumers must resolve the same SDK minor profile; package discovery must not retain the older 0.33 requirement.


## Book page stories (Windows profile qualified)

Installed paged-view consumers discover SDK 0.35 so footer roles and retained frame rectangles match the compiled widget ABI.


## Structured-report compatibility (implementation in qualification)

Discover the required SDK 0.36 model/geometry ABI for installed consumers; no implicit dependency download or GUI engine coupling is introduced.

## Equal-width column delivery

SDK 0.37 / writer 0.19 require rebuilt consumers for authored column metadata and retained input geometry. Column conversion/layout modules remain in the headless engine; independent synthetic model/native/OPC tests remain in Typelior. Normal configuration adds no downloads or dependencies.

SDK 0.37.1 / writer 0.19.1 pin the Word-reference column-flow correction; rebuilt source and installed consumers must use the corrected paginator.


## Scientific document delivery

Writer 0.20.0 requires SDK 0.38.0 for the extended formula/image/style ABI. No new UI dependency is introduced; all static consumers must rebuild.


## Margin-relative sidebar increment

The installed writer resolves SDK 0.39.0 so old static consumers cannot accidentally use the new frame model with earlier public headers.


## SDK 0.40 / writer 0.22

Matching static rebuilds are required for new paragraph fill/spacing and derived publication/measurement data. Engine core owns document_index; layout owns paragraph_cache. Host CTest adds independent repeated-image/paragraph fixtures, cold-versus-cached phase measurement and serial owned native event-to-flush checks. Installed consumers require the same SDK generation; normal configuration adds no downloads.


## Immediate input ABI (SDK 0.41 / writer 0.23)

Matching static consumer rebuilds are required for shared registry/page storage
and private derived flow checkpoints. The installed engine includes shared_vector.h;
local paragraph patching and flow checkpoints remain private implementation modules.
The host adds cold-versus-incremental inline-flow qualification and a test-only
actual-application typing probe with explicit isolated recovery. No new dependency
or normal-build download is introduced.

Writer 0.24 requires SDK 0.42 in the installed find_dependency as well as the source build, because TableProperties has the new placement value. Older static libraries are ABI incompatible.
