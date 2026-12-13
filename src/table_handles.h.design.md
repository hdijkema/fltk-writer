# Page-local table affordance contract

Private value types describe a visible table frame and canonical insertion seam.
Geometry is in page twips; scale maps fixed logical-pixel hit gutters to those
coordinates. Callers supply a current immutable layout and valid page. Results
borrow no rows and write no document/GUI state. Frames distinguish primary and
terminal occurrences. Insertion indices target source rows/columns, including
RTL mapping; repeated/continued/hidden edges and dimension limits are excluded.
The paged canvas owns display, hit priority, selection, preflight and history.

The private cursor accessor accepts cells/rows/columns and returns process-lifetime
immutable image artwork, borrowed by the GUI thread only. No caller deletes it.
This widget resource is not an engine or public SDK type.
