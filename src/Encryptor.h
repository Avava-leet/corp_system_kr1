#pragma once

#include <string>
#include <vector>
#include <cstdint>

class Encryptor {
public:
    static constexpr int SALT_LEN  = 8;
    static constexpr int KEY_LEN   = 32;
    static constexpr int IV_LEN    = 16;
    static constexpr int PBKDF2_ITER = 100000;

    bool encryptFile(const std::string& inputPath,
                     const std::string& outputPath,
                     const std::string& password);

    bool decryptFile(const std::string& inputPath,
                     const std::string& outputPath,
                     const std::string& password);

    std::string lastError() const;

private:
    bool deriveKey(const std::string& password,
                   const uint8_t* salt,
                   uint8_t* key,
                   uint8_t* iv);

    std::vector<uint8_t> encryptData(const std::vector<uint8_t>& plaintext,
                                     const uint8_t* key,
                                     const uint8_t* iv);

    std::vector<uint8_t> decryptData(const std::vector<uint8_t>& ciphertext,
                                     const uint8_t* key,
                                     const uint8_t* iv);

    std::string lastError_;
};
