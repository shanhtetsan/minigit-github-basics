#include "TextFiles.hpp"
#include <fstream>
#include <sstream>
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

bool readText(const std::filesystem::path& file, std::string& text, std::string& error) {
    if (!std::filesystem::is_regular_file(file)) {
        error = "file not found: " + file.string();
        return false;
    }

    std::ifstream in(file, std::ios::binary);
    if (!in) {
        error = "cannot open " + file.string() + " for reading";
        return false;
    }
    std::stringstream buffer;
    buffer << in.rdbuf();
    text = buffer.str();
    return true;
}

} // namespace minigit
