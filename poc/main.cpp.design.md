# Native ABI probe

`main.cpp` is a synthetic integration experiment, not the writer implementation.
It calls the pinned upstream C header from C++20 and links the Rust static archive.
`Document` and `Buffer` are unique owners with upstream deleters; no allocation is
freed across the wrong allocator. `take` copies returned bytes before releasing
the buffer. `write` persists results under the explicit output directory.

The execution chain is spec -> document -> replaceAll -> semantic DOCX -> reopen
-> text comparison -> PDF and PNG. Exceptions end the process with a failing exit
code and retrieve the upstream thread-local diagnostic. All calls are serialized.
No handle escapes the scope. Inputs remain alive for each call.

CTest checks the real native boundary. This does not establish interactive layout
latency, unknown DOCX feature preservation, multiview editing or typography quality.
The current sample uses bundled fonts; a separate book test must register EB Garamond.

Licensing: the owner-approved project grant is now LGPL-2.0-only WITH FLTK-exception.
Only the attribution header changes; behavior and API contracts remain unchanged.
See docs/LICENSING.md for third-party boundaries.
