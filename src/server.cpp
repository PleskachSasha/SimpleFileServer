#include <iostream>
#include <boost/asio.hpp>   

#include "Logger.hpp"
#include "TcpServer.hpp"

using namespace boost::asio;

int main() {
    try {
        TcpServer server(8080);
        server.run();
    }
    catch (const std::exception& ex) {
        Logger::error(std::string("Error sending exception: ") + ex.what());
    }
    return 0;
}

