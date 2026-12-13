# Headless formatting consumer build

Build inside writer tests or independently against installed fltk-writer 0.24.1
COMPONENTS formatting. Link only fltk-writer::formatting; canonical engine core and
Unicode dependency propagate transitively. No GUI discovery is needed, even when
the installed SDK also contains native views. A fresh standalone configure with
CMAKE_DISABLE_FIND_PACKAGE_FLTK=ON guards this boundary. CTest fails on actual
contract errors in Release and uses a bounded 15-second timeout.

Standalone discovery additionally rejects imported FLTK/layout/renderer targets;
source-subdirectory tests may share those with the surrounding widget build.
