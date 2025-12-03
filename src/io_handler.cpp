#include "io_handler.h"
#include "vigenere_cipher.h"
#include "crypto_analyzer.h"
#include <iostream>
#include <fstream>
#include <string>
#include <stdexcept>
#include <limits>
#include <iomanip>

std::optional<std::string> IOHandler::readFile(const std::string& file_path) {
    std::ifstream file(file_path);
    if (!file.is_open()) {
        return std::nullopt;
    }

    std::string content;
    std::string line;
    while (std::getline(file, line)) {
        content += line + '\n';
    }

    // 如果文件不为空且最后一个字符是换行符，移除它
    if (!content.empty() && content.back() == '\n') {
        content.pop_back();
    }

    file.close();
    return content;
}

bool IOHandler::writeFile(const std::string& file_path, const std::string& content) {
    std::ofstream file(file_path);
    if (!file.is_open()) {
        return false;
    }

    file << content;
    file.close();
    return true;
}

void IOHandler::interactiveMode() {
    std::cout << "===========================================" << std::endl;
    std::cout << "===    Vigenere Cipher Interactive Mode  ===" << std::endl;
    std::cout << "===========================================" << std::endl;

    // 获取密钥
    std::string key;
    while (true) {
        std::cout << "Enter encryption/decryption key: ";
        std::getline(std::cin, key);
        try {
            VigenereCipher temp_cipher(key);
            std::cout << "Key processed successfully: " << temp_cipher.getProcessedKey() << std::endl;
            break;
        } catch (const std::invalid_argument& e) {
            std::cout << "Error: " << e.what() << std::endl;
            std::cout << "Please try again." << std::endl;
        }
    }

    VigenereCipher cipher(key);

    // 获取操作模式
    char mode;
    while (true) {
        std::cout << "Choose mode (e=encrypt, d=decrypt): ";
        std::cin >> mode;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // 清除输入缓冲区

        mode = std::tolower(mode);
        if (mode == 'e' || mode == 'd') {
            break;
        }
        std::cout << "Invalid mode. Please enter 'e' for encrypt or 'd' for decrypt." << std::endl;
    }

    std::cout << "\nEnter text to process (type 'exit' to quit):" << std::endl;
    std::cout << "-------------------------------------------" << std::endl;

    std::string input_line;
    while (true) {
        std::cout << "> ";
        std::getline(std::cin, input_line);

        if (input_line == "exit") {
            break;
        }

        if (input_line.empty()) {
            continue;
        }

        try {
            std::string result;
            if (mode == 'e') {
                result = cipher.encrypt(input_line);
                std::cout << "Encrypted: " << result << std::endl;
            } else {
                result = cipher.decrypt(input_line);
                std::cout << "Decrypted: " << result << std::endl;
            }

            // 计算并显示重合指数
            double ic = CryptoAnalyzer::calculateIC(result);
            std::cout << "IC: " << std::fixed << std::setprecision(6) << ic << std::endl;
        } catch (const std::exception& e) {
            std::cout << "Error processing text: " << e.what() << std::endl;
        }

        std::cout << "-------------------------------------------" << std::endl;
    }

    std::cout << "\nExiting interactive mode..." << std::endl;
}
