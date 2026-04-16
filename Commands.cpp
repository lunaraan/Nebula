//
// Created by Danac on 06/21/2025.
//

#include "Commands.h"

#include <functional>

#include "Nebula.h"
#include "Console/Console.h"
#include "Console/Logger.h"
#include "Json/JSONFiles.h"
#include "Json/JSONSerializer.h"

using json = nlohmann::json;

namespace Nebula {
    NebulaApp *Commands::m_nebulaApp = nullptr;
    GamesManager *Commands::m_gamesManager = nullptr;

    const CommandsMap Commands::VALID_COMMANDS = { // ik the type is like 5 fuckass using statements, leave me alone
        {"--help", {"View this menu again", &ListHelp}},
        {"reg", {"Register a new game. E.g.: reg [path] [alias]", &RegisterGame} },
        {"ureg", {"Unregister an existing game by alias. E.g.: ureg [alias]", &UnregisterGame} },
        {"edit", {"Edit the alias of a game. E.g.: edit [alias] [new-alias]", &EditAlias}},
        {"add", {"Add a mod to a game. E.g.: add [mod-path] [game-alias]", &RegisterGame} }, // TODO: Add "adding" mod support
        {"sync", {"Synchronize registered-games.json and the fallback registered-games.json", &SyncJson}},
        {"list", {"List registered games", &ListGames}},
        {"--q", {"Quit the application", &QuitApp}}
    };

    void Commands::Init(NebulaApp *nebulaApp) {
        m_nebulaApp = nebulaApp;
        m_gamesManager = nebulaApp->GetGamesManager();
    }

    void Commands::RunCommand(const std::string &command, StringVec &args) {
        const auto &[desc, func] = VALID_COMMANDS.at(command);
        func(args);
    }

    void Commands::ListHelp(const StringVec &args) {
        Logger::LogLn("Command\t\tDescription");
        for (const auto &[command, pair] : VALID_COMMANDS) {
            const std::string &desc = pair.first;
            Logger::LogLn(command + "\t\t" += desc);
        }
    }

    void Commands::RegisterGame(const StringVec &args) {
        if (constexpr int MIN_ARGS = 2; !IsArgsValid(args, MIN_ARGS)) return;
        const std::string &path = args[0];
        const std::string &alias = args[1];
        m_gamesManager->RegisterGame(path, alias);
    }

    void Commands::UnregisterGame(const StringVec &args) {
        if (constexpr int MIN_ARGS = 1; !IsArgsValid(args, MIN_ARGS)) return;
        const std::string &alias = args[0];
        m_gamesManager->UnregisterGame(alias);
    }

    void Commands::EditAlias(const StringVec &args) {
        if (constexpr int MIN_ARGS = 2; !IsArgsValid(args, MIN_ARGS)) return;
        const std::string &oldAlias = args[0];
        const std::string &newAlias = args[1];
        m_gamesManager->EditAlias(oldAlias, newAlias);
    }

    void Commands::AddMod(const StringVec &args) {
        if (constexpr int MIN_ARGS = 2; !IsArgsValid(args, MIN_ARGS)) return;
        const std::string &alias = args[0];
        const std::string &modPath = args[1];
    }

    void Commands::SyncJson(const StringVec &args) {
        if (constexpr int MIN_ARGS = 1; !IsArgsValid(args, MIN_ARGS)) return;

        int syncMode;
        try {
            syncMode = std::stoi(args[0]);
        } catch (std::invalid_argument &e) {
            const std::string what = e.what();
            Logger::LogError("Invalid argument: " + what);
            return;
        } catch (std::out_of_range &e) {
            const std::string what = e.what();
            Logger::LogError("Out of range: " + what);
            return;
        } catch (std::exception &e) {
            const std::string what = e.what();
            Logger::LogError("Unexpected error: " + what);
            return;
        }

        const fs::path &regGamesPath = m_gamesManager->GetRegisteredPath();
        const fs::path fallbackPath = GamesManager::GetFallbackPath();

        json regGamesData;
        json fallbackData;
        try {
            regGamesData = JSON::JsonSerializer::Deserialize(regGamesPath);
            fallbackData = JSON::JsonSerializer::Deserialize(fallbackPath);
        } catch (std::exception &e) {
            constexpr std::string_view error = "Synchronization failed. Error:";
            Logger::LogError(error);
            Logger::LogError(e.what());
            return;
        }

        if (regGamesData == fallbackData) {
            Logger::LogLn("Files already synced");
            return;
        }

        constexpr int SYNC_FALLBACK = 0;
        constexpr int SYNC_REG = 1;
        if (syncMode <= SYNC_FALLBACK) {
            for (const auto &[key, value] : regGamesData.items()) {
                if (fallbackData.contains(key)) continue;
                fallbackData[key] = value;
            }
        }
        else if (syncMode <= SYNC_REG) {
            for (const auto &[key, value] : fallbackData.items()) {
                if (regGamesData.contains(key)) continue;
                regGamesData[key] = value;
            }
        }
        else {
            for (const auto &[key, value] : regGamesData.items()) {
                if (fallbackData.contains(key)) continue;
                fallbackData[key] = value;
            }
            for (const auto &[key, value] : fallbackData.items()) {
                if (regGamesData.contains(key)) continue;
                regGamesData[key] = value;
            }
        }

        JSON::JsonSerializer::Serialize(regGamesData, regGamesPath);
        JSON::JsonSerializer::Serialize(fallbackData, fallbackPath);
        Logger::LogLn("Successfully synced", Colors::BrightGreen);
    }

    void Commands::ListGames(const StringVec &args) {
        const auto games = m_gamesManager->GetGames();
        Logger::Log("Alias\tPath\n");

        constexpr auto ALIAS_COLOR = Colors::BrightYellow;
        constexpr auto PATH_COLOR = Colors::BrightBlue;
        int gamesListed = 0;
        for (const auto &game : *games) {
            Logger::Log(game->GetAlias() + '\t', ALIAS_COLOR);
            Logger::Log(game->GetPath().generic_string() + '\n', PATH_COLOR);
            gamesListed++;
        }

        if (gamesListed < 1) {
            Logger::LogLn("-> None <-", Colors::BrightRed); // Not using LogError just for code clarity, this isn't an actual error
        }
    }

    void Commands::QuitApp(const StringVec &args) {
        m_nebulaApp->Quit();
    }

    bool Commands::IsArgsValid(const StringVec &args, const int minArgs) {
        const bool isValid = args.size() >= minArgs;
        if (!isValid) {
            const std::string numArgs = std::to_string(args.size());
            const std::string numMinArgs = std::to_string(minArgs);
            const std::string argsSizeError = "Num of args required: " + numMinArgs + ", args provided: " + numArgs;
            Logger::LogError(argsSizeError);
        }
        return isValid;
    }
}
