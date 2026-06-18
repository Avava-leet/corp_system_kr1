#include "CryptoContext.h"

CryptoContext::CryptoContext()
    : ctx_(EVP_CIPHER_CTX_new())
{
}

CryptoContext::~CryptoContext()
{
    if (ctx_) {
        EVP_CIPHER_CTX_free(ctx_);
        ctx_ = nullptr;
    }
}

EVP_CIPHER_CTX* CryptoContext::get() const
{
    return ctx_;
}

bool CryptoContext::isValid() const
{
    return ctx_ != nullptr;
}
