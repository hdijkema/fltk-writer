// SPDX-License-Identifier: LGPL-2.0-only WITH FLTK-exception
#pragma once
#include "fltk_writer/layout_session.h"
#include "fltk_writer/text_editor.h"
#include <FL/Fl_Group.H>
#include <optional>
#include <functional>

namespace fltk_writer {
struct ContentContext {
    Snapshot state;
    turjan::Position at;
    int x,y; // Window-local logical coordinates; snapshot owns all queried data.
};
struct TableContext {
    Snapshot state;
    ObjectId table;
    StoryId cell;
    std::optional<TableCellRange> selection;
    int x,y; // Window-local logical coordinates; callback runs on the GUI thread.
};
struct PageRectangle { double x, y, width, height; }; // Absolute FLTK logical pixels.

// goal: Display canonical pages with independent scroll, zoom and text selection.
// pre: All widget operations on the FLTK/Document owner thread. Parent owns the
//      widget; it shares its session/document. Editing is enabled by default.
// result: Native page editing, tracked selection, keyboard/compose/clipboard and zoom.
// internals: Publish local layout immediately; cache bounded page-aligned tiles
//            within 16 MiB per view. Retain the last picture while pending, then
//            damage changed glyph ink/overlays only; interaction needs current layout.
//            Inherited selection_color() supplies the themed selection background;
//            FLTK contrast chooses its text color. Neither changes authored output.
class Fl_Paged_Writer_View : public Fl_Group {
public:
    Fl_Paged_Writer_View(int x, int y, int width, int height,
                        std::shared_ptr<LayoutSession> session, const char* label = nullptr);
    ~Fl_Paged_Writer_View() override;
    std::shared_ptr<LayoutSession> session() const noexcept;
    // Current geometry only; null while pending even though the old page stays visible.
    std::shared_ptr<const LayoutResult> layout() const noexcept;
    // 1.0 = 96 logical pixels/inch. Range .25..4; invalid values throw unchanged.
    double zoom() const noexcept;
    void zoom(double factor);
    void fit_width();
    void scroll_to(double x, double y); // Clamped logical pixels; finite values only.
    double scroll_x() const noexcept;
    double scroll_y() const noexcept;
    void dark_workspace(bool dark); // Paper/content remain unchanged.
    bool dark_workspace() const noexcept;
    // Screen-only paragraph/LF/tab/space/cell-end markers; default off, view-local.
    // Owner-thread only. Retained geometry, document/history, selection, scroll,
    // normal renderer/PDF and the page-tile cache are unchanged by this toggle.
    void formatting_marks(bool visible);
    bool formatting_marks() const noexcept;
    // Null in page gaps, outside the canvas or while current layout is pending.
    std::optional<Hit> hit_at(double x, double y) const;
    PageRectangle page_rectangle(std::size_t page) const;
    // Endpoints must be current body/cell/note editing boundaries in one story. Selection is a tracked
    // live range; view callbacks fire on mouse changes, not document mutations.
    // Explicit placement clears the previous physical arrow-navigation goal.
    // The next across-line key starts from this caret; document/history is unchanged.
    void select(TextRange range);
    TextRange selection() const;
    ParagraphId selected_paragraph() const;
    void select_paragraph(ParagraphId paragraph);
    bool editable() const noexcept;
    void editable(bool enabled);
    TextEditor& editor() noexcept; // Owner-thread commands; refresh redraws published edits.
    void insert_text(std::string_view text); // Same command boundary as native input/paste.
    ObjectId insert_table(std::size_t rows, std::size_t columns); // Body/cell caret; atomic split/insertion and first-cell reveal.
    void remove_table(); // Current cell's table; read-only rejects; shared undo restores it.
    void insert_table_row(bool after); // Cell context; enter new row, reveal and notify.
    void insert_table_column(bool after); // Cell context; enter new column, reveal and notify.
    void remove_table_row(); // Cell context; neighbor reveal, exact undo; read-only rejects.
    void remove_table_column(); // Last band removes the table; ownership stays in engine.
    // Set preferred physical widths (or empty for automatic). Read-only rejects;
    // one atomic history entry, unchanged text selection, no implicit scrolling.
    void set_table_column_widths(ObjectId table, const std::vector<Twips>& widths);
    // Structural selection is view-local and survives model history through IDs.
    void select_table(TableSelectionKind kind);
    void select_cells(ObjectId table,StoryId first,StoryId last,TableSelectionKind kind=TableSelectionKind::cells);
    std::optional<TableCellRange> table_selection() const;
    void clear_table_selection();
    // Host owns the entire context menu, labels and workflows. Empty disables it;
    // replace freely for embedding. Invoked for right-click/Menu/Shift-F10 in cells.
    void table_context_menu(std::function<void(Fl_Paged_Writer_View&,const TableContext&)> handler);
    // Request a host-owned modeless formatting toolbar after a corner-handle
    // click, or immediately before its table context menu. Empty disables it.
    // Selection is established first; no callback follows a move/cancel gesture.
    void table_toolbar(std::function<void(Fl_Paged_Writer_View&,const TableContext&)> handler);
    // Replace content menus for embedding. Invoked at current hit geometry before
    // table fallback; return true when handled. No implicit selection change.
    // A copied callback runs synchronously on the GUI thread; an empty callback
    // restores table-only behavior. Do not retain references to callback arguments.
    void context_menu(std::function<bool(Fl_Paged_Writer_View&,const ContentContext&)> handler);
    // Ctrl+left click activates a canonical link only through this host callback.
    // The widget never opens a URI. Plain click selects text; no callback means
    // ordinary input. The supplied link value is owned for the synchronous call.
    void hyperlink_activation(std::function<void(Fl_Paged_Writer_View&,const turjan::HyperlinkSpan&)> handler);
    void merge_cells(); // One canonical edit; read-only rejects before mutation.
    void split_cell(std::size_t rows,std::size_t columns); // Exactly one owner.
    // Split before selected/caret row, or join compatible next sibling. One
    // canonical history edit; read-only rejects. No host database/menu policy.
    ObjectId split_table();
    void join_table();
    // Selected root cells or caret cell; one history step, readonly rejects.
    void align_cells_vertically(turjan::CellVerticalAlignment alignment);
    // Selected logical rows, otherwise caret cell rows; one Undo, readonly rejects.
    void set_row_height(turjan::TableRowHeight height);
    // Current selected rows (or table): minimum equal to their tallest resolved row.
    // Current table content fit/window fit: intrinsic canonical fonts or parent width.
    // All commands are readonly-checked, preflighted and one atomic Undo.
    void distribute_rows();
    void auto_fit_table(bool contents);
    void copy_selection(int clipboard = 1);
    void cut_selection(int clipboard = 1);
    void paste(int clipboard = 1); // FLTK delivers FL_PASTE to the owned canvas.
    void focus_editor();
    void select_all();
    void pending_label(std::string text); // Host-translated pending-layout message, copied.
    std::size_t cached_bytes() const noexcept;
    std::string error() const;
    void refresh(); // Nonblocking poll, also called by the widget's scoped timer.
    void resize(int x, int y, int width, int height) override;
private:
    struct Data;
    std::unique_ptr<Data> data_;
    static void tick(void* context);
};
} // namespace fltk_writer
