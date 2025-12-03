#ifndef IO_HANDLER_H
#define IO_HANDLER_H

#include <string>
#include <optional>
#include "vigenere_cipher.h"

class IOHandler {
public:
    // 命令行参数解析结果
    struct CommandLineArgs {
        VigenereCipher::Mode mode;
        std::string key;
        std::optional<std::string> inputFile;
        std::optional<std::string> outputFile;
    };

    // 解析命令行参数
    static std::optional<CommandLineArgs> parseCommandLine(int argc, char* argv[]);

    // 运行交互式模式
    static void runInteractiveMode(const std::string& key);

    // 从文件读取内容
    static std::string readFile(const std::string& filePath);

    // 写入内容到文件
    static void writeFile(const std::string& filePath, const std::string& content);

    // 显示帮助信息
    static void showHelp();

public:
    // 从控制台读取一行输入
    static std::string readLineFromConsole();
};

#endif // IO_HANDLER_H