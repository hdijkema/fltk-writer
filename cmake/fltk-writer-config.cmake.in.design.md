# Installed package contract

find_package(fltk-writer CONFIG REQUIRED) loads core and its utf8proc/thread
dependencies. COMPONENTS view additionally finds FLTK and imports the view target.
Unsupported required components fail through check_required_components. A
core-only installation does not claim to contain a view or install its header.

The file is configured with the actual build's view option and installed next to
both target exports. Dependencies are discovered rather than hardcoded to the
author's SDK paths. No network or dependency build is performed here. Installed
core and view consumers are validated separately to catch export/link failures.

Unicode qualification update: utf8proc 2.12.0/data 18.0.0 is required by the package
and exposed read-only through unicode_version(). Runtime data version and existing
grapheme cases are checked without changing authored UTF-8 or coordinate semantics.
See ADR-025 for upstream conformance and installed-consumer evidence.

The optional shaping component has a separate export set and conditional HarfBuzz
find_dependency. Its build availability is substituted when configuring the package;
a core/view-only consumer does not discover HarfBuzz. The installed shaping consumer
builds without FLTK, exercising the static link dependency from its own project.

Layout component discovery first imports shaping, then its explicit FriBidi and
UniBreak dependencies and the separate layout export. All optional FOUND flags
start false, avoiding stale state from earlier find_package calls. Requesting core
alone from a layout-capable SDK does not import any paragraph or GUI dependency.

## Renderer/paged-view dependency closure

Compute the concrete requested component closure before importing targets:
paged-view -> renderer -> layout -> shaping. Import in dependency order, finding
FLTK only for actual GUI requests and WriterCairo only for rendering requests.
All optional FOUND flags start false; required missing components fail normally.
A core request from the full SDK is tested with every optional dependency disabled.
The package neither builds dependencies nor hardcodes their provisioning paths.
