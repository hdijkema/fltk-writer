# Installed-package consumer

This is a separate CMake project with no add_subdirectory/source-tree include paths.
It finds the installed core, or COMPONENTS view with WRITER_CONSUMER_WITH_VIEW=ON.
The same source then tests exported target names, transitive static Unicode/thread
linkage and the optional FLTK dependency. CTest runs the linked program; view mode
requires a display. It is not installed or included in the library's build graph.
