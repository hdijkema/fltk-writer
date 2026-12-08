// SPDX-License-Identifier: LGPL-2.0-only WITH FLTK-exception
#pragma once
#include <turjan/layout.h>
#include <algorithm>
#include <array>
#include <cmath>

namespace fltk_writer::detail {
// Derived screen-only geometry; no source pointers, authored values or font resources.
struct FormattingMark {
    enum Kind { space, nonbreaking_space, tab, line_break, paragraph, cell_end } kind;
    std::array<double,10> points{};
    double size=0,left=0,top=0,width=0,height=0;
    int angle=0;
    bool operator==(const FormattingMark&) const = default;
};

// Derive marks from retained source and canonical caret/cluster geometry, including
// empty paragraphs, consumed LF, repeated headers and quarter-turned table text.
inline std::vector<FormattingMark> formatting_marks(const turjan::DocumentState& document,const turjan::LineBox& line) {
    using namespace turjan;
    std::vector<FormattingMark> result;
    const auto& source=find_paragraph(document,line.paragraph);
    const double size=line.runs.empty() ? source.style.character.size : line.runs.back().shaped.size;
    auto add=[&](FormattingMark::Kind kind,double x,double width) -> FormattingMark& {
        FormattingMark mark{}; mark.kind=kind; mark.size=size;
        const auto bounds=line_rectangle(line,x-size*.15,line.top,width+size*.3,line.clip_to_line ? line.height : std::max(line.height,line.baseline-line.top+size*.3));
        mark.left=bounds.x; mark.top=bounds.y; mark.width=bounds.width; mark.height=bounds.height;
        if(line.horizontal_clip) {
            const auto right=std::min(mark.left+mark.width,line.horizontal_clip->right);
            mark.left=std::max(mark.left,line.horizontal_clip->left); mark.width=std::max(0.,right-mark.left);
        }
        if(line.vertical_clip) {
            const auto bottom=std::min(mark.top+mark.height,line.vertical_clip->bottom);
            mark.top=std::max(mark.top,line.vertical_clip->top); mark.height=std::max(0.,bottom-mark.top);
        }
        mark.angle=line.rotation.direction==CellTextDirection::clockwise ? -90 : line.rotation.direction==CellTextDirection::counterclockwise ? 90 : 0;
        result.push_back(mark); return result.back();
    };
    auto point=[&](FormattingMark& mark,int index,double x,double y) {
        const auto p=line_point(line,x,y); mark.points[index*2]=p.x; mark.points[index*2+1]=p.y;
    };
    double end_x=line.left+line.width,first_x=line.left;
    for(const auto& caret:line.carets) {
        if(caret.byte_offset==line.last) end_x=caret.x;
        if(caret.byte_offset==line.first) first_x=caret.x;
    }
    const bool rtl=end_x<first_x;
    double trailing_advance=0;
    for(const auto& cluster:line.clusters) {
        if(cluster.first>=line.last || cluster.first>=source.text.size()) continue;
        const auto character=source.text[cluster.first];
        const bool nbsp=source.text.compare(cluster.first,2,"\xc2\xa0")==0;
        if(character!=' ' && character!='\t' && !nbsp) continue;
        double left=std::min(cluster.left,cluster.right),width=std::abs(cluster.right-cluster.left);
        // Collapsed trailing spaces have no advance in the printed layout.
        // Spread their diagnostic dots in the gutter without moving any caret.
        if(character==' ' && width<.001) {
            width=size*.28;
            left+=rtl ? -trailing_advance-width : trailing_advance;
            trailing_advance+=width;
        }
        auto& mark=add(character=='\t' ? FormattingMark::tab : nbsp ? FormattingMark::nonbreaking_space : FormattingMark::space,left,width);
        const double middle=line.top+line.height*.55;
        if(character=='\t') {
            const double start=left+width*.15,end=left+width*.85,head=std::min(size*.2,width*.2);
            point(mark,0,start,middle); point(mark,1,end,middle);
            point(mark,2,end-head,middle-head); point(mark,3,end-head,middle+head);
        } else point(mark,0,left+width/2,middle);
    }
    if(line.last==source.text.size() || (line.last<source.text.size() && source.text[line.last]=='\n')) {
        double x=end_x+(rtl ? -trailing_advance : trailing_advance);
        const auto& story=find_story(document,line.story);
        const bool cell=story.kind==StoryKind::table_cell && !story.blocks.empty() && story.blocks.back().kind==BlockKind::paragraph && story.blocks.back().id==line.paragraph;
        const auto kind=line.last<source.text.size() ? FormattingMark::line_break : cell ? FormattingMark::cell_end : FormattingMark::paragraph;
        // An RTL end marker belongs to the left of its logical end caret.
        if(kind!=FormattingMark::line_break && rtl) x-=size*.7;
        auto& mark=add(kind,x,size*.85);
        if(kind==FormattingMark::line_break) {
            const double y=line.top+line.height*.6,left=x+size*.08,right=x+size*.65,head=size*.17;
            point(mark,0,right,y-size*.35); point(mark,1,right,y); point(mark,2,left,y);
            point(mark,3,left+head,y-head); point(mark,4,left+head,y+head);
        } else point(mark,0,x+size*.06,line.baseline);
    }
    return result;
}
}
