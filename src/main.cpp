#include "vigenere_cipher.h"
#include "crypto_analyzer.h"
#include "io_handler.h"
#include <iostream>
#include <string>
#include <getopt.h>
#include <stdexcept>
#include <iomanip>

void printUsage(const char* program_name) {
    std::cout << "Usage: " << program_name << " [options]" << std::endl;
    std::cout << "Options:" << std::endl;
    std::cout << "  -h, --help          Show this help message" << std::endl;
    std::cout << "  -e, --encrypt       Encrypt mode (default if neither -e nor -d is specified)" << std::endl;
    std::cout << "  -d, --decrypt       Decrypt mode" << std::endl;
    std::cout << "  -k, --key KEY       Encryption/decryption key" << std::endl;
    std::cout << "  -i, --input FILE    Input file path" << std::endl;
    std::cout << "  -o, --output FILE   Output file path" << std::endl;
    std::cout << std::endl;
    std::cout << "If no input file is specified, interactive mode will be started." << std::endl;
}

int main(int argc, char* argv[]) {
    bool encrypt_mode = true;
    std::string key;
    std::string input_file;
    std::string output_file;

    // 定义命令行选项
    const char* short_options = "hedk:i:o:";
    const struct option long_options[] = {
        {"help", no_argument, nullptr, 'h'},
        {"encrypt", no_argument, nullptr, 'e'},
        {"decrypt", no_argument, nullptr, 'd'},
        {"key", required_argument, nullptr, 'k'},
        {"input", required_argument, nullptr, 'i'},
        {"output", required_argument, nullptr, 'o'},
        {nullptr, 0, nullptr, 0}
    };

    int opt;
    int option_index = 0;

    // 解析命令行参数
    while ((opt = getopt_long(argc, argv, short_options, long_options, &option_index)) != -1) {
        switch (opt) {
            case 'h':
                printUsage(argv[0]);
                return 0;
            case 'e':
                encrypt_mode = true;
                break;
            case 'd':
                encrypt_mode = false;
                break;
            case 'k':
                key = optarg;
                break;
            case 'i':
                input_file = optarg;
                break;
            case 'o':
                output_file = optarg;
                break;
            case '?':
                printUsage(argv[0]);
                return 1;
            default:
                printUsage(argv[0]);
                return 1;
        }
    }

    try {
        // 如果没有输入文件，进入交互式模式
        if (input_file.empty()) {
            IOHandler::interactiveMode();
            return 0;
        }

        // 如果有输入文件但没有密钥，提示错误
        if (key.empty()) {
            std::cerr << "Error: Key is required when using input file" << std::endl;
            printUsage(argv[0]);
            return 1;
        }

        // 读取输入文件
        auto input_content = IOHandler::readFile(input_file);
        if (!input_content) {
            std::cerr << "Error: Failed to read input file: " << input_file << std::endl;
            return 1;
        }

        // 创建密码器实例
        VigenereCipher cipher(key);
        std::cout << "Using key: " << cipher.getProcessedKey() << std::endl;

        // 执行加解密操作
        std::string result;
        if (encrypt_mode) {
            std::cout << "Encrypting file: " << input_file << std::endl;
            result = cipher.encrypt(*input_content);
        } else {
            std::cout << "Decrypting file: " << input_file << std::endl;
            result = cipher.decrypt(*input_content);
        }

        // 计算并显示重合指数
        double ic = CryptoAnalyzer::calculateIC(result);
        std::cout << "Index of Coincidence (IC): " << std::fixed << std::setprecision(6) << ic << std::endl;

        // 写入输出文件
        if (!output_file.empty()) {
            if (IOHandler::writeFile(output_file, result)) {
                std::cout << "Result written to: " << output_file << std::endl;
            } else {
                std::cerr << "Error: Failed to write output file: " << output_file << std::endl;
                return 1;
            }
        } else {
            // 如果没有指定输出文件，打印结果到控制台
            std::cout << "Result:" << std::endl;
            std::cout << "-------------------------------------------" << std::endl;
            std::cout << result << std::endl;
            std::cout << "-------------------------------------------" << std::endl;
        }

    } catch (const std::invalid_argument& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    } catch (const std::exception& e) {
        std::cerr << "Error: An unexpected error occurred: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
