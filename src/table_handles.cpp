// SPDX-License-Identifier: LGPL-2.0-only WITH FLTK-exception
#include "table_handles.h"
#include <algorithm>
#include <cmath>
#include <unordered_map>
#include <array>
#include <FL/Fl_RGB_Image.H>
namespace fltk_writer::detail {
// Frame only rows physically present on this page. Narrower nested frames win
// without consulting source rows on offscreen pages or measuring any text.
std::optional<TableFrame> table_frame_at(const LayoutResult& layout,std::size_t page,double x,double y,double halo) {
    if(page>=layout.pages.size()) return {};
    std::unordered_map<ObjectId,TableFrame> frames;
    for(const auto& row:layout.pages[page].rows) {
        const auto bounds=row.vertical_clip.value_or(VerticalClip{row.top,row.top+row.height});if(bounds.bottom<=bounds.top) continue;
        const auto at=frames.try_emplace(row.table,TableFrame{row.table,row.left,bounds.top,row.left+row.width,bounds.bottom}).first;
        auto& frame=at->second;
        frame.left=std::min(frame.left,row.left);frame.right=std::max(frame.right,row.left+row.width);
        frame.top=std::min(frame.top,bounds.top);frame.bottom=std::max(frame.bottom,bounds.bottom);
        frame.primary|=row.row==0 && !row.repeated && !row.continues_before;
        frame.terminal|=row.row+1==find_table(*layout.document,row.table).rows && !row.repeated && !row.continues_after;
    }
    std::optional<TableFrame> result;
    int priority=3;double distance=0;
    for(const auto& [id,frame]:frames) if(x>=frame.left-halo && x<=frame.right+halo && y>=frame.top-halo && y<=frame.bottom+halo) {
        const auto unit=halo/22;
        const bool corner=frame.primary && x>=frame.left-20*unit && x<frame.left-2*unit && y>=frame.top-20*unit && y<frame.top-2*unit;
        const bool inside=x>=frame.left && x<=frame.right && y>=frame.top && y<=frame.bottom;
        const int rank=corner ? 0 : inside ? 1 : 2;
        const double outside=std::max({frame.left-x,x-frame.right,frame.top-y,y-frame.bottom,0.});
        const bool nearer=rank==2 && outside<distance;
        const bool narrower=result && (rank!=2 || outside==distance) && frame.right-frame.left<result->right-result->left;
        if(!result || rank<priority || (rank==priority && (nearer || narrower))) {result=frame;priority=rank;distance=outside;}
    }
    return result;
}
// Plus targets occupy the outer gutter; the inner gutter remains available for
// selecting entire source bands. A seam always maps to a canonical source index.
std::optional<TableInsertion> table_insertion_at(const LayoutResult& layout,std::size_t page,const TableFrame& frame,double x,double y,double scale) {
    const auto& table=find_table(*layout.document,frame.table);
    const auto tolerance=6/scale,offset=14/scale;
    std::optional<TableInsertion> result;double closest=tolerance+1;
    auto consider=[&](TableInsertion candidate,double error) {if(error<=tolerance && error<closest) {result=candidate;closest=error;}};
    if(table.rows<64 && std::abs(x-frame.left+offset)<=tolerance) {
        for(const auto& row:layout.pages[page].rows) if(row.table==table.id && !row.repeated) {
            const auto bounds=row.vertical_clip.value_or(VerticalClip{row.top,row.top+row.height});
            if(row.row==0 && !row.continues_before) consider({false,0,frame.left-offset,row.top},std::abs(y-row.top));
            const bool visible_edge=std::any_of(layout.pages[page].cells.begin(),layout.pages[page].cells.end(),[&](const auto& cell) {return cell.table==table.id && cell.row+cell.rows==row.row+1 && !cell.continues_after;});
            if(!row.continues_after && bounds.bottom==row.top+row.height && visible_edge)
                consider({false,row.row+1,frame.left-offset,bounds.bottom},std::abs(y-bounds.bottom));
        }
        return result;
    }
    if(frame.primary && table.columns<64 && std::abs(y-frame.top+offset)<=tolerance) {
        const bool rtl=table.properties.right_to_left;
        for(const auto& cell:layout.pages[page].cells) if(cell.table==table.id && cell.row==0 && !cell.repeated) {
            const auto start=rtl ? cell.left+cell.width : cell.left;
            const auto end=rtl ? cell.left : cell.left+cell.width;
            if(cell.column==0) consider({true,0,start,frame.top-offset},std::abs(x-start));
            consider({true,cell.column+cell.columns,end,frame.top-offset},std::abs(x-end));
        }
    }
    return result;
}
// Native resize cursors are not selection arrows. Keep small, white-outlined
// black pointers in owned static RGBA buffers; FLTK copies them into the cursor.
const Fl_RGB_Image& table_selection_cursor(TableSelectionKind kind) {
    struct Cursors {
        std::array<std::array<unsigned char,16*16*4>,3> pixels{};
        Fl_RGB_Image row,column,cell;
        Cursors():row(pixels[0].data(),16,16,4),column(pixels[1].data(),16,16,4),cell(pixels[2].data(),16,16,4) {
            for(int index=0;index<3;++index) {
                auto inside=[&](int x,int y) {
                    double u=x,v=y;
                    if(index==1) {u=y;v=15-x;}
                    if(index==2) {const auto dx=x-7.5,dy=y-7.5;u=7.5+(dx-dy)*.7071067811865476;v=7.5+(dx+dy)*.7071067811865476;}
                    return (u>=2 && u<=8 && std::abs(v-7)<=1.5) || (u>=7 && u<=14 && std::abs(v-7)<=(14-u)*.9);
                };
                for(int y=0;y<16;++y) for(int x=0;x<16;++x) {
                    const bool black=inside(x,y);bool visible=black;
                    for(int dy=-1;dy<=1;++dy) for(int dx=-1;dx<=1;++dx) visible|=inside(x+dx,y+dy);
                    auto* pixel=pixels[index].data()+(y*16+x)*4;
                    pixel[0]=pixel[1]=pixel[2]=black ? 0 : 255;pixel[3]=visible ? 255 : 0;
                }
            }
        }
    };
    static Cursors cursors;
    return kind==TableSelectionKind::rows ? cursors.row : kind==TableSelectionKind::columns ? cursors.column : cursors.cell;
}
}
