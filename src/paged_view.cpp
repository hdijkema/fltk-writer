// SPDX-License-Identifier: LGPL-2.0-only WITH FLTK-exception
#include "fltk_writer/paged_view.h"
#include "fltk_writer/render.h"
#include "formatting_marks.h"
#include "table_handles.h"
#include <FL/Fl.H>
#include <FL/Fl_Scrollbar.H>
#include <FL/Fl_Window.H>
#include <FL/fl_draw.H>
#include <algorithm>
#include <cmath>
#include <numeric>
#include <list>
#include <limits>
#ifdef _WIN32
#define NOMINMAX
#include <FL/platform.H>
#endif

namespace fltk_writer {
namespace {
constexpr int border = 18, gap = 20, tile_size = 256, bar = 16;
constexpr std::size_t cache_limit = 16 * 1024 * 1024;
// Tiles already contain physical pixels. FLTK's GDI image cache otherwise adds
// an extra pixel at fractional DPI, stretching ink past the next tile's clip.
struct TileImage final : Fl_RGB_Image {
    using Fl_RGB_Image::Fl_RGB_Image;
private:
    void cache_size_(int& width, int& height) override {
        width = data_w();
        height = data_h();
    }
};
// FLTK 1.4 GDI truncates scaled window positions toward zero. A scrolled tile
// above the window can therefore overlap its positive neighbor by one pixel.
double tile_phase(int position, double density) {
#ifdef _WIN32
    const double physical = position * density;
    const int pixel = static_cast<int>(std::abs(physical) + .001);
    return (physical < 0 ? -pixel : pixel) - physical;
#else
    return 0;
#endif
}
// Match the user's Windows text smoothing preference. Export renderers remain
// grayscale; RGB/BGR LCD sampling belongs only to the opaque physical screen.
TextAntialias display_antialias() {
#ifdef _WIN32
    UINT type = 0, order = 0;
    BOOL enabled = FALSE;
    if (SystemParametersInfoW(SPI_GETFONTSMOOTHING,0,&enabled,0) && enabled &&
        SystemParametersInfoW(SPI_GETFONTSMOOTHINGTYPE,0,&type,0) && type == FE_FONTSMOOTHINGCLEARTYPE &&
        SystemParametersInfoW(SPI_GETFONTSMOOTHINGORIENTATION,0,&order,0))
        return order == FE_FONTSMOOTHINGORIENTATIONBGR ? TextAntialias::subpixel_bgr : TextAntialias::subpixel_rgb;
#endif
    return TextAntialias::grayscale_hinted;
}
struct PixelRectangle {
    int x, y, width, height;
    bool operator==(const PixelRectangle&) const = default;
};
struct Overlay {
    PixelRectangle rectangle;
    bool caret;
    std::size_t page;
    bool operator==(const Overlay&) const = default;
};

// Compare paint inputs, not paragraph IDs/byte positions: editing an earlier line
// can change logical offsets without changing the pixels of a later line.
bool same_ink(const LineBox& a, const LineBox& b) {
    if(a.background!=b.background || a.background_band!=b.background_band) return false;
    if (a.rotation != b.rotation || a.horizontal_clip != b.horizontal_clip || a.top != b.top || a.height != b.height || a.baseline != b.baseline || a.clip_to_line != b.clip_to_line || a.vertical_clip != b.vertical_clip || a.runs.size() != b.runs.size() || a.images!=b.images || a.rules!=b.rules) return false;
    if(a.runs.shares_storage(b.runs)) return true;
    for (std::size_t i = 0; i < a.runs.size(); ++i) {
        const auto& x = a.runs[i];
        const auto& y = b.runs[i];
        if (x.inline_scale != y.inline_scale || x.x != y.x || x.baseline_shift != y.baseline_shift || x.shaped.size != y.shaped.size ||
            x.style != y.style ||
            x.shaped.face.bytes().data() != y.shaped.face.bytes().data() ||
            x.shaped.face.index() != y.shaped.face.index() ||
            x.shaped.glyphs.size() != y.shaped.glyphs.size()) return false;
        for (std::size_t j = 0; j < x.shaped.glyphs.size(); ++j) {
            const auto& p = x.shaped.glyphs[j];
            const auto& q = y.shaped.glyphs[j];
            if (p.id != q.id || p.advance_x != q.advance_x || p.advance_y != q.advance_y ||
                p.offset_x != q.offset_x || p.offset_y != q.offset_y) return false;
        }
    }
    return true;
}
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
        bool selected;
        double phase_x, phase_y;
        std::optional<PixelRectangle> dirty; // Physical pixels within this retained raster.
    };
    Fl_Paged_Writer_View& view;
    std::shared_ptr<LayoutSession> session;
    std::shared_ptr<const LayoutResult> layout;
    TextEditor editor;
    bool editable = true, reveal = false, blink = true;
    double blink_time = 0;
    std::optional<Hit> caret_hint;
    std::optional<std::size_t> caret_page; // Preferred visual occurrence of repeated source text.
    std::optional<double> goal_x;
    Canvas* canvas;
    Fl_Scrollbar* horizontal;
    Fl_Scrollbar* vertical;
    PageRenderer renderer;
    double zoom = 1, device = 1, sx = 0, sy = 0;
    bool dark = false, dragging = false, show_marks = false;
    Anchor drag_anchor{};
    bool cell_dragging=false;
    TableSelectionKind cell_drag_kind=TableSelectionKind::cells;
    std::function<void(Fl_Paged_Writer_View&,const TableContext&)> context_menu;
    std::function<void(Fl_Paged_Writer_View&,const TableContext&)> toolbar;
    std::function<bool(Fl_Paged_Writer_View&,const ContentContext&)> content_context;
    std::function<void(Fl_Paged_Writer_View&,const turjan::HyperlinkSpan&)> activate_link;
    struct TableDrag {
        std::shared_ptr<const LayoutResult> original;
        ObjectId table;
        std::size_t column, page;
        std::vector<Twips> widths;
        int start_x;
        double boundary, top, bottom;
        Twips delta=0, minimum_delta=0, maximum_delta=0;
        enum Kind { column_edge,row_edge,table_corner } kind=column_edge;
        int start_y=0;
        double boundary_y=0,left=0,right=0;
        Twips delta_y=0,minimum_y=0,maximum_y=0;
        std::size_t row=0;
        std::vector<double> heights;
        double horizontal_sign=1;
    };
    std::optional<TableDrag> table_drag;
    struct TableMove {
        std::shared_ptr<const LayoutResult> original;
        detail::TableFrame frame;
        std::size_t page;
        int x,y;
        bool active=false,movable=false;
        ParagraphId before=0;
        TablePlacement placement;
    };
    std::optional<TableMove> table_move;
    std::list<std::unique_ptr<Tile>> tiles; // Front is most recently used.
    std::size_t bytes = 0;
    std::vector<Overlay> overlays;
    std::optional<PixelRectangle> resize_handle;
    struct TableHover {
        std::size_t page;
        detail::TableFrame frame;
        std::optional<detail::TableInsertion> insertion;
        bool operator==(const TableHover&) const = default;
    };
    std::optional<TableHover> table_hover;
    std::optional<TableSelectionKind> selection_pointer;
    RasterPalette selection_palette;
    std::array<unsigned char, 6> selection_colors{};
    bool palette_ready = false;
    std::string failure;
    std::string layout_failure;
    std::string pending_label = "Laying out document...";
    Connection connection; // Disconnect before other Data members are destroyed.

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
    std::optional<Hit> caret();
    void ensure_caret();
    void moved();
    void navigate(int key, bool extend, bool control);
    PageRectangle page_rectangle(std::size_t page) const;
    void damage(PixelRectangle rectangle);
    void update_overlays();
    void replace_layout(std::shared_ptr<const LayoutResult> result);
    void invalidate(std::size_t page, const InkRectangle& ink);
    void draw_tiles(std::size_t page, bool selected = false);
    void update_palette();
    void draw_marks(std::size_t page);
    std::optional<std::pair<std::size_t,LayoutCell>> cell_at(int x,int y) const;
    void context(int x,int y);
    std::optional<std::pair<LayoutCell,TableSelectionKind>> selector_at(int x,int y) const;
    std::optional<TableDrag> table_resize_at(int x,int y,bool prepare=true) const;
    void cancel_table_drag();
    void cancel_table_move();
    void move_table_pointer(int x,int y);
    void finish_table_move();
    void damage_table_guide();
    void update_table_hover(int x,int y);
    void clear_table_hover();
    void damage_table_hover();
    void insert_table_band();


    // Keep scroll positions in logical pixels; the raster device scale only affects
    // sampling. The practical scrollbar range is checked before integer conversion.
    void geometry(bool repaint = true) {
        clear_table_hover();
        const double width = content_width(), height = content_height();
        if (width > 1000000000 || height > 1000000000) throw std::length_error("Viewport extent exceeds scrollbar range");
        const auto old_x = sx, old_y = sy;
        sx = std::clamp(sx, 0., std::max(0., width - canvas->w()));
        sy = std::clamp(sy, 0., std::max(0., height - canvas->h()));
        horizontal->value(static_cast<int>(sx), canvas->w(), 0, static_cast<int>(std::ceil(width)));
        vertical->value(static_cast<int>(sy), canvas->h(), 0, static_cast<int>(std::ceil(height)));
        if (repaint || sx != old_x || sy != old_y) canvas->redraw();
        update_overlays();
    }

