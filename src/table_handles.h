// SPDX-License-Identifier: LGPL-2.0-only WITH FLTK-exception
#pragma once
#include "fltk_writer/layout.h"
#include "fltk_writer/text_editor.h"
class Fl_RGB_Image;
namespace fltk_writer::detail {
// Derived page-local affordances. No document mutation, GUI state or borrowed rows.
struct TableFrame {
    ObjectId table=0;
    double left=0,top=0,right=0,bottom=0;
    bool primary=false,terminal=false;
    bool operator==(const TableFrame&) const = default;
};
struct TableInsertion {
    bool column=false;
    std::size_t before=0;
    double x=0,y=0;
    bool operator==(const TableInsertion&) const = default;
};
// Find the innermost visible table near a point, including its logical-pixel halo
// expressed in twips. Continuations/repeated headers never impersonate a start.
std::optional<TableFrame> table_frame_at(const LayoutResult&,std::size_t page,double x,double y,double halo);
// Hit insertion seams outside the text/select gutters. Hidden span separators,
// repeated/continued row edges and dimensions already at the engine limit reject.
std::optional<TableInsertion> table_insertion_at(const LayoutResult&,std::size_t page,const TableFrame&,double x,double y,double scale);
// GUI-thread-only immutable cursor artwork; process lifetime, no caller ownership.
const Fl_RGB_Image& table_selection_cursor(TableSelectionKind);
}
