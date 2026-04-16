//
// Created by Danac on 07/12/2025.
//

#include "JSONSerializer.h"

#include <fstream>

#include "../Console/Console.h"

namespace fs = std::filesystem;

namespace Nebula::JSON {
    void JsonSerializer::Serialize(const json &data, const fs::path &fileLocation) {
        std::ofstream file(fileLocation, std::ios::trunc);
        if (!file.is_open()) {
            throw std::runtime_error("File cannot be opened for serialization");
        }
        file << data.dump(4) << std::endl;
    }

    void JsonSerializer::Serialize(const json &data, std::ofstream &file) {
        if (!file.is_open()) {
            throw std::runtime_error("File is not open for serialization");
        }
        file << data.dump(4) << std::endl;
    }

    json JsonSerializer::Deserialize(const fs::path &fileLocation) {
        std::ifstream file(fileLocation);
        if (!file.is_open()) {
            throw std::runtime_error("File cannot be opened for deserialization");
        }
        json j;
        file >> j;
        return std::move(j);
    }
}
