//
// Created by Danac on 07/16/2025.
//

#pragma once

#include <iostream>

#include "Console.h"
#include "ConsoleColors.h"

namespace Nebula {
    template<typename T>
    concept OStreamable = requires(T t, std::ostream &os) {
        {os << t} -> std::same_as<std::ostream&>;
    };

    namespace impl {
        constexpr std::string_view TYPE_ERROR = "Type cannot be streamed. Please provide << operator overload\n";

        template<typename T>
        void Print(const T &obj) {
            if constexpr (!OStreamable<T>) {
                std::cout << TYPE_ERROR;
            }
            else {
                std::cout << obj;
            }
        }

        template<typename T>
        void PrintLn(const T &obj) {
            if constexpr (!OStreamable<T>) {
                std::cout << TYPE_ERROR;
            }
            else {
                std::cout << obj << '\n';
            }
        }
    }

    class Logger {
    public:
        Logger() = delete;
        ~Logger() = delete;

        template<typename T>
        static void Log(const T &obj, const Colors color=Colors::Default, const bool resetColor=true) {
            Console::ChangeColor(color);
            impl::Print(obj);
            if (resetColor) {
                Console::ResetColor();
            }
        }

        template<typename T>
        static void LogLn(const T &obj, const Colors color=Colors::Default, const bool resetColor=true) {
            Console::ChangeColor(color);
            impl::PrintLn(obj);
            if (resetColor) {
                Console::ResetColor();
            }
        }

        template<typename T>
        static void LogWarning(const T &obj) {
            Console::ChangeColor(Colors::Yellow);
            impl::PrintLn(obj);
            Console::ResetColor();
        }

        template<typename T>
        static void LogError(const T &obj) {
            Console::ChangeColor(Colors::BrightRed);
            impl::PrintLn(obj);
            Console::ResetColor();
        }
    };
}
