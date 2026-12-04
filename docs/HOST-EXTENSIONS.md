# Host extension contract: Typelior and Anathrion

Status: required integration design, not an implemented extension API. The current
page view has editor selection/hit_at/current layout but no public overlay/menu
provider hooks yet. This contract prevents word-processor chrome or clinical policy
from being embedded in the reusable widget. Implementation follows a real two-host
fixture; do not freeze unused callback types in advance.

## Responsibilities

Turjan owns UTF-8 positions, stable identities, snapshots, edit/range rebasing and
layout geometry. fltk-writer owns native drawing, coordinate conversion, clipped
overlays, hit routing, pointer capture and editor interaction. The host owns the
meaning of a marker, actions, tooltips, icons, menus, encrypted persistence and
permissions. Typelior's ribbon, recovery and font picker are host compositions, not
requirements for embedding the editor in Anathrion. No default patient/temp store.

## Fully replaceable context menus

The host must be able to request default editing actions, augment them, replace the
entire menu or deliberately suppress it. Returning no additional commands must be
distinguishable from suppressing the default menu. Support mouse invocation and
keyboard Menu/Shift+F10. Supply immutable invocation context: snapshot/revision,
current selection, hit paragraph/story/object/marker, read-only state, page position
and logical/screen coordinates. A right click inside a selection must preserve it;
outside it, caret/selection policy must be explicit, not an accidental left click.
Keyboard invocation anchors at the current caret/selection.

Replacement includes presentation, not just command contents: a host may handle
the invocation itself and show its own native menu, richer popup or context panel.
The view must not require every host action to be an item in a fixed Fl_Menu_Button.

Host captions/commands remain host-owned; the widget does not identify clinical
actions by translated labels or native menu indexes. Execute actions through the
same owner-thread command path as toolbar/macros. Check the captured revision and
marker/selection before authoring: a menu's nested event loop may outlive edits.
Read-only mode still permits inspection/copy and host information actions, while
document mutations remain prohibited. Dismissal authors nothing.

## Interactive markers and custom drawing

Marker keys are stable host identities attached to tracked document ranges or
objects, never cached byte/pixel offsets. Decide explicitly whether each marker is
host metadata, a transient view decoration or authored document content. Persistent
review/comments and exportable annotations need a canonical model/storage policy;
arbitrary view overlays must not silently enter DOCX/PDF or change document styles.

If an interactive control reserves text-flow space, represent it as an anchored/
inline semantic object with explicit layout support. Painting an overlapping view
control is not a substitute for authored object geometry or export semantics.

Required hooks support host drawing behind text and above content/selection,
including margin indicators, range highlights, glyph underlines, badges and handles.
The view supplies clipped page/canvas geometry and zoom/DPI transforms, current
snapshot/layout and palette context. Hosts can convert text ranges to current
rectangles without duplicating pagination. During pending/stale layout, retain the
old picture if useful but disable geometry-dependent marker interaction.

Pointer routing must distinguish ignored, handled and captured interactions. Hosts
need hover/tooltips/cursors, clicks, double clicks, drag/capture, cancellation on
Escape/focus loss/hide and context invocation on the actual marker. A handled marker
click must not also move the editor caret or start text selection. Define overlap/
z-order and hit priority relative to selection handles, embedded objects and links.
Hit/draw callbacks borrow current context only; none retain raw widget/layout
pointers after return. Host drawing is GUI-thread-only and must not mutate the
document or run modal IO. Mutating actions use validated commands after hit routing.

## Lifetime, invalidation and acceptance

Host registrations need scoped detach or an explicit borrowed-owner lifetime.
Destroying either view/host closes menus, cancels captured drags and releases all
callbacks; independent views keep separate hover/selection/overlay state. Shared
semantic markers rebase through the document command path. Targeted old/new overlay
bounds must be damaged rather than refreshing the complete document per hover.
No host GUI callback is invoked by layout/export workers.

Before claiming support, add a synthetic host fixture with two independent views:

- Replace/suppress/augment menus, mouse and keyboard invocation, preserve selection,
  dismiss without revision changes, reject stale actions and respect read-only mode.
- Draw/hit overlapping markers at multiple zoom/DPI/scroll values and in cells;
  handle clicks/drags/tooltips without accidental text edits or selection changes.
- Rebase ranges through insert/erase/split/undo; reject pending layout hits; detach
  while a menu/drag is active and verify independent view state and bounded redraw.
- Verify overlays stay absent from canonical PDF/checkpoints unless explicitly
  represented as authored content; never access patient data in qualification.

These are tracked implementation requirements, not completed roadmap checkmarks.

## Structural table interaction, 0.1.3

The paged view exposes tracked cell/row/column/table selections, themed overlays,
gutter gestures and a replaceable GUI-thread table-context callback. Turjan 0.10
owns clear/format/history and aligned/indented geometry; hosts own menus/dialogs.
Rebuild static consumers. See [contracts, workflow and remaining scope](adr/067-structural-table-selection.md).
