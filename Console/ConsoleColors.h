//
// Created by Danac on 07/13/2025.
//

#pragma once
#include <string>

namespace Nebula {
    enum class Colors {
        // Regular Colors

        Black,
        Red,
        Green,
        Yellow,
        Blue,
        Magenta,
        Cyan,
        White,

        // Bright Colors
        Grey, // "BrightBlack"
        BrightRed,
        BrightGreen,
        BrightYellow,
        BrightBlue,
        BrightMagenta,
        BrightCyan,
        BrightWhite,

        Default
    };

    class ConsoleColors {
    public:
        ConsoleColors() = delete;
        ~ConsoleColors() = delete;
        static std::string GetColorCode(Colors color);
    };
}
