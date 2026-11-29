# Native widget build and compatibility

Build only view.cpp/paged_view.cpp, diagnostic example and native contracts.
Acquire turjan-docengine from its checkout or installed package. Legacy feature
flags map to engine requests and aliases, without a second core archive. INTERFACE compatibility targets add wrapper headers and link canonical engine
targets without creating another archive. Installed engine imports are global so
parent source consumers can use the same dependency targets.

Widgets own their include directory and link turjan dependencies. FLTK/Objective-C++
discovery is restricted to GUI requests. Exports contain widgets only; compatibility
headers forward to independently installed engine headers. No application storage,
engine implementation or network provisioning is added here.
