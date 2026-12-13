// SPDX-License-Identifier: LGPL-2.0-only WITH FLTK-exception
#include <fltk_writer/formatting.h>
#include <turjan/text_editor.h>
#include <iostream>
#include <limits>

namespace {
void require(bool value, const char* message) {
    if (!value) throw std::runtime_error(message);
}
}

// A second headless host uses only the public writer target: mixed state,
// canonical history/selection and failed multi-target publication remain shared.
int main() {
    using namespace turjan;
    using namespace fltk_writer;
    try {
        auto document = std::make_shared<Document>();
        TextEditor first(document), second(document);
        first.insert("First paragraph\nSecond paragraph");
        const auto paragraphs = body_paragraphs(document->snapshot());
        require(paragraphs.size() == 2, "Missing authored paragraphs");
        const auto a = paragraphs[0], b = paragraphs[1];
        second.select({{{b, 0}}, {{b, 6}}});
        const auto selection = second.selection();
        const auto original = document->snapshot();
        ParagraphFormatPatch patch;
        patch.bold = true;
        patch.after = 120;
        apply_format_to(*document, paragraphs, patch);
        auto summary = paragraph_format_for(document->snapshot(), paragraphs);
        require(summary.count == 2 && summary.bold == true && summary.after == 120,
                "Common formatting was not applied to both paragraphs");
        const auto retained = second.selection();
        require(retained.first.position.paragraph == selection.first.position.paragraph &&
                retained.first.position.byte_offset == selection.first.position.byte_offset &&
                retained.last.position.paragraph == selection.last.position.paragraph &&
                retained.last.position.byte_offset == selection.last.position.byte_offset &&
                second.selected_text() == "Second",
                "Other host selection changed");
        document->undo();
        require(find_paragraph(*document->snapshot(), a).style == find_paragraph(*original, a).style &&
                find_paragraph(*document->snapshot(), b).style == find_paragraph(*original, b).style,
                "Formatting did not undo as one command");
        document->redo();
        patch.bold = false;
        apply_format_to(*document, {b}, patch);
        summary = paragraph_format_for(document->snapshot(), paragraphs);
        require(!summary.bold && summary.after == 120, "Mixed bold lost independent common spacing");
        const auto unchanged = document->snapshot();
        bool rejected = false;
        try {
            patch.bold = false;
            apply_format_to(*document, {a, std::numeric_limits<ParagraphId>::max()}, patch);
        } catch (const std::out_of_range&) { rejected = true; }
        require(rejected && document->snapshot() == unchanged,
                "Invalid later target published an earlier target");
        apply_format_to(*document, paragraphs, {});
        require(document->snapshot() == unchanged, "Empty patch published a revision");
        apply_preset_to(*document, paragraphs, ParagraphPreset::heading2);
        const auto style_id = find_paragraph(*document->snapshot(), a).style_definition;
        require(style_id && style_id == find_paragraph(*document->snapshot(), b).style_definition,
                "Preset did not bind both paragraphs to one document definition");
        document->undo();
        require(find_paragraph(*document->snapshot(), a).style_definition ==
                find_paragraph(*unchanged, a).style_definition, "Preset did not undo atomically");
        require(parse_points(" 1,25 ") == 25 && point_text(25) == "1.25" && !parse_points(" "),
                "Point parsing changed at the component boundary");
        std::cout << "Writer formatting consumer passed\n";
        return 0;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
