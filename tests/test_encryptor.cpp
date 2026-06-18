#include <catch2/catch_all.hpp>

#include <cstdio>
#include <cstring>
#include <string>
#include <vector>
#include <fstream>

#include "Encryptor.h"
#include "FileManager.h"

namespace {

std::string tmpPath(const std::string& suffix)
{
    return std::string("/tmp/enc_test_") + suffix;
}

void createFile(const std::string& path, const std::vector<uint8_t>& data)
{
    FileManager::writeBinary(path, data);
}

void createTextFile(const std::string& path, const std::string& text)
{
    std::vector<uint8_t> data(text.begin(), text.end());
    FileManager::writeBinary(path, data);
}

std::vector<uint8_t> readFile(const std::string& path)
{
    return FileManager::readBinary(path);
}

void cleanup(std::initializer_list<std::string> paths)
{
    for (const auto& p : paths) {
        FileManager::removeFile(p);
    }
}

}

TEST_CASE("encryptFile — basic text file", "[encryptor][encrypt]")
{
    Encryptor enc;
    const std::string src = tmpPath("enc_basic_src.txt");
    const std::string dst = tmpPath("enc_basic_dst.enc");

    createTextFile(src, "Hello, world!");
    REQUIRE(enc.encryptFile(src, dst, "secret"));
    REQUIRE(FileManager::fileExists(dst));
    REQUIRE(FileManager::fileSize(dst) > 0);

    cleanup({src, dst});
}

TEST_CASE("encryptFile — empty file produces non-empty output (salt + padding)", "[encryptor][encrypt]")
{
    Encryptor enc;
    const std::string src = tmpPath("enc_empty_src");
    const std::string dst = tmpPath("enc_empty_dst.enc");

    createFile(src, {});
    REQUIRE(enc.encryptFile(src, dst, "pass"));

    REQUIRE(FileManager::fileSize(dst) > static_cast<std::size_t>(Encryptor::SALT_LEN));

    cleanup({src, dst});
}

TEST_CASE("encryptFile — binary file", "[encryptor][encrypt]")
{
    Encryptor enc;
    const std::string src = tmpPath("enc_bin_src");
    const std::string dst = tmpPath("enc_bin_dst.enc");

    std::vector<uint8_t> bin;
    for (int i = 0; i < 256; ++i) bin.push_back(static_cast<uint8_t>(i));
    createFile(src, bin);

    REQUIRE(enc.encryptFile(src, dst, "binpass"));
    REQUIRE(FileManager::fileExists(dst));

    cleanup({src, dst});
}

TEST_CASE("encryptFile — 1 MB file", "[encryptor][encrypt]")
{
    Encryptor enc;
    const std::string src = tmpPath("enc_1mb_src");
    const std::string dst = tmpPath("enc_1mb_dst.enc");

    std::vector<uint8_t> big(1024 * 1024, 0xAB);
    createFile(src, big);

    REQUIRE(enc.encryptFile(src, dst, "bigpassword"));
    REQUIRE(FileManager::fileSize(dst) > 1024 * 1024);

    cleanup({src, dst});
}

TEST_CASE("encryptFile — nonexistent input returns false", "[encryptor][encrypt]")
{
    Encryptor enc;
    REQUIRE_FALSE(enc.encryptFile("/nonexistent/path.txt", tmpPath("enc_fail.enc"), "pass"));
    REQUIRE_FALSE(enc.lastError().empty());
}

TEST_CASE("encryptFile — empty password returns false", "[encryptor][encrypt]")
{
    Encryptor enc;
    const std::string src = tmpPath("enc_nopwd_src");
    createTextFile(src, "data");

    REQUIRE_FALSE(enc.encryptFile(src, tmpPath("enc_nopwd.enc"), ""));
    REQUIRE_FALSE(enc.lastError().empty());

    cleanup({src});
}

TEST_CASE("encryptFile — same plaintext, different passwords give different ciphertext", "[encryptor][encrypt]")
{
    Encryptor enc;
    const std::string src  = tmpPath("enc_diff_src.txt");
    const std::string dst1 = tmpPath("enc_diff_out1.enc");
    const std::string dst2 = tmpPath("enc_diff_out2.enc");

    createTextFile(src, "identical content");
    REQUIRE(enc.encryptFile(src, dst1, "password1"));
    REQUIRE(enc.encryptFile(src, dst2, "password2"));

    REQUIRE(readFile(dst1) != readFile(dst2));

    cleanup({src, dst1, dst2});
}

