#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <cctype>
#include <algorithm>
#include <stdexcept>
#include <iomanip>

// 维吉尼亚密码引擎类
class VigenereCipher {
private:
    std::string key;
    
    // 处理负数取模，确保结果在0-25之间
    int mod(int a, int b) const {
        int result = a % b;
        if (result < 0) {
            result += b;
        }
        return result;
    }
    
    // 预处理密钥：移除非字母字符，统一转为大写
    std::string processKey(const std::string& inputKey) const {
        std::string processedKey;
        for (char c : inputKey) {
            if (std::isalpha(c)) {
                processedKey += std::toupper(c);
            }
        }
        if (processedKey.empty()) {
            throw std::invalid_argument("密钥不能为空，必须包含至少一个英文字母");
        }
        return processedKey;
    }
    
    // 获取密钥字符（循环复用）
    char getKeyChar(int index) const {
        return key[index % key.length()];
    }
    
public:
    // 构造函数
    VigenereCipher(const std::string& inputKey) {
        key = processKey(inputKey);
    }
    
    // 获取处理后的密钥
    std::string getProcessedKey() const {
        return key;
    }
    
    // 加密单个字符
    char encryptChar(char plaintextChar, char keyChar) const {
        if (!std::isalpha(plaintextChar)) {
            return plaintextChar;
        }
        
        bool isLower = std::islower(plaintextChar);
        int plaintextOffset = isLower ? 'a' : 'A';
        int keyOffset = 'A';
        
        int plaintextNum = plaintextChar - plaintextOffset;
        int keyNum = keyChar - keyOffset;
        
        int ciphertextNum = mod(plaintextNum + keyNum, 26);
        char ciphertextChar = ciphertextNum + plaintextOffset;
        
        return isLower ? std::tolower(ciphertextChar) : ciphertextChar;
    }
    
    // 解密单个字符
    char decryptChar(char ciphertextChar, char keyChar) const {
        if (!std::isalpha(ciphertextChar)) {
            return ciphertextChar;
        }
        
        bool isLower = std::islower(ciphertextChar);
        int ciphertextOffset = isLower ? 'a' : 'A';
        int keyOffset = 'A';
        
        int ciphertextNum = ciphertextChar - ciphertextOffset;
        int keyNum = keyChar - keyOffset;
        
        int plaintextNum = mod(ciphertextNum - keyNum, 26);
        char plaintextChar = plaintextNum + ciphertextOffset;
        
        return isLower ? std::tolower(plaintextChar) : plaintextChar;
    }
    
    // 加密字符串
    std::string encrypt(const std::string& plaintext) const {
        std::string ciphertext;
        int keyIndex = 0;
        
        for (char c : plaintext) {
            if (std::isalpha(c)) {
                char keyChar = getKeyChar(keyIndex);
                ciphertext += encryptChar(c, keyChar);
                keyIndex++;
            } else {
                ciphertext += c;
            }
        }
        
        return ciphertext;
    }
    
    // 解密字符串
    std::string decrypt(const std::string& ciphertext) const {
        std::string plaintext;
        int keyIndex = 0;
        
        for (char c : ciphertext) {
            if (std::isalpha(c)) {
                char keyChar = getKeyChar(keyIndex);
                plaintext += decryptChar(c, keyChar);
                keyIndex++;
            } else {
                plaintext += c;
            }
        }
        
        return plaintext;
    }
};

// 密码分析工具类
class CryptoAnalyzer {
public:
    // 计算重合指数 (Index of Coincidence)
    static double calculateIC(const std::string& text) {
        std::vector<int> freq(26, 0);
        int totalLetters = 0;
        
        for (char c : text) {
            if (std::isalpha(c)) {
                char upperC = std::toupper(c);
                freq[upperC - 'A']++;
                totalLetters++;
            }
        }
        
        if (totalLetters < 2) {
            return 0.0;
        }
        
        double sum = 0.0;
        for (int count : freq) {
            sum += count * (count - 1);
        }
        
        double ic = sum / (totalLetters * (totalLetters - 1));
        return ic;
    }
    
    // 计算预期的随机文本重合指数 (英语)
    static double getRandomIC() {
        return 0.0385; // 随机英语文本的预期IC值
    }
    
    // 计算预期的自然英语文本重合指数
    static double getEnglishIC() {
        return 0.0667; // 自然英语文本的预期IC值
    }
};

