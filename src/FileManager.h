#pragma once

#include <string>
#include <vector>
#include <cstdint>

class FileManager {
public:
    static std::vector<uint8_t> readBinary(const std::string& path);
    static bool writeBinary(const std::string& path, const std::vector<uint8_t>& data);
    static bool fileExists(const std::string& path);
    static std::size_t fileSize(const std::string& path);
    static bool removeFile(const std::string& path);
};
