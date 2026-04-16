//
// Created by Danac on 06/16/2025.
//

#include "PathUtils.h"
#include <windows.h>

bool PathUtils::PathExists(const fs::path& path) {
    return !path.empty() && fs::exists(path);
}

bool PathUtils::IsReadOnly(const fs::path& path) {
    const DWORD attributes = GetFileAttributes(path.string().c_str());
    if (attributes == INVALID_FILE_ATTRIBUTES) {
        return false;
    }
    return (attributes & FILE_ATTRIBUTE_READONLY) != 0;
}
