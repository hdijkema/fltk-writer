# Component build and installation

The default project builds C++20 fltk-writer::core and optionally
fltk-writer::view. The core links utf8proc and the standard platform thread target;
the view links FLTK 1.4.5. Neither target links Rust, Qt, a browser or an AI provider.
find_package uses explicit installed dependencies with developer-local hints;
configuration never downloads source or tools. Explicit package paths take priority.

BUILD_VIEW=OFF removes the FLTK lookup/target. Examples/tests default on only for
a top-level checkout. NATIVE_TESTS is opt-in because a display is required. Model
contracts run headlessly; the example/native tests draw real FLTK windows briefly.
PNG support is a native-test dependency only, not a dependency of the view library.

Separate core/view export sets permit installed headless consumers to load only
the core. Public headers install separately; companion designs remain in source.
The generated config/version files and license directory are installed together.
The old OpenDoc poc remains a separate experiment and is not part of this build.
Version 0.1 is experimental; package version compatibility is bounded by minor.
Windows/MSVC is verified; other systems are intended targets, not tested claims.

The core also compiles src/style.cpp and installs style.h, which document.h includes.

The core compiles fields.cpp and installs fields.h for semantic field evaluation;
no layout/font/GUI dependency is added. Metadata scenarios live in Typelior.

Unicode qualification update: utf8proc 2.12.0/data 18.0.0 is required by the package
and exposed read-only through unicode_version(). Runtime data version and existing
grapheme cases are checked without changing authored UTF-8 or coordinate semantics.
See ADR-025 for upstream conformance and installed-consumer evidence.

The core now compiles structure.cpp/structure_edit.cpp and installs structure.h.
FLTK_WRITER_BUILD_SHAPING defaults OFF. When enabled, it discovers an explicitly
installed HarfBuzz, builds a separate fltk-writer::shaping archive, installs shaping.h
and exports a separate target set. Core/view-only package discovery never requests
HarfBuzz. The component config imports that dependency only for COMPONENTS shaping.

FLTK_WRITER_BUILD_LAYOUT defaults OFF and implies shaping. The separate layout
archive uses installed FriBidi/UniBreak plus core/shaping, exports layout.h and its
own target set, and installs FindFriBidi.cmake. Normal core/view/shaping-only
package discovery does not request these paragraph dependencies. Dependency
provisioning stays explicit and outside ordinary build configuration.

Unicode SDK discovery supports both a workspace-local dependencies directory and the shared devel/dependencies directory one level above zc5. The FLTK SDK remains sibling-relative.

## Step 3.2 targets

BUILD_PAGED_VIEW implies BUILD_RENDERER, which implies BUILD_LAYOUT/SHAPING.
All remain OFF by default in the component. Renderer links only the explicit
WriterCairo SDK target and layout; paged-view adds FLTK. Each has its own export
set/header. Layout also compiles layout_session.cpp and installs its public header.
Core-only requests remain independent of optional SDK discovery. The static Cairo
find module and upstream notices install with the optional package; there is no
implicit download. Installed viewport and renderer scenarios live in Typelior.

## Step 4.1 core commands

Core also compiles text_editor.cpp and installs text_editor.h. Document's grouped
publication/checkpoint import and TextEditor have no new external dependency.
The separate headless/core-only installed consumer remains valid; SQLite/CSS
application adapters live in Typelior. Native editing integration tests remain in
Typelior's installed viewport project.
