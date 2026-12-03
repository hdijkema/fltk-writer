// SPDX-License-Identifier: LGPL-2.0-only WITH FLTK-exception
#include <opendoc.h>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

using Document = std::unique_ptr<OdDocument, decltype(&opendoc_free)>;
using Buffer = std::unique_ptr<OdBuffer, decltype(&opendoc_buffer_free)>;

// Copy while the Rust buffer is alive; Rust also releases its allocation.
std::string take(OdBuffer* raw) {
    Buffer buffer(raw, opendoc_buffer_free);
    if (!buffer) throw std::runtime_error("OpenDoc call failed");
    return {reinterpret_cast<const char*>(opendoc_buffer_data(buffer.get())),
            opendoc_buffer_len(buffer.get())};
}

// Write only synthetic results, checking errors before reporting success.
void write(const std::filesystem::path& path, const std::string& bytes) {
    std::ofstream out(path, std::ios::binary);
    out.exceptions(std::ios::badbit | std::ios::failbit);
    out.write(bytes.data(), static_cast<std::streamsize>(bytes.size()));
}

// Exercise the unmodified upstream ABI from a statically linked C++ program.
// There is no FLTK, Scheme, patient database or second document model here.
int main(int argc, char** argv) {
    try {
        const auto folder = std::filesystem::absolute(argc > 1 ? argv[1] : "probe-output");
        std::filesystem::create_directories(folder);
        if (opendoc_abi_version() != OPENDOC_ABI_VERSION)
            throw std::runtime_error("ABI mismatch");
        const auto start = std::chrono::steady_clock::now();
        Document doc(opendoc_from_spec(R"({"sections":[{"children":[{"type":"paragraph","text":"Synthetic writer probe"},{"type":"paragraph","children":[{"type":"text","text":"Styled text","bold":true,"font":"Liberation Serif","size":22}]}]}]})"), opendoc_free);
        if (!doc) throw std::runtime_error("Cannot create document");
        const auto before = take(opendoc_call(doc.get(), "text", nullptr));
        write(folder / "edit.json", take(opendoc_call(doc.get(), "edit",
            R"([{"op":"replaceAll","find":"probe","replace":"proof"}])")));
        const auto after = take(opendoc_call(doc.get(), "text", nullptr));
        if (before == after || after.find("proof") == std::string::npos)
            throw std::runtime_error("Edit did not change text");
        const auto docx = take(opendoc_save(doc.get(), "docx", "semantic"));
        write(folder / "synthetic.docx", docx);
        write(folder / "save-report.json", take(opendoc_call(doc.get(), "lastSaveReport", nullptr)));
        Document reopened(opendoc_open(reinterpret_cast<const uint8_t*>(docx.data()), docx.size(), nullptr), opendoc_free);
        if (!reopened || take(opendoc_call(reopened.get(), "text", nullptr)) != after)
            throw std::runtime_error("DOCX text roundtrip differs");
        const auto pdf = take(opendoc_to_pdf(reopened.get()));
        const auto png = take(opendoc_render_png(reopened.get(), 0, 96));
        if (!pdf.starts_with("%PDF-") || !png.starts_with("\x89PNG"))
            throw std::runtime_error("Export signature mismatch");
        write(folder / "synthetic.pdf", pdf);
        write(folder / "page.png", png);
        write(folder / "page-count.json", take(opendoc_call(reopened.get(), "pageCount", nullptr)));
        const auto elapsed = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - start).count();
        std::cout << "PASS static C++ ABI, edit, DOCX reopen, PDF, PNG; " << elapsed << " ms\n";
        return 0;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        Buffer details(opendoc_last_error(), opendoc_buffer_free);
        if (details) std::cerr.write(reinterpret_cast<const char*>(opendoc_buffer_data(details.get())), opendoc_buffer_len(details.get()));
        return 1;
    }
}
