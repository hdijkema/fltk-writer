# ADR-045: Installed font resources and canonical style previews

Date: 2026-12-01. Status: implemented and qualified bounded Windows profile.

The initial strict real-face-only policy below is superseded by
[ADR-046](046-missing-font-style-synthesis.md); missing B/I now uses explicit
canonical synthesis while real variants keep priority.

## Problem and Make or Reuse Open Source

Three pinned families are useful for deterministic tests but insufficient for a
word processor. The main style editor also needs direct controls and a trustworthy
preview. Reuse Turjan/HarfBuzz/FreeType/Cairo exact-font infrastructure, FLTK choices/
boxes/checkbuttons, toolbar SVG controls and the CSS tri-state control. Use the
native Windows font API at the application boundary rather than creating a second
font registry/parser or introducing another GUI/document framework. DirectWrite is
an OS service, not an engine dependency or commercial document SDK. No paid
component, cloud runtime, font redistribution or normal-build download is added.

A cross-platform font framework would add dependencies without solving a currently
qualified non-Windows host. Hand-scanning directories/registry would miss OS family
grouping, face selection, per-user installation and variable instances. Discovery
remains replaceable host code; the independent engine's input stays portable exact
bytes/index/coordinates. No fork or new document model is justified for this slice.

| Component | Reuse decision and maintenance boundary |
| --- | --- |
| OS discovery | Compact host-only DirectWrite adapter; no new distributed library or font directory scanner; Windows API compatibility remains host-specific |
| Resource generations and variable coordinates | Extend existing LGPL engine; shared immutable ownership, existing HB/FT/Cairo dependencies, no new engine toolkit/runtime |
| Style composition and preview | Reuse existing LGPL FLTK/toolbar/CSS controls and engine raster; app-owned adapter around an ordinary box, no second text/layout implementation |

Font bytes are loaded on demand, but representative startup/memory/large-document
performance has not been measured. Source/build ownership stays within the three
existing repositories; normal builds remain standalone/offline with explicit SDKs.
Existing dependency notices/licenses remain in force; no licensing grants change.

## Decisions and action flow

Typelior FontCatalog enumerates names once and lazily loads requested real B/I
faces. Bundled names remain first and deterministic smoke keeps OS discovery off.
Windows discovery uses DirectWrite metadata/file streams; unsupported/absent faces
fail explicitly. Real variable axes retain coordinates, excluding static axis
descriptors. FontFace validates axes and HarfBuzz/FreeType apply the same instance
for metrics, ink and PDF.

Home/preset/style commands prepare a private candidate and ensure its used fonts
before authoring. LayoutSession.set_fonts replaces immutable resources, cancels
old work and advances a generation independently of document revision. Jobs retain
their configuration; publication requires snapshot and generation to match. Views,
history and retained old results survive. Static consumers require SDK 0.3.1;
no authored property/schema/codec is changed.

Modify style directly edits font/size/B/I, alignment, spacing and indentation over
the same private draft as nested editors. A canonical synthetic preview shows the
sample and dim neighbors; the Font child also uses canonical output. Main OK
validates actual rendering, then returns save/apply according to the real apply
checkbox. Main/child cancellation preserves authored state. Existing widgets are
composed; no new application-specific reusable widget class is introduced.

## Ownership and limitations

The host GUI thread owns COM discovery and font loads. Immutable bytes/coordinates
cross the worker boundary; no DirectWrite interface enters Turjan. Preview owns
renderer/pixels/image around a parent-owned box and detaches the image before
destruction. Cancel may leave warmed font resources, but authors/persists nothing.

All discovered family names are offered, but not every legacy/multi-file/bitmap or
color format/style is supported. There is no faux B/I, advanced weight/stretch/axis
selector, live catalog refresh or comprehensive fallback/substitution workflow.
Missing fonts in recovery currently cause an explicit startup error. Font files
are not stored/bundled; general embedding-permission policy remains separate work.
Windows is qualified; non-Windows discovery remains unimplemented. Preview content
is fitted synthetic text; gallery thumbnails remain native illustrations. Remaining
effects/style semantics are in the [capability map](../../../typelior/docs/STYLE-CAPABILITIES.md).

## Evidence

Windows/MSVC Release source/installed app suites pass 17/17 each, model 9/9,
layout/independent PDF 9/9, native input/repaint 4/4, engine full/core and installed
core consumer 1/1 each. Actual Home callback selection asserts Arial face identity.
The qualification machine has 281 bundled/OS families. Arial regular/bold/italic/
bold-italic embed as distinct fonts; pypdf verifies Unicode and 12/14/16/18 pt.
Poppler-vs-production RGB mean channel errors are 0.419/255 for Arial and 0.255/255
for Bahnschrift wght=700. Actual main/Font light/dark and Arial captures are reviewed.
Tests use synthetic explicit state, never user recovery, patient data, Word or the
OS clipboard. Results do not prove every font/script/platform, Word compatibility
or representative performance. No new C++ warnings; old relocated-build MSB8028
warnings remain.

## Primary API references

- [DirectWrite font enumeration](https://learn.microsoft.com/en-us/windows/win32/directwrite/font-enumeration)
- [System font collection](https://learn.microsoft.com/en-us/windows/win32/api/dwrite/nf-dwrite-idwritefactory-getsystemfontcollection)
- [Exact face files](https://learn.microsoft.com/en-us/windows/win32/api/dwrite/nf-dwrite-idwritefontface-getfiles)
- [Font stream fragment ownership](https://learn.microsoft.com/en-us/windows/win32/api/dwrite/nf-dwrite-idwritefontfilestream-readfilefragment)
- [Simulation flags](https://learn.microsoft.com/en-us/windows/win32/api/dwrite/nf-dwrite-idwritefont-getsimulations)

Implementation also follows installed Windows SDK dwrite_3.h contracts for face5
coordinates/resource ranges. See [host fonts](../../../typelior/docs/FONTS.md) and
[engine API](../../../../turjan-docengine/API.md) for executable ownership contracts.
