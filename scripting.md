# Scheme and automation

Scripting uses the document command API. It does not mutate engine structs or
FLTK widgets directly. A macro operates on one document revision and its explicit
range; the active window selection is a separate optional context.

## Make or Reuse Open Source: runtimes

| Runtime | Fit and tradeoff | Licensing/build evidence | Decision |
| --- | --- | --- | --- |
| s7 | Embeddable C interpreter, direct C API, extension-friendly | Actual upstream s7.c/s7.h inspected: 11.9, 2026-11-16, 0BSD; [source](https://cm-gitlab.stanford.edu/bil/s7), hashes below | Strong embedding candidate; local build not yet tested |
| Chibi | Small embedded interpreter, R7RS-small, per-VM heaps; no mandatory external libraries | [Source/build/Windows instructions](https://github.com/ashinn/chibi-scheme), [BSD-style license](https://github.com/ashinn/chibi-scheme/blob/master/COPYING) | Preferred first embedding experiment if standard Scheme is desired |
| CHICKEN | Scheme-to-C plus interpreter/runtime, strong FFI and ecosystem | [Official project](https://www.call-cc.org/), BSD; portable C and Make toolchain | Sound alternative; more build/extension machinery than a minimal macro VM |
| Gambit | Mature interpreter/compiler to C with FFI and threading | [Source](https://github.com/gambit/gambit), [Apache-2.0 license](https://github.com/gambit/gambit/blob/master/LICENSE-2.0.txt); selected release/options still to pin | Alternative if runtime/compiler features justify footprint |

No runtime has been built or benchmarked here. A final runtime choice requires
Windows/Linux/macOS embedding, exception/GC behavior, cancellation, size and a
license inventory. A quiet but stable project is not penalized merely for activity.
No custom Scheme implementation is justified.

The retrieved s7 source provides `s7_init`, `s7_free`, `s7_eval_c_string`, native
function registration and explicit `s7_gc_protect` facilities. Source has MSVC and
MinGW paths; multiprecision GMP is optional and disabled by default. These are
source findings, not a verified Windows build. Retrieved file sizes: s7.c 4,237,877
bytes and s7.h 80,614 bytes. Source hashes:

- s7.c: `64893f84c871274d7b7d0f7a34fb43c937fd3abf9299daf475a5734638c81c57`
- s7.h: `1c596cfa23a94c775379f858cbe10a801d59727a5cb305a6baa167618aed9b8d`

Use official upstream source instead of assuming an arbitrary GitHub mirror is
current. A version/hash is needed because raw master URLs can change.

## Object API and transaction behavior

Expose Document, Range, Paragraph, Table, Style and Comment concepts, plus query,
insert/delete, format and inspect operations. A proposed `with-edit` groups one
macro into one undo transaction. Do not publish Scheme syntax as an existing API
until tested. Reentrant callbacks cannot start conflicting document mutations.
Root Scheme objects across native calls, and keep Rust buffers under Rust ownership.
Finalizers release handles, but deterministic scope cleanup is preferred for large
documents. Invalidation/revision errors become Scheme conditions, not crashes.

Scheme->C++ commands->C ABI->Rust is a viable boundary, with owned values and no
Rust/C++ object pointers exposed to scripts. The layout loop must not invoke a
Scheme callback for every glyph or line. Inspectors and diagnostic hooks can return
batched immutable data; deterministic layout inputs remain explicit.

## Safety and scheduling

Trusted local macros may have documented file/extension access. Untrusted embedded
macros are disabled by default. Hiding document API functions alone is not a secure
sandbox: Scheme runtime IO, FFI, dynamic loading, resource limits and interrupts also
matter. Use process isolation for genuinely untrusted execution if needed. Long
macros must yield/cancel without touching FLTK off-thread or leaving partial edits.
An interrupted transaction rolls back; completed user actions remain recoverable.

## VBA migration

VBA is not the native language. Treat migration as a separate tool: extract source
from compound Office containers -> parse -> analyze references/types/unsupported
constructs -> translate a bounded subset -> emit Scheme plus a report -> verify
behavior against tests. Evaluate [oletools](https://github.com/decalage2/oletools)
and [ANTLR grammars-v4](https://github.com/antlr/grammars-v4) before writing extraction
or parsing code; neither has been adopted or validated here.

Account for ByRef/default properties, variants, indexing, error handling, implicit
conversions, late binding and Word object semantics. Provide optional compatibility
helpers for the subset we can test. Arbitrary COM/ActiveX automation, full VBA and
automatic migration of arbitrary programs are outside the promise. Preserve source
and diagnostics; never execute imported Office macros while opening documents.
