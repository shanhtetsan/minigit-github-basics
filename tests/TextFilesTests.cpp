#include "TextFiles.hpp"
#include <fstream>
#include <iostream>
#include <sstream>

namespace fs = std::filesystem;

static bool check(bool condition, const std::string& message) {
    if (!condition) {
        std::cerr << "TextFiles check failed: " << message << "\n";
        return false;
    }
    return true;
}

int main() {
    const fs::path temp = fs::temp_directory_path() / "minigit_textfiles_test";
    fs::remove_all(temp);
    bool ok = true;

    // Issue 3: writing into a new nested folder creates the folders and the text.
    const fs::path file = temp / "a" / "b" / "note.txt";
    std::string error;
    ok = ok && check(minigit::writeText(file, "hello minigit\n", error), "writeText should succeed: " + error);
    ok = ok && check(fs::exists(file), "file should exist after writeText");
    std::ifstream in(file, std::ios::binary);
    std::stringstream buffer;
    buffer << in.rdbuf();
    in.close();
    ok = ok && check(buffer.str() == "hello minigit\n", "file should hold the exact text");

    // Failure is reported, not ignored: a regular file cannot be used as a folder.
    std::string blockedError;
    const fs::path blocked = file / "child.txt";
    ok = ok && check(!minigit::writeText(blocked, "x", blockedError), "writing under a file should fail");
    ok = ok && check(!blockedError.empty(), "failure should explain why");

    fs::remove_all(temp);
    ok = ok && check(!fs::exists(temp), "temporary folder should be cleaned up");

    if (!ok) {
        return 1;
    }
    std::cout << "TextFiles checks passed\n";
    return 0;
}
