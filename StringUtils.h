//
// Created by Danac on 06/20/2025.
//

#pragma once
#include <string>
#include <vector>

using StringVec = std::vector<std::string>;

class StringUtils {
public:
    StringUtils() = delete;
    static StringVec SplitBySpaces(const std::string& str);
    static std::string ToLower(std::string str);
    static int GetLevenshteinDistance(std::string word1, std::string word2, bool ignoreCase=true);
};
