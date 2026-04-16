//
// Created by Danac on 06/16/2025.
//

#include "Console.h"
#include <cctype>
#include <functional>
#include <iostream>

#include "Logger.h"
#include "Response.h"

namespace Nebula {
    constexpr char YES = 'y';

    namespace impl {
        template<typename T>
        concept StringOrStringView = std::same_as<std::remove_cvref_t<T>, std::string> ||
            std::same_as<std::remove_cvref_t<T>, std::string_view>;

        template<StringOrStringView Request>
        static char RequestRuntime(const Request &request) {
            char response;
            Logger::LogLn(request);
            Logger::Log("Y(es)/n(o): ");
            std::cin >> response;
            return static_cast<char>(std::tolower(response));
        }
    }

    void Console::MakeRequest(const std::string &request, const std::function<void()> &func) {
        bool continueRunning = true;
        while (continueRunning) {
            char response = impl::RequestRuntime(request);
            if (std::isspace(response) || response == '\0') continue;
            if (const Response result(response); result.Value() == YES) {
                func();
            }
            continueRunning = false;
        }
    }

    void Console::MakeRequest(const std::string_view &request, const std::function<void()> &func) {
        bool continueRunning = true;
        while (continueRunning) {
            char response = impl::RequestRuntime(request);
            if (std::isspace(response) || response == '\0') continue;
            if (const Response result(response); result.Value() == YES) {
                func();
            }
            continueRunning = false;
        }
    }

    void Console::MakeRequest(const std::string &request, const std::function<void()> &funcYes, const std::function<void()> &funcNo) {
        bool continueRunning = true;
        while (continueRunning) {
            char response = impl::RequestRuntime(request);
            if (std::isspace(response) || response == '\0') continue;
            if (const Response result(response); result.Value() == YES) {
                funcYes();
            }
            else {
                funcNo();
            }
            continueRunning = false;
        }
    }

    void Console::ChangeColor(const Colors color) {
        const std::string colorCode = ConsoleColors::GetColorCode(color);
        std::cout << colorCode;
    }
    void Console::ResetColor() {
        const std::string colorCode = ConsoleColors::GetColorCode(Colors::Default);
        std::cout << colorCode;
    }
}
