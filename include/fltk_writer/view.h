// SPDX-License-Identifier: LGPL-2.0-only WITH FLTK-exception
#pragma once
#include "fltk_writer/document.h"
#include <FL/Fl_Widget.H>

namespace fltk_writer {

// goal: Inspect one shared document with an independent paragraph selection/scroll.
// pre: Construct, use and destroy on the FLTK/document owner thread; document is
//      non-null. FLTK's parent owns the widget; the widget shares its Document.
// result: Read-only diagnostic paragraph view, not a paginated rich-text editor.
// internals: A scoped observer replaces an immutable snapshot and requests redraw;
//            draw paints visible rows. Text shaping/pagination is not implemented.
class Fl_Writer_View : public Fl_Widget {
public:
    Fl_Writer_View(int x, int y, int width, int height,
                   std::shared_ptr<Document> document, const char* label = nullptr);
    std::shared_ptr<Document> document() const noexcept { return document_; }
    ParagraphId selected_paragraph() const noexcept { return selected_; }
    // Select an existing ID and scroll it into view; unknown IDs throw unchanged.
    void select_paragraph(ParagraphId id);
    int handle(int event) override;
protected:
    void draw() override;
private:
    static void changed(void* context, const Change& change) noexcept;
    int row_height() const noexcept { return labelsize() + 10; }
    int visible_rows() const noexcept;
    std::shared_ptr<Document> document_;
    Snapshot snapshot_;
    ParagraphId selected_ = 0;
    std::size_t first_ = 0;
    Connection connection_;
};
} // namespace fltk_writer
