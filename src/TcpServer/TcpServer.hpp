#pragma once
#include <iostream>
#include <boost/asio.hpp>   

using namespace boost::asio;

class TcpServer {
private:
    io_context io;
    ip::tcp::acceptor acc;
    ip::tcp::endpoint ep;

public:
    TcpServer(uint16_t port_);

    void run();
};
