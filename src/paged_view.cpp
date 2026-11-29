// SPDX-License-Identifier: LGPL-3.0-or-later
#include "fltk_writer/paged_view.h"
#include "fltk_writer/render.h"
#include <FL/Fl.H>
#include <FL/Fl_Scrollbar.H>
#include <FL/Fl_Window.H>
#include <FL/fl_draw.H>
#include <algorithm>
#include <cmath>
#include <list>

namespace fltk_writer {
namespace {
constexpr int border = 18, gap = 20, tile_size = 256, bar = 16;
constexpr std::size_t cache_limit = 16 * 1024 * 1024;
}
struct Fl_Paged_Writer_View::Data {
    struct Canvas : Fl_Widget {
        Data& data;
        Canvas(int x, int y, int w, int h, Data& owner) : Fl_Widget(x, y, w, h), data(owner) {}
        void draw() override;
        int handle(int event) override;
    };
    struct Tile {
        std::size_t page;
        int x, y, width, height;
        RasterImage raster;
        std::unique_ptr<Fl_RGB_Image> image;
    };
    Fl_Paged_Writer_View& view;
    std::shared_ptr<LayoutSession> session;
    std::shared_ptr<const LayoutResult> layout;
    TextEditor editor;
    bool editable = true, reveal = false, blink = true;
    double blink_time = 0;
    std::optional<Hit> caret_hint;
    std::optional<double> goal_x;
    Canvas* canvas;
    Fl_Scrollbar* horizontal;
    Fl_Scrollbar* vertical;
    PageRenderer renderer;
    double zoom = 1, device = 1, sx = 0, sy = 0;
    bool dark = false, dragging = false;
    Anchor drag_anchor{};
    std::list<std::unique_ptr<Tile>> tiles; // Front is most recently used.
    std::size_t bytes = 0;
    std::string failure;
    std::string pending_label = "Laying out document...";

    // Register transient selection before creating children; FLTK alone owns them.
    Data(Fl_Paged_Writer_View& owner, std::shared_ptr<LayoutSession> input)
        : view(owner), session(std::move(input)), editor(session->document()) {
        canvas = new Canvas(view.x(), view.y(), std::max(1, view.w() - bar), std::max(1, view.h() - bar), *this);
        horizontal = new Fl_Scrollbar(view.x(), view.y() + view.h() - bar, view.w() - bar, bar);
        horizontal->type(FL_HORIZONTAL);
        vertical = new Fl_Scrollbar(view.x() + view.w() - bar, view.y(), bar, view.h() - bar);
        auto callback = [](Fl_Widget*, void* context) {
            auto& data = *static_cast<Data*>(context);
            data.view.scroll_to(data.horizontal->value(), data.vertical->value());
        };
        horizontal->callback(callback, this);
        vertical->callback(callback, this);
    }
    double scale() const { return zoom * 96 / 1440.; }
    double page_width() const { return layout ? layout->document->page.width * scale() : 0; }
    double page_height() const { return layout ? layout->document->page.height * scale() : 0; }
    double content_width() const { return std::max(double(canvas->w()), page_width() + 2 * border); }
    double content_height() const { return layout ? 2 * border + layout->pages.size() * (page_height() + gap) - gap : 0; }
    bool current() const { return layout && layout->document == session->document()->snapshot(); }
    void clear_cache() { tiles.clear(); bytes = 0; }
    std::optional<Hit> caret() const;
    void ensure_caret();
    void moved();
    void navigate(int key, bool extend, bool control);


    // Keep scroll positions in logical pixels; the raster device scale only affects
    // sampling. The practical scrollbar range is checked before integer conversion.
    void geometry() {
        const double width = content_width(), height = content_height();
        if (width > 1000000000 || height > 1000000000) throw std::length_error("Viewport extent exceeds scrollbar range");
        sx = std::clamp(sx, 0., std::max(0., width - canvas->w()));
        sy = std::clamp(sy, 0., std::max(0., height - canvas->h()));
        horizontal->value(static_cast<int>(sx), canvas->w(), 0, static_cast<int>(std::ceil(width)));
        vertical->value(static_cast<int>(sy), canvas->h(), 0, static_cast<int>(std::ceil(height)));
        canvas->redraw();
    }

