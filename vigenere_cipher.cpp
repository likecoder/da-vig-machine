#include "vigenere_cipher.h"
#include <cctype>
#include <algorithm>
#include <numeric>
#include <stdexcept>

VigenereCipher::VigenereCipher(const std::string& key) {
    setKey(key);
}

void VigenereCipher::setKey(const std::string& key) {
    processedKey_ = preprocessKey(key);
    if (processedKey_.empty()) {
        throw std::invalid_argument("Key must contain at least one alphabetic character");
    }
}

std::string VigenereCipher::getProcessedKey() const {
    return processedKey_;
}

std::string VigenereCipher::processText(const std::string& text, Mode mode) const {
    std::string result;
    result.reserve(text.size());

    size_t keyIndex = 0;
    const size_t keyLength = processedKey_.size();

    for (char c : text) {
        if (std::isalpha(c)) {
            char keyChar = processedKey_[keyIndex % keyLength];
            result.push_back(processChar(c, keyChar, mode));
            keyIndex++;
        } else {
            result.push_back(c);
        }
    }

    return result;
}

double VigenereCipher::calculateIndexOfCoincidence(const std::string& text) {
    std::vector<int> frequency(26, 0);
    int totalAlphabets = 0;

    for (char c : text) {
        if (std::isalpha(c)) {
            int index = std::tolower(c) - 'a';
            frequency[index]++;
            totalAlphabets++;
        }
    }

    if (totalAlphabets < 2) {
        return 0.0;
    }

    double numerator = 0.0;
    for (int count : frequency) {
        numerator += static_cast<double>(count) * (count - 1);
    }

    double denominator = static_cast<double>(totalAlphabets) * (totalAlphabets - 1);
    return numerator / denominator;
}

std::string VigenereCipher::preprocessKey(const std::string& key) const {
    std::string processed;
    processed.reserve(key.size());

    for (char c : key) {
        if (std::isalpha(c)) {
            processed.push_back(std::toupper(c));
        }
    }

    return processed;
}

char VigenereCipher::processChar(char c, char keyChar, Mode mode) const {
    bool isUpper = std::isupper(c);
    int textIndex = charToIndex(c);
    int keyIndex = charToIndex(keyChar);

    int resultIndex;
    if (mode == Mode::Encrypt) {
        resultIndex = mod(textIndex + keyIndex, 26);
    } else {
        resultIndex = mod(textIndex - keyIndex, 26);
    }

    return indexToChar(resultIndex, isUpper);
}

int VigenereCipher::charToIndex(char c) const {
    if (std::isupper(c)) {
        return c - 'A';
    } else if (std::islower(c)) {
        return c - 'a';
    } else {
        return 0;
    }
}

char VigenereCipher::indexToChar(int index, bool isUpper) const {
    if (isUpper) {
        return static_cast<char>(index + 'A');
    } else {
        return static_cast<char>(index + 'a');
    }
}

int VigenereCipher::mod(int a, int b) const {
    int result = a % b;
    return result >= 0 ? result : result + b;
}