TEST_CASE("decryptFile — round-trip: basic text", "[encryptor][decrypt]")
{
    Encryptor enc;
    const std::string src     = tmpPath("dec_rt_src.txt");
    const std::string enc_out = tmpPath("dec_rt.enc");
    const std::string dec_out = tmpPath("dec_rt_result.txt");
    const std::string original = "Round-trip test content!";

    createTextFile(src, original);
    REQUIRE(enc.encryptFile(src, enc_out, "testpass"));
    REQUIRE(enc.decryptFile(enc_out, dec_out, "testpass"));

    auto result = readFile(dec_out);
    std::string resultStr(result.begin(), result.end());
    REQUIRE(resultStr == original);

    cleanup({src, enc_out, dec_out});
}

TEST_CASE("decryptFile — round-trip: empty file", "[encryptor][decrypt]")
{
    Encryptor enc;
    const std::string src     = tmpPath("dec_empty_src");
    const std::string enc_out = tmpPath("dec_empty.enc");
    const std::string dec_out = tmpPath("dec_empty_result");

    createFile(src, {});
    REQUIRE(enc.encryptFile(src, enc_out, "emptypass"));
    REQUIRE(enc.decryptFile(enc_out, dec_out, "emptypass"));
    REQUIRE(readFile(dec_out).empty());

    cleanup({src, enc_out, dec_out});
}

TEST_CASE("decryptFile — round-trip: binary data preserved", "[encryptor][decrypt]")
{
    Encryptor enc;
    const std::string src     = tmpPath("dec_bin_src");
    const std::string enc_out = tmpPath("dec_bin.enc");
    const std::string dec_out = tmpPath("dec_bin_result");

    std::vector<uint8_t> original;
    for (int i = 0; i < 256; ++i) original.push_back(static_cast<uint8_t>(i));
    createFile(src, original);

    REQUIRE(enc.encryptFile(src, enc_out, "binpass"));
    REQUIRE(enc.decryptFile(enc_out, dec_out, "binpass"));
    REQUIRE(readFile(dec_out) == original);

    cleanup({src, enc_out, dec_out});
}

TEST_CASE("decryptFile — wrong password returns false", "[encryptor][decrypt]")
{
    Encryptor enc;
    const std::string src     = tmpPath("dec_wrongpwd_src.txt");
    const std::string enc_out = tmpPath("dec_wrongpwd.enc");
    const std::string dec_out = tmpPath("dec_wrongpwd_result.txt");

    createTextFile(src, "secret data");
    REQUIRE(enc.encryptFile(src, enc_out, "correct_password"));
    REQUIRE_FALSE(enc.decryptFile(enc_out, dec_out, "wrong_password"));
    REQUIRE_FALSE(enc.lastError().empty());

    cleanup({src, enc_out, dec_out});
}

TEST_CASE("decryptFile — nonexistent encrypted file returns false", "[encryptor][decrypt]")
{
    Encryptor enc;
    REQUIRE_FALSE(enc.decryptFile("/nonexistent/file.enc", tmpPath("dec_fail_out"), "pass"));
    REQUIRE_FALSE(enc.lastError().empty());
}

TEST_CASE("decryptFile — empty password returns false", "[encryptor][decrypt]")
{
    Encryptor enc;
    const std::string src     = tmpPath("dec_nopwd_src.txt");
    const std::string enc_out = tmpPath("dec_nopwd.enc");

    createTextFile(src, "data");
    REQUIRE(enc.encryptFile(src, enc_out, "pass"));
    REQUIRE_FALSE(enc.decryptFile(enc_out, tmpPath("dec_nopwd_result"), ""));

    cleanup({src, enc_out});
}

TEST_CASE("decryptFile — file too small to contain salt returns false", "[encryptor][decrypt]")
{
    Encryptor enc;
    const std::string tiny = tmpPath("dec_tiny.enc");
    createFile(tiny, {0x01, 0x02, 0x03});

    REQUIRE_FALSE(enc.decryptFile(tiny, tmpPath("dec_tiny_result"), "pass"));

    cleanup({tiny});
}
