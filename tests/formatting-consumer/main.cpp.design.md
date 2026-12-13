# Second-host formatting contract

Synthetic two-editor document, no window, files, preferences or external fixtures.
Uses public installed headers/target to apply common/mixed formatting, preserve
another editor selection, Undo/Redo one atomic command, reject an invalid later
target without publication, preserve empty-patch revision, register/reuse a named
preset and parse point values. Explicit runtime checks remain active in Release.
This verifies API independence; native UI, read-only host guards, actual ribbon
composition and physical input remain separate integration qualifications.
