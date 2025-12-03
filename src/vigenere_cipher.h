#ifndef VIGENERE_CIPHER_H
#define VIGENERE_CIPHER_H

#include <string>
#include <vector>

class VigenereCipher {
private:
    std::string processed_key;
    std::string processKey(const std::string& key);
    int mod(int a, int b);
    char shiftChar(char c, char key_char, bool encrypt);

public:
    explicit VigenereCipher(const std::string& key);
    std::string encrypt(const std::string& plaintext);
    std::string decrypt(const std::string& ciphertext);
    const std::string& getProcessedKey() const;
};

#endif // VIGENERE_CIPHER_H
