#include "vigenere_cipher.h"
#include "io_handler.h"
#include <iostream>
#include <stdexcept>

int main(int argc, char* argv[]) {
    try {
        // 解析命令行参数
        auto args = IOHandler::parseCommandLine(argc, argv);

        if (args) {
            // 命令行模式
            VigenereCipher cipher(args->key);

            std::string inputText;
            if (args->inputFile) {
                // 从文件读取输入
                inputText = IOHandler::readFile(args->inputFile.value());
            } else {
                // 从命令行读取输入
                if (argc > 3) {
                    // 找到最后一个非选项参数
                    for (int i = argc - 1; i >= 3; i--) {
                        std::string arg(argv[i]);
                        if (arg.find('-') != 0) {
                            inputText = arg;
                            break;
                        }
                    }
                }

                if (inputText.empty()) {
                    // 如果没有找到输入文本，从标准输入读取
                    std::cout << "请输入文本: ";
                    inputText = IOHandler::readLineFromConsole();
                }
            }

            // 处理文本
            std::string outputText = cipher.processText(inputText, args->mode);
            double ic = VigenereCipher::calculateIndexOfCoincidence(outputText);

            // 输出结果
            if (args->outputFile) {
                // 写入到文件
                IOHandler::writeFile(args->outputFile.value(), outputText);
                std::cout << "处理完成。结果已写入文件: " << args->outputFile.value() << "\n";
            } else {
                // 输出到标准输出
                std::cout << "处理结果: " << outputText << "\n";
            }

            // 输出重合指数
            std::cout << "重合指数: " << ic << "\n";
        } else {
            // 交互式模式
            if (argc > 1) {
                // 如果提供了参数但解析失败，显示帮助信息
                IOHandler::showHelp();
                return 1;
            }

            // 提示用户输入密钥
            std::cout << "维吉尼亚密码机 - 交互式模式\n";
            std::cout << "请输入密钥: ";
            std::string key = IOHandler::readLineFromConsole();

            // 运行交互式模式
            IOHandler::runInteractiveMode(key);
        }

        return 0;
    } catch (const std::invalid_argument& e) {
        std::cerr << "错误: " << e.what() << "\n";
        return 1;
    } catch (const std::runtime_error& e) {
        std::cerr << "错误: " << e.what() << "\n";
        return 1;
    } catch (const std::exception& e) {
        std::cerr << "未知错误: " << e.what() << "\n";
        return 1;
    }
}
