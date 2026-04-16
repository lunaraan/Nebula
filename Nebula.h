//
// Created by Danac on 06/13/2025.
//
#pragma once
#include "GamesManager.h"

namespace Nebula {
    class NebulaApp {
    public:
        NebulaApp();

        void Start() const;
        void Quit();

        [[nodiscard]] GamesManager *GetGamesManager() const {
            return m_gamesManager.get();
        }
    private:
        bool m_isRunning = true;
        std::unique_ptr<GamesManager> m_gamesManager;
    };

}
