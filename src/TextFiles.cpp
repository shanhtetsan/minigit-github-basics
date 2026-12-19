#include "TextFiles.hpp"
#include <fstream>
#include <system_error>

namespace minigit {

bool writeText(const std::filesystem::path& file, const std::string& text, std::string& error) {
    // Create the parent folder first, if the path has one.
    const std::filesystem::path parent = file.parent_path();
    if (!parent.empty()) {
        std::error_code ec;
        std::filesystem::create_directories(parent, ec);
        if (ec) {
            error = "cannot create folder " + parent.string() + ": " + ec.message();
            return false;
        }
    }

    std::ofstream out(file, std::ios::binary | std::ios::trunc);
    if (!out) {
        error = "cannot open " + file.string() + " for writing";
        return false;
    }
    out << text;
    if (!out) {
        error = "cannot write to " + file.string();
        return false;
    }
    return true;
}

} // namespace minigit
