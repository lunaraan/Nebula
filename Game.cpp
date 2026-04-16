//
// Created by Danac on 06/13/2025.
//

#include "Game.h"

#include <future>
#include <iostream>
#include <optional>
#include <vector>
#include <windows.h>

#include "Console/Console.h"
#include "PathUtils.h"
#include "Console/Logger.h"

namespace fs = std::filesystem;
using OptionalPath = std::optional<fs::path>;

namespace Nebula {
    fs::path TryGetSteamPath() {
        HKEY hKey;
        LONG result = RegOpenKeyExA(HKEY_LOCAL_MACHINE, R"(SOFTWARE\WOW6432Node\Valve\Steam)", 0, KEY_READ, &hKey);

        if (result != ERROR_SUCCESS) {
            // Try the non-WOW6432Node path for 32-bit Windows
            result = RegOpenKeyExA(HKEY_LOCAL_MACHINE, R"(SOFTWARE\\Valve\\Steam)", 0, KEY_READ, &hKey);
            if (result != ERROR_SUCCESS) {
                return {};
            }
        }

        char steamPath[MAX_PATH];
        DWORD steamPathSize = sizeof(steamPath);
        result = RegQueryValueExA(hKey, "InstallPath", nullptr, nullptr, reinterpret_cast<BYTE*>(steamPath), &steamPathSize);

        RegCloseKey(hKey);

        if (result != ERROR_SUCCESS) {
            return {};
        }

        return { steamPath };
    }

    fs::path Game::GetPath() const {
        auto newPath = fs::path(m_gamePath);
        return std::move(newPath);
    }

    std::string Game::GetAlias() const {
        return m_alias;
    }

    Game::Game(fs::path gamePath, std::string alias) {
        m_gamePath = std::move(gamePath);
        m_alias = std::move(alias);

        FindPaksDir();

        if (!fs::exists(m_paksPath)) {
            constexpr std::string_view paksNotFoundErr = "Provided directory does not contain a Paks folder";
            Logger::LogWarning(paksNotFoundErr);
            return;
        }

        if (const OptionalPath modPath = GetModPath(); modPath.has_value()) {
            m_modsPath = modPath.value();
        }
        if (!(PathUtils::PathExists(m_gamePath) && PathUtils::PathExists(m_paksPath) && PathUtils::PathExists(m_modsPath))) {
            constexpr std::string_view problem = "One or more paths did not exist";
            constexpr std::string_view request = "Would you like to view all paths?";

            Logger::LogLn(problem);
            Console::MakeRequest(request, [this] {
                ListPaths();
            });
        }
    }

    bool Game::IsGameValid() const {
        return !m_alias.empty() && fs::exists(m_gamePath) && fs::exists(m_paksPath) && fs::exists(m_modsPath);
    }

    void Game::ListPaths() {
        const std::unordered_map<std::string_view, fs::path> PATHS_TO_LIST = {
            {"Game", m_gamePath},
            {"Paks", m_paksPath},
            {"Mods", m_modsPath},
        };
        for (const auto &[name, path] : PATHS_TO_LIST) {
            std::cout << name << ": " << path.string();
            if (!PathUtils::PathExists(path)) {
                std::cout << " <---";
            }
            std::cout << '\n';
        }
    }

    void Game::FindPaksWorker() {
        while (m_continuePaksSearch) {
            fs::path dirToSearch;
            {
                std::lock_guard lock(m_pathQueueMutex);
                if (m_pathQueue.empty()) {
                    return;
                }
                dirToSearch = m_pathQueue.front();
                m_pathQueue.pop();
            }

            if (const std::string PAKS_FILENAME = "Paks"; dirToSearch.filename() == PAKS_FILENAME) {
                m_continuePaksSearch = false;
                m_paksPath = dirToSearch;
                return;
            }

            try {
                for (const auto& entry : fs::directory_iterator(dirToSearch)) {
                    if (!m_continuePaksSearch) return;
                    if (entry.is_directory()) {
                        std::lock_guard lock(m_pathQueueMutex);
                        m_pathQueue.push(entry);
                    }
                }
            } catch (std::exception& e) {
               std::cout << e.what() << '\n';
            }
        }
    }

    void Game::FindPaksDir() {
        for (const auto& entry : fs::directory_iterator(m_gamePath)) {
            if (entry.is_directory()) {
                std::lock_guard lock(m_pathQueueMutex);
                m_pathQueue.push(entry);
            }
        }

        unsigned int threadCount = std::thread::hardware_concurrency();
        if (threadCount == 0) {
            constexpr unsigned int THREADS_TO_WORK = 4;
            threadCount = THREADS_TO_WORK;
        }

        std::vector<std::thread> workers;
        for (unsigned int i = 0; i < threadCount; i++) {
            workers.emplace_back(&FindPaksWorker, this);
        }

        for (auto& t : workers) {
            t.join();
        }
    }

    void DeterminePathErr(const fs::path& path) {
        if (PathUtils::IsReadOnly(path)) {
            std::cout << "Unable to modify directory as it's read-only\n";
        }
        else {
            std::cout << "Unable to determine path error. Try running in admin\n";
        }
    }

    OptionalPath Game::GetModPath() const {
        if (m_paksPath.empty()) {
            return {};
        }

        const std::string MOD_DIRECTORY_NAME = "~mods";
        OptionalPath modsPath = m_paksPath / MOD_DIRECTORY_NAME;
        if (!PathUtils::PathExists(modsPath.value())) {
            const std::string REQUEST = "Mods folder not found. Would you like to create it?";
            std::cout << "Attempting mods creation\n";
            auto responseYes = [&modsPath, this] {
                fs::create_directory(modsPath.value());
                if (!PathUtils::PathExists(modsPath.value())) {
                    DeterminePathErr(m_paksPath);
                    modsPath = { };
                    return;
                }
                std::cout << "Successfully created mods folder\n";
            };
            auto responseNo = [&modsPath] {
                modsPath = {};
            };

            Console::MakeRequest(REQUEST, responseYes, responseNo);
        }
        return modsPath;
    }
}
