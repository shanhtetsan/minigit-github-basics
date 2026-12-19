#pragma once
#include <filesystem>
#include <string>

namespace minigit {

// Create any missing parent folders, then write text to the file.
// Returns true on success. On failure returns false and puts the reason in error.
bool writeText(const std::filesystem::path& file, const std::string& text, std::string& error);

} // namespace minigit
