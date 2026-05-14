#pragma once 

#include <string>

class FileService {
public:
    static void copyFile(const std::string& srcFilePath, const std::string& dstFilePath);
    static std::string readFile(const std::string& srcFilePath);
};