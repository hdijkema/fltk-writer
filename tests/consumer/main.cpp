// SPDX-License-Identifier: LGPL-2.0-only WITH FLTK-exception
#include <fltk_writer/fields.h>
#ifdef WRITER_CONSUMER_WITH_VIEW
#include <fltk_writer/view.h>
#include <FL/Fl.H>
#include <FL/Fl_Double_Window.H>
#endif

// Compile/link through the installed package only, exercising transitive Unicode
// linkage and optionally the separate FLTK export rather than build-tree aliases.
int main() {
    auto document = std::make_shared<fltk_writer::Document>();
    document->edit("Consumer", [](fltk_writer::Edit& edit) { edit.insert({1, 0}, "Installed component"); });
    if (document->snapshot()->paragraphs[0]->text != "Installed component") return 1;
    auto range = document->track({{{1, 0}}, {{1, 9}}});
    document->edit("Style", [](fltk_writer::Edit& edit) {
        fltk_writer::ParagraphStyle style;
        style.character.bold = true;
        style.character_origin = fltk_writer::StyleOrigin::direct;
        edit.set_style(1, style);
    });
    if (!document->snapshot()->paragraphs[0]->style.character.bold) return 4;
    if (fltk_writer::grapheme_boundaries("abc").size() != 4) return 5;
    if (range.value().last.position.byte_offset != 9) return 6;
    fltk_writer::FieldId reference = 0;
    document->edit("Reference", [&](fltk_writer::Edit& edit) {
        const auto target = edit.add_bookmark("consumer", {{{1, 0}}, {{1, 9}}});
        reference = edit.add_field(fltk_writer::FieldKind::bookmark_text, {{1, 0}}, target);
    });
    if (fltk_writer::evaluate_field(*document->snapshot(), reference).text != "Installed") return 7;
    document->edit("Installed topology", [](fltk_writer::Edit& edit) {
        const auto table = edit.insert_table(fltk_writer::body_story, 1, 1, 2);
        const auto cell = fltk_writer::find_table(edit.state(), table).cells.front();
        const auto paragraph = fltk_writer::find_story(edit.state(), cell).blocks.front().id;
        edit.insert({paragraph, 0}, "Installed cell");
    });
    fltk_writer::validate_structure(*document->snapshot());
    if (document->snapshot()->tables.size() != 1) return 8;
#ifdef WRITER_CONSUMER_WITH_VIEW
    Fl_Double_Window window(400, 160);
    auto* view = new fltk_writer::Fl_Writer_View(10, 10, 380, 140, document);
    window.end();
    window.show();
    Fl::check();
    if (view->document() != document) return 2;
    window.hide();
#endif
    return document->undo() ? 0 : 3;
}
