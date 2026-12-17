#pragma once

#include <filesystem>
#include <unordered_set>
#include <vector>

namespace agp {
template <typename Range>
void append_new_paths(std::vector<std::filesystem::path>& existing, const Range& incoming) {
    std::unordered_set<std::filesystem::path> seen;
    seen.reserve(existing.size() + incoming.size());
    seen.insert(existing.begin(), existing.end());
    for (const auto& path : incoming) {
        if (seen.insert(path).second)
            existing.push_back(path);
    }
}
}  // namespace agp
