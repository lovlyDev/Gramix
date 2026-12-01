/*
 * Copyright (C) 2026 lovlydev.
 * SPDX-License-Identifier: AGPL-3.0-only
 *
 * This file is part of Gramix.
 *
 * See LICENSE for details.
 */

#pragma once

#include <openssl/rand.h>
#include <array>
#include <cstdio>
#include <filesystem>
#include <stdexcept>
#include <string>

#ifdef _WIN32
#include <windows.h>
#else
#include <fcntl.h>
#include <unistd.h>
#endif

namespace gramix {
enum class PublishMode { create_only, replace };

inline void publish_file(const std::filesystem::path& path, const std::string& data, PublishMode mode) {
    std::array<unsigned char, 16> random{};
    if (RAND_bytes(random.data(), static_cast<int>(random.size())) != 1)
        throw std::runtime_error("Cannot generate temporary filename");
    std::string name = ".gramix-";
    constexpr char digits[] = "0123456789abcdef";
    for (auto byte : random) {
        name += digits[byte >> 4];
        name += digits[byte & 15];
    }
    const auto temp = path.parent_path() / name;
#ifdef _WIN32
    auto* file = _wfopen(temp.c_str(), L"wbx");
#else
    const int fd = ::open(temp.c_str(), O_WRONLY | O_CREAT | O_EXCL | O_CLOEXEC, 0600);
    if (fd < 0) throw std::runtime_error("Cannot create temporary file");
    auto* file = ::fdopen(fd, "wb");
    if (!file) { ::close(fd); ::unlink(temp.c_str()); }
#endif
    if (!file) throw std::runtime_error("Cannot create temporary file");
    struct Cleanup {
        const std::filesystem::path& path;
        ~Cleanup() { std::error_code ec; std::filesystem::remove(path, ec); }
    } cleanup{temp};
    const bool written = std::fwrite(data.data(), 1, data.size(), file) == data.size();
    if (std::fclose(file) != 0 || !written) throw std::runtime_error("Cannot write result file");
#ifdef _WIN32
    if (!MoveFileExW(temp.c_str(), path.c_str(), mode == PublishMode::replace ? MOVEFILE_REPLACE_EXISTING : 0))
        throw std::runtime_error("Cannot publish result file");
#elif defined(__linux__)
    if (::renameat2(AT_FDCWD, temp.c_str(), AT_FDCWD, path.c_str(),
                    mode == PublishMode::create_only ? RENAME_NOREPLACE : 0) != 0)
        throw std::runtime_error("Cannot publish result file");
#else
    if (mode == PublishMode::replace) std::filesystem::rename(temp, path);
    else std::filesystem::create_hard_link(temp, path);
#endif
}
}
