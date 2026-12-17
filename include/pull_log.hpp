#ifndef PULL_LOG_HPP
#define PULL_LOG_HPP

#include <cerrno>
#include <cstdio>
#include <filesystem>
#include <optional>
#include <string>
#include <string_view>

namespace scanner_detail {

// Create without truncating another worker's existing result, even if both
// runs have the same repository basename and timestamp.
inline std::optional<std::filesystem::path> write_pull_log(const std::filesystem::path& directory,
                                                           const std::filesystem::path& stem,
                                                           std::string_view contents) {
    for (unsigned int attempt = 0; attempt < 1024; ++attempt) {
        auto path = directory / stem;
        if (attempt != 0)
            path += "_" + std::to_string(attempt);
        path += ".log";

        std::FILE* file = nullptr;
#ifdef _MSC_VER
        const int error = _wfopen_s(&file, path.c_str(), L"wbx");
#elif defined(_WIN32)
        file = _wfopen(path.c_str(), L"wbx");
        const int error = file ? 0 : errno;
#else
        file = std::fopen(path.c_str(), "wbx");
        const int error = file ? 0 : errno;
#endif
        if (!file) {
            if (error == EEXIST)
                continue;
            return std::nullopt;
        }
        const bool wrote = contents.empty() || std::fwrite(contents.data(), 1, contents.size(),
                                                           file) == contents.size();
        const bool closed = std::fclose(file) == 0;
        if (wrote && closed)
            return path;

        std::error_code ignored;
        std::filesystem::remove(path, ignored);
        return std::nullopt;
    }
    return std::nullopt;
}

} // namespace scanner_detail

#endif // PULL_LOG_HPP
