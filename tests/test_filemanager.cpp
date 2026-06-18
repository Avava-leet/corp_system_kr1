#include <catch2/catch_all.hpp>

#include <cstdio>
#include <string>
#include <vector>

#include "FileManager.h"

namespace {

std::string tmpPath(const std::string& suffix)
{
    return std::string("/tmp/fm_test_") + suffix;
}

}

TEST_CASE("fileExists — returns false for nonexistent path", "[filemanager][exists]")
{
    REQUIRE_FALSE(FileManager::fileExists("/nonexistent/path/file.txt"));
}

TEST_CASE("fileExists — returns true for a file that was written", "[filemanager][exists]")
{
    const std::string path = tmpPath("exists.txt");
    FileManager::writeBinary(path, {0x01});
    REQUIRE(FileManager::fileExists(path));
    FileManager::removeFile(path);
}

TEST_CASE("writeBinary + readBinary — empty data round-trip", "[filemanager][rw]")
{
    const std::string path = tmpPath("empty.bin");
    REQUIRE(FileManager::writeBinary(path, {}));
    REQUIRE(FileManager::readBinary(path).empty());
    FileManager::removeFile(path);
}

TEST_CASE("writeBinary + readBinary — small binary data", "[filemanager][rw]")
{
    const std::string path = tmpPath("small.bin");
    std::vector<uint8_t> data = {0x00, 0x01, 0xFF, 0xAB, 0xCD};
    REQUIRE(FileManager::writeBinary(path, data));
    REQUIRE(FileManager::readBinary(path) == data);
    FileManager::removeFile(path);
}

TEST_CASE("writeBinary + readBinary — all 256 byte values", "[filemanager][rw]")
{
    const std::string path = tmpPath("allbytes.bin");
    std::vector<uint8_t> data;
    for (int i = 0; i < 256; ++i) data.push_back(static_cast<uint8_t>(i));
    REQUIRE(FileManager::writeBinary(path, data));
    REQUIRE(FileManager::readBinary(path) == data);
    FileManager::removeFile(path);
}

TEST_CASE("writeBinary — overwrites existing content", "[filemanager][rw]")
{
    const std::string path = tmpPath("overwrite.bin");
    FileManager::writeBinary(path, {0x01, 0x02, 0x03, 0x04, 0x05});
    FileManager::writeBinary(path, {0xAA, 0xBB});
    auto result = FileManager::readBinary(path);
    REQUIRE(result.size() == 2);
    REQUIRE(result[0] == 0xAA);
    REQUIRE(result[1] == 0xBB);
    FileManager::removeFile(path);
}

TEST_CASE("readBinary — nonexistent file returns empty vector", "[filemanager][read]")
{
    REQUIRE(FileManager::readBinary("/nonexistent/file.bin").empty());
}

TEST_CASE("fileSize — empty file is 0 bytes", "[filemanager][size]")
{
    const std::string path = tmpPath("size_empty.bin");
    FileManager::writeBinary(path, {});
    REQUIRE(FileManager::fileSize(path) == 0);
    FileManager::removeFile(path);
}

TEST_CASE("fileSize — correct size for known data", "[filemanager][size]")
{
    const std::string path = tmpPath("size_known.bin");
    FileManager::writeBinary(path, {1, 2, 3, 4, 5, 6, 7, 8, 9, 10});
    REQUIRE(FileManager::fileSize(path) == 10);
    FileManager::removeFile(path);
}

TEST_CASE("fileSize — nonexistent file returns 0", "[filemanager][size]")
{
    REQUIRE(FileManager::fileSize("/nonexistent/file.bin") == 0);
}

TEST_CASE("removeFile — removes an existing file", "[filemanager][remove]")
{
    const std::string path = tmpPath("remove_me.bin");
    FileManager::writeBinary(path, {1, 2, 3});
    REQUIRE(FileManager::fileExists(path));
    REQUIRE(FileManager::removeFile(path));
    REQUIRE_FALSE(FileManager::fileExists(path));
}

TEST_CASE("removeFile — returns false for nonexistent file", "[filemanager][remove]")
{
    REQUIRE_FALSE(FileManager::removeFile("/nonexistent/file.bin"));
}
