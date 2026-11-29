# ADR-018: Screen ONLYOFFICE/Euro-Office by engine boundary

Status: accepted screening direction; no implementation dependency adopted.
Date: 2026-11-27.

Context: a large C++ core repository can appear to offer a ready C++ alternative
to Rust document engines. The inspected products separate native conversion/
graphics from significant interactive document/model/layout code in sdkjs.

Options: existing Qt/CEF desktop stack, custom FLTK/native-JS host, selected native
subsystems, a C++ port of sdkjs, or source/behavior reference use.

Decision: retain reference/targeted-subsystem reuse. Do not adopt the whole stack
for the FLTK-only GUI or describe its core as a complete isolated C++ editor engine.
The browserless JS/native bridge remains a possible experiment if accepted later;
it is not evidence of a small or already-tested FLTK integration.

Consequences: engine language and GUI language must be assessed separately. C++
porting sdkjs would be a major undertaking. The AGPL sources require a separate
licensing decision from our LGPL component; wrappers/translation do not relicense
source. No paid/proprietary dependency route is proposed.

Evidence and exact versions: [source screening](../research/onlyoffice-eurooffice.md).
Revisit when a concrete native subsystem or interactive-JS-host prototype demonstrates
size, ownership, behavior and acceptable distribution terms.
