# Visible table frame and seam calculation

Rows on one physical page accumulate per-table bounds, primary/terminal status
and clipped extents. Nested frames are resolved from pointer proximity. Outer
row/column gutters locate visible canonical seams; logical-pixel offsets stay
constant with zoom. The source engine alone validates/publishes structural edits.
No font measurement, IO or document mutation occurs here. The installed native
table-controls consumer drives these calculations through the public widget,
checking zoom, source selection, insertion, nested/RTL mapping and Undo.

Selection pointers use immutable 16x16 RGBA artwork owned by a function-local
Cursors value. Its pixel arrays outlive the Fl_RGB_Image wrappers; only the GUI
thread requests these images. The view copies an image into its native cursor
only when entering/changing selection kind. Selection arrows are distinct from
resize arrows, and leaving/canceling restores the regular native cursor.

Frame resolution prioritizes an actual corner target, then nested interior, then
nearest outer frame. The view retains an already hovered nested seam target so a
child plus in parent padding stays reachable. Seam lookup chooses the nearest
visible source boundary and suppresses hidden merged-cell separators.
