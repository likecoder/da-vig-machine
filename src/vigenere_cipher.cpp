#include "vigenere_cipher.h"
#include <cctype>
#include <algorithm>
#include <stdexcept>

VigenereCipher::VigenereCipher(const std::string& key) {
    processed_key = processKey(key);
    if (processed_key.empty()) {
        throw std::invalid_argument("Key must contain at least one alphabetic character");
    }
}

std::string VigenereCipher::processKey(const std::string& key) {
    std::string result;
    for (char c : key) {
        if (std::isalpha(c)) {
            result += std::toupper(c);
        }
    }
    return result;
}

int VigenereCipher::mod(int a, int b) {
    int result = a % b;
    return result >= 0 ? result : result + b;
}

char VigenereCipher::shiftChar(char c, char key_char, bool encrypt) {
    if (!std::isalpha(c)) {
        return c;
    }

    char base = std::isupper(c) ? 'A' : 'a';
    int char_pos = c - base;
    int key_pos = std::toupper(key_char) - 'A';
    int shift = encrypt ? key_pos : -key_pos;
    int new_pos = mod(char_pos + shift, 26);

    return base + new_pos;
}

std::string VigenereCipher::encrypt(const std::string& plaintext) {
    std::string ciphertext;
    size_t key_index = 0;
    size_t key_length = processed_key.length();

    for (char c : plaintext) {
        if (std::isalpha(c)) {
            ciphertext += shiftChar(c, processed_key[key_index], true);
            key_index = (key_index + 1) % key_length;
        } else {
            ciphertext += c;
        }
    }

    return ciphertext;
}

std::string VigenereCipher::decrypt(const std::string& ciphertext) {
    std::string plaintext;
    size_t key_index = 0;
    size_t key_length = processed_key.length();

    for (char c : ciphertext) {
        if (std::isalpha(c)) {
            plaintext += shiftChar(c, processed_key[key_index], false);
            key_index = (key_index + 1) % key_length;
        } else {
            plaintext += c;
        }
    }

    return plaintext;
}

const std::string& VigenereCipher::getProcessedKey() const {
    return processed_key;
}
