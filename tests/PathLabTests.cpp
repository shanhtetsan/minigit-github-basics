#include "PathLab.hpp"
#include <iostream>

bool check (bool condition, const std::string& message) {
    if (!condition) {
        std::cerr << "PathLab check failed: " << message << "\n";
        return false;
    }
    return true;
}

int main() {
    // Baseline smoke check: the project and CTest wiring work before students
    // begin the path Issues. Add focused assertions with each Issue.
    std::filesystem::path sample = "course/repo";
    if (sample.filename() != "repo") {
        std::cerr << "path smoke check failed\n";
        return 1;
    }
    const std::filesystem::path root = "course/repo";
    if (!check(minigit::metadataDirectory(root) == root / ".minigit",
               "metadataDirectory should append .minigit to the root path")) {
        return 1;
    }
    // Issue 1: metadataDirectory works for ordinary and nested roots.
    if (!check(minigit::metadataDirectory("project") == std::filesystem::path("project") / ".minigit",
               "ordinary root should end in .minigit")) {
        return 1;
    }
    const std::filesystem::path nested = std::filesystem::path("work") / "team" / "minigit";
    if (!check(minigit::metadataDirectory(nested) == nested / ".minigit",
               "nested root should keep every folder and add .minigit")) {
        return 1;
    }
    if (!check(minigit::metadataDirectory(nested).filename() == ".minigit",
               "last part of the path should be .minigit")) {
        return 1;
    }

    // Issue 2: headFile is HEAD inside .minigit, for ordinary and nested roots.
    if (!check(minigit::headFile("project") == std::filesystem::path("project") / ".minigit" / "HEAD",
               "headFile should be project/.minigit/HEAD")) {
        return 1;
    }
    if (!check(minigit::headFile(nested) == minigit::metadataDirectory(nested) / "HEAD",
               "headFile should reuse metadataDirectory for a nested root")) {
        return 1;
    }

    std::cout << "PathLab smoke check passed\n";
    return 0;
}
