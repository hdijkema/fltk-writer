# Probe build

This independent CMake project builds only `writer_engine_probe`. `OPENDOC_SOURCE`
selects an immutable research checkout, and `OPENDOC_LIBRARY` selects its already
built static archive. It neither downloads dependencies nor builds a browser GUI.
The caller builds upstream with Cargo first. Windows native link libraries satisfy
Rust's OS dependencies; the resulting executable still uses the system C runtime.

CTest executes the probe with an isolated output path. The build is currently
validated on Windows/MSVC only; Linux and macOS linker settings need separate CI.
This is a probe, not a production package or a public wrapper ABI.
