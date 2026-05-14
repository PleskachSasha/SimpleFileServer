#pragma once
#include <string>

#include <boost/asio.hpp>   
#include <boost/algorithm/string.hpp>

using namespace boost::asio;

class ClientSession {
private:
    ip::tcp::socket sock;
    
public:
    ClientSession(ip::tcp::socket _sock) : sock(std::move(_sock)) {}
    void start();
private:    
    void run();
    boost::system::error_code sendResponse(ip::tcp::socket& sock, const std::string& response);
};