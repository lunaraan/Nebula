//
// Created by Danac on 07/15/2025.
//

#include "JSONFiles.h"
#include <fstream>

namespace Nebula::JSON {
    void JSONFiles::InitializeJSON(std::ofstream &file) {
        constexpr std::string_view EMPTY_JSON = "{}";
        file << EMPTY_JSON;
    }
}
