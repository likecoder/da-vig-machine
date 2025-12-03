#include <iostream>
#include <string>
#include <cassert>
#include <vector>
#include <cctype>
#include <iomanip>

// 复制必要的类定义到测试文件中
class VigenereCipher {
private:
    std::string key;
    
    int mod(int a, int b) const {
        int result = a % b;
        if (result < 0) {
            result += b;
        }
        return result;
    }
    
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
    
    char getKeyChar(int index) const {
        return key[index % key.length()];
    }
    
public:
    VigenereCipher(const std::string& inputKey) {
        key = processKey(inputKey);
    }
    
    std::string getProcessedKey() const {
        return key;
    }
    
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

class CryptoAnalyzer {
public:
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
};

void testEncryption() {
    std::cout << "测试加密功能..." << std::endl;
    
    VigenereCipher cipher("KEY");
    
    // 基本加密测试
    std::string plaintext = "HELLO";
    std::string expected = "RIJVS";
    std::string result = cipher.encrypt(plaintext);
    assert(result == expected);
    std::cout << "✓ 基本加密测试通过: " << plaintext << " -> " << result << std::endl;
    
    // 大小写混合测试
    plaintext = "HelloWorld";
    expected = "RijvsUyvjn";
    result = cipher.encrypt(plaintext);
    assert(result == expected);
    std::cout << "✓ 大小写混合测试通过: " << plaintext << " -> " << result << std::endl;
    
    // 包含非字母字符测试
    plaintext = "Hello, World! 123";
    expected = "Rijvs, Uyvjn! 123";
    result = cipher.encrypt(plaintext);
    assert(result == expected);
    std::cout << "✓ 非字母字符测试通过: " << plaintext << " -> " << result << std::endl;
    
    // 空字符串测试
    plaintext = "";
    expected = "";
    result = cipher.encrypt(plaintext);
    assert(result == expected);
    std::cout << "✓ 空字符串测试通过" << std::endl;
    
    std::cout << "所有加密测试通过!" << std::endl << std::endl;
}

void testDecryption() {
    std::cout << "测试解密功能..." << std::endl;
    
    VigenereCipher cipher("KEY");
    
    // 基本解密测试
    std::string ciphertext = "RIJVS";
    std::string expected = "HELLO";
    std::string result = cipher.decrypt(ciphertext);
    assert(result == expected);
    std::cout << "✓ 基本解密测试通过: " << ciphertext << " -> " << result << std::endl;
    
    // 大小写混合测试
    ciphertext = "RijvsUyvjn";
    expected = "HelloWorld";
    result = cipher.decrypt(ciphertext);
    assert(result == expected);
    std::cout << "✓ 大小写混合测试通过: " << ciphertext << " -> " << result << std::endl;
    
    // 包含非字母字符测试
    ciphertext = "Rijvs, Uyvjn! 123";
    expected = "Hello, World! 123";
    result = cipher.decrypt(ciphertext);
    assert(result == expected);
    std::cout << "✓ 非字母字符测试通过: " << ciphertext << " -> " << result << std::endl;
    
    // 加密解密一致性测试
    std::string original = "TheQuickBrownFoxJumpsOverTheLazyDog";
    std::string encrypted = cipher.encrypt(original);
    std::string decrypted = cipher.decrypt(encrypted);
    assert(decrypted == original);
    std::cout << "✓ 加密解密一致性测试通过" << std::endl;
    
    std::cout << "所有解密测试通过!" << std::endl << std::endl;
}

void testKeyManagement() {
    std::cout << "测试密钥管理功能..." << std::endl;
    
    // 密钥预处理测试 - 移除非字母字符
    VigenereCipher cipher1("K3Y w1th numb3rs!");
    assert(cipher1.getProcessedKey() == "KEYWITHNUMBERS");
    std::cout << "✓ 密钥预处理测试通过: K3Y w1th numb3rs! -> KEYWITHNUMBERS" << std::endl;
    
    // 密钥预处理测试 - 统一转为大写
    VigenereCipher cipher2("KeyWithMixedCase");
    assert(cipher2.getProcessedKey() == "KEYWITHMIXEDCASE");
    std::cout << "✓ 密钥大小写统一测试通过: KeyWithMixedCase -> KEYWITHMIXEDCASE" << std::endl;
    
    // 密钥循环复用测试
    VigenereCipher cipher3("AB");
    std::string plaintext = "ABCDEFGHIJ";
    std::string expected = "ACEGIKMOQS";
    std::string result = cipher3.encrypt(plaintext);
    assert(result == expected);
    std::cout << "✓ 密钥循环复用测试通过: " << plaintext << " -> " << result << std::endl;
    
    std::cout << "所有密钥管理测试通过!" << std::endl << std::endl;
}

void testNegativeModulo() {
    std::cout << "测试负数取模功能..." << std::endl;
    
    VigenereCipher cipher("KEY");
    
    // 测试解密时的负数取模情况
    std::string ciphertext = "ABC";
    std::string expected = "XZA";
    std::string result = cipher.decrypt(ciphertext);
    assert(result == expected);
    std::cout << "✓ 负数取模测试通过: " << ciphertext << " -> " << result << std::endl;
    
    std::cout << "所有负数取模测试通过!" << std::endl << std::endl;
}

void testICCalculation() {
    std::cout << "测试重合指数计算功能..." << std::endl;
    
    // 自然英语文本（高IC值）
    std::string englishText = "The quick brown fox jumps over the lazy dog";
    double icEnglish = CryptoAnalyzer::calculateIC(englishText);
    assert(icEnglish > 0.05 && icEnglish < 0.08); // 应该接近0.0667
    std::cout << "✓ 自然英语文本IC测试通过: " << icEnglish << std::endl;
    
    // 随机文本（低IC值）
    std::string randomText = "xqfztk clwrmv jpd bqgxe aozm xqf nvyu sdh";
    double icRandom = CryptoAnalyzer::calculateIC(randomText);
    assert(icRandom > 0.03 && icRandom < 0.05); // 应该接近0.0385
    std::cout << "✓ 随机文本IC测试通过: " << icRandom << std::endl;
    
    // 空文本测试
    std::string emptyText = "";
    double icEmpty = CryptoAnalyzer::calculateIC(emptyText);
    assert(icEmpty == 0.0);
    std::cout << "✓ 空文本IC测试通过: " << icEmpty << std::endl;
    
    // 单字符测试
    std::string singleChar = "A";
    double icSingle = CryptoAnalyzer::calculateIC(singleChar);
    assert(icSingle == 0.0);
    std::cout << "✓ 单字符IC测试通过: " << icSingle << std::endl;
    
    std::cout << "所有重合指数测试通过!" << std::endl << std::endl;
}

void testEdgeCases() {
    std::cout << "测试边界情况..." << std::endl;
    
    // 长文本测试
    VigenereCipher cipher("SECRET");
    std::string longText(1000, 'A');
    std::string encrypted = cipher.encrypt(longText);
    std::string decrypted = cipher.decrypt(encrypted);
    assert(decrypted == longText);
    std::cout << "✓ 长文本测试通过 (1000字符)" << std::endl;
    
    // 全大写文本
    std::string allUpper = "HELLO WORLD";
    std::string encryptedUpper = cipher.encrypt(allUpper);
    bool isAllUpper = true;
    for (char c : encryptedUpper) {
        if (std::isalpha(c) && std::islower(c)) {
            isAllUpper = false;
            break;
        }
    }
    assert(isAllUpper);
    std::cout << "✓ 全大写文本测试通过" << std::endl;
    
    // 全小写文本
    std::string allLower = "hello world";
    std::string encryptedLower = cipher.encrypt(allLower);
    bool isAllLower = true;
    for (char c : encryptedLower) {
        if (std::isalpha(c) && std::isupper(c)) {
            isAllLower = false;
            break;
        }
    }
    assert(isAllLower);
    std::cout << "✓ 全小写文本测试通过" << std::endl;
    
    std::cout << "所有边界情况测试通过!" << std::endl << std::endl;
}

int main() {
    std::cout << "================================" << std::endl;
    std::cout << "维吉尼亚密码机 - 单元测试" << std::endl;
    std::cout << "================================" << std::endl << std::endl;
    
    try {
        testEncryption();
        testDecryption();
        testKeyManagement();
        testNegativeModulo();
        testICCalculation();
        testEdgeCases();
        
        std::cout << "================================" << std::endl;
        std::cout << "🎉 所有测试通过!" << std::endl;
        std::cout << "================================" << std::endl;
        
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "❌ 测试失败: " << e.what() << std::endl;
        return 1;
    }
}