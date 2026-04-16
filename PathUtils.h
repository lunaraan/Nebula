//
// Created by Danac on 06/16/2025.
//
#pragma once

#include <filesystem>
namespace fs = std::filesystem;

class PathUtils {
public:
    PathUtils() = delete;
    static bool PathExists(const fs::path& path);
    static bool IsReadOnly(const fs::path& path);
};