#include "FileManager.h"

#include <fstream>
#include <sys/stat.h>

std::vector<uint8_t> FileManager::readBinary(const std::string& path)
{
    std::ifstream file(path, std::ios::binary | std::ios::ate);
    if (!file.is_open()) {
        return {};
    }
    std::streamsize size = file.tellg();
    if (size <= 0) {
        return {};
    }
    file.seekg(0, std::ios::beg);
    std::vector<uint8_t> buffer(static_cast<std::size_t>(size));
    if (!file.read(reinterpret_cast<char*>(buffer.data()), size)) {
        return {};
    }
    return buffer;
}

bool FileManager::writeBinary(const std::string& path, const std::vector<uint8_t>& data)
{
    std::ofstream file(path, std::ios::binary | std::ios::trunc);
    if (!file.is_open()) {
        return false;
    }
    if (!data.empty()) {
        file.write(reinterpret_cast<const char*>(data.data()),
                   static_cast<std::streamsize>(data.size()));
    }
    return file.good();
}

bool FileManager::fileExists(const std::string& path)
{
    struct stat st{};
    return stat(path.c_str(), &st) == 0;
}

std::size_t FileManager::fileSize(const std::string& path)
{
    struct stat st{};
    if (stat(path.c_str(), &st) != 0) {
        return 0;
    }
    return static_cast<std::size_t>(st.st_size);
}

bool FileManager::removeFile(const std::string& path)
{
    return std::remove(path.c_str()) == 0;
}
