#include "CommandHandler.hpp"
#include <iostream>

Command CommandHandler::getCommand(const std::string& cmd) {
    if (cmd == "inform") return Command::inform;
    if (cmd == "copy") return Command::copy;
    if (cmd == "read") return Command::read;    
    if (cmd == "exit") return Command::exit;    
    return Command::unknown;
}

std::string CommandHandler::getInformMessage() {
    return  "1. \"inform\" - get info\n"
            "2. \"copy *path from* *path to*\" - copy file from to\n"
            "3. \"read *path*\" - read from file\n"
            "4. \"exit\" - close program\n";
}
