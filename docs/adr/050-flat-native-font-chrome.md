# ADR-050: Flat native appearance and compact font chrome

Date: 2026-12-01. Status: implemented initial profile.

## Make or Reuse Open Source

Reuse FLTK boxes/events/geometry and fltk-css palette/adapters. Add explicit flat
native scheme in fltk-css 0.1.2 while retaining input/menu/scrollbar classes and CSS
wrapper painting. Reuse fltk-ribbon measurement/overflow/parenting with smaller
content in 0.3. No new UI framework, renderer dependency, paid component or fork.

Typelior opts in at startup. Content/group/expanded heights become 64/88/130;
header remains 30. Manual tools and inner nonresizable children must fit. Captions/
launchers align. CSS shades/radii affect chrome only. More pinned MIT Fluent font
artwork uses existing SvgButton and offline hashed embed. Picker stays FLTK-only.

Scheme is process-wide; later Fl::scheme/reload_scheme replaces it. Radio/custom/
title-bar paths remain native. No exact Office appearance claim. Component decisions:
[CSS ADR-002](../../../fltk-css/docs/adr/002-flat-native-scheme.md),
[ribbon ADR-005](../../../fltk-ribbon/docs/adr/005-compact-content-band.md).
Source/installed contracts and actual Typelior captures qualify initial Windows use.
Document appearance/persistence is separate.
