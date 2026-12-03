// SPDX-License-Identifier: LGPL-2.0-only WITH FLTK-exception
#include "fltk_writer/view.h"
#include <FL/Fl.H>
#include <FL/Fl_Button.H>
#include <FL/Fl_Box.H>
#include <FL/Fl_Double_Window.H>
#include <FL/Fl_Input.H>
#include <FL/fl_ask.H>
#include <iostream>
#include <string_view>

struct Example {
    std::shared_ptr<fltk_writer::Document> document;
    fltk_writer::Fl_Writer_View* left = nullptr;
    Fl_Input* text = nullptr;
};

// All example commands go through the same transaction authority as a macro/AI.
void append(Fl_Widget*, void* context) {
    auto& example = *static_cast<Example*>(context);
    try {
        example.document->edit("Add paragraph", [&](fltk_writer::Edit& edit) {
            edit.append_paragraph(example.text->value());
        });
    } catch (const std::exception& error) { fl_alert("%s", error.what()); }
}

void prefix(Fl_Widget*, void* context) {
    auto& example = *static_cast<Example*>(context);
    try {
        example.document->edit("Insert at paragraph start", [&](fltk_writer::Edit& edit) {
            edit.insert({example.left->selected_paragraph(), 0}, example.text->value());
        });
    } catch (const std::exception& error) { fl_alert("%s", error.what()); }
}

// Two views bind the same model. This is a diagnostic component example, not
// a word-processing UI or an engine that already performs page layout.
int main(int argc, char** argv) {
    Example example{std::make_shared<fltk_writer::Document>()};
    example.document->edit("Synthetic document", [](fltk_writer::Edit& edit) {
        edit.insert({1, 0}, "One document, two independent views.");
        edit.append_paragraph("Select a paragraph in either view.");
        edit.append_paragraph("Commands edit the model; Undo applies to the shared document.");
        edit.append_paragraph("Unicode: café, naïef, Ελληνικά.");
    });
    example.document->clear_history();
    Fl::scheme("gtk+");
    Fl_Double_Window window(1020, 460, "fltk-writer | C++ component foundation");
    auto* heading = new Fl_Box(20, 12, 980, 30,
        "Diagnostic paragraph views - pagination and text-caret editing follow next");
    heading->align(FL_ALIGN_LEFT | FL_ALIGN_INSIDE);
    example.left = new fltk_writer::Fl_Writer_View(20, 50, 480, 310, example.document);
    new fltk_writer::Fl_Writer_View(520, 50, 480, 310, example.document);
    example.text = new Fl_Input(20, 380, 350, 30);
    example.text->value("New text ");
    auto* add = new Fl_Button(385, 380, 150, 30, "Add paragraph");
    add->callback(append, &example);
    auto* insert = new Fl_Button(545, 380, 190, 30, "Insert at left selection");
    insert->callback(prefix, &example);
    auto* undo = new Fl_Button(755, 380, 110, 30, "Undo");
    undo->callback([](Fl_Widget*, void* p) {
        static_cast<Example*>(p)->document->undo();
    }, &example);
    auto* redo = new Fl_Button(880, 380, 110, 30, "Redo");
    redo->callback([](Fl_Widget*, void* p) {
        static_cast<Example*>(p)->document->redo();
    }, &example);
    window.end();
    window.resizable(example.left);
    window.show();
    if (argc == 2 && std::string_view(argv[1]) == "--smoke") {
        append(nullptr, &example);
        prefix(nullptr, &example);
        example.document->undo();
        example.document->redo();
        Fl::add_timeout(0.2, [](void* p) { static_cast<Fl_Double_Window*>(p)->hide(); }, &window);
    }
    return Fl::run();
}
