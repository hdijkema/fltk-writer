# ADR-001: Reuse a document engine before developing one

Status: research completed; direction superseded by
[ADR-019](019-native-cpp-component.md) at the owner's request. Date: 2026-11-27.
The text below records the original research decision and remains evidence.

Context: full native word processing includes formats, layout, editing invariants,
review and typography. C++/FLTK is fixed for the frontend, while reusable Rust is
allowed. All essential components must be open source and independently buildable.

Options: whole OpenDoc/WordCraft; selected Rust crates; a bounded upstream extension
or fork; extraction of AbiWord; own C++ engine. The source audit compares concrete
API gaps, paging behavior, licenses and dependencies rather than language alone.

Decision: first prove OpenDoc's existing C ABI with static C++ linking; keep
WordCraft on the shortlist and validate its independent model/layout. Do not write
an independent engine or translate Rust to C++ merely for homogeneity. Prefer C++
at genuinely equivalent quality/integration/maintenance cost. Separate consuming a
stable library from maintaining deep engine changes for professional typography.

Consequences: some build tooling is Rust. Native editor/custom-font exposure is
still real work; the existing SDK is not a complete FLTK editor backend. Phase 0C/D
must price patches and typography before choosing upstream extension vs fork.
AbiWord remains a reference/extraction candidate with coupling/GPL costs, not a
ready LGPL C++ substitute. See [evidence](../research/engine-audit.md).

Revisit after same-corpus editing, book typography and distribution measurements.
