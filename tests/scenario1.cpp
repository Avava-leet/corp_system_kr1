#include <iostream>
#include <string>
#include <vector>
#include <cassert>
#include <cstring>

#include "Encryptor.h"
#include "FileManager.h"

static bool assertEqual(const std::vector<uint8_t>& a,
                        const std::vector<uint8_t>& b,
                        const std::string& label)
{
    if (a == b) {
        std::cout << "  [PASS] " << label << "\n";
        return true;
    }
    std::cout << "  [FAIL] " << label
              << " (sizes " << a.size() << " vs " << b.size() << ")\n";
    return false;
}

static bool assertTrue(bool cond, const std::string& label)
{
    if (cond) {
        std::cout << "  [PASS] " << label << "\n";
        return true;
    }
    std::cout << "  [FAIL] " << label << "\n";
    return false;
}

int main()
{
    std::cout << "=== Scenario 1: Encrypt/Decrypt Round-Trip ===\n\n";

    Encryptor enc;
    int passed = 0, total = 0;
    const std::string base = "/tmp/sc1_";

    auto check = [&](bool cond, const std::string& label) {
        ++total;
        if (assertTrue(cond, label)) ++passed;
    };
    auto checkVec = [&](const std::vector<uint8_t>& a,
                        const std::vector<uint8_t>& b,
                        const std::string& label) {
        ++total;
        if (assertEqual(a, b, label)) ++passed;
    };

    std::cout << "[Step 1] Text file round-trip\n";
    {
        const std::string src = base + "text_src.txt";
        const std::string enc_out = base + "text.enc";
        const std::string dec_out = base + "text_result.txt";
        const std::string text = "The quick brown fox jumps over the lazy dog.";
        std::vector<uint8_t> original(text.begin(), text.end());

        FileManager::writeBinary(src, original);
        check(enc.encryptFile(src, enc_out, "password123"), "encryptFile succeeds");
        check(FileManager::fileSize(enc_out) > Encryptor::SALT_LEN, "encrypted file not empty");
        check(enc.decryptFile(enc_out, dec_out, "password123"), "decryptFile succeeds");
        checkVec(FileManager::readBinary(dec_out), original, "decrypted content matches original");
        FileManager::removeFile(src);
        FileManager::removeFile(enc_out);
        FileManager::removeFile(dec_out);
    }

    std::cout << "\n[Step 2] Binary file round-trip\n";
    {
        const std::string src = base + "bin_src";
        const std::string enc_out = base + "bin.enc";
        const std::string dec_out = base + "bin_result";

        std::vector<uint8_t> original;
        for (int i = 0; i < 512; ++i) original.push_back(static_cast<uint8_t>(i % 256));

        FileManager::writeBinary(src, original);
        check(enc.encryptFile(src, enc_out, "binpassword"), "encryptFile succeeds");
        check(enc.decryptFile(enc_out, dec_out, "binpassword"), "decryptFile succeeds");
        checkVec(FileManager::readBinary(dec_out), original, "binary data preserved");
        FileManager::removeFile(src);
        FileManager::removeFile(enc_out);
        FileManager::removeFile(dec_out);
    }

    std::cout << "\n[Step 3] Empty file round-trip\n";
    {
        const std::string src = base + "empty_src";
        const std::string enc_out = base + "empty.enc";
        const std::string dec_out = base + "empty_result";

        FileManager::writeBinary(src, {});
        check(enc.encryptFile(src, enc_out, "emptypass"), "encryptFile succeeds");
        check(enc.decryptFile(enc_out, dec_out, "emptypass"), "decryptFile succeeds");
        checkVec(FileManager::readBinary(dec_out), {}, "empty file preserved");
        FileManager::removeFile(src);
        FileManager::removeFile(enc_out);
        FileManager::removeFile(dec_out);
    }

    std::cout << "\n[Step 4] 1 MB file round-trip\n";
    {
        const std::string src = base + "large_src";
        const std::string enc_out = base + "large.enc";
        const std::string dec_out = base + "large_result";

        std::vector<uint8_t> original(1024 * 1024);
        for (std::size_t i = 0; i < original.size(); ++i)
            original[i] = static_cast<uint8_t>(i & 0xFF);

        FileManager::writeBinary(src, original);
        check(enc.encryptFile(src, enc_out, "largefilepass"), "encryptFile succeeds");
        check(enc.decryptFile(enc_out, dec_out, "largefilepass"), "decryptFile succeeds");
        checkVec(FileManager::readBinary(dec_out), original, "1 MB data preserved exactly");
        FileManager::removeFile(src);
        FileManager::removeFile(enc_out);
        FileManager::removeFile(dec_out);
    }

    std::cout << "\n=== Results: " << passed << "/" << total << " passed ===\n";
    return (passed == total) ? 0 : 1;
}
