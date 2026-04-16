//
// Created by Danac on 06/13/2025.
//
#pragma once
#include <atomic>
#include <filesystem>
#include <mutex>
#include <optional>
#include <queue>

namespace fs = std::filesystem;

namespace Nebula {
    class Game {
    public:
        explicit Game(fs::path gamePath, std::string alias);

        [[nodiscard]] fs::path GetPath() const;
        [[nodiscard]] std::string GetAlias() const;

        bool IsGameValid() const;
    private:
        fs::path m_gamePath;
        fs::path m_modsPath;
        fs::path m_paksPath;

        std::string m_alias;

        std::queue<fs::path> m_pathQueue;
        std::mutex m_pathQueueMutex;
        std::atomic_bool m_continuePaksSearch = true;

        void FindPaksDir();
        void FindPaksWorker();
        void ListPaths();
        [[nodiscard]] std::optional<fs::path> GetModPath() const;
    };
}