    // Page-aligned tiles survive scrolling and never allocate an entire zoomed page.
    // FLTK receives high-resolution image data with a separate logical drawing size.
    Tile& tile(std::size_t page, int x, int y, int width, int height, bool selected) {
        const auto rect = page_rectangle(page);
        const auto phase_x = tile_phase(static_cast<int>(std::round(rect.x)) + x, device);
        const auto phase_y = tile_phase(static_cast<int>(std::round(rect.y)) + y, device);
        auto found = std::find_if(tiles.begin(), tiles.end(), [&](const auto& t) {
            return t->page == page && t->x == x && t->y == y && t->width == width && t->height == height && t->selected == selected &&
                t->phase_x == phase_x && t->phase_y == phase_y;
        });
        if (found != tiles.end()) {
            auto& t=**found;
            if(t.dirty) {
                // Repair only the changed physical strip, retaining its exact
                // page-aligned sampling phase and the original RGB allocation.
                // Keep the original horizontal sampling transform for LCD ink.
                // Diagnostic marks can damage only a fringe of a neighboring
                // line; restore the entire touched tile in that display mode.
                const PixelRectangle r{0,show_marks ? 0 : t.dirty->y,t.raster.width,show_marks ? t.raster.height : t.dirty->height};
                const auto palette=selected ? selection_palette : RasterPalette{};
                auto patch=renderer.rasterize(*layout,page,(x+(phase_x+r.x)/device)/scale(),
                    (y+(phase_y+r.y)/device)/scale(),r.width,r.height,scale()*device,palette);
                for(int row=0;row<r.height;++row)
                    std::copy_n(patch.rgb.data()+std::size_t(row)*r.width*3,std::size_t(r.width)*3,
                        t.raster.rgb.data()+(std::size_t(row+r.y)*t.raster.width+r.x)*3);
                t.image->uncache();t.dirty.reset();
            }
            tiles.splice(tiles.begin(), tiles, found);
            return **tiles.begin();
        }
        auto value = std::make_unique<Tile>();
        value->page = page; value->x = x; value->y = y; value->width = width; value->height = height;
        value->selected = selected;
        value->phase_x = phase_x; value->phase_y = phase_y;
        const auto palette = selected ? selection_palette : RasterPalette{};
        value->raster = renderer.rasterize(*layout, page, (x + phase_x / device) / scale(), (y + phase_y / device) / scale(),
            static_cast<int>(std::ceil(width * device)), static_cast<int>(std::ceil(height * device)), scale() * device, palette);
        value->image = std::make_unique<TileImage>(value->raster.rgb.data(), value->raster.width, value->raster.height, 3);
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

// Transient controls damage only their handles and seam guides, never page ink.
void Fl_Paged_Writer_View::Data::damage_table_hover() {
    if(!table_hover) return;
    const auto& hover=*table_hover;const auto page=page_rectangle(hover.page);
    const auto left=int(std::round(page.x+hover.frame.left*scale())),top=int(std::round(page.y+hover.frame.top*scale()));
    if(hover.frame.primary) damage({left-21,top-21,20,20});
    if(hover.frame.terminal) damage({int(std::round(page.x+hover.frame.right*scale())),int(std::round(page.y+hover.frame.bottom*scale())),11,11});
    if(hover.insertion) {
        const auto& insert=*hover.insertion;
        const int x=int(std::round(page.x+insert.x*scale())),y=int(std::round(page.y+insert.y*scale()));
        damage({x-9,y-9,18,18});
        if(insert.column) damage({x-2,top-2,4,int(std::ceil((hover.frame.bottom-hover.frame.top)*scale()))+4});
        else damage({left-2,y-2,int(std::ceil((hover.frame.right-hover.frame.left)*scale()))+4,4});
    }
}
void Fl_Paged_Writer_View::Data::clear_table_hover() {damage_table_hover();table_hover.reset();}
// Hover scans just the physical page, choosing the innermost source table.
void Fl_Paged_Writer_View::Data::update_table_hover(int x,int y) {
    std::optional<TableHover> next;
    if(current() && x>=canvas->x() && x<canvas->x()+canvas->w() && y>=canvas->y() && y<canvas->y()+canvas->h()) {
        const auto index=std::floor((y-canvas->y()+sy-border)/(page_height()+gap));
        if(index>=0 && index<layout->pages.size()) {
            const auto page=std::size_t(index);const auto rect=page_rectangle(page);
            const auto px=(x-rect.x)/scale(),py=(y-rect.y)/scale();
            if(auto frame=detail::table_frame_at(*layout,page,px,py,22/scale())) {
                next=TableHover{page,*frame,{}};
                if(editable) next->insertion=detail::table_insertion_at(*layout,page,*frame,px,py,scale());
                if(editable && table_hover && table_hover->page==page)
                    if(auto insertion=detail::table_insertion_at(*layout,page,table_hover->frame,px,py,scale()))
                        next=TableHover{page,table_hover->frame,insertion};
            }
        }
    }
    if(next==table_hover) return;
    damage_table_hover();table_hover=std::move(next);damage_table_hover();
}
// A plus authors one revision-checked source insertion after full private
// preflight. Selection moves only after success, into the new canonical owner.
void Fl_Paged_Writer_View::Data::insert_table_band() {
    if(!editable || !current() || !table_hover || !table_hover->insertion) return;
    const auto id=table_hover->frame.table;const auto insertion=*table_hover->insertion;
    const auto checkpoint=session->document()->checkpoint();
    auto apply=[&](Edit& edit) {
        if(insertion.column) edit.insert_table_column(id,insertion.before);
        else edit.insert_table_row(id,insertion.before);
    };
    Document candidate(checkpoint);candidate.edit("Insert table band",apply);(void)session->preview(candidate.snapshot());
    session->document()->edit(checkpoint.state->revision,"Insert table band",apply);
    const auto state=session->document()->snapshot();const auto& table=find_table(*state,id);
    const auto owner=table_cell_at(table,insertion.column ? 0 : insertion.before,insertion.column ? insertion.before : 0);
    const auto& story=find_story(*state,owner);
    for(const auto& block:story.blocks) if(block.kind==BlockKind::paragraph) {editor.select({{{block.id,0}},{{block.id,0}}});break;}
    clear_table_hover();goal_x.reset();moved();reveal=false;
}

// A corner press is selection first. Only a deliberate movement starts a
// source-neutral outline; source placement is committed once, after preflight.
void Fl_Paged_Writer_View::Data::cancel_table_move() {
    if(!table_move) return;
    table_move.reset();dragging=false;cell_dragging=false;canvas->redraw();
    if(view.window()) view.window()->cursor(FL_CURSOR_DEFAULT);
}
void Fl_Paged_Writer_View::Data::move_table_pointer(int x,int y) {
    auto& move=*table_move;
    if(!current() || layout->document!=move.original->document) {cancel_table_move();return;}
    if(!move.active && std::max(std::abs(x-move.x),std::abs(y-move.y))<4) return;
    move.active=true;
    if(!move.movable) return;
    const auto index=std::floor((y-canvas->y()+sy-border)/(page_height()+gap));
    if(index<0 || index>=layout->pages.size()) return;
    const auto page=static_cast<std::size_t>(index);const auto rect=page_rectangle(page);
    const auto& setup=layout->document->page;
    const double width=move.frame.right-move.frame.left,height=move.frame.bottom-move.frame.top;
    const auto maximum_x=double(setup.width-setup.margin_left-setup.margin_right)-width;
    const auto maximum_y=double(setup.height-setup.margin_top-setup.margin_bottom)-height;
    if(maximum_x<0 || maximum_y<0) return;
    move.placement.x=static_cast<Twips>(std::llround(std::clamp((x-rect.x+11)/scale()-setup.margin_left,0.,maximum_x)));
    move.placement.y=static_cast<Twips>(std::llround(std::clamp((y-rect.y+11)/scale()-setup.margin_top,0.,maximum_y)));
    double nearest=1e100;ParagraphId target=0;
    for(const auto& line:layout->pages[page].lines) if(line.story==body_story) {
        const auto distance=std::abs(line.top-(setup.margin_top+move.placement.y));
        if(distance<nearest) {nearest=distance;target=line.paragraph;}
    }
    move.before=target;move.page=page;canvas->redraw();
    if(view.window()) view.window()->cursor(FL_CURSOR_MOVE);
}
void Fl_Paged_Writer_View::Data::finish_table_move() {
    const auto move=*table_move;cancel_table_move();
    if(!current() || layout->document!=move.original->document) return;
    const auto& table=find_table(*layout->document,move.frame.table);
    if(!move.active) {
        if(toolbar) {auto callback=toolbar;callback(view,{layout->document,table.id,table.cells.front(),editor.table_selection(),move.x,move.y});}
        return;
    }
    if(!move.movable || !move.before || !editable) return;
    const auto resolved=table_column_widths(*layout->document,table.id,move.frame.right-move.frame.left);
    std::vector<Twips> widths;double sum=0;Twips previous=0;
    for(auto width:resolved) {sum+=width;const auto edge=static_cast<Twips>(std::llround(sum));widths.push_back(edge-previous);previous=edge;}
    auto apply=[&](Edit& edit) {
        auto properties=table.properties;properties.relative_width=0;properties.alignment=TableAlignment::left;properties.left_indent=0;
        edit.set_table_properties(table.id,properties);edit.set_table_column_widths(table.id,widths);
        edit.move_table(table.id,move.before,move.placement);
    };
    const auto checkpoint=session->document()->checkpoint();Document trial(checkpoint);
    trial.edit("Move table",apply);(void)session->preview(trial.snapshot());
    session->document()->edit(checkpoint.state->revision,"Move table",apply);
    moved();reveal=false;
}

// Exact cell containment avoids interpreting a nearest text hit in the page
// margin as a table action. Nested cells take precedence over their parent.
std::optional<std::pair<std::size_t,LayoutCell>> Fl_Paged_Writer_View::Data::cell_at(int x,int y) const {
    if(!current() || x<canvas->x() || x>=canvas->x()+canvas->w() || y<canvas->y() || y>=canvas->y()+canvas->h()) return {};
    const auto index=std::floor((y-canvas->y()+sy-border)/(page_height()+gap));
    if(index<0 || index>=layout->pages.size()) return {};
    const auto page=static_cast<std::size_t>(index); const auto rect=page_rectangle(page);
    const auto px=(x-rect.x)/scale(),py=(y-rect.y)/scale();
    std::optional<std::pair<std::size_t,LayoutCell>> found;
    for(const auto& cell:layout->pages[page].cells) {
        const auto bounds=visible_vertical_bounds(cell);
        if(px>=cell.left && px<cell.left+cell.width && py>=bounds.top && py<bounds.bottom && (!found || cell.width<found->second.width)) found=std::pair{page,cell};
    }
    return found;
}
// Conventional left/top gutters select rows/columns; the top-left corner selects
// a table. Only current visible page boxes authorize selection, including nesting.
std::optional<std::pair<LayoutCell,TableSelectionKind>> Fl_Paged_Writer_View::Data::selector_at(int x,int y) const {
    if(!current() || x<canvas->x() || x>=canvas->x()+canvas->w() || y<canvas->y() || y>=canvas->y()+canvas->h()) return {};
    const auto index=std::floor((y-canvas->y()+sy-border)/(page_height()+gap));
    if(index<0 || index>=layout->pages.size()) return {};
    const auto page=static_cast<std::size_t>(index); const auto rect=page_rectangle(page);
    const auto px=(x-rect.x)/scale(),py=(y-rect.y)/scale();
    if(auto frame=detail::table_frame_at(*layout,page,px,py,22/scale()); frame && frame->primary &&
        x>=rect.x+frame->left*scale()-20 && x<rect.x+frame->left*scale()-2 && y>=rect.y+frame->top*scale()-20 && y<rect.y+frame->top*scale()-2) {
        for(const auto& cell:layout->pages[page].cells) if(cell.table==frame->table && cell.row==0 && !cell.repeated)
            return std::pair{cell,TableSelectionKind::table};
    }
    std::optional<std::pair<LayoutCell,TableSelectionKind>> found;
    for(const auto& cell:layout->pages[page].cells) {
        const auto bounds=visible_vertical_bounds(cell); if(bounds.bottom<=bounds.top) continue;
        const auto left=rect.x+cell.left*scale(),top=rect.y+cell.top*scale();
        const auto rtl=find_table(*layout->document,cell.table).properties.right_to_left;
        const auto side=rtl ? left+cell.width*scale() : left;
        const bool side_hit=rtl ? x>=side && x<side+9 : x>=side-9 && x<side;
        const bool row=cell.column==0 && side_hit && y>=rect.y+bounds.top*scale() && y<rect.y+bounds.bottom*scale();
        const bool column=cell.row==0 && bounds.top==cell.top && y>=top-9 && y<top && x>=left && x<left+cell.width*scale();
        const auto margins=cell_margins(find_table(*layout->document,cell.table),find_story(*layout->document,cell.story));
        const auto inner=rtl ? left+cell.width*scale()-margins.right*scale() : left+margins.left*scale();
        const auto bottom=rect.y+bounds.bottom*scale();
        const bool lower_corner=y>=std::max(top,bottom-8) && y<bottom-1 &&
            (rtl ? x>left+cell.width*scale()-9 && x<left+cell.width*scale()-1 : x>left+1 && x<left+9);
        bool cell_gutter=lower_corner || y>=top && y<rect.y+bounds.bottom*scale() && (rtl ? x>inner+1.25 && x<left+cell.width*scale()-2 : x>left+2 && x<inner-1.25);
        // Integer event coordinates may round a first caret into the padding.
        // Indented/rotated actual text also takes precedence over cell selection.
        if(cell_gutter) for(const auto& line:layout->pages[page].lines) if(line.story==cell.story) {
            const auto ink=line_bounds(line);
            if(x>=rect.x+ink.x*scale()-1.25 && x<=rect.x+(ink.x+ink.width)*scale()+1.25 &&
                y>=rect.y+ink.y*scale() && y<=rect.y+(ink.y+ink.height)*scale()) {cell_gutter=false;break;}
        }
        if((row || column || cell_gutter) && (!found || cell.width<found->first.width)) found=std::pair{cell,row ? TableSelectionKind::rows : column ? TableSelectionKind::columns : TableSelectionKind::cells};
    }
    return found;
}

// Preserve an existing rectangle when opening a menu within it. A click outside
// it moves the text caret first; the host receives immutable identity/context.
void Fl_Paged_Writer_View::Data::context(int x,int y) {
    if(content_context) if(const auto hit=view.hit_at(x,y)) {
        auto callback=content_context;const auto state=layout->document;
        Fl_Widget_Tracker alive(&view);
        if(callback(view,{state,hit->at,x,y}) || alive.deleted()) return;
    }
    auto found=cell_at(x,y);
    if(!found) if(auto selector=selector_at(x,y)) {
        view.select_cells(selector->first.table,selector->first.story,selector->first.story,selector->second);
        const auto page=std::size_t(std::floor((y-canvas->y()+sy-border)/(page_height()+gap)));
        found=std::pair{page,selector->first};
    }
    if(!found || !context_menu) return;
    const auto& cell=found->second; const auto grid=editor.table_selection();
    const bool inside=grid && grid->table==cell.table && cell.row>=grid->row && cell.row<grid->row+grid->rows && cell.column>=grid->column && cell.column<grid->column+grid->columns;
    const auto text=editor.selection();
    const bool selected_text=!grid && paragraph_story(*layout->document,text.first.position.paragraph)==cell.story &&
        (text.first.position.paragraph!=text.last.position.paragraph || text.first.position.byte_offset!=text.last.position.byte_offset);
    if(!inside && !selected_text) {
        ParagraphId paragraph=0;
        for(const auto& block:find_story(*layout->document,cell.story).blocks) if(block.kind==BlockKind::paragraph) { paragraph=block.id; break; }
        if(const auto hit=view.hit_at(x,y); hit && paragraph_story(*layout->document,hit->at.paragraph)==cell.story) editor.select({{hit->at},{hit->at}});
        else editor.select({{{paragraph,0}},{{paragraph,0}}});
        moved(); reveal=false;
    }
    const TableContext context{layout->document,cell.table,cell.story,editor.table_selection(),x,y};
    auto callback=context_menu;Fl_Widget_Tracker alive(&view);
    if(toolbar) {auto callback=toolbar;callback(view,context);if(alive.deleted()) return;}
    callback(view,context);
}

// Prefer the innermost matching cell edge. Hit tolerance is in logical pixels,
// while dimensions/constraints stay in canonical twips at every zoom/DPI.
// A page fragment is not a logical row height. Whole-table scaling remains
// available only when every source row has intact geometry.
static bool fragmented_table(const LayoutResult& layout,ObjectId id) {
    for(const auto& page:layout.pages) for(const auto& row:page.rows)
        if(row.table==id && (row.continues_before || row.continues_after || row.source_height>0)) return true;
    return false;
}
std::optional<Fl_Paged_Writer_View::Data::TableDrag> Fl_Paged_Writer_View::Data::table_resize_at(int x,int y,bool prepare) const {
    if(!editable || !current() || x<canvas->x() || x>=canvas->x()+canvas->w() || y<canvas->y() || y>=canvas->y()+canvas->h()) return {};
    const auto index=std::floor((y-canvas->y()+sy-border)/(page_height()+gap));
    if(index<0 || index>=layout->pages.size()) return {};
    const auto page=static_cast<std::size_t>(index); const auto rect=page_rectangle(page);
    if(y<rect.y || y>=rect.y+rect.height) return {};
    // A real row_drag cell edge or visible bottom-right corner takes precedence
    // over a vertical separator. Clipped/hidden row edges never authorize edits.
    std::optional<TableDrag> row_drag;
    double inner=std::numeric_limits<double>::max();
    const auto px=(x-rect.x)/scale();
    for(const auto& row:layout->pages[page].rows) {
        if(row.repeated || row.continues_before || row.continues_after || row.source_height>0) continue; // Resize the authored row on its primary occurrence.
        const auto bounds=row.vertical_clip.value_or(VerticalClip{row.top,row.top+row.height});
        if(bounds.bottom<=bounds.top || std::abs(bounds.bottom-row.top-row.height)>.001) continue;
        const auto& table=find_table(*layout->document,row.table);
        const bool corner=row.row+1==table.rows && !fragmented_table(*layout,table.id) && std::abs(x-(rect.x+(row.left+row.width)*scale())-3)<=5 && std::abs(y-(rect.y+(row.top+row.height)*scale())-3)<=5;
        bool edge=false;
        if(px>=row.left && px<row.left+row.width && std::abs(y-(rect.y+(row.top+row.height)*scale()))<=3)
            for(const auto& cell:layout->pages[page].cells)
                if(cell.table==row.table && cell.row+cell.rows==row.row+1 && px>=cell.left && px<cell.left+cell.width) { edge=true; break; }
        if((corner || edge) && row.width<inner) {
            TableDrag drag{layout,table.id,0,page,{},x,row.left+row.width,row.top,row.top+row.height};
            drag.kind=corner ? TableDrag::table_corner : TableDrag::row_edge;
            drag.start_y=y; drag.boundary_y=row.top+row.height; drag.left=row.left; drag.right=row.left+row.width; drag.row=row.row;
            row_drag=std::move(drag); inner=row.width;
        }
    }
    if(row_drag) {
        if(!prepare) return row_drag;
        auto& drag=*row_drag; const auto& table=find_table(*layout->document,drag.table);
        drag.heights=table_row_heights(*layout,table.id);
        const auto body=layout->document->page.height-layout->document->page.margin_top-layout->document->page.margin_bottom;
        if(drag.kind==TableDrag::row_edge) {
            drag.minimum_y=static_cast<Twips>(1-drag.heights[drag.row]);
            drag.maximum_y=static_cast<Twips>(body-drag.heights[drag.row]);
        } else {
            const auto widths=table_column_widths(*layout->document,table.id,drag.right-drag.left);
            const auto minimum=table_column_minimums(*layout->document,table.id);
            double sum=0,min_factor=0;
            for(std::size_t c=0;c<widths.size();++c) { sum+=widths[c]; min_factor=std::max(min_factor,minimum[c]/widths[c]); drag.widths.push_back(static_cast<Twips>(std::llround(widths[c]))); }
            double available=layout->document->page.width-layout->document->page.margin_left-layout->document->page.margin_right;
            for(const auto& parent:layout->document->stories) for(const auto& block:parent.blocks) if(block==Block{BlockKind::table,table.id} && parent.kind==StoryKind::table_cell)
                for(const auto& cell:layout->pages[page].cells) if(cell.story==parent.id) available=cell.width-parent.margins.left-parent.margins.right;
            available-=table.properties.alignment==TableAlignment::left ? table.properties.left_indent : 0;
            drag.minimum_delta=static_cast<Twips>(std::ceil(sum*min_factor-sum)); drag.maximum_delta=static_cast<Twips>(std::floor(available-sum));
            const auto total=std::accumulate(drag.heights.begin(),drag.heights.end(),0.);
            double min_height=0,max_height=body;
            for(auto height:drag.heights) { min_height=std::max(min_height,1./std::max(1.,height)); max_height=std::min(max_height,body/std::max(1.,height)); }
            drag.minimum_y=static_cast<Twips>(std::ceil(total*min_height-total)); drag.maximum_y=static_cast<Twips>(std::floor(total*max_height-total));
        }
        return row_drag;
    }
    std::optional<TableDrag> result;
    std::size_t row=0;
    double smallest=std::numeric_limits<double>::max();
    for(const auto& cell : layout->pages[page].cells) {
        if(cell.width>=smallest) continue;
        const auto& table=find_table(*layout->document,cell.table);
        const auto edge=table.properties.right_to_left ? cell.left : cell.left+cell.width; const auto bounds=visible_vertical_bounds(cell);
        if(bounds.bottom<=bounds.top || std::abs(x-(rect.x+edge*scale()))>4 || y<rect.y+bounds.top*scale() || y>rect.y+bounds.bottom*scale()) continue;
        if(cell.column+cell.columns>=table.columns) continue;
        result=TableDrag{layout,table.id,cell.column+cell.columns-1,page,{},x,edge,cell.top,cell.top+cell.height};
        result->horizontal_sign=table.properties.right_to_left ? -1 : 1;
        row=cell.row;
        // A continued spanning owner starts on an earlier source row. Resolve
        // widths from the logical row physically under this separator hit.
        const auto py=(y-rect.y)/scale();
        for(const auto& logical:layout->pages[page].rows)
            if(logical.table==cell.table && logical.row>=cell.row && logical.row<cell.row+cell.rows && py>=logical.top && py<=logical.top+logical.height) { row=logical.row; break; }
        smallest=cell.width;
    }
    // Hover only needs the hit. Materialize widths and walk nested constraints
    // once on mouse-down, never on every mouse move over a large document.
    if(!result || !prepare) return result;
    auto& drag=*result; const auto& table=find_table(*layout->document,drag.table);
    double extent=0;
    for(const auto& cell:layout->pages[page].cells) if(cell.table==table.id && cell.row<=row && row<cell.row+cell.rows) extent+=cell.width;
    const auto resolved=table_column_widths(*layout->document,table.id,extent);
    double prefix=0; Twips previous=0;
    for(auto width:resolved) { prefix+=width; const auto next=static_cast<Twips>(std::llround(prefix)); drag.widths.push_back(next-previous); previous=next; }
    for(const auto& cell : layout->pages[page].cells) if(cell.table==table.id) {
        const auto bounds=visible_vertical_bounds(cell); if(bounds.bottom<=bounds.top) continue;
        drag.top=std::min(drag.top,bounds.top); drag.bottom=std::max(drag.bottom,bounds.bottom);

    }
    const auto minimum=table_column_minimums(*layout->document,table.id);
    drag.minimum_delta=static_cast<Twips>(std::ceil(minimum[drag.column]))-drag.widths[drag.column];
    drag.maximum_delta=drag.widths[drag.column+1]-static_cast<Twips>(std::ceil(minimum[drag.column+1]));
    if(drag.minimum_delta>0 || drag.maximum_delta<0) return {};
    return result;
}

// Only the transient guide strip is damaged while dragging. The shared document
// and layout remain untouched until release publishes one reversible edit.
void Fl_Paged_Writer_View::Data::damage_table_guide() {
    if(!table_drag) return;
    const auto& drag=*table_drag; const auto rect=page_rectangle(drag.page);
    const auto x=static_cast<int>(std::round(rect.x+(drag.boundary+drag.delta*drag.horizontal_sign)*scale()));
    if(drag.kind!=TableDrag::row_edge) damage({x-2,static_cast<int>(std::floor(rect.y+drag.top*scale())),5,static_cast<int>(std::ceil((drag.bottom-drag.top+std::max<Twips>(0,drag.delta_y))*scale()))+1});
    if(drag.kind!=TableDrag::column_edge) {
        const auto y=static_cast<int>(std::round(rect.y+(drag.boundary_y+drag.delta_y)*scale()));
        damage({static_cast<int>(std::floor(rect.x+drag.left*scale()))-2,y-2,static_cast<int>(std::ceil((drag.right-drag.left+std::max<Twips>(0,drag.delta))*scale()))+5,5});
    }
}
void Fl_Paged_Writer_View::Data::cancel_table_drag() {
    selection_pointer.reset();
    damage_table_guide(); table_drag.reset();
    if(canvas->window()) canvas->window()->cursor(FL_CURSOR_DEFAULT);
}

// Follow the ordinary FLTK widget selection color, including CSS/global palette
// updates. Resolve RGB values because indexed colors can change without a new ID.
void Fl_Paged_Writer_View::Data::update_palette() {
    std::array<unsigned char, 6> colors{};
    const auto background = view.selection_color();
    Fl::get_color(background, colors[0], colors[1], colors[2]);
    Fl::get_color(fl_contrast(FL_WHITE, background), colors[3], colors[4], colors[5]);
    if (palette_ready && colors == selection_colors) return;
    selection_colors = colors; palette_ready = true; selection_palette.override_text_paint = true;
    for (std::size_t i = 0; i < 3; ++i) {
        selection_palette.paper[i] = colors[i] / 255.;
        selection_palette.ink[i] = colors[i + 3] / 255.;
    }
    for (auto tile = tiles.begin(); tile != tiles.end();) {
        if ((*tile)->selected) { bytes -= (*tile)->raster.rgb.size(); tile = tiles.erase(tile); }
        else ++tile;
    }
    for (const auto& overlay : overlays) if (!overlay.caret) damage(overlay.rectangle);
}

// Paper and selected-ink variants share one bounded LRU. The selection clip, not
// another layout, chooses which palette reaches the screen.
void Fl_Paged_Writer_View::Data::draw_tiles(std::size_t page, bool selected) {
    const auto rect = page_rectangle(page);
    const int px = static_cast<int>(std::round(rect.x)), py = static_cast<int>(std::round(rect.y));
    const int pw = static_cast<int>(std::ceil(rect.width)), ph = static_cast<int>(std::ceil(rect.height));
    const int tx = std::max(0, (canvas->x() - px) / tile_size) * tile_size;
    const int ty = std::max(0, (canvas->y() - py) / tile_size) * tile_size;
    for (int row = ty; row < ph && py + row < canvas->y() + canvas->h(); row += tile_size)
        for (int col = tx; col < pw && px + col < canvas->x() + canvas->w(); col += tile_size) {
            const int width = std::min(tile_size, pw - col), height = std::min(tile_size, ph - row);
            if (!fl_not_clipped(px + col, py + row, width, height)) continue;
            tile(page, col, row, width, height, selected).image->draw(px + col, py + row);
        }
}

// Presentation alone may use the retained result. Public geometry/hit APIs still
// require the current snapshot, so an old picture cannot authorize a stale edit.
PageRectangle Fl_Paged_Writer_View::Data::page_rectangle(std::size_t page) const {
    return {canvas->x() + (content_width() - page_width()) / 2 - sx,
        canvas->y() + border + page * (page_height() + gap) - sy, page_width(), page_height()};
}

// FLTK accumulates window damage regions. Offscreen changes evict their tiles but
// request no screen paint; coordinates are absolute logical pixels, not local.
void Fl_Paged_Writer_View::Data::damage(PixelRectangle r) {
    // Fractional display scaling can round a native caret/clip edge outward.
    // Clear that device-pixel fringe without invalidating document rasters.
    r.x -= 2; r.y -= 2; r.width += 4; r.height += 4;
    const int right = std::min(canvas->x() + canvas->w(), r.x + r.width);
    const int bottom = std::min(canvas->y() + canvas->h(), r.y + r.height);
    r.x = std::max(canvas->x(), r.x);
    r.y = std::max(canvas->y(), r.y);
    if (right > r.x && bottom > r.y) canvas->damage(FL_DAMAGE_USER1, r.x, r.y, right - r.x, bottom - r.y);
}

// Damage previous and next transient ink only. In particular a blink neither
// discards cached paper nor asks FLTK to repaint the entire canvas.
void Fl_Paged_Writer_View::Data::update_overlays() {
    std::vector<Overlay> next;
    if (current()) {
        const auto grid=editor.table_selection();
        if(grid) for(std::size_t page=0;page<layout->pages.size();++page) for(const auto& cell:layout->pages[page].cells)
            if(cell.table==grid->table && cell.row>=grid->row && cell.row<grid->row+grid->rows && cell.column>=grid->column && cell.column<grid->column+grid->columns) {
                const auto bounds=visible_vertical_bounds(cell); if(bounds.bottom<=bounds.top) continue;
                const auto rect=page_rectangle(page);
                next.push_back({{static_cast<int>(std::round(rect.x+cell.left*scale())),static_cast<int>(std::round(rect.y+bounds.top*scale())),
                    std::max(1,static_cast<int>(std::ceil(cell.width*scale()))),std::max(1,static_cast<int>(std::ceil((bounds.bottom-bounds.top)*scale())))},false,page});
            }
        const auto range = editor.selection();
        const bool collapsed = range.first.position.paragraph == range.last.position.paragraph &&
            range.first.position.byte_offset == range.last.position.byte_offset;
        const auto blocks=editor.block_selection();
        if (!grid && (!collapsed || blocks)) {
            const auto boxes=blocks ? selection_boxes(*layout,*blocks) : selection_boxes(*layout, range);
            for (const auto& box : boxes) {
                const auto rect = page_rectangle(box.page);
                next.push_back({{static_cast<int>(std::round(rect.x + box.x * scale())),
                    static_cast<int>(std::round(rect.y + box.y * scale())),
                    std::max(1, static_cast<int>(std::ceil(box.width * scale()))),
                    std::max(1, static_cast<int>(std::ceil(box.height * scale())))}, false, box.page});
            }
        }
        if (!grid && editable && Fl::focus() == canvas) {
            if (const auto hit = caret()) {
                const auto& line = layout->pages[hit->page].lines[hit->line];
                const auto rect = page_rectangle(hit->page);
                const auto caret=caret_rectangle(line,hit->stop);
                const int x=static_cast<int>(std::round(rect.x+caret.x*scale())),y=static_cast<int>(std::round(rect.y+caret.y*scale()));
                const int width=std::max(1,static_cast<int>(std::ceil(caret.width*scale()))),height=std::max(1,static_cast<int>(std::ceil(caret.height*scale())));
                const bool visible=line.rotation.direction==CellTextDirection::horizontal ? caret.height>0 : caret.width>0;
                if(blink && collapsed && !blocks && visible) next.push_back({{x,y,width,height},true,hit->page});
                fl_set_spot(FL_HELVETICA,std::max(1,static_cast<int>(std::ceil(line.height*scale()))),x,y+height,width,height,canvas->window());
            }
        }
    }
    std::optional<PixelRectangle> handle;
    if(current() && editable && !editor.block_selection()) {
        const auto& owner=find_story(*layout->document,paragraph_story(*layout->document,editor.selection().last.position.paragraph));
        if(owner.kind==StoryKind::table_cell) for(std::size_t page=0;page<layout->pages.size();++page) for(const auto& row:layout->pages[page].rows)
            if(row.table==owner.owner && row.row+1==find_table(*layout->document,row.table).rows && !row.vertical_clip && !row.repeated && !row.continues_before && !row.continues_after && !fragmented_table(*layout,row.table)) {
                const auto rect=page_rectangle(page);
                handle=PixelRectangle{static_cast<int>(std::round(rect.x+(row.left+row.width)*scale()))+1,
                    static_cast<int>(std::round(rect.y+(row.top+row.height)*scale()))+1,6,6};
            }
    }
    if(handle!=resize_handle) {
        if(resize_handle) damage(*resize_handle);
        if(handle) damage(*handle);
        resize_handle=handle;
    }
    if (next == overlays) return;
    for (const auto& value : overlays) damage(value.rectangle);
    for (const auto& value : next) damage(value.rectangle);
    overlays = std::move(next);
}

// Mark physical strips in both retained palette variants for exact repair.
// Offscreen invalidations update the cache without scheduling screen paint.
void Fl_Paged_Writer_View::Data::invalidate(std::size_t page, const InkRectangle& ink) {
    // Two logical pixels also cover device antialias rounding at supported DPI.
    const int left = static_cast<int>(std::floor(ink.x * scale())) - 2;
    const int top = static_cast<int>(std::floor(ink.y * scale())) - 2;
    const int right = static_cast<int>(std::ceil((ink.x + ink.width) * scale())) + 2;
    const int bottom = static_cast<int>(std::ceil((ink.y + ink.height) * scale())) + 2;
    for(auto& value:tiles) {
        auto& t=*value;
        if(t.page!=page || t.x>=right || t.x+t.width<=left || t.y>=bottom || t.y+t.height<=top) continue;
        int x=std::clamp(int(std::floor((left-t.x)*device-t.phase_x)),0,t.raster.width);
        int y=std::clamp(int(std::floor((top-t.y)*device-t.phase_y)),0,t.raster.height);
        int end_x=std::clamp(int(std::ceil((right-t.x)*device-t.phase_x)),0,t.raster.width);
        int end_y=std::clamp(int(std::ceil((bottom-t.y)*device-t.phase_y)),0,t.raster.height);
        if(t.dirty) {
            x=std::min(x,t.dirty->x);y=std::min(y,t.dirty->y);
            end_x=std::max(end_x,t.dirty->x+t.dirty->width);end_y=std::max(end_y,t.dirty->y+t.dirty->height);
        }
        if(end_x>x && end_y>y) t.dirty=PixelRectangle{x,y,end_x-x,end_y-y};
    }
    const auto rect = page_rectangle(page);
    damage({static_cast<int>(std::round(rect.x)) + left, static_cast<int>(std::round(rect.y)) + top,
        right - left, bottom - top});
}

// Reconcile complete immutable results without clearing complete page rasters.
// Matching prefixes/suffixes need no paint. Changed outlines determine cache and
// window damage, including glyph overhangs outside nominal line/paragraph boxes.
void Fl_Paged_Writer_View::Data::replace_layout(std::shared_ptr<const LayoutResult> result) {
    clear_table_hover();
    auto previous = layout;
    layout = std::move(result);
    if(previous && previous->document!=layout->document) {cancel_table_move();dragging=false;cell_dragging=false;}
    editor.normalize_selection();
    if(caret_hint) caret_page=caret_hint->page;
    caret_hint.reset();
    if (!previous || previous->document->page.width != layout->document->page.width ||
        previous->document->page.height != layout->document->page.height) {
        clear_cache();
        geometry();
        return;
    }
    const auto common = std::min(previous->pages.size(), layout->pages.size());
    for (std::size_t page = 0; page < common; ++page) {
        const auto& a=previous->pages[page];const auto& b=layout->pages[page];
        if(a.lines.shares_storage(b.lines) && a.cells.shares_storage(b.cells) && a.rows.shares_storage(b.rows) &&
           a.frames.shares_storage(b.frames) && a.borders.shares_storage(b.borders)) continue;
        const auto rect=page_rectangle(page);
        if(rect.x+rect.width<canvas->x()-2 || rect.x>canvas->x()+canvas->w()+2 ||
           rect.y+rect.height<canvas->y()-2 || rect.y>canvas->y()+canvas->h()+2) {
            // No visible paint depends on this changed page. Retire retained
            // tiles without measuring every old/new glyph outline offscreen.
            for(auto tile=tiles.begin();tile!=tiles.end();) {
                if((*tile)->page==page) {bytes-=(*tile)->raster.rgb.size();tile=tiles.erase(tile);}
                else ++tile;
            }
            continue;
        }
        const auto& old_cells = previous->pages[page].cells;
        const auto& new_cells = layout->pages[page].cells;
        for (std::size_t cell = 0; cell < std::max(old_cells.size(), new_cells.size()); ++cell) {
            if (cell < old_cells.size() && cell < new_cells.size() && old_cells[cell] == new_cells[cell]) continue;
            auto grid = [&](const LayoutCell& box) {
                invalidate(page, {box.left - box.border / 2, box.top - box.border / 2,
                    box.width + box.border, box.height + box.border});
            };
            if (cell < old_cells.size()) grid(old_cells[cell]);
            if (cell < new_cells.size()) grid(new_cells[cell]);
        }
        if(previous->pages[page].frames!=layout->pages[page].frames)
            for(const auto* frames:{&previous->pages[page].frames,&layout->pages[page].frames}) for(const auto& frame:*frames) {
                const auto pad=frame.border.width/2.+2;
                invalidate(page,{frame.left-pad,frame.top-pad,frame.width+2*pad,frame.height+2*pad});
            }
        const auto& old_borders=previous->pages[page].borders; const auto& new_borders=layout->pages[page].borders;
        if(old_borders!=new_borders) for(const auto* edges:{&old_borders,&new_borders}) for(const auto& edge:*edges) {
            const double pad=edge.style.width/2.+2;
            invalidate(page,{std::min(edge.x1,edge.x2)-pad,std::min(edge.y1,edge.y2)-pad,std::abs(edge.x2-edge.x1)+2*pad,std::abs(edge.y2-edge.y1)+2*pad});
        }
        const auto& before = previous->pages[page].lines;
        const auto& after = layout->pages[page].lines;
        auto same=[&](const LineBox& a,const LineBox& b) {
            return same_ink(a,b) && (!show_marks || detail::formatting_marks(*previous->document,a)==detail::formatting_marks(*layout->document,b));
        };
        std::size_t first = 0, old_last = before.size(), new_last = after.size();
        while (first < old_last && first < new_last && same(before[first], after[first])) ++first;
        while (old_last > first && new_last > first && same(before[old_last - 1], after[new_last - 1])) {
            --old_last; --new_last;
        }
        std::optional<InkRectangle> changed;
        auto include_ink = [&](const std::optional<InkRectangle>& ink) {
            if (!ink) return;
            if (!changed) { changed = ink; return; }
            const double right = std::max(changed->x + changed->width, ink->x + ink->width);
            const double bottom = std::max(changed->y + changed->height, ink->y + ink->height);
            changed->x = std::min(changed->x, ink->x);
            changed->y = std::min(changed->y, ink->y);
            changed->width = right - changed->x;
            changed->height = bottom - changed->y;
        };
        auto include=[&](const DocumentState& source,const LineBox& line) {
            include_ink(renderer.ink_bounds(line));
            if(show_marks) for(const auto& mark:detail::formatting_marks(source,line))
                include_ink(InkRectangle{mark.left,mark.top,mark.width,mark.height});
        };
        for (auto line = first; line < old_last; ++line) include(*previous->document,before[line]);
        for (auto line = first; line < new_last; ++line) include(*layout->document,after[line]);
        if (!changed) continue;
        invalidate(page, *changed);
    }
    for (auto tile = tiles.begin(); tile != tiles.end();) {
        if ((*tile)->page >= common) { bytes -= (*tile)->raster.rgb.size(); tile = tiles.erase(tile); }
        else ++tile;
    }
    const auto count = std::max(previous->pages.size(), layout->pages.size());
    for (auto page = common; page < count; ++page) {
        const auto rect = page_rectangle(page);
        damage({static_cast<int>(std::round(rect.x)) - 1, static_cast<int>(std::round(rect.y)) - 1,
            static_cast<int>(std::ceil(rect.width)) + 2, static_cast<int>(std::ceil(rect.height)) + 2});
    }
    geometry(false);
}

// Preserve bidi/wrap ambiguity from a click while it still belongs to this result.
std::optional<Hit> Fl_Paged_Writer_View::Data::caret() {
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
    // Typing normally stays on the known physical page. A changed caret/source
    // may fall back to the full search, then retains its new page for next time.
    if(caret_page && *caret_page<layout->pages.size()) {
        const auto& lines=layout->pages[*caret_page].lines;
        for(std::size_t line=0;line<lines.size();++line) if(lines[line].paragraph==at.paragraph)
            for(std::size_t stop=0;stop<lines[line].carets.size();++stop) if(lines[line].carets[stop].byte_offset==at.byte_offset)
                return Hit{at,*caret_page,line,stop};
    }
    std::optional<Hit> closest; std::size_t distance=std::numeric_limits<std::size_t>::max();
    for (std::size_t page = 0; page < layout->pages.size(); ++page)
        for (std::size_t line = 0; line < layout->pages[page].lines.size(); ++line) {
            const auto& value = layout->pages[page].lines[line];
            if (value.paragraph != at.paragraph) continue;
            for (std::size_t stop = 0; stop < value.carets.size(); ++stop)
                if(value.carets[stop].byte_offset==at.byte_offset) {
                    // The usual unique/unchanged occurrence needs no whole-document
                    // scan. Only a moved preferred page needs nearest-copy search.
                    if(!caret_page || page==*caret_page) {caret_page=page;return Hit{at,page,line,stop};}
                    const auto delta=page>*caret_page ? page-*caret_page : *caret_page-page;
                    if(!closest || delta<distance) { closest=Hit{at,page,line,stop}; distance=delta; }
                    break;
                }
        }
    if(closest) caret_page=closest->page;
    return closest;
}

// Reveal only the current caret; pending full layout never guesses new geometry.
void Fl_Paged_Writer_View::Data::ensure_caret() {
    const auto hit = caret();
    if (!hit) return;
    const auto& line = layout->pages[hit->page].lines[hit->line];
    const auto rect = view.page_rectangle(hit->page);
    const auto caret=caret_rectangle(line,hit->stop);
    const double x=rect.x+caret.x*scale(),y=rect.y+caret.y*scale(),height=caret.height*scale(),width=caret.width*scale();
    double nx = sx, ny = sy;
    if (x < canvas->x() + 8) nx -= canvas->x() + 8 - x;
    if (x+width > canvas->x() + canvas->w() - 8) nx += x+width - (canvas->x() + canvas->w() - 8);
    if (y < canvas->y() + 8) ny -= canvas->y() + 8 - y;
    if (y + height > canvas->y() + canvas->h() - 8)
        ny += y + height - (canvas->y() + canvas->h() - 8);
    reveal = false;
    view.scroll_to(nx, ny);
}
void Fl_Paged_Writer_View::Data::moved() {
    view.refresh(); // A synchronous local publication need not wait for polling.
    blink = true; reveal = true;
    if(caret_hint) caret_page=caret_hint->page;
    caret_hint.reset();
    blink_time = std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();
    update_overlays();
    view.do_callback();
}

// Vertical movement uses stored physical x; horizontal logical grapheme movement
// remains available while layout is pending. No stale line geometry is consumed.
void Fl_Paged_Writer_View::Data::navigate(int key, bool extend, bool control) {
    Fl::compose_reset(); editor.break_group();
    if(editor.block_selection() && !extend) {
        editor.move_horizontal(key==FL_Left || key==FL_Up || key==FL_Home ? -1 : 1);
        goal_x.reset(); moved(); return;
    }
    if(current()) if(const auto active=caret()) {
        const auto& line=layout->pages[active->page].lines[active->line];
        if(line.rotation.direction!=CellTextDirection::horizontal) {
            const bool clockwise=line.rotation.direction==CellTextDirection::clockwise;
            if(key==FL_Up || key==FL_Down) {
                const int direction=(key==FL_Down)==clockwise ? 1 : -1;
                if(control) editor.move_word(direction,extend); else editor.move_horizontal(direction,extend);
                goal_x.reset(); moved(); return;
            }
            if(key==FL_Left || key==FL_Right) {
                const auto point=line_point(line,line.carets[active->stop].x,line.top+line.height/2);
                if(!goal_x) goal_x=point.y;
                double nearest=std::numeric_limits<double>::max(); std::optional<Hit> target;
                for(const auto& candidate:layout->pages[active->page].lines) {
                    if(candidate.story!=line.story || &candidate==&line) continue;
                    const auto box=line_bounds(candidate); if(box.width<=0) continue;
                    const auto distance=box.x+box.width/2-point.x;
                    if((key==FL_Left && distance>=-.001) || (key==FL_Right && distance<=.001) || std::abs(distance)>=nearest) continue;
                    nearest=std::abs(distance); target=hit_test(*layout,active->page,box.x+box.width/2,*goal_x);
                }
                if(target) {
                    const auto range=editor.selection(); editor.select({extend ? range.first : Anchor{target->at},{target->at}});
                    moved(); caret_hint=target; update_overlays();
                }
                return;
            }
        }
    }
    if (key == FL_Left || key == FL_Right) {
        if (control) editor.move_word(key == FL_Left ? -1 : 1, extend);
        else editor.move_horizontal(key == FL_Left ? -1 : 1, extend);
        goal_x.reset(); moved(); return;
    }
    auto range = editor.selection();
    Position at = range.last.position;
    if (control && (key == FL_Home || key == FL_End)) {
        const auto state = session->document()->snapshot();
        const auto& owner=find_story(*state,paragraph_story(*state,range.last.position.paragraph));
        const bool note=owner.kind==StoryKind::endnote || owner.kind==StoryKind::footnote || (owner.kind==StoryKind::header || owner.kind==StoryKind::footer) || owner.kind==StoryKind::text_box;
        const auto& blocks = find_story(*state, note ? owner.id : body_story).blocks;
        const auto selected = key == FL_Home
            ? std::find_if(blocks.begin(), blocks.end(), [](const auto& block) { return block.kind == BlockKind::paragraph; })->id
            : std::find_if(blocks.rbegin(), blocks.rend(), [](const auto& block) { return block.kind == BlockKind::paragraph; })->id;
        const auto& paragraph = find_paragraph(*state, selected);
        at = {paragraph.id, key == FL_Home ? 0 : paragraph.text.size()};
    } else {
        auto hit = caret();
        if (!hit) return;
        const auto& line = layout->pages[hit->page].lines[hit->line];
        if (key == FL_Home || key == FL_End) {
            at = {line.paragraph, key == FL_Home ? line.first : line.last};
            goal_x.reset();
        } else {
            if (!goal_x) goal_x = line_point(line,line.carets[hit->stop].x,line.top).x;
            // Text columns follow body reading order across their bottom/top
            // boundary. Translate the preferred x to the next physical column.
            if(layout->document->page.columns.count>1 && line.story==body_story) {
                std::optional<std::pair<std::size_t,std::size_t>> next_line;
                const auto current=std::pair{hit->page,hit->line};
                for(std::size_t page=0;page<layout->pages.size();++page) for(std::size_t n=0;n<layout->pages[page].lines.size();++n) {
                    const auto& candidate=layout->pages[page].lines[n];
                    if(candidate.story!=body_story || candidate.height<=0) continue;
                    const auto position=std::pair{page,n};
                    if(key==FL_Up && position<current) next_line=position;
                    if(key==FL_Down && position>current && !next_line) next_line=position;
                }
                if(!next_line) return;
                const auto& next=layout->pages[next_line->first].lines[next_line->second];
                const auto& setup=layout->document->page;const auto& columns=setup.columns;
                const auto width=(double(setup.width)-setup.margin_left-setup.margin_right-(columns.count-1)*double(columns.gap))/columns.count;
                *goal_x+=(int(next.text_column)-int(line.text_column))*(width+columns.gap);
                hit=hit_test(*layout,next_line->first,*goal_x,next.top+next.height/2);
                at=hit->at;editor.select({extend ? range.first : Anchor{at},{at}});
                moved();caret_hint=hit;update_overlays();return;
            }
            // Follow physical vertical position and the preferred column, rather
            // than row-major storage (which would jump sideways between cells).
            const double stride = layout->document->page.height + gap / scale();
            const auto physical=line_bounds(line);
            const double origin = hit->page * stride + physical.y + physical.height / 2;
            double nearest = std::numeric_limits<double>::max();
            std::optional<Hit> target;
            for (std::size_t page = 0; page < layout->pages.size(); ++page) {
                const auto& geometry = layout->pages[page];
                for (const auto& next : geometry.lines) {
                    const auto visible=visible_vertical_bounds(next); if(visible.bottom<=visible.top) continue;
                    const auto active_kind=find_story(*layout->document,line.story).kind;
                    const auto next_kind=find_story(*layout->document,next.story).kind;
                    const bool active_note=active_kind==StoryKind::endnote || active_kind==StoryKind::footnote || (active_kind==StoryKind::header || active_kind==StoryKind::footer) || active_kind==StoryKind::text_box;
                    const bool next_note=next_kind==StoryKind::endnote || next_kind==StoryKind::footnote || (next_kind==StoryKind::header || next_kind==StoryKind::footer) || next_kind==StoryKind::text_box;
                    if((active_note && next.story!=line.story) || (!active_note && next_note)) continue;
                    if (!next_note && next.story != body_story) {
                        const auto cell = std::find_if(geometry.cells.begin(), geometry.cells.end(), [&](const auto& box) { return box.story == next.story; });
                        if (cell == geometry.cells.end() || *goal_x < cell->left || *goal_x >= cell->left + cell->width) continue;
                    }
                    const double distance = page * stride + (visible.top+visible.bottom)/2 - origin;
                    if ((key == FL_Up && distance >= -.001) || (key == FL_Down && distance <= .001)) continue;
                    if (std::abs(distance) >= nearest) continue;
                    nearest = std::abs(distance);
                    target = hit_test(*layout, page, *goal_x, (visible.top+visible.bottom)/2);
                }
            }
            if (!target) return;
            hit = target;
            at = hit->at;
            editor.select({extend ? range.first : Anchor{at}, {at}});
            moved(); caret_hint = hit; update_overlays(); return;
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
    data_->connection=data_->session->document()->observe([](void* context,const Change&) noexcept {
        auto& data=*static_cast<Data*>(context);
        try {data.view.refresh();}
        catch(const std::exception& error) {data.failure=error.what();data.canvas->redraw();}
        catch(...) {data.canvas->redraw();}
    },data_.get());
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
bool Fl_Paged_Writer_View::formatting_marks() const noexcept { return data_->show_marks; }
void Fl_Paged_Writer_View::formatting_marks(bool visible) {
    if(data_->show_marks==visible) return;
    data_->show_marks=visible;
    data_->canvas->redraw();
}
bool Fl_Paged_Writer_View::dark_workspace() const noexcept { return data_->dark; }
void Fl_Paged_Writer_View::dark_workspace(bool dark) {
    if (data_->dark == dark) return;
    data_->dark = dark; data_->canvas->redraw();
}
std::string Fl_Paged_Writer_View::error() const { return data_->failure.empty() ? data_->session->error() : data_->failure; }
bool Fl_Paged_Writer_View::editable() const noexcept { return data_->editable; }
void Fl_Paged_Writer_View::editable(bool value) { data_->cancel_table_move();data_->cancel_table_drag();data_->clear_table_hover();data_->editable = value; data_->editor.break_group(); data_->update_overlays(); }
TextEditor& Fl_Paged_Writer_View::editor() noexcept { return data_->editor; }
void Fl_Paged_Writer_View::pending_label(std::string text) {
    data_->pending_label = std::move(text);
    if (!data_->layout) data_->canvas->redraw();
}
void Fl_Paged_Writer_View::focus_editor() { data_->canvas->take_focus(); }
// Keep whole-body mixed selection, but scope an active note to its own text story.
void Fl_Paged_Writer_View::select_all() {
    const auto state=data_->session->document()->snapshot();
    const auto kind=find_story(*state,paragraph_story(*state,data_->editor.selection().last.position.paragraph)).kind;
    if(kind==StoryKind::endnote || kind==StoryKind::footnote || (kind==StoryKind::header || kind==StoryKind::footer) || kind==StoryKind::text_box) data_->editor.select_all();
    else data_->editor.select_document();
    data_->goal_x.reset(); data_->moved();
}
void Fl_Paged_Writer_View::insert_text(std::string_view text) {
    if (!data_->editable) throw std::logic_error("View is read-only");
    data_->editor.insert(text); data_->moved();
}
// The engine owns structure/history; the view owns only reveal/callback/overlay state.
ObjectId Fl_Paged_Writer_View::insert_table(std::size_t rows, std::size_t columns) {
    if (!data_->editable) throw std::logic_error("View is read-only");
    const auto id = data_->editor.insert_table(rows, columns);
    data_->goal_x.reset(); data_->moved();
    return id;
}
void Fl_Paged_Writer_View::remove_table() {
    if (!data_->editable) throw std::logic_error("View is read-only");
    data_->editor.remove_table(); data_->goal_x.reset(); data_->moved();
}

// Same owner-thread/read-only/notification contract as whole-table insertion.
void Fl_Paged_Writer_View::insert_table_row(bool after) {
    if (!data_->editable) throw std::logic_error("View is read-only");
    data_->editor.insert_table_row(after); data_->goal_x.reset(); data_->moved();
}
void Fl_Paged_Writer_View::insert_table_column(bool after) {
    if (!data_->editable) throw std::logic_error("View is read-only");
    data_->editor.insert_table_column(after); data_->goal_x.reset(); data_->moved();
}

// Engine removal maps keep every view's live selection valid across deletion.
void Fl_Paged_Writer_View::remove_table_row() {
    if (!data_->editable) throw std::logic_error("View is read-only");
    data_->editor.remove_table_row(); data_->goal_x.reset(); data_->moved();
}
void Fl_Paged_Writer_View::remove_table_column() {
    if (!data_->editable) throw std::logic_error("View is read-only");
    data_->editor.remove_table_column(); data_->goal_x.reset(); data_->moved();
}

// Reuse the canonical width command; host controls can supply exact numeric values.
void Fl_Paged_Writer_View::set_table_column_widths(ObjectId id,const std::vector<Twips>& widths) {
    if(!data_->editable) throw std::logic_error("View is read-only");
    data_->cancel_table_move();data_->cancel_table_drag(); data_->editor.break_group();
    data_->session->document()->edit("Table column widths",[&](Edit& edit) { edit.set_table_column_widths(id,widths); });
    data_->goal_x.reset(); data_->moved(); data_->reveal=false;
}

// These are transient metadata operations: no document revision/history entry.
void Fl_Paged_Writer_View::select_table(TableSelectionKind kind) { data_->editor.select_table(kind); data_->moved(); data_->reveal=false; }
void Fl_Paged_Writer_View::select_cells(ObjectId id,StoryId first,StoryId last,TableSelectionKind kind) { data_->editor.select_cells(id,first,last,kind); data_->moved(); data_->reveal=false; }
std::optional<TableCellRange> Fl_Paged_Writer_View::table_selection() const { return data_->editor.table_selection(); }
void Fl_Paged_Writer_View::clear_table_selection() { data_->editor.clear_table_selection(); data_->moved(); }
void Fl_Paged_Writer_View::table_toolbar(std::function<void(Fl_Paged_Writer_View&,const TableContext&)> handler) {data_->toolbar=std::move(handler);}
void Fl_Paged_Writer_View::table_context_menu(std::function<void(Fl_Paged_Writer_View&,const TableContext&)> handler) { data_->context_menu=std::move(handler); }
void Fl_Paged_Writer_View::context_menu(std::function<bool(Fl_Paged_Writer_View&,const ContentContext&)> handler) { data_->content_context=std::move(handler); }
void Fl_Paged_Writer_View::hyperlink_activation(std::function<void(Fl_Paged_Writer_View&,const turjan::HyperlinkSpan&)> handler) { data_->activate_link=std::move(handler); }

// The engine owns coverage/content/history; the view only enforces input policy.
void Fl_Paged_Writer_View::merge_cells() {
    if(!data_->editable) throw std::logic_error("Writer view is read-only");
    data_->editor.merge_cells(); data_->goal_x.reset(); data_->moved(); data_->reveal=false;
}
void Fl_Paged_Writer_View::split_cell(std::size_t rows,std::size_t columns) {
    if(!data_->editable) throw std::logic_error("Writer view is read-only");
    data_->editor.split_cell(rows,columns); data_->goal_x.reset(); data_->moved(); data_->reveal=false;
}
ObjectId Fl_Paged_Writer_View::split_table() {
    if(!data_->editable) throw std::logic_error("Writer view is read-only");
    const auto id=data_->editor.split_table(); data_->goal_x.reset(); data_->moved(); data_->reveal=false; return id;
}
void Fl_Paged_Writer_View::join_table() {
    if(!data_->editable) throw std::logic_error("Writer view is read-only");
    data_->editor.join_table(); data_->goal_x.reset(); data_->moved(); data_->reveal=false;
}
// Reuse the canonical property command and ordinary shared layout notification.
// Use current geometry, not authored minima, so merging/nesting and automatic
// rows participate consistently. Increasing shorter rows never clips their text.
void Fl_Paged_Writer_View::distribute_rows() {
    if(!data_->editable) throw std::logic_error("Writer view is read-only");
    if(!data_->current()) throw std::logic_error("Row distribution requires current layout");
    const auto state=data_->layout->document;
    const auto& owner=find_story(*state,paragraph_story(*state,selected_paragraph()));
    if(owner.kind!=StoryKind::table_cell) throw std::invalid_argument("Place the caret inside a table");
    const auto& table=find_table(*state,owner.owner); const auto range=data_->editor.table_selection();
    const auto begin=range ? range->row : 0,count=range ? range->rows : table.rows;
    const auto heights=table_row_heights(*data_->layout,table.id); double tallest=0;
    for(auto r=begin;r<begin+count;++r) tallest=std::max(tallest,heights[r]);
    auto apply=[&](Edit& edit) { for(auto r=begin;r<begin+count;++r) edit.set_table_row_height(table.id,r,{RowHeightRule::minimum,static_cast<Twips>(std::ceil(tallest)),table_row_height(table,r).allow_split}); };
    Document validation(data_->session->document()->checkpoint()); validation.edit("Distribute rows",apply); (void)data_->session->preview(validation.snapshot());
    data_->session->document()->edit(state->revision,"Distribute rows",apply); data_->moved(); data_->reveal=false;
}
// Content fitting reuses canonical shaping; window fitting retains column weights
// while a 100-percent parent-relative width follows later page/cell resizing.
void Fl_Paged_Writer_View::auto_fit_table(bool contents) {
    if(!data_->editable) throw std::logic_error("Writer view is read-only");
    if(!data_->current()) throw std::logic_error("AutoFit requires current layout");
    const auto state=data_->layout->document; const auto& owner=find_story(*state,paragraph_story(*state,selected_paragraph()));
    if(owner.kind!=StoryKind::table_cell) throw std::invalid_argument("Place the caret inside a table");
    const auto& table=find_table(*state,owner.owner);
    double available=state->page.width-state->page.margin_left-state->page.margin_right;
    for(const auto& parent:state->stories) for(const auto& block:parent.blocks) if(block==Block{BlockKind::table,table.id} && parent.kind==StoryKind::table_cell)
        for(const auto& page:data_->layout->pages) for(const auto& cell:page.cells) if(cell.story==parent.id) available=cell.width-parent.margins.left-parent.margins.right;
    available-=table.properties.alignment==TableAlignment::left ? table.properties.left_indent : 0;
    auto props=table.properties; props.relative_width=contents ? 0 : 10000;
    auto widths=contents ? table_content_widths(*state,table.id,available,*data_->session->font_bindings(),data_->layout->options) : table.column_widths;
    auto apply=[&](Edit& edit) { edit.set_table_properties(table.id,props); edit.set_table_column_widths(table.id,widths); };
    Document validation(data_->session->document()->checkpoint()); validation.edit("AutoFit table",apply); (void)data_->session->preview(validation.snapshot());
    data_->session->document()->edit(state->revision,"AutoFit table",apply); data_->moved(); data_->reveal=false;
}

// Readonly guard precedes canonical row scope/height validation and publication.
void Fl_Paged_Writer_View::set_row_height(turjan::TableRowHeight height) {
    if(!data_->editable) throw std::logic_error("Writer view is read-only");
    data_->editor.set_row_height(height); data_->goal_x.reset(); data_->moved(); data_->reveal=false;
}
void Fl_Paged_Writer_View::align_cells_vertically(turjan::CellVerticalAlignment alignment) {
    if(!data_->editable) throw std::logic_error("Writer view is read-only");
    data_->editor.align_cells_vertically(alignment); data_->goal_x.reset(); data_->moved(); data_->reveal=false;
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
    if (factor == data_->zoom) return;
    data_->cancel_table_move();data_->cancel_table_drag();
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
    x = std::clamp(x, 0., std::max(0., data_->content_width() - data_->canvas->w()));
    y = std::clamp(y, 0., std::max(0., data_->content_height() - data_->canvas->h()));
    if (x == data_->sx && y == data_->sy) return;
    data_->cancel_table_move();data_->cancel_table_drag();
    data_->sx = x; data_->sy = y; data_->geometry();
}

// Keep the last complete picture during pending work; interaction still rejects
// stale geometry. An idle poll itself must never cause a paint or cache eviction.
void Fl_Paged_Writer_View::refresh() {
    if(data_->table_move && data_->table_move->original->document!=data_->session->document()->snapshot()) data_->cancel_table_move();
    if(data_->table_drag && data_->table_drag->original->document!=data_->session->document()->snapshot()) data_->cancel_table_drag();
    data_->update_palette();
    auto result = data_->session->result();
    const auto failure = data_->session->error();
    if (failure != data_->layout_failure) {
        data_->layout_failure = failure;
        data_->damage({data_->canvas->x(), data_->canvas->y(), data_->canvas->w(), 45});
    }
    if (result && result != data_->layout) {
        // Font-resource replacement can change geometry without an authored edit.
        if(data_->table_drag) data_->cancel_table_drag();
        if (!data_->failure.empty()) {
            data_->failure.clear();
            data_->damage({data_->canvas->x(), data_->canvas->y(), data_->canvas->w(), 45});
        }
        try { data_->replace_layout(std::move(result)); }
        catch (...) { data_->clear_cache(); data_->canvas->redraw(); throw; }
    }
    data_->update_overlays();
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
            view.data_->update_overlays();
        }
    }
    catch (const std::exception& error) { view.data_->failure = error.what(); view.data_->canvas->redraw(); }
    // Poll current state after this work finishes; overdue polls must not catch up.
    Fl::add_timeout(.03, tick, context);
}

// Explicit child placement avoids proportional scrollbar stretching on resize.
void Fl_Paged_Writer_View::resize(int x, int y, int width, int height) {
    data_->cancel_table_move();data_->cancel_table_drag();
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
    return data_->page_rectangle(page);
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
    data_->goal_x.reset(); // Explicit placement starts a new physical navigation goal.
    data_->blink = true;
    data_->reveal = true;
    if(data_->caret_hint) data_->caret_page=data_->caret_hint->page;
    data_->caret_hint.reset();
    data_->update_overlays();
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
            scroll_to(0, border + page * (data_->page_height() + gap) + visible_vertical_bounds(line).top * data_->scale() - 20);
            return;
        }
    }
    throw std::out_of_range("Unknown body paragraph");
}

// Paint diagnostic glyphs/vectors over existing page/selection rasters. Every
// anchor and clip is projected from the retained result, never a second layout.
void Fl_Paged_Writer_View::Data::draw_marks(std::size_t page) {
    if(!show_marks) return;
    const auto paper=page_rectangle(page);
    fl_push_clip(static_cast<int>(std::floor(paper.x)),static_cast<int>(std::floor(paper.y)),
        static_cast<int>(std::ceil(paper.width)),static_cast<int>(std::ceil(paper.height)));
    for(const auto& line:layout->pages[page].lines) for(const auto& mark:detail::formatting_marks(*layout->document,line)) {
        if(mark.width<=0 || mark.height<=0) continue;
        const int left=static_cast<int>(std::floor(paper.x+mark.left*scale()));
        const int top=static_cast<int>(std::floor(paper.y+mark.top*scale()));
        const int width=static_cast<int>(std::ceil(mark.width*scale()))+2,height=static_cast<int>(std::ceil(mark.height*scale()))+2;
        if(left>canvas->x()+canvas->w() || left+width<canvas->x() || top>canvas->y()+canvas->h() || top+height<canvas->y()) continue;
        auto x=[&](int i) { return static_cast<int>(std::round(paper.x+mark.points[i*2]*scale())); };
        auto y=[&](int i) { return static_cast<int>(std::round(paper.y+mark.points[i*2+1]*scale())); };
        Fl_Color color=fl_rgb_color(110,110,110);
        for(const auto& overlay:overlays) if(!overlay.caret && overlay.page==page) {
            const auto& r=overlay.rectangle;
            if(x(0)>=r.x && x(0)<r.x+r.width && y(0)>=r.y && y(0)<r.y+r.height) color=fl_contrast(color,view.selection_color());
        }
        fl_push_clip(left,top,width,height); fl_color(color);
        if(mark.kind==detail::FormattingMark::space) {
            const int diameter=std::max(1,static_cast<int>(std::round(zoom)));
            fl_rectf(x(0),y(0),diameter,diameter);
        } else if(mark.kind==detail::FormattingMark::nonbreaking_space) {
            const int diameter=std::max(3,static_cast<int>(std::round(3*zoom)));
            fl_arc(x(0)-diameter/2,y(0)-diameter/2,diameter,diameter,0,360);
        } else if(mark.kind==detail::FormattingMark::tab) {
            fl_line(x(0),y(0),x(1),y(1)); fl_line(x(1),y(1),x(2),y(2)); fl_line(x(1),y(1),x(3),y(3));
        } else if(mark.kind==detail::FormattingMark::line_break) {
            fl_line(x(0),y(0),x(1),y(1)); fl_line(x(1),y(1),x(2),y(2));
            fl_line(x(2),y(2),x(3),y(3)); fl_line(x(2),y(2),x(4),y(4));
        } else {
            fl_font(FL_HELVETICA,std::clamp(static_cast<int>(std::round(mark.size*scale())),7,512));
            fl_draw(mark.angle,mark.kind==detail::FormattingMark::paragraph ? "\xc2\xb6" : "\xc2\xa4",x(0),y(0));
        }
        fl_pop_clip();
    }
    fl_pop_clip();
}

// Only intersecting pages/tiles are sampled. Paper remains white in dark mode;
// selection is a transient overlay and never enters the bitmap/PDF document output.
void Fl_Paged_Writer_View::Data::Canvas::draw() {
    fl_push_clip(x(), y(), w(), h());
    fl_color(data.dark ? fl_rgb_color(40, 43, 48) : fl_rgb_color(222, 226, 231));
    fl_rectf(x(), y(), w(), h());
    try {
        data.update_palette();
        const auto antialias = display_antialias();
        if (antialias != data.renderer.text_antialias()) { data.renderer.text_antialias(antialias); data.clear_cache(); }
        const auto screen_scale = window() ? std::clamp(double(Fl::screen_scale(window()->screen_num())), 1., 4.) : 1.;
        if (screen_scale != data.device) { data.device = screen_scale; data.clear_cache(); }
        if (data.layout) {
            const auto first = static_cast<std::size_t>(std::max(0., std::floor((data.sy - border) / (data.page_height() + gap))));
            for (auto page = first; page < data.layout->pages.size(); ++page) {
                const auto rect = data.page_rectangle(page);
                if (rect.y >= y() + h()) break;
                const int px = static_cast<int>(std::round(rect.x)), py = static_cast<int>(std::round(rect.y));
                const int pw = static_cast<int>(std::ceil(rect.width)), ph = static_cast<int>(std::ceil(rect.height));
                fl_color(fl_rgb_color(130, 135, 142)); fl_rect(px - 1, py - 1, pw + 2, ph + 2);
                data.draw_tiles(page);
            }
            if (data.current()) for (const auto& overlay : data.overlays) {
                const auto& r = overlay.rectangle;
                fl_color(overlay.caret ? FL_BLACK : fl_rgb_color(70, 120, 210));
                if (overlay.caret) fl_rectf(r.x, r.y, r.width, r.height);
                else {
                    fl_push_clip(r.x, r.y, r.width, r.height);
                    try { data.draw_tiles(overlay.page, true); }
                    catch (...) { fl_pop_clip(); throw; }
                    fl_pop_clip();
                }
            }
            for(auto page=first;page<data.layout->pages.size();++page) {
                if(data.page_rectangle(page).y>=y()+h()) break;
                data.draw_marks(page);
            }
        } else {
            auto message = data.view.error();
            if (message.empty()) message = data.pending_label;
            fl_color(data.dark ? FL_WHITE : FL_BLACK); fl_font(FL_HELVETICA, 14);
            fl_draw(message.c_str(), x() + 20, y() + 30);
        }
        if(data.resize_handle) {
            const auto& handle=*data.resize_handle; fl_color(FL_FOREGROUND_COLOR);
            fl_rect(handle.x,handle.y,handle.width,handle.height);
        }
        if(data.table_hover && data.current()) {
            const auto& hover=*data.table_hover;const auto page=data.page_rectangle(hover.page);
            const int left=int(std::round(page.x+hover.frame.left*data.scale())),top=int(std::round(page.y+hover.frame.top*data.scale()));
            fl_color(FL_WHITE);
            if(hover.frame.primary) {
                fl_rectf(left-19,top-19,16,16);fl_color(fl_rgb_color(110,110,110));fl_rect(left-19,top-19,16,16);
                const int cx=left-11,cy=top-11;
                fl_line(cx-5,cy,cx+5,cy);fl_line(cx,cy-5,cx,cy+5);
                for(int sign:{-1,1}) {fl_line(cx+sign*5,cy,cx+sign*3,cy-2);fl_line(cx+sign*5,cy,cx+sign*3,cy+2);fl_line(cx,cy+sign*5,cx-2,cy+sign*3);fl_line(cx,cy+sign*5,cx+2,cy+sign*3);}
            }
            if(hover.frame.terminal && data.editable && !data.editor.block_selection() && !fragmented_table(*data.layout,hover.frame.table)) {
                const int x=int(std::round(page.x+hover.frame.right*data.scale()))+1,y=int(std::round(page.y+hover.frame.bottom*data.scale()))+1;
                fl_color(FL_WHITE);fl_rectf(x,y,8,8);fl_color(fl_rgb_color(110,110,110));fl_rect(x,y,8,8);
            }
            if(hover.insertion) {
                const auto& insert=*hover.insertion;const int x=int(std::round(page.x+insert.x*data.scale())),y=int(std::round(page.y+insert.y*data.scale()));
                fl_color(fl_rgb_color(40,110,210));
                if(insert.column) fl_line(x,top,x,int(std::round(page.y+hover.frame.bottom*data.scale())));
                else fl_line(left,y,int(std::round(page.x+hover.frame.right*data.scale())),y);
                fl_color(FL_WHITE);fl_pie(x-7,y-7,14,14,0,360);fl_color(fl_rgb_color(40,110,210));fl_arc(x-7,y-7,14,14,0,360);
                fl_line(x-4,y,x+4,y);fl_line(x,y-4,x,y+4);
            }
        }
        if(data.table_move && data.table_move->active && data.table_move->movable && data.table_move->before) {
            const auto& move=*data.table_move;const auto rect=data.page_rectangle(move.page);const auto& setup=data.layout->document->page;
            fl_color(FL_SELECTION_COLOR);fl_line_style(FL_DASH);
            fl_rect(static_cast<int>(std::round(rect.x+(setup.margin_left+move.placement.x)*data.scale())),
                static_cast<int>(std::round(rect.y+(setup.margin_top+move.placement.y)*data.scale())),
                static_cast<int>(std::round((move.frame.right-move.frame.left)*data.scale())),
                static_cast<int>(std::round((move.frame.bottom-move.frame.top)*data.scale())));
            fl_line_style(0);
        }
        if(data.table_drag && data.current()) {
            const auto& drag=*data.table_drag; const auto rect=data.page_rectangle(drag.page);
            const auto guide=static_cast<int>(std::round(rect.x+(drag.boundary+drag.delta*drag.horizontal_sign)*data.scale()));
            fl_color(fl_rgb_color(40,110,210)); fl_line_style(FL_DASH);
            if(drag.kind!=TableDrag::row_edge) fl_line(guide,static_cast<int>(std::round(rect.y+drag.top*data.scale())),guide,static_cast<int>(std::round(rect.y+(drag.bottom+drag.delta_y)*data.scale())));
            if(drag.kind!=TableDrag::column_edge) {
                const auto y=static_cast<int>(std::round(rect.y+(drag.boundary_y+drag.delta_y)*data.scale()));
                fl_line(static_cast<int>(std::round(rect.x+drag.left*data.scale())),y,static_cast<int>(std::round(rect.x+(drag.right+drag.delta)*data.scale())),y);
            }
            fl_line_style(0);
        }
        const auto diagnostic = data.view.error();
        if (!diagnostic.empty()) {
            fl_color(FL_RED); fl_font(FL_HELVETICA, 14);
            fl_draw(diagnostic.c_str(), x() + 20, y() + 30);
        }
    } catch (const std::exception& error) {
        data.failure = error.what();
        fl_color(FL_RED); fl_font(FL_HELVETICA, 14);
        fl_draw(data.failure.c_str(), x() + 20, y() + 30);
    }
    fl_pop_clip();
}

// Mouse coordinates travel through the same inverse transform exposed to hosts.
// Dragging across page gaps keeps the last valid endpoint; keys share TextEditor.
int Fl_Paged_Writer_View::Data::Canvas::handle(int event) {
    try {
        if(data.table_move) {
            if(event==FL_UNFOCUS || (event==FL_KEYDOWN && Fl::event_key()==FL_Escape)) {data.cancel_table_move();return 1;}
            if(event==FL_DRAG) {data.move_table_pointer(Fl::event_x(),Fl::event_y());return 1;}
            if(event==FL_RELEASE) {data.finish_table_move();return 1;}
        }
        if(data.table_drag) {
            if(event==FL_UNFOCUS) { data.cancel_table_drag(); fl_reset_spot(); return 1; }
            if(event==FL_KEYDOWN && Fl::event_key()==FL_Escape) { data.cancel_table_drag(); return 1; }
            if(event==FL_DRAG) {
                if(!data.current() || data.table_drag->original->document!=data.layout->document) { data.cancel_table_drag(); return 1; }
                data.damage_table_guide();
                auto& drag=*data.table_drag;
                const auto movement=std::clamp((Fl::event_x()-double(drag.start_x))/data.scale()*drag.horizontal_sign,double(drag.minimum_delta),double(drag.maximum_delta));
                if(drag.kind!=TableDrag::row_edge) drag.delta=static_cast<Twips>(std::llround(movement));
                if(drag.kind!=TableDrag::column_edge) drag.delta_y=static_cast<Twips>(std::llround(std::clamp((Fl::event_y()-double(drag.start_y))/data.scale(),double(drag.minimum_y),double(drag.maximum_y))));
                data.damage_table_guide(); return 1;
            }
            if(event==FL_RELEASE) {
                auto drag=*data.table_drag; data.cancel_table_drag();
                if((drag.delta || drag.delta_y) && data.editable) {
                    const auto& table=find_table(*drag.original->document,drag.table);
                    if(drag.kind==TableDrag::column_edge) { drag.widths[drag.column]+=drag.delta; drag.widths[drag.column+1]-=drag.delta; }
                    else if(drag.kind==TableDrag::table_corner && drag.delta) {
                        const auto total=std::accumulate(drag.widths.begin(),drag.widths.end(),0.); double cumulative=0; Twips previous=0;
                        for(auto& width:drag.widths) { cumulative+=width; const auto next=static_cast<Twips>(std::llround((total+drag.delta)*cumulative/total)); width=next-previous; previous=next; }
                    }
                    auto apply=[&](Edit& edit) {
                        if(drag.kind!=TableDrag::row_edge && drag.delta) {
                            if(drag.kind==TableDrag::table_corner) { auto props=table.properties; props.relative_width=0; edit.set_table_properties(drag.table,props); }
                            edit.set_table_column_widths(drag.table,drag.widths);
                        }
                        if(drag.kind==TableDrag::row_edge && drag.delta_y) {
                            const auto rule=table_row_height(table,drag.row).rule==RowHeightRule::exact ? RowHeightRule::exact : RowHeightRule::minimum;
                            edit.set_table_row_height(drag.table,drag.row,{rule,static_cast<Twips>(std::llround(drag.heights[drag.row]+drag.delta_y)),table_row_height(table,drag.row).allow_split});
                        } else if(drag.kind==TableDrag::table_corner && drag.delta_y) {
                            const auto total=std::accumulate(drag.heights.begin(),drag.heights.end(),0.); double cumulative=0; Twips previous=0;
                            for(std::size_t r=0;r<drag.heights.size();++r) {
                                cumulative+=drag.heights[r]; const auto next=static_cast<Twips>(std::llround((total+drag.delta_y)*cumulative/total));
                                const auto rule=table_row_height(table,r).rule==RowHeightRule::exact ? RowHeightRule::exact : RowHeightRule::minimum;
                                edit.set_table_row_height(drag.table,r,{rule,std::max<Twips>(1,next-previous),table_row_height(table,r).allow_split}); previous=next;
                            }
                        }
                    };
                    Document validation(data.session->document()->checkpoint()); validation.edit("Resize table",apply);
                    (void)data.session->preview(validation.snapshot());
                    data.session->document()->edit(drag.original->document->revision,"Resize table",apply);
                    data.goal_x.reset(); data.moved(); data.reveal=false;
                }
                return 1;
            }
            if(event==FL_KEYDOWN) return 1;
        }
        if(event==FL_ENTER || event==FL_MOVE) {
            data.update_table_hover(Fl::event_x(),Fl::event_y());
            const auto resize=data.table_resize_at(Fl::event_x(),Fl::event_y(),false);
            const auto selector=data.selector_at(Fl::event_x(),Fl::event_y());
            bool link=false;
            if(data.activate_link) if(const auto hit=data.view.hit_at(Fl::event_x(),Fl::event_y()))
                link=hyperlink_at(find_paragraph(*data.layout->document,hit->at.paragraph),hit->at.byte_offset)!=nullptr;
            const auto selection_cursor=selector ? selector->second==TableSelectionKind::rows ? FL_CURSOR_E : selector->second==TableSelectionKind::columns ? FL_CURSOR_S : selector->second==TableSelectionKind::table ? FL_CURSOR_HAND : FL_CURSOR_NE : link ? FL_CURSOR_HAND : FL_CURSOR_INSERT;
            const bool insertion=data.table_hover && data.table_hover->insertion;
            if(window() && selector && !insertion && selector->second!=TableSelectionKind::table) {
                if(event==FL_ENTER || data.selection_pointer!=selector->second) {
                    const auto kind=selector->second;const auto& image=detail::table_selection_cursor(kind);
                    window()->cursor(&image,kind==TableSelectionKind::rows ? 14 : kind==TableSelectionKind::columns ? 8 : 12,kind==TableSelectionKind::rows ? 7 : kind==TableSelectionKind::columns ? 14 : 3);
                    data.selection_pointer=kind;
                }
            } else {
                data.selection_pointer.reset();
                if(window()) window()->cursor(insertion ? FL_CURSOR_HAND : selector ? selection_cursor : resize ? resize->kind==TableDrag::row_edge ? FL_CURSOR_NS : resize->kind==TableDrag::table_corner ? FL_CURSOR_NWSE : FL_CURSOR_WE : selection_cursor);
            }
            return 1;
        }
        if(event==FL_LEAVE) { data.clear_table_hover();data.selection_pointer.reset(); if(!data.table_drag && window()) window()->cursor(FL_CURSOR_DEFAULT); return 1; }
        if (event == FL_FOCUS || event == FL_UNFOCUS) {
            data.editor.break_group(); Fl::compose_reset();
            if (event == FL_UNFOCUS) fl_reset_spot();
            data.blink = true; data.update_overlays(); return 1;
        }
        if(event==FL_PUSH && Fl::event_button()==FL_RIGHT_MOUSE) { take_focus(); data.context(Fl::event_x(),Fl::event_y()); return 1; }
        if(event==FL_KEYDOWN && (Fl::event_key()==FL_Menu || (Fl::event_key()==FL_F+10 && Fl::event_state(FL_SHIFT)))) {
            if(const auto hit=data.caret()) {
                const auto& line=data.layout->pages[hit->page].lines[hit->line]; const auto rect=data.page_rectangle(hit->page);
                const auto bounds=visible_vertical_bounds(line); double y=(bounds.top+bounds.bottom)/2;
                if(find_story(*data.layout->document,line.story).kind==StoryKind::table_cell) {
                    const auto& cells=data.layout->pages[hit->page].cells;
                    const auto cell=std::find_if(cells.begin(),cells.end(),[&](const auto& value) { return value.story==line.story; });
                    if(cell==cells.end()) return 1;
                    const auto visible=visible_vertical_bounds(*cell); if(visible.bottom<=visible.top) return 1;
                    if(y<=visible.top || y>=visible.bottom) y=(visible.top+visible.bottom)/2;
                }
                const auto caret=caret_rectangle(line,hit->stop);
                data.context(static_cast<int>(rect.x+caret.x*data.scale()),static_cast<int>(rect.y+y*data.scale()));
            }
            return 1;
        }
        if(event==FL_KEYDOWN && Fl::event_key()==FL_Escape && data.editor.table_selection()) { data.view.clear_table_selection(); return 1; }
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
            if (control && key == 'a') { data.view.select_all(); return 1; }
            if (data.editable && control && (key == 'z' || key == 'y')) {
                data.editor.break_group(); Fl::compose_reset();
                data.editor.clear_typing_format();
                if (key == 'y' || shift) data.session->document()->redo(); else data.session->document()->undo();
                data.moved(); return 1;
            }
            if (key == FL_BackSpace || key == FL_Delete) {
                Fl::compose_reset();
                if (data.editable) {
                    if (control) data.editor.erase_word(key == FL_BackSpace ? -1 : 1);
                    else if (key == FL_BackSpace) data.editor.erase_backward();
                    else data.editor.erase_forward();
                    data.goal_x.reset(); data.moved();
                }
                return 1;
            }
            if (data.editable && (key == FL_Enter || key == FL_KP_Enter)) {
                if (shift) data.editor.soft_break(); else data.editor.insert("\n");
                data.moved(); return 1;
            }
            if (key == FL_Tab && !control) {
                const auto state = data.session->document()->snapshot();
                const auto& story = find_story(*state, paragraph_story(*state, data.editor.selection().last.position.paragraph));
                if (story.kind == StoryKind::table_cell) {
                    Fl::compose_reset(); data.editor.move_cell(shift ? -1 : 1);
                    data.goal_x.reset(); data.moved(); return 1;
                }
                if (data.editable && !shift) { data.editor.insert("\t"); data.moved(); return 1; }
            }
            if (key == FL_Left || key == FL_Right || key == FL_Up || key == FL_Down || key == FL_Home || key == FL_End) {
                data.navigate(key, shift, control); return 1;
            }
        }
        if (event == FL_PUSH && Fl::event_button() == FL_LEFT_MOUSE) {
            if(data.activate_link && Fl::event_state(FL_CTRL)) if(const auto hit=data.view.hit_at(Fl::event_x(),Fl::event_y()))
                if(const auto* link=hyperlink_at(find_paragraph(*data.layout->document,hit->at.paragraph),hit->at.byte_offset)) {
                    const auto value=*link;auto callback=data.activate_link;callback(data.view,value);return 1;
                }
            take_focus();
            Fl::compose_reset(); data.editor.break_group(); data.goal_x.reset();
            data.update_table_hover(Fl::event_x(),Fl::event_y());
            if(data.table_hover && data.table_hover->insertion) {data.insert_table_band();return 1;}
            if(const auto selector=data.selector_at(Fl::event_x(),Fl::event_y())) {
                auto first=selector->first.story;const auto selected=data.editor.table_selection();
                if(Fl::event_state(FL_SHIFT) && selected && selected->table==selector->first.table)
                    first=table_cell_at(find_table(*data.layout->document,selected->table),selected->row,selected->column);
                data.view.select_cells(selector->first.table,first,selector->first.story,selector->second);
                if(selector->second==TableSelectionKind::table && data.table_hover) {
                    const auto& hover=*data.table_hover;
                    const auto& blocks=find_story(*data.layout->document,body_story).blocks;
                    const bool body=std::find(blocks.begin(),blocks.end(),Block{BlockKind::table,hover.frame.table})!=blocks.end();
                    data.table_move=TableMove{data.layout,hover.frame,hover.page,Fl::event_x(),Fl::event_y(),false,data.editable && body && hover.frame.terminal};
                    return 1;
                }
                data.cell_drag_kind=selector->second; data.cell_dragging=true; data.drag_anchor=data.editor.selection().first; data.dragging=true; return 1;
            }
            if(auto column=data.table_resize_at(Fl::event_x(),Fl::event_y())) {
                data.dragging=false; data.table_drag=std::move(column); data.damage_table_guide();
                if(window()) window()->cursor(data.table_drag->kind==TableDrag::row_edge ? FL_CURSOR_NS : data.table_drag->kind==TableDrag::table_corner ? FL_CURSOR_NWSE : FL_CURSOR_WE);
                return 1;
            }
            if(const auto cell=data.cell_at(Fl::event_x(),Fl::event_y()); cell && (Fl::event_state(FL_CTRL) || (Fl::event_state(FL_SHIFT) && data.editor.table_selection()))) {
                const auto grid=data.editor.table_selection();
                StoryId first=cell->second.story;
                if(grid && grid->table==cell->second.table) first=table_cell_at(find_table(*data.layout->document,grid->table),grid->row,grid->column);
                data.cell_drag_kind=Fl::event_state(FL_SHIFT) && grid ? grid->kind : TableSelectionKind::cells;
                data.view.select_cells(cell->second.table,first,cell->second.story,data.cell_drag_kind); data.cell_dragging=true; data.drag_anchor=data.editor.selection().first; data.dragging=true; return 1;
            }
            data.cell_dragging=false; data.cell_drag_kind=TableSelectionKind::cells;
            if (auto hit = data.view.hit_at(Fl::event_x(), Fl::event_y())) {
                data.drag_anchor = {hit->at}; data.dragging = true;
                auto first=Fl::event_state(FL_SHIFT) ? data.editor.selection().first : data.drag_anchor;
                const auto& a=find_story(*data.layout->document,paragraph_story(*data.layout->document,first.position.paragraph));
                const auto& b=find_story(*data.layout->document,paragraph_story(*data.layout->document,hit->at.paragraph));
                if(a.id!=b.id && (a.kind==StoryKind::endnote || a.kind==StoryKind::footnote || b.kind==StoryKind::endnote || b.kind==StoryKind::footnote || (a.kind==StoryKind::header || a.kind==StoryKind::footer) || (b.kind==StoryKind::header || b.kind==StoryKind::footer) || a.kind==StoryKind::text_box || b.kind==StoryKind::text_box)) first=data.drag_anchor;
                data.view.select({first,data.drag_anchor});
                data.drag_anchor = data.editor.selection().first;
                data.caret_hint = hit;
                data.update_overlays();
                data.view.do_callback();
            }
            return 1;
        }
        if (event == FL_DRAG && data.dragging) {
            if(data.cell_dragging && data.current()) {
                if(data.cell_drag_kind==TableSelectionKind::table) return 1;
                const auto& anchor=find_story(*data.layout->document,paragraph_story(*data.layout->document,data.drag_anchor.position.paragraph));
                auto target=data.selector_at(Fl::event_x(),Fl::event_y());
                if(!target) if(auto cell=data.cell_at(Fl::event_x(),Fl::event_y())) target=std::pair{cell->second,data.cell_drag_kind};
                if(target && target->first.table==anchor.owner) {data.view.select_cells(anchor.owner,anchor.id,target->first.story,data.cell_drag_kind);return 1;}
                if(data.cell_drag_kind==TableSelectionKind::rows || data.cell_drag_kind==TableSelectionKind::columns) return 1;
            }
            if (auto hit = data.view.hit_at(Fl::event_x(), Fl::event_y())) {
                const auto& anchor=find_story(*data.layout->document,paragraph_story(*data.layout->document,data.drag_anchor.position.paragraph));
                const auto& target=find_story(*data.layout->document,paragraph_story(*data.layout->document,hit->at.paragraph));
                if(anchor.id!=target.id && (anchor.kind==StoryKind::endnote || anchor.kind==StoryKind::footnote || target.kind==StoryKind::endnote || target.kind==StoryKind::footnote || (anchor.kind==StoryKind::header || anchor.kind==StoryKind::footer) || (target.kind==StoryKind::header || target.kind==StoryKind::footer) || anchor.kind==StoryKind::text_box || target.kind==StoryKind::text_box)) return 1;
                if(anchor.kind==StoryKind::table_cell && target.kind==StoryKind::table_cell && anchor.owner==target.owner && (anchor.id!=target.id || data.cell_dragging)) {
                    data.view.select_cells(anchor.owner,anchor.id,target.id,data.cell_drag_kind); data.cell_dragging=true; return 1;
                }
                data.view.select({data.drag_anchor, {hit->at}});
                data.caret_hint = hit;
                data.update_overlays();
                data.view.do_callback();
            }
            return 1;
        }
        if (event == FL_RELEASE) { data.cell_dragging=false; data.dragging = false; return 1; }
        if (event == FL_MOUSEWHEEL) {
            if (Fl::event_state(FL_CTRL)) data.view.zoom(std::clamp(data.zoom * std::pow(1.1, -Fl::event_dy()), .25, 4.));
            else data.view.scroll_to(data.sx + 40 * Fl::event_dx(), data.sy + 40 * Fl::event_dy());
            return 1;
        }
        if (event == FL_KEYDOWN && (Fl::event_key() == FL_Page_Down || Fl::event_key() == FL_Page_Up)) {
            data.view.scroll_to(data.sx, data.sy + (Fl::event_key() == FL_Page_Down ? h() * .9 : -h() * .9));
            return 1;
        }
    } catch (const std::exception& error) { data.cancel_table_move(); data.cancel_table_drag(); data.failure = error.what(); redraw(); return 1; }
    return Fl_Widget::handle(event);
}
} // namespace fltk_writer
