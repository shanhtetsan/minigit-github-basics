#pragma once
#include <filesystem>
#include <string>

namespace minigit {

// Create any missing parent folders, then write text to the file.
// Returns true on success. On failure returns false and puts the reason in error.
bool writeText(const std::filesystem::path& file, const std::string& text, std::string& error);

// Read the whole file into text.
// Returns true on success. If the file is missing or unreadable, returns false
// and puts the reason in error; text is left unchanged.
bool readText(const std::filesystem::path& file, std::string& text, std::string& error);

} // namespace minigit
