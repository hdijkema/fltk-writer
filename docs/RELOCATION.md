# Workspace relocation, 2026-11-28

The widget repositories now live under `C:/devel/zc5/FLTK`; Anathrion remains its
sibling `C:/devel/zc5/Anathrion`. Shared external SDKs stay in
`C:/devel/dependencies`. Relative sibling component discovery remains valid.

Anathrion's four local component defaults now use `../FLTK`. Writer also considers
the still-shared dependency root for utf8proc. Typelior's optional Word capture
Python default has one extra parent directory. Maintained developer commands and
Word macro defaults use the new paths. No Word capture was launched for this move.

Existing CMake build trees embed absolute source paths. Their active configurations
were regenerated with `cmake --fresh`, preserving selected original project/kit
options. The static Release FLTK SDK was rebuilt/reinstalled from its unchanged
downloaded source so generated FLTK include paths refer to the new location.
Fixtures, Word references and source checkouts were retained. Historical experiment
builds are not all regenerated; archived research dependency inventories retain
their original capture paths; do not reuse an old cache merely by editing strings.

Windows x64 Release relocation checks passed before the new 3.2 work:

| Configuration | CTest result |
| --- | --- |
| CSS native / calendar / cell | 2/2, 3/3, 2/2 |
| Toolbar / dock | 1/1 each |
| Writer component / headless / shaping / layout | 3/3, 1/1, 1/1, 1/1 |
| Installed writer core / view / layout-SDK core consumers | 1/1 each |
| Typelior source / installed / model / shaping / layout | 5/5, 5/5, 2/2, 1/1, 5/5 |
| Anathrion development / Qt Creator Release | 9/9, 4/4 |
| Shared libunibreak source wrapper after relocation | 6/6 |

Anathrion's Qt Creator Debug configuration was regenerated, not compiled/tested.
The exact per-build logs/original cache inventory remain under ignored
`build/relocation`. Earlier MSBuild intermediate metadata can report relocation
warnings; successful build/test results are recorded separately from those warnings.
No patient/key/database, device or database-admin workflow was used for validation.
Release qualification on another machine and other platforms remains open.
