//
// Created by Danac on 07/12/2025.
//

#pragma once
#include "json.hpp"

using json = nlohmann::json;

namespace fs = std::filesystem;

namespace Nebula::JSON {
    class JsonSerializer {
    public:
        static void Serialize(const json &data, const fs::path &fileLocation);
        static void Serialize(const json &data, std::ofstream &file);
        static json Deserialize(const fs::path &fileLocation);
    };
}
