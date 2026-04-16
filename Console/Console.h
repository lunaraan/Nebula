//
// Created by Danac on 06/16/2025.
//
#pragma once
#include <functional>
#include <iostream>
#include <string>

#include "ConsoleColors.h"

namespace Nebula {

    class Console {
    public:
        static void MakeRequest(const std::string& request, const std::function<void()>& func);
        static void MakeRequest(const std::string_view& request, const std::function<void()>& func);
        static void MakeRequest(const std::string& request, const std::function<void()>& funcYes, const std::function<void()>& funcNo);\

        static void ResetColor();
        static void ChangeColor(Colors color);
    };
}
