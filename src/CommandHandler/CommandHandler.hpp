#pragma once
#include "Command.hpp"
#include "Logger.hpp"

#include <string>

class CommandHandler {
public:
    static Command getCommand(const std::string& cmd);

    static std::string getInformMessage();
};