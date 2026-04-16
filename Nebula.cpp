//
// Created by Danac on 06/13/2025.
//

#include "Nebula.h"

#include <iostream>

#include "Commands.h"
#include "StringUtils.h"
#include "Console/Logger.h"

using StringVec = std::vector<std::string>;
using OptionalStringVec = std::optional<StringVec>;

namespace Nebula {
    std::string GetCommandStmt() {
        bool gotCommand = false;
        std::string command;
        constexpr std::string_view enterCommand = "> ";
        while (!gotCommand) {
            Logger::Log(enterCommand);
            std::getline(std::cin, command);
            if (!command.empty()) {
                gotCommand = true;
            }
        }
        return command;
    }

    OptionalStringVec ProcessCommandStmt(const std::string &line) {
        StringVec tokens = StringUtils::SplitBySpaces(line);
        const std::string &command = tokens[0];
        if (!Commands::VALID_COMMANDS.contains(command)) {
            Logger::LogLn("Unknown command");
            return {};
        }
        return tokens;
    }

    NebulaApp::NebulaApp() {
        m_gamesManager = std::make_unique<GamesManager>();
    }

    void NebulaApp::Start() const {
        Logger::LogLn("--help for info");
        while (m_isRunning) {
            std::string commandStatement = GetCommandStmt();
            auto tokens = ProcessCommandStmt(commandStatement);
            if (tokens.has_value()) {
                const std::string &command = tokens.value()[0];
                StringVec args(tokens.value().begin() + 1, tokens.value().end());
                Commands::RunCommand(command, args);
            }
        }
    }

    void NebulaApp::Quit() {
        m_isRunning = false;
    }
}
