# ABI inspection companion

The script drives the shared version of the same upstream C ABI independently of
the static C++ probe. `load_abi` declares all ctypes signatures; `take` copies
buffer data and releases its Rust owner in a `finally` block. `call` uses Python's
JSON parser rather than a second hand-written serialization format.

`functional` checks a real inverse and redo, a batch that partially applies then
fails, comment and insertion-revision DOCX roundtrips, and unchanged exact-byte
save. These are synthetic fixtures, not a claim of general Word compatibility.
All document owners are freed even on assertions. No handle is shared concurrently.

`measure` creates 10/100/1000 paragraphs, lays out once, then measures three local
insert-plus-pageCount operations. These timings include JSON/FFI and full SDK
layout. They are exploratory single-process samples on a busy Windows workstation,
not release performance budgets. Output contains raw samples and medians.

On Windows `memory_counters` calls GetProcessMemoryInfo with declared pointer and
structure sizes. It reports working set/peak/private bytes for the entire Python
host, including the loaded engine and earlier allocations. It is not engine-only
memory or the C++ executable's memory. Other systems return no memory measurement.

Licensing: the owner-approved project grant is now LGPL-2.0-only WITH FLTK-exception.
Only the attribution header changes; behavior and API contracts remain unchanged.
See docs/LICENSING.md for third-party boundaries.
