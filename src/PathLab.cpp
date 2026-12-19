#include "PathLab.hpp"

namespace minigit {
std::filesystem::path metadataDirectory(const std::filesystem::path& root) {
    return root / ".minigit";
}

std::filesystem::path headFile(const std::filesystem::path& root) {
    // Reuse the metadata helper so .minigit is defined in one place.
    return metadataDirectory(root) / "HEAD";
}
} // namespace minigit
