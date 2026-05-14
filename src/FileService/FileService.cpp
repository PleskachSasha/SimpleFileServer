#include "FileService.hpp" 
#include "CommandHandler.hpp" 

#include <boost/filesystem.hpp>  

#include <iostream>
#include <fstream>  
#include <sstream>
#include <string>


namespace fs = boost::filesystem;

void FileService::copyFile(const std::string& srcFilePath, const std::string& dstFilePath) {
    fs::path p_from(srcFilePath);

    if (!fs::exists(p_from)) {
        throw std::runtime_error("File not found: " + p_from.filename().string());
    }
    else if (fs::is_directory(p_from)) {
        throw std::runtime_error(p_from.filename().string() + " — this is a folder\n");
    }
    Logger::log("file found, size: " + std::to_string(fs::file_size(p_from)) + " byte");

    fs::path p_to(dstFilePath);
    fs::path dir_path;

    if (fs::is_directory(p_to)) {
        dir_path = p_to;
        p_to = p_to / p_from.filename();
    } else {
        dir_path = p_to.parent_path();
    }

    boost::system::error_code error;

    if (!fs::exists(dir_path)) {
        if (!fs::create_directories(dir_path, error)) {
            throw std::runtime_error("Failed to create directory: " + dir_path.string() + " (" + error.message() + ")\n");
        }
    }

    bool copy_status = fs::copy_file(p_from, p_to, fs::copy_option::overwrite_if_exists, error);

    if (error || !copy_status) {
        throw std::runtime_error("Error: " + error.message());
    }
}

std::string FileService::readFile(const std::string& srcFilePath) {
    fs::path p(srcFilePath);

    if (!fs::exists(p)) {
        throw std::runtime_error("File not found: " + p.string() + "\n");
    } else if (fs::is_directory(p)) {
        throw std::runtime_error("Path is a directory: " + p.filename().string() + "\n");
    } else if (!fs::is_regular_file(p)) {
        throw std::runtime_error("Path is not a regular file: " + p.filename().string() + "\n");
    }

    std::ifstream inFile(p.string(), std::ios::in | std::ios::binary);
    if (!inFile) {
        throw std::runtime_error("Error: Cannot open file for reading.");
    }

    std::ostringstream buffer;
    buffer << inFile.rdbuf();
    if (inFile.fail()) {
        throw std::runtime_error("Error: Failed during file read.");
    }
    
    return buffer.str();
}