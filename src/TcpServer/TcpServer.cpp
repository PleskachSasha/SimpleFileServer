#include "TcpServer.hpp"
#include "Logger.hpp"
#include "ClientSession.hpp"

TcpServer::TcpServer(uint16_t port) 
    : io(), ep(ip::tcp::v4(), port), acc(io) 
{
    boost::system::error_code ec;

    acc.open(ep.protocol(), ec);
    if (ec) throw std::runtime_error("Error opening acceptor: " + ec.message());

    acc.set_option(ip::tcp::acceptor::reuse_address(true), ec);
    if (ec) throw std::runtime_error("Error setting reuse_address: " + ec.message());

    acc.bind(ep, ec);
    if (ec) throw std::runtime_error("Error binding to port: " + ec.message());

    acc.listen(socket_base::max_listen_connections, ec);
    if (ec) throw std::runtime_error("Error listening to port: " + ec.message());

    Logger::log("Server initialized on port " + std::to_string(ep.port()));
}

void TcpServer::run() { //Перевірити обговорити повертання типу інт
    Logger::log("Server is running!");

    while (true) {
        ip::tcp::socket socket(io);
        try {
            ip::tcp::socket socket(io);
            acc.accept(socket);
            std::thread([sock = std::move(socket)]() mutable {
                ClientSession(std::move(sock)).start();
            }).detach();
        } catch (const std::exception& ex) {
            Logger::error("Accept failed: " + std::string(ex.what()));
        }
    }
}