// 文件处理工具类
class FileHandler {
public:
    // 从文件读取内容
    static std::string readFile(const std::string& filePath) {
        std::ifstream file(filePath);
        if (!file.is_open()) {
            throw std::runtime_error("无法打开文件: " + filePath);
        }
        
        std::string content((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
        file.close();
        return content;
    }
    
    // 写入内容到文件
    static void writeFile(const std::string& filePath, const std::string& content) {
        std::ofstream file(filePath);
        if (!file.is_open()) {
            throw std::runtime_error("无法创建文件: " + filePath);
        }
        
        file << content;
        file.close();
    }
};

// 命令行参数解析类
class CommandLineParser {
private:
    int argc;
    char** argv;
    
public:
    enum Mode { ENCRYPT, DECRYPT, INTERACTIVE, HELP };
    
    struct Options {
        Mode mode = INTERACTIVE;
        std::string inputFile;
        std::string outputFile;
        std::string key;
        bool showHelp = false;
    };
    
    CommandLineParser(int argc, char** argv) : argc(argc), argv(argv) {}
    
    Options parse() {
        Options options;
        
        if (argc == 1) {
            options.mode = INTERACTIVE;
            return options;
        }
        
        for (int i = 1; i < argc; i++) {
            std::string arg = argv[i];
            
            if (arg == "-e" || arg == "--encrypt") {
                options.mode = ENCRYPT;
            } else if (arg == "-d" || arg == "--decrypt") {
                options.mode = DECRYPT;
            } else if (arg == "-i" || arg == "--input") {
                if (i + 1 < argc) {
                    options.inputFile = argv[++i];
                } else {
                    throw std::invalid_argument("-i/--input 参数需要指定文件路径");
                }
            } else if (arg == "-o" || arg == "--output") {
                if (i + 1 < argc) {
                    options.outputFile = argv[++i];
                } else {
                    throw std::invalid_argument("-o/--output 参数需要指定文件路径");
                }
            } else if (arg == "-k" || arg == "--key") {
                if (i + 1 < argc) {
                    options.key = argv[++i];
                } else {
                    throw std::invalid_argument("-k/--key 参数需要指定密钥");
                }
            } else if (arg == "-h" || arg == "--help") {
                options.showHelp = true;
                options.mode = HELP;
            } else {
                throw std::invalid_argument("未知参数: " + arg);
            }
        }
        
        // 验证必要参数
        if ((options.mode == ENCRYPT || options.mode == DECRYPT) && options.key.empty()) {
            throw std::invalid_argument("加密/解密模式必须指定密钥 (-k/--key)");
        }
        
        return options;
    }
    
    static void showHelp() {
        std::cout << "维吉尼亚密码机 - 使用说明\n";
        std::cout << "================================\n\n";
        std::cout << "命令行模式:\n";
        std::cout << "  vigenere_cipher -e -k <密钥> [-i <输入文件>] [-o <输出文件>]\n";
        std::cout << "  vigenere_cipher -d -k <密钥> [-i <输入文件>] [-o <输出文件>]\n\n";
        std::cout << "参数说明:\n";
        std::cout << "  -e, --encrypt      加密模式\n";
        std::cout << "  -d, --decrypt      解密模式\n";
        std::cout << "  -k, --key <密钥>   加密/解密密钥（仅英文字母有效）\n";
        std::cout << "  -i, --input <文件> 输入文件路径（默认：标准输入）\n";
        std::cout << "  -o, --output <文件> 输出文件路径（默认：标准输出）\n";
        std::cout << "  -h, --help         显示此帮助信息\n\n";
        std::cout << "交互式模式:\n";
        std::cout << "  直接运行程序不带任何参数即可进入交互式模式\n";
        std::cout << "  在交互式模式下，您可以:\n";
        std::cout << "    1. 设置密钥\n";
        std::cout << "    2. 选择加密或解密模式\n";
        std::cout << "    3. 逐行输入文本进行处理\n";
        std::cout << "    4. 输入 'exit' 或 'quit' 退出程序\n";
        std::cout << "    5. 输入 'help' 显示帮助信息\n\n";
        std::cout << "示例:\n";
        std::cout << "  加密文件: vigenere_cipher -e -k KEY -i plain.txt -o cipher.txt\n";
        std::cout << "  解密文件: vigenere_cipher -d -k KEY -i cipher.txt -o plain.txt\n";
        std::cout << "  控制台加密: echo \"Hello\" | vigenere_cipher -e -k KEY\n";
    }
};

// 交互式界面类
class InteractiveInterface {
private:
    VigenereCipher* cipher = nullptr;
    CommandLineParser::Mode mode = CommandLineParser::ENCRYPT;
    
    void setKey() {
        std::string key;
        std::cout << "请输入密钥（仅英文字母有效）: ";
        std::getline(std::cin, key);
        
        try {
            delete cipher;
            cipher = new VigenereCipher(key);
            std::cout << "密钥已设置: " << cipher->getProcessedKey() << "\n";
        } catch (const std::exception& e) {
            std::cerr << "密钥设置失败: " << e.what() << "\n";
        }
    }
    
    void selectMode() {
        std::string choice;
        std::cout << "请选择模式 (e=加密/d=解密): ";
        std::getline(std::cin, choice);
        
        if (choice == "e" || choice == "E" || choice == "加密") {
            mode = CommandLineParser::ENCRYPT;
            std::cout << "已切换到加密模式\n";
        } else if (choice == "d" || choice == "D" || choice == "解密") {
            mode = CommandLineParser::DECRYPT;
            std::cout << "已切换到解密模式\n";
        } else {
            std::cerr << "无效选择，保持当前模式\n";
        }
    }
    
    void processText(const std::string& inputText) {
        if (!cipher) {
            std::cerr << "错误: 请先设置密钥\n";
            return;
        }
        
        std::string outputText;
        if (mode == CommandLineParser::ENCRYPT) {
            outputText = cipher->encrypt(inputText);
        } else {
            outputText = cipher->decrypt(inputText);
        }
        
        // 计算重合指数
        double ic = CryptoAnalyzer::calculateIC(outputText);
        
        std::cout << "处理结果: " << outputText << "\n";
        std::cout << std::fixed << std::setprecision(4);
        std::cout << "重合指数: " << ic << "\n";
        std::cout << "参考值: 自然英语=" << CryptoAnalyzer::getEnglishIC() 
                  << " 随机文本=" << CryptoAnalyzer::getRandomIC() << "\n";
    }
    
    void showHelp() {
        std::cout << "\n交互式模式帮助:\n";
        std::cout << "================================\n";
        std::cout << "可用命令:\n";
        std::cout << "  key       - 设置密钥\n";
        std::cout << "  mode      - 切换加密/解密模式\n";
        std::cout << "  exit/quit - 退出程序\n";
        std::cout << "  help      - 显示此帮助信息\n";
        std::cout << "  其他文本  - 直接处理输入的文本\n";
        std::cout << "================================\n\n";
    }
    
public:
    InteractiveInterface() = default;
    
    ~InteractiveInterface() {
        delete cipher;
    }
    
    void run() {
        std::cout << "维吉尼亚密码机 - 交互式模式\n";
        std::cout << "================================\n";
        std::cout << "输入 'help' 查看帮助信息\n";
        std::cout << "================================\n\n";
        
        std::string input;
        while (true) {
            std::cout << "> ";
            if (!std::getline(std::cin, input)) {
                break;
            }
            
            if (input.empty()) {
                continue;
            }
            
            if (input == "exit" || input == "quit") {
                std::cout << "程序已退出\n";
                break;
            } else if (input == "help") {
                showHelp();
            } else if (input == "key") {
                setKey();
            } else if (input == "mode") {
                selectMode();
            } else {
                processText(input);
            }
        }
    }
};

// 主函数
int main(int argc, char** argv) {
    try {
        CommandLineParser parser(argc, argv);
        CommandLineParser::Options options = parser.parse();
        
        if (options.showHelp) {
            CommandLineParser::showHelp();
            return 0;
        }
        
        if (options.mode == CommandLineParser::INTERACTIVE) {
            InteractiveInterface interface;
            interface.run();
            return 0;
        }
        
        // 命令行模式处理
        VigenereCipher cipher(options.key);
        
        // 读取输入
        std::string inputText;
        if (options.inputFile.empty()) {
            // 从标准输入读取
            std::string line;
            while (std::getline(std::cin, line)) {
                inputText += line + "\n";
            }
            if (!inputText.empty() && inputText.back() == '\n') {
                inputText.pop_back();
            }
        } else {
            inputText = FileHandler::readFile(options.inputFile);
        }
        
        // 处理文本
        std::string outputText;
        if (options.mode == CommandLineParser::ENCRYPT) {
            outputText = cipher.encrypt(inputText);
        } else {
            outputText = cipher.decrypt(inputText);
        }
        
        // 计算并显示重合指数
        double ic = CryptoAnalyzer::calculateIC(outputText);
        std::cerr << std::fixed << std::setprecision(4);
        std::cerr << "================================\n";
        std::cerr << "处理完成!\n";
        std::cerr << "使用密钥: " << cipher.getProcessedKey() << "\n";
        std::cerr << "重合指数: " << ic << "\n";
        std::cerr << "参考值: 自然英语=" << CryptoAnalyzer::getEnglishIC() 
                  << " 随机文本=" << CryptoAnalyzer::getRandomIC() << "\n";
        std::cerr << "================================\n";
        
        // 写入输出
        if (options.outputFile.empty()) {
            // 输出到标准输出
            std::cout << outputText;
        } else {
            FileHandler::writeFile(options.outputFile, outputText);
            std::cerr << "结果已写入文件: " << options.outputFile << "\n";
        }
        
        return 0;
        
    } catch (const std::exception& e) {
        std::cerr << "错误: " << e.what() << "\n";
        std::cerr << "使用 -h 或 --help 参数查看帮助信息\n";
        return 1;
    }
}