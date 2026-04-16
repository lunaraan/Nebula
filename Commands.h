//
// Created by Danac on 06/21/2025.
//

#pragma once
#include <functional>
#include <map>
#include <string>
#include <vector>

#include "Nebula.h"

using StringVec = std::vector<std::string>;
using CommandFunc = std::function<void(StringVec& args)>;
using CommandPair = std::pair<std::string, CommandFunc>;
using CommandsMap = std::map<std::string, CommandPair>;

namespace Nebula {
    class Commands {
    public:
        Commands() = delete;

        static const CommandsMap VALID_COMMANDS;

        static void Init(NebulaApp *nebulaApp);
        static void RunCommand(const std::string &command, StringVec& args);
        static void ListHelp(const StringVec &args);
        static void RegisterGame(const StringVec &args);
        static void UnregisterGame(const StringVec &args);
        static void EditAlias(const StringVec &args);
        static void AddMod(const StringVec &args);
        static void ListGames(const StringVec &args);
        static void SyncJson(const StringVec &args);
        static void QuitApp(const StringVec &args);
    private:
        static bool IsArgsValid(const StringVec &args, int minArgs);

        // Non-owning raw ptrs, safe
        static NebulaApp *m_nebulaApp;
        static GamesManager *m_gamesManager;
    };
}
