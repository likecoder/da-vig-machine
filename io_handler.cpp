#include "io_handler.h"
#include <iostream>
#include <fstream>
#include <algorithm>
#include <stdexcept>

std::optional<IOHandler::CommandLineArgs> IOHandler::parseCommandLine(int argc, char* argv[]) {
    if (argc < 3) {
        return std::nullopt;
    }

    CommandLineArgs args;

    // 解析模式
    std::string modeStr(argv[1]);
    std::transform(modeStr.begin(), modeStr.end(), modeStr.begin(), ::tolower);
    if (modeStr == "encrypt" || modeStr == "e") {
        args.mode = VigenereCipher::Mode::Encrypt;
    } else if (modeStr == "decrypt" || modeStr == "d") {
        args.mode = VigenereCipher::Mode::Decrypt;
    } else {
        std::cerr << "错误：无效的模式。必须是 'encrypt' (或 'e') 或 'decrypt' (或 'd')。\n";
        return std::nullopt;
    }

    // 解析密钥
    args.key = argv[2];

    // 解析可选的输入和输出文件
    for (int i = 3; i < argc; i++) {
        std::string arg(argv[i]);
        if (arg == "-i" || arg == "--input") {
            if (i + 1 < argc) {
                args.inputFile = argv[i + 1];
                i++;
            } else {
                std::cerr << "错误：选项 '-i' (或 '--input') 需要一个参数。\n";
                return std::nullopt;
            }
        } else if (arg == "-o" || arg == "--output") {
            if (i + 1 < argc) {
                args.outputFile = argv[i + 1];
                i++;
            } else {
                std::cerr << "错误：选项 '-o' (或 '--output') 需要一个参数。\n";
                return std::nullopt;
            }
        } else if (arg == "-h" || arg == "--help") {
            showHelp();
            return std::nullopt;
        } else {
            std::cerr << "错误：无效的参数 '" << arg << "'。使用 '-h' (或 '--help') 查看帮助信息。\n";
            return std::nullopt;
        }
    }

    return args;
}

void IOHandler::runInteractiveMode(const std::string& key) {
    std::cout << "维吉尼亚密码机 - 交互式模式\n";
    std::cout << "密钥：" << key << "\n";
    std::cout << "输入 'quit' 或 'exit' 退出程序。\n";
    std::cout << "\n";

    VigenereCipher cipher(key);

    while (true) {
        std::cout << "请选择操作 (e: 加密, d: 解密): ";
        std::string modeInput = readLineFromConsole();
        std::transform(modeInput.begin(), modeInput.end(), modeInput.begin(), ::tolower);

        VigenereCipher::Mode mode;
        if (modeInput == "e" || modeInput == "encrypt") {
            mode = VigenereCipher::Mode::Encrypt;
        } else if (modeInput == "d" || modeInput == "decrypt") {
            mode = VigenereCipher::Mode::Decrypt;
        } else {
            std::cout << "错误：无效的操作。请输入 'e' (加密) 或 'd' (解密)。\n";
            std::cout << "\n";
            continue;
        }

        std::cout << "请输入文本: ";
        std::string inputText = readLineFromConsole();

        if (inputText == "quit" || inputText == "exit") {
            break;
        }

        std::string outputText = cipher.processText(inputText, mode);
        double ic = VigenereCipher::calculateIndexOfCoincidence(outputText);

        std::cout << "处理结果: " << outputText << "\n";
        std::cout << "重合指数: " << ic << "\n";
        std::cout << "\n";
    }

    std::cout << "程序已退出。\n";
}

std::string IOHandler::readFile(const std::string& filePath) {
    std::ifstream file(filePath);
    if (!file.is_open()) {
        throw std::runtime_error("无法打开文件: " + filePath);
    }

    std::string content;
    std::string line;
    while (std::getline(file, line)) {
        content += line + "\n";
    }

    // 移除最后一个换行符
    if (!content.empty() && content.back() == '\n') {
        content.pop_back();
    }

    file.close();
    return content;
}

void IOHandler::writeFile(const std::string& filePath, const std::string& content) {
    std::ofstream file(filePath);
    if (!file.is_open()) {
        throw std::runtime_error("无法创建文件: " + filePath);
    }

    file << content;
    file.close();
}

void IOHandler::showHelp() {
    std::cout << "维吉尼亚密码机 - 使用说明\n";
    std::cout << "\n";
    std::cout << "命令行模式:\n";
    std::cout << "  vigenere_cipher <模式> <密钥> [选项]\n";
    std::cout << "\n";
    std::cout << "模式:\n";
    std::cout << "  e, encrypt    加密模式\n";
    std::cout << "  d, decrypt    解密模式\n";
    std::cout << "\n";
    std::cout << "选项:\n";
    std::cout << "  -i, --input   指定输入文件路径\n";
    std::cout << "  -o, --output  指定输出文件路径\n";
    std::cout << "  -h, --help    显示此帮助信息\n";
    std::cout << "\n";
    std::cout << "交互式模式:\n";
    std::cout << "  直接运行程序 (不提供任何参数) 即可进入交互式模式。\n";
    std::cout << "\n";
    std::cout << "示例:\n";
    std::cout << "  加密字符串:\n";
    std::cout << "    vigenere_cipher e KEY \"Hello World!\"\n";
    std::cout << "\n";
    std::cout << "  解密文件:\n";
    std::cout << "    vigenere_cipher d KEY -i encrypted.txt -o decrypted.txt\n";
    std::cout << "\n";
}

std::string IOHandler::readLineFromConsole() {
    std::string line;
    std::getline(std::cin, line);
    return line;
}