    // Page-aligned tiles survive scrolling and never allocate an entire zoomed page.
    // FLTK receives high-resolution image data with a separate logical drawing size.
    Tile& tile(std::size_t page, int x, int y, int width, int height) {
        auto found = std::find_if(tiles.begin(), tiles.end(), [&](const auto& t) {
            return t->page == page && t->x == x && t->y == y && t->width == width && t->height == height;
        });
        if (found != tiles.end()) {
            tiles.splice(tiles.begin(), tiles, found);
            return **tiles.begin();
        }
        auto value = std::make_unique<Tile>();
        value->page = page; value->x = x; value->y = y; value->width = width; value->height = height;
        value->raster = renderer.rasterize(*layout, page, x / scale(), y / scale(),
            static_cast<int>(std::ceil(width * device)), static_cast<int>(std::ceil(height * device)), scale() * device);
        value->image = std::make_unique<Fl_RGB_Image>(value->raster.rgb.data(), value->raster.width, value->raster.height, 3);
        value->image->scale(width, height, 0, 1);
        const auto size = value->raster.rgb.size();
        while (!tiles.empty() && bytes + size > cache_limit) {
            bytes -= tiles.back()->raster.rgb.size();
            tiles.pop_back();
        }
        bytes += size;
        tiles.push_front(std::move(value));
        return **tiles.begin();
    }
};

// Preserve bidi/wrap ambiguity from a click while it still belongs to this result.
std::optional<Hit> Fl_Paged_Writer_View::Data::caret() const {
    if (!current()) return {};
    const auto at = editor.selection().last.position;
    if (caret_hint && caret_hint->page < layout->pages.size()) {
        const auto& lines = layout->pages[caret_hint->page].lines;
        if (caret_hint->line < lines.size()) {
            const auto& line = lines[caret_hint->line];
            if (caret_hint->stop < line.carets.size() && line.paragraph == at.paragraph &&
                line.carets[caret_hint->stop].byte_offset == at.byte_offset) return caret_hint;
        }
    }
    for (std::size_t page = 0; page < layout->pages.size(); ++page)
        for (std::size_t line = 0; line < layout->pages[page].lines.size(); ++line) {
            const auto& value = layout->pages[page].lines[line];
            if (value.paragraph != at.paragraph) continue;
            for (std::size_t stop = 0; stop < value.carets.size(); ++stop)
                if (value.carets[stop].byte_offset == at.byte_offset) return Hit{at, page, line, stop};
        }
    return {};
}

// Reveal only the current caret; pending full layout never guesses new geometry.
void Fl_Paged_Writer_View::Data::ensure_caret() {
    const auto hit = caret();
    if (!hit) return;
    const auto& line = layout->pages[hit->page].lines[hit->line];
    const auto rect = view.page_rectangle(hit->page);
    const double x = rect.x + line.carets[hit->stop].x * scale();
    const double y = rect.y + line.top * scale();
    double nx = sx, ny = sy;
    if (x < canvas->x() + 8) nx -= canvas->x() + 8 - x;
    if (x > canvas->x() + canvas->w() - 8) nx += x - (canvas->x() + canvas->w() - 8);
    if (y < canvas->y() + 8) ny -= canvas->y() + 8 - y;
    if (y + line.height * scale() > canvas->y() + canvas->h() - 8)
        ny += y + line.height * scale() - (canvas->y() + canvas->h() - 8);
    reveal = false;
    view.scroll_to(nx, ny);
}
void Fl_Paged_Writer_View::Data::moved() {
    blink = true; reveal = true; caret_hint.reset();
    canvas->redraw();
    view.do_callback();
}

// Vertical movement uses stored physical x; horizontal logical grapheme movement
// remains available while layout is pending. No stale line geometry is consumed.
void Fl_Paged_Writer_View::Data::navigate(int key, bool extend, bool control) {
    Fl::compose_reset(); editor.break_group();
    if (key == FL_Left || key == FL_Right) {
        editor.move_horizontal(key == FL_Left ? -1 : 1, extend);
        goal_x.reset(); moved(); return;
    }
    auto range = editor.selection();
    Position at = range.last.position;
    if (control && (key == FL_Home || key == FL_End)) {
        const auto state = session->document()->snapshot();
        const auto& blocks = find_story(*state, body_story).blocks;
        const auto& paragraph = find_paragraph(*state, key == FL_Home ? blocks.front().id : blocks.back().id);
        at = {paragraph.id, key == FL_Home ? 0 : paragraph.text.size()};
    } else {
        auto hit = caret();
        if (!hit) return;
        const auto& line = layout->pages[hit->page].lines[hit->line];
        if (key == FL_Home || key == FL_End) {
            at = {line.paragraph, key == FL_Home ? line.first : line.last};
            goal_x.reset();
        } else {
            if (!goal_x) goal_x = line.carets[hit->stop].x;
            auto page = hit->page, row = hit->line;
            if (key == FL_Up) {
                if (row) --row;
                else if (page) { --page; row = layout->pages[page].lines.size() - 1; }
            } else {
                if (row + 1 < layout->pages[page].lines.size()) ++row;
                else if (page + 1 < layout->pages.size()) { ++page; row = 0; }
            }
            const auto& next = layout->pages[page].lines[row];
            hit = hit_test(*layout, page, *goal_x, next.top + next.height / 2);
            at = hit->at;
            editor.select({extend ? range.first : Anchor{at}, {at}});
            moved(); caret_hint = hit; return;
        }
    }
    editor.select({extend ? range.first : Anchor{at}, {at}});
    moved();
}

// Child widgets belong to the FLTK group; Data owns only non-widget resources.
Fl_Paged_Writer_View::Fl_Paged_Writer_View(int x, int y, int width, int height,
    std::shared_ptr<LayoutSession> session, const char* label) : Fl_Group(x, y, width, height, label) {
    if (!session) { end(); throw std::invalid_argument("Paged view requires a session"); }
    data_ = std::make_unique<Data>(*this, std::move(session));
    end();
    resizable(nullptr);
    Fl::add_timeout(.03, tick, this);
}
Fl_Paged_Writer_View::~Fl_Paged_Writer_View() { Fl::remove_timeout(tick, this); }
std::shared_ptr<LayoutSession> Fl_Paged_Writer_View::session() const noexcept { return data_->session; }
std::shared_ptr<const LayoutResult> Fl_Paged_Writer_View::layout() const noexcept {
    return data_->current() ? data_->layout : nullptr;
}
double Fl_Paged_Writer_View::zoom() const noexcept { return data_->zoom; }
double Fl_Paged_Writer_View::scroll_x() const noexcept { return data_->sx; }
double Fl_Paged_Writer_View::scroll_y() const noexcept { return data_->sy; }
std::size_t Fl_Paged_Writer_View::cached_bytes() const noexcept { return data_->bytes; }
bool Fl_Paged_Writer_View::dark_workspace() const noexcept { return data_->dark; }
void Fl_Paged_Writer_View::dark_workspace(bool dark) { data_->dark = dark; data_->canvas->redraw(); }
std::string Fl_Paged_Writer_View::error() const { return data_->failure.empty() ? data_->session->error() : data_->failure; }
bool Fl_Paged_Writer_View::editable() const noexcept { return data_->editable; }
void Fl_Paged_Writer_View::editable(bool value) { data_->editable = value; data_->editor.break_group(); data_->canvas->redraw(); }
TextEditor& Fl_Paged_Writer_View::editor() noexcept { return data_->editor; }
void Fl_Paged_Writer_View::pending_label(std::string text) { data_->pending_label = std::move(text); data_->canvas->redraw(); }
void Fl_Paged_Writer_View::focus_editor() { data_->canvas->take_focus(); }
void Fl_Paged_Writer_View::select_all() { data_->editor.select_all(); data_->moved(); }
void Fl_Paged_Writer_View::insert_text(std::string_view text) {
    if (!data_->editable) throw std::logic_error("View is read-only");
    data_->editor.insert(text); data_->moved();
}

// FLTK owns native clipboard conversion and asynchronous delivery. Clipboard 0
// is available to isolated tests; normal application commands use clipboard 1.
void Fl_Paged_Writer_View::copy_selection(int clipboard) {
    if (clipboard != 0 && clipboard != 1) throw std::invalid_argument("Clipboard must be 0 or 1");
    const auto text = data_->editor.selected_text();
    if (text.size() > 0x7fffffff) throw std::length_error("Selection exceeds clipboard API");
    if (!text.empty()) Fl::copy(text.data(), static_cast<int>(text.size()), clipboard);
    data_->editor.break_group();
}
void Fl_Paged_Writer_View::cut_selection(int clipboard) {
    if (!data_->editable) return;
    copy_selection(clipboard);
    data_->editor.insert(""); data_->moved();
}
void Fl_Paged_Writer_View::paste(int clipboard) {
    if (clipboard != 0 && clipboard != 1) throw std::invalid_argument("Clipboard must be 0 or 1");
    if (data_->editable) { data_->editor.break_group(); Fl::paste(*data_->canvas, clipboard); }
}


// Zoom changes only the viewport transform/cache. It never requests a new layout.
void Fl_Paged_Writer_View::zoom(double factor) {
    if (!std::isfinite(factor) || factor < .25 || factor > 4) throw std::invalid_argument("Zoom must be between 25% and 400%");
    const auto ratio = factor / data_->zoom;
    data_->zoom = factor;
    data_->sx *= ratio; data_->sy *= ratio;
    data_->clear_cache();
    data_->geometry();
}
void Fl_Paged_Writer_View::fit_width() {
    if (data_->current()) zoom(std::clamp((data_->canvas->w() - 2. * border) * 1440. / (96 * data_->layout->document->page.width), .25, 4.));
}
void Fl_Paged_Writer_View::scroll_to(double x, double y) {
    if (!std::isfinite(x) || !std::isfinite(y)) throw std::invalid_argument("Scroll coordinates must be finite");
    data_->sx = x; data_->sy = y; data_->geometry();
}

// Polling transfers only immutable results. Invalidate stale geometry immediately,
// before another click can apply coordinates from an earlier document revision.
void Fl_Paged_Writer_View::refresh() {
    auto result = data_->session->result();
    if (!result) { data_->canvas->redraw(); return; }
    if (result != data_->layout) {
        data_->layout = std::move(result);
        data_->failure.clear();
        data_->clear_cache();
        if (data_->layout) data_->editor.normalize_selection();
        data_->caret_hint.reset();
        data_->geometry();
    }
}
void Fl_Paged_Writer_View::tick(void* context) {
    auto& view = *static_cast<Fl_Paged_Writer_View*>(context);
    try {
        view.refresh();
        if (view.data_->current() && view.data_->reveal) view.data_->ensure_caret();
        const auto now = std::chrono::steady_clock::now().time_since_epoch();
        const double seconds = std::chrono::duration<double>(now).count();
        if (seconds - view.data_->blink_time > .5) {
            view.data_->blink_time = seconds;
            view.data_->blink = !view.data_->blink;
            if (Fl::focus() == view.data_->canvas) view.data_->canvas->redraw();
        }
    }
    catch (const std::exception& error) { view.data_->failure = error.what(); view.data_->canvas->redraw(); }
    Fl::repeat_timeout(.03, tick, context);
}

// Explicit child placement avoids proportional scrollbar stretching on resize.
void Fl_Paged_Writer_View::resize(int x, int y, int width, int height) {
    Fl_Widget::resize(x, y, width, height);
    data_->canvas->resize(x, y, std::max(1, width - bar), std::max(1, height - bar));
    data_->horizontal->resize(x, y + height - bar, std::max(1, width - bar), bar);
    data_->vertical->resize(x + width - bar, y, bar, std::max(1, height - bar));
    data_->geometry();
    redraw();
}

// The public screen/page transform is the single inverse used by painting, hit
// testing and selection. Inter-page gaps deliberately have no text position.
PageRectangle Fl_Paged_Writer_View::page_rectangle(std::size_t page) const {
    if (!data_->current() || page >= data_->layout->pages.size()) throw std::out_of_range("No current page");
    return {data_->canvas->x() + (data_->content_width() - data_->page_width()) / 2 - data_->sx,
            data_->canvas->y() + border + page * (data_->page_height() + gap) - data_->sy,
            data_->page_width(), data_->page_height()};
}
std::optional<Hit> Fl_Paged_Writer_View::hit_at(double x, double y) const {
    if (!std::isfinite(x) || !std::isfinite(y) || !data_->current() || x < data_->canvas->x() || y < data_->canvas->y() ||
        x >= data_->canvas->x() + data_->canvas->w() || y >= data_->canvas->y() + data_->canvas->h()) return {};
    const auto index = std::floor((y - data_->canvas->y() + data_->sy - border) / (data_->page_height() + gap));
    if (index < 0 || index >= data_->layout->pages.size()) return {};
    const auto page = static_cast<std::size_t>(index);
    const auto rect = page_rectangle(page);
    if (x < rect.x || x >= rect.x + rect.width || y < rect.y || y >= rect.y + rect.height) return {};
    return hit_test(*data_->layout, page, (x - rect.x) / data_->scale(), (y - rect.y) / data_->scale());
}

// Selection movement changes transient metadata, never authored history.
void Fl_Paged_Writer_View::select(TextRange range) {
    if (!data_->current()) throw std::logic_error("Selection requires current layout");
    data_->editor.select(range);
    data_->blink = true;
    data_->reveal = true;
    data_->caret_hint.reset();
    data_->canvas->redraw();
}
TextRange Fl_Paged_Writer_View::selection() const { return data_->editor.selection(); }
ParagraphId Fl_Paged_Writer_View::selected_paragraph() const { return selection().last.position.paragraph; }

// Paragraph navigation reuses canonical line positions; the selection remains local.
void Fl_Paged_Writer_View::select_paragraph(ParagraphId id) {
    if (!data_->current()) throw std::logic_error("Navigation requires current layout");
    for (std::size_t page = 0; page < data_->layout->pages.size(); ++page) {
        for (const auto& line : data_->layout->pages[page].lines) {
            if (line.paragraph != id) continue;
            select({{{id, 0}}, {{id, 0}}});
            scroll_to(0, border + page * (data_->page_height() + gap) + line.top * data_->scale() - 20);
            return;
        }
    }
    throw std::out_of_range("Unknown body paragraph");
}

// Only intersecting pages/tiles are sampled. Paper remains white in dark mode;
// selection is a transient overlay and never enters the bitmap/PDF document output.
void Fl_Paged_Writer_View::Data::Canvas::draw() {
    fl_push_clip(x(), y(), w(), h());
    fl_color(data.dark ? fl_rgb_color(40, 43, 48) : fl_rgb_color(222, 226, 231));
    fl_rectf(x(), y(), w(), h());
    try {
        const auto screen_scale = window() ? std::clamp(double(Fl::screen_scale(window()->screen_num())), 1., 4.) : 1.;
        if (screen_scale != data.device) { data.device = screen_scale; data.clear_cache(); }
        if (data.current()) {
            const auto first = static_cast<std::size_t>(std::max(0., std::floor((data.sy - border) / (data.page_height() + gap))));
            for (auto page = first; page < data.layout->pages.size(); ++page) {
                const auto rect = data.view.page_rectangle(page);
                if (rect.y >= y() + h()) break;
                const int px = static_cast<int>(std::round(rect.x)), py = static_cast<int>(std::round(rect.y));
                const int pw = static_cast<int>(std::ceil(rect.width)), ph = static_cast<int>(std::ceil(rect.height));
                fl_color(fl_rgb_color(130, 135, 142)); fl_rect(px - 1, py - 1, pw + 2, ph + 2);
                const int tx = std::max(0, (x() - px) / tile_size) * tile_size;
                const int ty = std::max(0, (y() - py) / tile_size) * tile_size;
                for (int row = ty; row < ph && py + row < y() + h(); row += tile_size) {
                    for (int col = tx; col < pw && px + col < x() + w(); col += tile_size) {
                        auto& tile = data.tile(page, col, row, std::min(tile_size, pw - col), std::min(tile_size, ph - row));
                        tile.image->draw(px + col, py + row);
                    }
                }
            }
            const auto range = data.editor.selection();
            const auto boxes = selection_boxes(*data.layout, range);
            fl_color(fl_rgb_color(70, 120, 210));
            for (const auto& box : boxes) {
                const auto rect = data.view.page_rectangle(box.page);
                fl_rect(static_cast<int>(std::round(rect.x + box.x * data.scale())),
                        static_cast<int>(std::round(rect.y + box.y * data.scale())),
                        std::max(1, static_cast<int>(std::ceil(box.width * data.scale()))),
                        std::max(1, static_cast<int>(std::ceil(box.height * data.scale()))));
            }
            if (data.editable && Fl::focus() == this) {
                if (const auto hit = data.caret()) {
                    const auto& line = data.layout->pages[hit->page].lines[hit->line];
                    const auto rect = data.view.page_rectangle(hit->page);
                    const auto cx = static_cast<int>(std::round(rect.x + line.carets[hit->stop].x * data.scale()));
                    const auto cy = static_cast<int>(std::round(rect.y + line.top * data.scale()));
                    const auto height = std::max(1, static_cast<int>(std::ceil(line.height * data.scale())));
                    const auto caret_range = data.editor.selection();
                    if (data.blink && caret_range.first.position.paragraph == caret_range.last.position.paragraph &&
                        caret_range.first.position.byte_offset == caret_range.last.position.byte_offset) {
                        fl_color(FL_BLACK); fl_line(cx, cy, cx, cy + height);
                    }
                    fl_set_spot(FL_HELVETICA, height, cx, cy + height, 1, height, window());
                }
            }
        } else {
            auto message = data.view.error();
            if (message.empty()) message = data.pending_label;
            fl_color(data.dark ? FL_WHITE : FL_BLACK); fl_font(FL_HELVETICA, 14);
            fl_draw(message.c_str(), x() + 20, y() + 30);
        }
        if (!data.failure.empty()) {
            fl_color(FL_RED); fl_font(FL_HELVETICA, 14);
            fl_draw(data.failure.c_str(), x() + 20, y() + 30);
        }
    } catch (const std::exception& error) {
        data.failure = error.what();
        fl_color(FL_RED); fl_font(FL_HELVETICA, 14);
        fl_draw(data.failure.c_str(), x() + 20, y() + 30);
    }
    fl_pop_clip();
}

// Mouse coordinates travel through the same inverse transform exposed to hosts.
// Dragging across page gaps keeps the last valid endpoint; text input is later work.
int Fl_Paged_Writer_View::Data::Canvas::handle(int event) {
    try {
        if (event == FL_FOCUS || event == FL_UNFOCUS) {
            data.editor.break_group(); Fl::compose_reset();
            if (event == FL_UNFOCUS) fl_reset_spot();
            data.blink = true; redraw(); return 1;
        }
        if (event == FL_PASTE) {
            if (data.editable && Fl::event_text() && Fl::event_length() > 0) {
                data.editor.insert(std::string_view(Fl::event_text(), Fl::event_length()));
                data.moved();
            }
            return 1;
        }
        if (event == FL_KEYDOWN) {
            int erase_bytes = 0;
            if (Fl::compose(erase_bytes)) {
                if (data.editable) {
                    data.editor.compose(std::string_view(Fl::event_text(), Fl::event_length()), static_cast<std::size_t>(erase_bytes));
                    data.moved();
                }
                return 1;
            }
            const auto key = Fl::event_key();
            const bool control = Fl::event_state(FL_CTRL) != 0;
            const bool shift = Fl::event_state(FL_SHIFT) != 0;
            if (control && key == 'c') { data.view.copy_selection(); return 1; }
            if (control && key == 'x') { data.view.cut_selection(); return 1; }
            if (control && key == 'v') { data.view.paste(); return 1; }
            if (control && key == 'a') { data.editor.select_all(); data.moved(); return 1; }
            if (data.editable && control && (key == 'z' || key == 'y')) {
                data.editor.break_group(); Fl::compose_reset();
                if (key == 'y' || shift) data.session->document()->redo(); else data.session->document()->undo();
                data.moved(); return 1;
            }
            if (data.editable && key == FL_BackSpace) { data.editor.erase_backward(); data.moved(); return 1; }
            if (data.editable && key == FL_Delete) { data.editor.erase_forward(); data.moved(); return 1; }
            if (data.editable && (key == FL_Enter || key == FL_KP_Enter)) {
                if (shift) data.editor.soft_break(); else data.editor.insert("\n");
                data.moved(); return 1;
            }
            if (data.editable && key == FL_Tab && !control && !shift) { data.editor.insert("\t"); data.moved(); return 1; }
            if (key == FL_Left || key == FL_Right || key == FL_Up || key == FL_Down || key == FL_Home || key == FL_End) {
                data.navigate(key, shift, control); return 1;
            }
        }
        if (event == FL_PUSH && Fl::event_button() == FL_LEFT_MOUSE) {
            take_focus();
            Fl::compose_reset(); data.editor.break_group(); data.goal_x.reset();
            if (auto hit = data.view.hit_at(Fl::event_x(), Fl::event_y())) {
                data.drag_anchor = {hit->at}; data.dragging = true;
                data.view.select({Fl::event_state(FL_SHIFT) ? data.editor.selection().first : data.drag_anchor, data.drag_anchor});
                data.drag_anchor = data.editor.selection().first;
                data.caret_hint = hit;
                data.view.do_callback();
            }
            return 1;
        }
        if (event == FL_DRAG && data.dragging) {
            if (auto hit = data.view.hit_at(Fl::event_x(), Fl::event_y())) {
                data.view.select({data.drag_anchor, {hit->at}});
                data.caret_hint = hit;
                data.view.do_callback();
            }
            return 1;
        }
        if (event == FL_RELEASE) { data.dragging = false; return 1; }
        if (event == FL_MOUSEWHEEL) {
            if (Fl::event_state(FL_CTRL)) data.view.zoom(std::clamp(data.zoom * std::pow(1.1, -Fl::event_dy()), .25, 4.));
            else data.view.scroll_to(data.sx + 40 * Fl::event_dx(), data.sy + 40 * Fl::event_dy());
            return 1;
        }
        if (event == FL_KEYDOWN && (Fl::event_key() == FL_Page_Down || Fl::event_key() == FL_Page_Up)) {
            data.view.scroll_to(data.sx, data.sy + (Fl::event_key() == FL_Page_Down ? h() * .9 : -h() * .9));
            return 1;
        }
    } catch (const std::exception& error) { data.failure = error.what(); redraw(); return 1; }
    return Fl_Widget::handle(event);
}
} // namespace fltk_writer
