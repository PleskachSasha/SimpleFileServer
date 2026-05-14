#include "ClientSession.hpp"
#include "FileService.hpp"
#include "Command.hpp"
#include "CommandHandler.hpp"

#include <iostream>

void ClientSession::start() {
    run();
}

void ClientSession::run() {
    Logger::log("Client connected");
            
    boost::system::error_code ec;

    bool clientActive = true;
    std::array<char, 1024> buf; 

    while (clientActive) {         
        buf.fill(0);

        std::size_t bytes = sock.read_some(buffer(buf), ec);

        if (ec == boost::asio::error::eof) {
            Logger::error("Client disconnected");
            break; 
        }

        std::istringstream iss(std::string(buf.data(), bytes));
        std::string commandName;
        iss >> commandName; 

        boost::algorithm::trim(commandName);

        switch (CommandHandler::getCommand(commandName)) {
            case Command::inform : {
                if (ec = sendResponse(sock, CommandHandler::getInformMessage())) {
                    Logger::error("Error sending response: " + ec.message());
                }
                break;
            }

            case Command::copy : {
                try {
                    std::string srcFilePath, dstFilePath;
                    iss >> srcFilePath >> dstFilePath; 

                    FileService::copyFile(srcFilePath, dstFilePath);

                    if (ec = sendResponse(sock, "File was copied")) { // Перевірити
                        Logger::error("Error sending response: " + ec.message());
                    }
                }
                catch (const std::exception& ex) {
                    Logger::log("Exception in copy command: " + std::string(ex.what()));
                    try {
                        sendResponse(sock, std::string(ex.what()));
                    }
                    catch (const std::exception& ex) {
                        Logger::error("Error sending exception: " + ec.message());
                    }
                }

                break;
            }

            case Command::read : {
                try {
                    std::string srcFilePath;
                    iss >> srcFilePath; 

                    std::string response = FileService::readFile(srcFilePath); 

                    if (ec = sendResponse(sock, response)) {
                        Logger::error("Error sending response: " + ec.message());
                    }

                }
                catch (const std::exception& ex) {
                    Logger::log("Exception in copy command: " + std::string(ex.what()));
                    try {
                        sendResponse(sock, std::string(ex.what()));
                    }
                    catch (const std::exception& ex) {
                        Logger::error("Error sending exception: " + ec.message());
                    }
                }
                break;
            }

            case Command::exit : {
                clientActive = false;
                std::string response = ""; 
                if (ec = sendResponse(sock, response)) {
                    Logger::error("Error sending response: " + ec.message());
                }
                break;
            }
            
            default:
                sendResponse(sock, "Command is missing\n");
                break;

        }
    }
    sock.shutdown(boost::asio::ip::tcp::socket::shutdown_both, ec);
    if (ec) {
        Logger::error("Shutdown failed: " + ec.message()); //ПЕРЕВІРИТИ
    }

    sock.close(ec);
    if (ec) {
        Logger::error("Close failed: " + ec.message());
    }
}

boost::system::error_code ClientSession::sendResponse(ip::tcp::socket& sock, const std::string& response) {
    Logger::log(response);

    boost::system::error_code error;

    uint64_t len = response.size();

    boost::asio::write(sock, boost::asio::buffer(&len, sizeof(len)), error);
    if (error) {
        return error;
    }

    sock.write_some(buffer(response), error);

    return error;
}