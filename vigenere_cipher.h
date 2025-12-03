#ifndef VIGENERE_CIPHER_H
#define VIGENERE_CIPHER_H

#include <string>
#include <vector>

class VigenereCipher {
public:
    // 加密模式
    enum class Mode {
        Encrypt,
        Decrypt
    };

    // 构造函数
    VigenereCipher() = default;
    explicit VigenereCipher(const std::string& key);

    // 设置密钥
    void setKey(const std::string& key);

    // 获取处理后的密钥
    std::string getProcessedKey() const;

    // 加密/解密单个字符串
    std::string processText(const std::string& text, Mode mode) const;

    // 计算重合指数
    static double calculateIndexOfCoincidence(const std::string& text);

private:
    // 预处理密钥
    std::string preprocessKey(const std::string& key) const;

    // 加密/解密单个字符
    char processChar(char c, char keyChar, Mode mode) const;

    // 调整字符到0-25的范围
    int charToIndex(char c) const;

    // 从0-25的范围调整回字符
    char indexToChar(int index, bool isUpper) const;

    // 处理负数取模的情况
    int mod(int a, int b) const;

    std::string processedKey_; // 预处理后的密钥
};

#endif // VIGENERE_CIPHER_H