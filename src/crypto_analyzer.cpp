#include "crypto_analyzer.h"
#include <cctype>
#include <unordered_map>
#include <cmath>

// 计算重合指数(Index of Coincidence)
double CryptoAnalyzer::calculateIC(const std::string& text) {
    std::unordered_map<char, int> frequency;
    int total_chars = 0;

    // 统计字母频率
    for (char c : text) {
        if (std::isalpha(c)) {
            char upper_c = std::toupper(c);
            frequency[upper_c]++;
            total_chars++;
        }
    }

    if (total_chars < 2) {
        return 0.0; // 无法计算有效IC
    }

    // 计算IC
    double ic = 0.0;
    for (const auto& pair : frequency) {
        long long count = pair.second;
        ic += count * (count - 1);
    }

    ic /= (static_cast<double>(total_chars) * (total_chars - 1));
    return ic;
}
