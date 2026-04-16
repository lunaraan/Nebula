//
// Created by Danac on 07/13/2025.
//

#include "FileHelper.h"

#include <fstream>

#include <windows.h>

#include "../Console/Logger.h"
#include "../Json/json.hpp"
#include "../Json/JSONFiles.h"

namespace Nebula::Files::impl {
    fs::path GetExecutableParent() {
        wchar_t path[MAX_PATH];
        GetModuleFileNameW(nullptr, path, MAX_PATH);
        return fs::path(path).parent_path();
    }

    OptionalPath GetLocalAppData() {
        const char *localAppData = getenv("LOCALAPPDATA");
        if (!localAppData) {
            Logger::LogWarning("Env var 'LOCALAPPDATA' not found. Please make sure it exists");
            return {};
        }
        return fs::path(localAppData);
    }

    OptionalPath CreateRegGamesJson(const fs::path &nebulaAppData) {
        OptionalPath regGamesPath = {};
        // Create in exe parent
        {
            fs::path location = GetExecutableParent() / REGISTERED_GAMES_NAME;
            if (std::ofstream file(location); file.is_open()) {
                regGamesPath = std::move(location);
                JSON::JSONFiles::InitializeJSON(file);
            }
            else {
                constexpr std::string_view error = "Couldn't create JSON file in executable parent";
                Logger::LogWarning(error);
            }
        }

        // Create in %LOCALAPPDATA%\Nebula
        {
            fs::path location = nebulaAppData / REGISTERED_GAMES_NAME;
            if (std::ofstream file(location); file.is_open()) {
                regGamesPath = std::move(location);
                JSON::JSONFiles::InitializeJSON(file);
            }
            else {
                constexpr std::string_view error = "Couldn't create JSON file in %LOCALAPPDATA%";
                Logger::LogError(error);
            }
        }

        return regGamesPath;
    }
}

namespace Nebula::Files {
    OptionalPath FileHelper::GetRegisteredGames() {
        const OptionalPath nebulaAppData = GetNebulaAppData();
        if (!nebulaAppData.has_value()) return {};

        fs::path registeredGames = nebulaAppData.value() / REGISTERED_GAMES_NAME;
        if (!fs::exists(registeredGames)) {
            //constexpr std::string_view creationError = REGISTERED_GAMES_NAME + " not found in %LOCALAPPDATA%\\Nebula. Attempting creation";
            Logger::LogLn("registered-games.json not found in %LOCALAPPDATA%\\Nebula. Attempting creation", Colors::Cyan);

            const OptionalPath path = impl::CreateRegGamesJson(nebulaAppData.value());
            if (path.has_value()) {
                registeredGames = path.value();
                Logger::LogLn("Successfully created JSON", Colors::Green);
            }
            else {
                return {};
            }
        }

        return registeredGames;
    }

    fs::path FileHelper::GetExecutableParent() {
        return impl::GetExecutableParent();
    }

    OptionalPath FileHelper::GetNebulaAppData() {
        const OptionalPath appDataPath = impl::GetLocalAppData();
        if (!appDataPath.has_value()) return {};

        fs::path nebulaPath = appDataPath.value() / "Nebula";
        if (!fs::exists(nebulaPath)) {
            if (const bool created = fs::create_directory(nebulaPath); !created) return {};
        }

        return nebulaPath;
    }
}