//
// Created by Danac on 07/13/2025.
//

#pragma once

#include <filesystem>

namespace fs = std::filesystem;

using OptionalPath = std::optional<fs::path>;

namespace Nebula::Files {
    constexpr std::string_view REGISTERED_GAMES_NAME = "registered-games.json";

    class FileHelper {
    public:
        FileHelper() = delete;
        ~FileHelper() = delete;

        static fs::path GetExecutableParent();
        static OptionalPath GetRegisteredGames();
        static OptionalPath GetSteamPath();
    private:
        static OptionalPath GetNebulaAppData();
    };
}