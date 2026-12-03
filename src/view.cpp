// SPDX-License-Identifier: LGPL-2.0-only WITH FLTK-exception
#include "fltk_writer/view.h"
#include <FL/Fl.H>
#include <FL/fl_draw.H>
#include <algorithm>
#include <stdexcept>
#include <utility>

namespace fltk_writer {

// The widget owns a subscription, never the FLTK parent or another widget.
Fl_Writer_View::Fl_Writer_View(int x, int y, int width, int height,
                             std::shared_ptr<Document> document, const char* label)
    : Fl_Widget(x, y, width, height, label), document_(std::move(document)) {
    if (!document_) throw std::invalid_argument("Writer view requires a document");
    snapshot_ = document_->snapshot();
    selected_ = snapshot_->paragraphs.front()->id;
    box(FL_DOWN_BOX);
    color(FL_BACKGROUND2_COLOR);
    selection_color(FL_SELECTION_COLOR);
    labelsize(15);
    connection_ = document_->observe(changed, this);
}

int Fl_Writer_View::visible_rows() const noexcept {
    return std::max(1, (h() - Fl::box_dh(box())) / row_height());
}

// Notifications do no layout or document mutation; FLTK redraws on its own thread.
void Fl_Writer_View::changed(void* context, const Change& change) noexcept {
    auto& view = *static_cast<Fl_Writer_View*>(context);
    view.snapshot_ = change.after;
    const auto& paragraphs = view.snapshot_->paragraphs;
    const auto selected = std::find_if(paragraphs.begin(), paragraphs.end(),
        [&](const auto& paragraph) { return paragraph->id == view.selected_; });
    if (selected == paragraphs.end()) view.selected_ = paragraphs.front()->id;
    view.first_ = std::min(view.first_, paragraphs.size() - 1);
    view.redraw();
}

// Programmatic navigation changes this view only, leaving document/undo untouched.
void Fl_Writer_View::select_paragraph(ParagraphId id) {
    const auto& paragraphs = snapshot_->paragraphs;
    const auto found = std::find_if(paragraphs.begin(), paragraphs.end(),
        [id](const auto& paragraph) { return paragraph->id == id; });
    if (found == paragraphs.end()) throw std::out_of_range("Unknown paragraph id");
    const auto index = static_cast<std::size_t>(found - paragraphs.begin());
    selected_ = id;
    if (index < first_) first_ = index;
    if (index >= first_ + static_cast<std::size_t>(visible_rows()))
        first_ = index - static_cast<std::size_t>(visible_rows()) + 1;
    redraw();
}

// This initial viewport displays paragraph rows. LF soft breaks are shown as a
// space in this diagnostic projection; the canonical paragraph retains its LF.
void Fl_Writer_View::draw() {
    draw_box();
    const int left = x() + Fl::box_dx(box());
    const int top = y() + Fl::box_dy(box());
    const int width = std::max(0, w() - Fl::box_dw(box()));
    const int height = std::max(0, h() - Fl::box_dh(box()));
    fl_push_clip(left, top, width, height);
    fl_font(labelfont(), labelsize());
    for (std::size_t i = first_; i < snapshot_->paragraphs.size(); ++i) {
        const int row = static_cast<int>(i - first_);
        const int yrow = top + row * row_height();
        if (yrow >= top + height) break;
        const auto& paragraph = *snapshot_->paragraphs[i];
        const bool selected = paragraph.id == selected_;
        if (selected) {
            fl_color(selection_color());
            fl_rectf(left, yrow, width, row_height());
        }
        fl_color(fl_contrast(labelcolor(), selected ? selection_color() : color()));
        auto text = paragraph.text;
        std::replace(text.begin(), text.end(), '\n', ' ');
        fl_draw(text.c_str(), left + 8, yrow + labelsize() + 4);
    }
    fl_pop_clip();
    if (Fl::focus() == this) draw_focus();
}

// Mouse/arrow navigation is local view state. Editing remains in the host's
// command controls until the actual text-layout/caret layer is implemented.
int Fl_Writer_View::handle(int event) {
    if (event == FL_FOCUS || event == FL_UNFOCUS) { redraw(); return 1; }
    if (event == FL_PUSH && Fl::event_button() == FL_LEFT_MOUSE) {
        take_focus();
        const int row = (Fl::event_y() - y() - Fl::box_dy(box())) / row_height();
        if (row >= 0 && first_ + static_cast<std::size_t>(row) < snapshot_->paragraphs.size()) {
            select_paragraph(snapshot_->paragraphs[first_ + static_cast<std::size_t>(row)]->id);
            do_callback();
        }
        return 1;
    }
    if (event == FL_MOUSEWHEEL) {
        const auto next = static_cast<std::int64_t>(first_) + 3LL * Fl::event_dy();
        first_ = static_cast<std::size_t>(std::clamp<std::int64_t>(next, 0,
            static_cast<std::int64_t>(snapshot_->paragraphs.size() - 1)));
        redraw();
        return 1;
    }
    if (event == FL_KEYDOWN && (Fl::event_key() == FL_Up || Fl::event_key() == FL_Down)) {
        const auto& paragraphs = snapshot_->paragraphs;
        const auto selected = std::find_if(paragraphs.begin(), paragraphs.end(),
            [&](const auto& paragraph) { return paragraph->id == selected_; });
        auto index = selected - paragraphs.begin();
        index += Fl::event_key() == FL_Up ? -1 : 1;
        index = std::clamp<std::ptrdiff_t>(index, 0, static_cast<std::ptrdiff_t>(paragraphs.size() - 1));
        select_paragraph(paragraphs[static_cast<std::size_t>(index)]->id);
        do_callback();
        return 1;
    }
    return Fl_Widget::handle(event);
}
} // namespace fltk_writer
