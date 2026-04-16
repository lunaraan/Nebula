//
// Created by Danac on 07/13/2025.
//

#include "ConsoleColors.h"

namespace Nebula {
    std::string ConsoleColors::GetColorCode(const Colors color) {
        std::string colorCode;
        switch (color) {
            case Colors::Black:
                colorCode = "\u001b[30m";
                break;
            case Colors::Red:
                colorCode = "\u001b[31m";
                break;
            case Colors::Green:
                colorCode = "\u001b[32m";
                break;
            case Colors::Yellow:
                colorCode = "\u001b[33m";
                break;
            case Colors::Blue:
                colorCode = "\u001b[34m";
                break;
            case Colors::Magenta:
                colorCode = "\u001b[35m";
                break;
            case Colors::Cyan:
                colorCode = "\u001b[36m";
                break;
            case Colors::White:
                colorCode = "\u001b[37m";
                break;
            case Colors::Grey:
                colorCode = "\u001b[90m";
                break;
            case Colors::BrightRed:
                colorCode = "\u001b[91m";
                break;
            case Colors::BrightGreen:
                colorCode = "\u001b[92m";
                break;
            case Colors::BrightYellow:
                colorCode = "\u001b[93m";
                break;
            case Colors::BrightBlue:
                colorCode = "\u001b[94m";
                break;
            case Colors::BrightMagenta:
                colorCode = "\u001b[95m";
                break;
            case Colors::BrightCyan:
                colorCode = "\u001b[96m";
                break;
            case Colors::BrightWhite:
                colorCode = "\u001b[97m";
                break;
            case Colors::Default:
            default:
                colorCode = "\u001b[0m";
                break;
        }
        return colorCode;
    }
}
