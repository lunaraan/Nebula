//
// Created by Danac on 07/08/2025.
//

#pragma once

#include <fstream>
#include <vector>

#include "Game.h"
#include "Result.h"
#include "Json/json.hpp"

using UniquePtrGame = std::unique_ptr<Nebula::Game>;
namespace fs = std::filesystem;

namespace Nebula {
    class GamesManager {
    public:
        GamesManager();

        void RegisterGame(const fs::path &gamePath, const std::string &gameAlias);
        void UnregisterGame(const std::string &gameAlias);

        void EditAlias(const std::string &oldAlias, const std::string &newAlias) const;

        void AddGameMod(const std::string &gameAlias, const std::string &modPathName);
        [[nodiscard]] const fs::path &GetRegisteredPath() const;
        [[nodiscard]] static fs::path GetFallbackPath();
        [[nodiscard]] const std::vector<std::unique_ptr<Game>> *GetGames() const;
    private:
        std::vector<UniquePtrGame> m_registeredGames; // Using ptr to game because of issues with allocation and vectors.
        fs::path m_registeredPath;

        void RegisterExisting();
        [[nodiscard]] Result CanCreateGame(const fs::path &path, const std::string &alias) const;
    };
}
