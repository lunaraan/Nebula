//
// Created by Danac on 07/15/2025.
//

#pragma once
#include <iosfwd>

namespace Nebula::JSON {
    class JSONFiles {
    public:
        JSONFiles() = delete;
        ~JSONFiles() = delete;

        static void InitializeJSON(std::ofstream &file);
    };
}
