#pragma once

#include <openssl/evp.h>

class CryptoContext {
public:
    CryptoContext();
    ~CryptoContext();

    CryptoContext(const CryptoContext&) = delete;
    CryptoContext& operator=(const CryptoContext&) = delete;

    EVP_CIPHER_CTX* get() const;
    bool isValid() const;

private:
    EVP_CIPHER_CTX* ctx_;
};
