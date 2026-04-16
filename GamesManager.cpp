//
// Created by Danac on 07/08/2025.
//

#include "GamesManager.h"

#include "Result.h"
#include "StringUtils.h"
#include "Console/Logger.h"
#include "Files/FileHelper.h"
#include "Json/json.hpp"
#include "Json/JSONSerializer.h"

using json = nlohmann::json;
namespace fs = std::filesystem;

namespace Nebula {
    namespace impl {
        json CreateGameJson(const Game *game) {
            json gameData;
            gameData["location"] = game->GetPath();
            gameData["mods"] = {};
            gameData["alias"] = game->GetAlias();
            return gameData;
        }
    }

    GamesManager::GamesManager() {
        if (const OptionalPath path = Files::FileHelper::GetRegisteredGames(); path.has_value()) {
            m_registeredPath = path.value();
        }
        else {
            m_registeredPath = GetFallbackPath();
            constexpr std::string_view warning = "Using fallback 'registered-games'. Consider using 'sync'";
            Logger::LogWarning(warning);
        }
        RegisterExisting();
    }

    void GamesManager::RegisterGame(const fs::path &gamePath, const std::string &gameAlias) {
        if (const auto [Success, Reason] = CanCreateGame(gamePath, gameAlias); !Success) {
            Logger::LogError(Reason);
            return;
        }

        auto game = std::make_unique<Game>(gamePath, gameAlias);
        if (!game->IsGameValid()) {
            constexpr std::string_view gameInvalidError = "Can't register game. Invalid game";
            Logger::LogError(gameInvalidError);
            return;
        }

        const json newGame = impl::CreateGameJson(game.get());
        json data;
        try {
            data = JSON::JsonSerializer::Deserialize(m_registeredPath);
        } catch (const std::runtime_error &e) {
            Logger::LogError(e.what());
            return;
        }

        data[gameAlias] = newGame;

        JSON::JsonSerializer::Serialize(data, m_registeredPath);
        m_registeredGames.push_back(std::move(game));

        constexpr std::string_view success = "Successfully registered game";
        Logger::LogLn(success, Colors::Green);
    }

    void GamesManager::UnregisterGame(const std::string &gameAlias) {
        StringVec potentialGameAliases;
        for (int i = 0; i < m_registeredGames.size(); i++) {
            const auto &game = m_registeredGames[i];
            const std::string thisAlias = game->GetAlias();
            if (thisAlias != gameAlias) {
                constexpr int MIN = 5;
                const int MAX = static_cast<int>(gameAlias.length() / 2);

                const int threshold = std::min(MIN, MAX);
                const int distance = StringUtils::GetLevenshteinDistance(gameAlias, thisAlias);
                if (distance <= threshold) {
                    potentialGameAliases.push_back(thisAlias);
                }
                continue;
            }

            json data;
            try {
                data = JSON::JsonSerializer::Deserialize(m_registeredPath);
            } catch (const std::runtime_error &e) {
                Logger::LogError(e.what());
                return;
            }

            if (!data.contains(gameAlias)) {
                constexpr std::string_view error = "Unable to unregister: game not found in JSON";
                Logger::LogError(error);
                return;
            }

            data.erase(gameAlias);
            m_registeredGames.erase(m_registeredGames.begin() + i);
            JSON::JsonSerializer::Serialize(data, m_registeredPath);

            constexpr std::string_view success = "Successfully unregistered game";
            Logger::LogLn(success, Colors::Green);
            return;
        }
        constexpr std::string_view error = "Unable to unregister: game not found";
        Logger::LogError(error);

        if (!potentialGameAliases.empty()) {
            Logger::LogLn("Did you mean...", Colors::BrightBlue);
            for (const std::string &alias : potentialGameAliases) {
                Logger::LogLn("'" + alias += "'", Colors::BrightBlue);
            }
        }
    }

    void GamesManager::EditAlias(const std::string &oldAlias, const std::string &newAlias) const {
        json data = JSON::JsonSerializer::Deserialize(m_registeredPath);
        if (data.empty()) {
            constexpr std::string_view error = "Unable to deserialize data to edit alias";
            Logger::LogError(error);
            return;
        }
        if (!data.contains(oldAlias)) {
            constexpr std::string_view error = "Alias provided does not exist";
            Logger::LogError(error);
            return;
        }

        const auto value = data[oldAlias];
        data.erase(oldAlias);
        data[newAlias] = value;

        Logger::LogLn(data.dump(4));
        JSON::JsonSerializer::Serialize(data, m_registeredPath);
    }

    void GamesManager::AddGameMod(const std::string &gameAlias, const std::string &modPathName) {

    }

    const fs::path &GamesManager::GetRegisteredPath() const {
        return m_registeredPath;
    }

    fs::path GamesManager::GetFallbackPath() {
        const fs::path parent = Files::FileHelper::GetExecutableParent();
        fs::path fallback = parent / Files::REGISTERED_GAMES_NAME;
        return fallback;
    }

    const std::vector<std::unique_ptr<Game>> *GamesManager::GetGames() const {
        return &m_registeredGames;
    }

    void GamesManager::RegisterExisting() {
        json data;
        try {
            data = std::move(JSON::JsonSerializer::Deserialize(m_registeredPath));
        } catch (const std::runtime_error &e) {
            Logger::LogError(e.what());
            return;
        }

        for (const auto &[gameName, gameData] : data.items()) {
            const std::string location = gameData["location"];
            auto game = std::make_unique<Game>(location, gameName);
            m_registeredGames.push_back(std::move(game));
        }
    }

    Result GamesManager::CanCreateGame(const fs::path &path, const std::string &alias) const {
        if (!fs::exists(path)) {
            return {false, "Invalid path"};
        }
        const json data = JSON::JsonSerializer::Deserialize(m_registeredPath);
        for (const auto &[gameName, gameData] : data.items()) {
            if (alias == gameName) {
                return {false, "Alias already exist"};
            }
            if (path == static_cast<fs::path>(gameData["location"])) {
                return {false, "Game already registered"};
            }
        }

        return {true};
    }
}
