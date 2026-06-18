#include <iostream>
#include <string>
#include <vector>

#include "Encryptor.h"
#include "FileManager.h"

static bool assertFalse(bool cond, const std::string& label, const std::string& detail = "")
{
    if (!cond) {
        std::cout << "  [PASS] " << label;
        if (!detail.empty()) std::cout << " (" << detail << ")";
        std::cout << "\n";
        return true;
    }
    std::cout << "  [FAIL] " << label << " — expected failure but got success\n";
    return false;
}

static bool assertTrue(bool cond, const std::string& label, const std::string& detail = "")
{
    if (cond) {
        std::cout << "  [PASS] " << label;
        if (!detail.empty()) std::cout << " (" << detail << ")";
        std::cout << "\n";
        return true;
    }
    std::cout << "  [FAIL] " << label << "\n";
    return false;
}

int main()
{
    std::cout << "=== Scenario 2: Error Handling ===\n\n";

    Encryptor enc;
    int passed = 0, total = 0;
    const std::string base = "/tmp/sc2_";

    auto checkFalse = [&](bool cond, const std::string& label) {
        ++total;
        if (assertFalse(cond, label, enc.lastError())) ++passed;
    };
    auto checkTrue = [&](bool cond, const std::string& label) {
        ++total;
        if (assertTrue(cond, label)) ++passed;
    };

    std::cout << "[Step 1] Encrypt nonexistent file\n";
    checkFalse(enc.encryptFile("/no/such/file.txt", base + "out.enc", "pass"),
               "encryptFile fails on missing input");
    checkTrue(!enc.lastError().empty(), "lastError is set");

    std::cout << "\n[Step 2] Decrypt nonexistent file\n";
    checkFalse(enc.decryptFile("/no/such/file.enc", base + "out.dec", "pass"),
               "decryptFile fails on missing input");
    checkTrue(!enc.lastError().empty(), "lastError is set");

    std::cout << "\n[Step 3] Empty password\n";
    {
        const std::string src = base + "src.txt";
        FileManager::writeBinary(src, {0x61, 0x62, 0x63});

        checkFalse(enc.encryptFile(src, base + "out.enc", ""), "encrypt fails with empty password");
        checkFalse(enc.decryptFile(src, base + "out.dec", ""), "decrypt fails with empty password");

        FileManager::removeFile(src);
    }

    std::cout << "\n[Step 4] Decrypt with wrong password\n";
    {
        const std::string src     = base + "wp_src.txt";
        const std::string enc_out = base + "wp.enc";
        const std::string dec_out = base + "wp_result.txt";

        FileManager::writeBinary(src, std::vector<uint8_t>{'s','e','c','r','e','t'});
        checkTrue(enc.encryptFile(src, enc_out, "correct"), "encrypt with correct password succeeds");
        checkFalse(enc.decryptFile(enc_out, dec_out, "wrong_password"),
                   "decrypt with wrong password fails");
        checkTrue(!enc.lastError().empty(), "lastError describes the failure");

        FileManager::removeFile(src);
        FileManager::removeFile(enc_out);
        FileManager::removeFile(dec_out);
    }

    std::cout << "\n[Step 5] Decrypt file too small to contain salt\n";
    {
        const std::string tiny = base + "tiny.enc";
        FileManager::writeBinary(tiny, {0xDE, 0xAD, 0xBE});
        checkFalse(enc.decryptFile(tiny, base + "tiny_result", "pass"),
                   "decrypt fails on too-small file");
        FileManager::removeFile(tiny);
    }

    std::cout << "\n=== Results: " << passed << "/" << total << " passed ===\n";
    return (passed == total) ? 0 : 1;
}
