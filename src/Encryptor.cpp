#include "Encryptor.h"
#include "CryptoContext.h"
#include "FileManager.h"

#include <openssl/evp.h>
#include <openssl/rand.h>

bool Encryptor::deriveKey(const std::string& password,
                          const uint8_t* salt,
                          uint8_t* key,
                          uint8_t* iv)
{
    int result = PKCS5_PBKDF2_HMAC(
        password.c_str(),
        static_cast<int>(password.size()),
        salt,
        SALT_LEN,
        PBKDF2_ITER,
        EVP_sha256(),
        KEY_LEN,
        key
    );
    if (result != 1) {
        lastError_ = "Key derivation failed";
        return false;
    }
    result = PKCS5_PBKDF2_HMAC(
        password.c_str(),
        static_cast<int>(password.size()),
        salt,
        SALT_LEN,
        1,
        EVP_sha256(),
        IV_LEN,
        iv
    );
    if (result != 1) {
        lastError_ = "IV derivation failed";
        return false;
    }
    return true;
}

std::vector<uint8_t> Encryptor::encryptData(const std::vector<uint8_t>& plaintext,
                                             const uint8_t* key,
                                             const uint8_t* iv)
{
    CryptoContext ctx;
    if (!ctx.isValid()) {
        lastError_ = "Failed to create cipher context";
        return {};
    }
    if (EVP_EncryptInit_ex(ctx.get(), EVP_aes_256_cbc(), nullptr, key, iv) != 1) {
        lastError_ = "EVP_EncryptInit_ex failed";
        return {};
    }

    const int blockSize  = EVP_CIPHER_CTX_block_size(ctx.get());
    std::vector<uint8_t> ciphertext(plaintext.size() + static_cast<std::size_t>(blockSize));
    int outLen1 = 0;

    const unsigned char* in = plaintext.empty() ? nullptr : plaintext.data();
    int inLen = static_cast<int>(plaintext.size());

    if (EVP_EncryptUpdate(ctx.get(), ciphertext.data(), &outLen1, in, inLen) != 1) {
        lastError_ = "EVP_EncryptUpdate failed";
        return {};
    }
    int outLen2 = 0;
    if (EVP_EncryptFinal_ex(ctx.get(), ciphertext.data() + outLen1, &outLen2) != 1) {
        lastError_ = "EVP_EncryptFinal_ex failed";
        return {};
    }
    ciphertext.resize(static_cast<std::size_t>(outLen1 + outLen2));
    return ciphertext;
}

std::vector<uint8_t> Encryptor::decryptData(const std::vector<uint8_t>& ciphertext,
                                             const uint8_t* key,
                                             const uint8_t* iv)
{
    CryptoContext ctx;
    if (!ctx.isValid()) {
        lastError_ = "Failed to create cipher context";
        return {};
    }
    if (EVP_DecryptInit_ex(ctx.get(), EVP_aes_256_cbc(), nullptr, key, iv) != 1) {
        lastError_ = "EVP_DecryptInit_ex failed";
        return {};
    }

    std::vector<uint8_t> plaintext(ciphertext.size());
    int outLen1 = 0;

    const unsigned char* in = ciphertext.empty() ? nullptr : ciphertext.data();
    int inLen = static_cast<int>(ciphertext.size());

    if (EVP_DecryptUpdate(ctx.get(), plaintext.data(), &outLen1, in, inLen) != 1) {
        lastError_ = "EVP_DecryptUpdate failed";
        return {};
    }
    int outLen2 = 0;
    if (EVP_DecryptFinal_ex(ctx.get(), plaintext.data() + outLen1, &outLen2) != 1) {
        lastError_ = "EVP_DecryptFinal_ex failed (wrong password or corrupted data)";
        return {};
    }
    plaintext.resize(static_cast<std::size_t>(outLen1 + outLen2));
    return plaintext;
}

bool Encryptor::encryptFile(const std::string& inputPath,
                            const std::string& outputPath,
                            const std::string& password)
{
    lastError_.clear();

    if (!FileManager::fileExists(inputPath)) {
        lastError_ = "Input file does not exist: " + inputPath;
        return false;
    }
    if (password.empty()) {
        lastError_ = "Password must not be empty";
        return false;
    }

    std::vector<uint8_t> plaintext = FileManager::readBinary(inputPath);

    uint8_t salt[SALT_LEN];
    if (RAND_bytes(salt, SALT_LEN) != 1) {
        lastError_ = "Failed to generate random salt";
        return false;
    }

    uint8_t key[KEY_LEN];
    uint8_t iv[IV_LEN];
    if (!deriveKey(password, salt, key, iv)) {
        return false;
    }

    std::vector<uint8_t> ciphertext = encryptData(plaintext, key, iv);
    if (ciphertext.empty() && !plaintext.empty()) {
        return false;
    }

    std::vector<uint8_t> output;
    output.insert(output.end(), salt, salt + SALT_LEN);
    output.insert(output.end(), ciphertext.begin(), ciphertext.end());

    if (!FileManager::writeBinary(outputPath, output)) {
        lastError_ = "Failed to write output file: " + outputPath;
        return false;
    }
    return true;
}

bool Encryptor::decryptFile(const std::string& inputPath,
                            const std::string& outputPath,
                            const std::string& password)
{
    lastError_.clear();

    if (!FileManager::fileExists(inputPath)) {
        lastError_ = "Input file does not exist: " + inputPath;
        return false;
    }
    if (password.empty()) {
        lastError_ = "Password must not be empty";
        return false;
    }

    std::vector<uint8_t> input = FileManager::readBinary(inputPath);
    if (input.size() < static_cast<std::size_t>(SALT_LEN)) {
        lastError_ = "File too small to contain a valid salt";
        return false;
    }

    uint8_t salt[SALT_LEN];
    std::copy(input.begin(), input.begin() + SALT_LEN, salt);

    std::vector<uint8_t> ciphertext(input.begin() + SALT_LEN, input.end());

    uint8_t key[KEY_LEN];
    uint8_t iv[IV_LEN];
    if (!deriveKey(password, salt, key, iv)) {
        return false;
    }

    std::vector<uint8_t> plaintext = decryptData(ciphertext, key, iv);
    if (plaintext.empty() && !ciphertext.empty()) {
        return false;
    }

    if (!FileManager::writeBinary(outputPath, plaintext)) {
        lastError_ = "Failed to write output file: " + outputPath;
        return false;
    }
    return true;
}

std::string Encryptor::lastError() const
{
    return lastError_;
}
