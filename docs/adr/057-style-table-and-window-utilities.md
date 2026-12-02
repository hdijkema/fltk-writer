# ADR-057: Stable native style cells and window utilities

Date: 2026-12-02. Status: implemented; qualification in Typelior QUALITY.

Hover and resize exposed drift/stale paint in the new style pane. A reproducer
confirmed that adding four pixels to Fl_Scroll's recalculated origin fed back on
every refresh. Native per-row widgets/manual geometry were the wrong composition
for this list. Another strict paint test found that Panel::draw cleared the whole
dock background before updating only damaged children.

Make or Reuse Open Source: reuse FLTK Fl_Table and extend the existing fltk-cell
drawers with a native menu-arrow and non-upscaling borrowed image renderer. Keep
style semantics in the host adapter, exact preview fonts in resource-only private
samples, and geometry/hits in the native table. Fix generic child-damage handling
in fltk-dock 0.2.1 rather than forcing full app/document redraws. No new framework
or document model is introduced.

Reuse the Anathrion/Penthario window-placement policies in independent fltk-utils
with FLTK/preferences only. This belongs outside docking. Typelior chooses normal
preference access and ignores cancelled-close reasons for editing windows; modal
dialog/menu Escape remains native. Preserve normal bounds on maximize and key UI
rectangles by monitor/work geometry plus DPI. Existing other applications are not
silently migrated. Document/checkpoint formats are unchanged.

Focused native regression compares partial/full pixels, actual cell/menu hits,
hover/scroll/drag cancel, moves/resizes/float/redock, two themes, previews, four DPI
scales and 1000 styles with constant native widget count. Source/installed component
consumers qualify exports. Real multi-monitor hardware changes, non-Windows,
accessibility and full Word parity remain unqualified.
