// SPDX-License-Identifier: LGPL-2.0-only WITH FLTK-exception
#include "fltk_writer/view.h"
#include <FL/Fl.H>
#include <FL/Fl_Double_Window.H>
#include <FL/Fl_PNG_Image.H>
#include <FL/fl_draw.H>
#include <iostream>
#include <stdexcept>

// Run with a display: independent selections survive a shared edit/undo and the
// remaining view stays subscribed after the other widget is destroyed.
int main(int argc, char** argv) {
    try {
        auto document = std::make_shared<fltk_writer::Document>();
        fltk_writer::ParagraphId second = 0;
        document->edit("Seed", [&](fltk_writer::Edit& edit) {
            edit.insert({1, 0}, "First paragraph");
            second = edit.append_paragraph("Second paragraph");
        });
        Fl_Double_Window window(700, 300, "fltk-writer native contracts");
        auto* left = new fltk_writer::Fl_Writer_View(10, 10, 330, 280, document);
        auto* right = new fltk_writer::Fl_Writer_View(350, 10, 340, 280, document);
        window.end();
        right->select_paragraph(second);
        window.show();
        Fl::check();
        document->edit("Shared edit", [&](fltk_writer::Edit& edit) { edit.insert({1, 0}, "New "); });
        if (left->selected_paragraph() != 1 || right->selected_paragraph() != second)
            throw std::runtime_error("Views do not have independent selection");
        document->undo();
        if (right->selected_paragraph() != second) throw std::runtime_error("Undo moved other selection");
        Fl::check();
        if (argc == 2) {
            std::unique_ptr<Fl_RGB_Image> image(fl_capture_window(&window, 0, 0, window.w(), window.h()));
            if (!image || fl_write_png(argv[1], image.get()) != 0)
                throw std::runtime_error("Cannot capture diagnostic views");
        }
        delete left;
        document->redo();
        Fl::check();
        window.hide();
        std::cout << "PASS native shared document and view lifetime\n";
        return 0;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
