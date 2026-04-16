//
// Created by Danac on 06/20/2025.
//

#include "StringUtils.h"

#include <sstream>

StringVec StringUtils::SplitBySpaces(const std::string &str) {
    StringVec tokens;
    std::istringstream iss(str);
    std::string token;
    while (iss >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

std::string StringUtils::ToLower(std::string str) {
    std::transform(str.begin(), str.end(), str.begin(), [](const unsigned char c) {
        return std::tolower(c);
    });
    return str;
}

int StringUtils::GetLevenshteinDistance(std::string word1, std::string word2, const bool ignoreCase) {
    if (ignoreCase) {
        word1 = ToLower(word1);
        word2 = ToLower(word2);
    }

    std::vector dp(word2.size() + 1, std::vector<int>(word1.size() + 1));

    for (int i = 0; i < dp.size(); i++) {
        dp[i][0] = i;
    }
    for (int i = 0; i < dp[0].size(); i++) {
        dp[0][i] = i;
    }

    for (int row = 1; row < dp.size(); row++) {
        for (int col = 1; col < dp[0].size(); col++) {
            if (word1[col - 1] == word2[row - 1]) {
                dp[row][col] = dp[row - 1][col - 1];
            } else {
                dp[row][col] = std::min({
                    dp[row][col - 1], dp[row - 1][col], dp[row - 1][col -1]
                }) + 1;
            }
        }
    }

    return dp[dp.size() - 1][dp[0].size() - 1];
}
