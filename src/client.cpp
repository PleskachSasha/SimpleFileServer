#include <boost/asio.hpp>
#include <iostream>

using namespace boost::asio;

void log(const std::string& message);
void log(const std::vector<char>& data);

int main() {
    io_context io_context;
    ip::tcp::socket sock(io_context);
    boost::system::error_code error;

    try {
        ip::tcp::endpoint ep(ip::make_address("127.0.0.1"), 8080);
        
        sock.connect(ep, error);
        if (error) {
            log("Error connecting: " + error.message());
            return 1; 
        }

        log("Connected");

        std::string input;
        std::vector<char> reply;
        uint64_t len;

        sock.write_some(buffer(std::string("inform")), error);
        std::array<char, 1024> info_reply;
        boost::asio::read(sock, boost::asio::buffer(&len, sizeof(len)), error); 
        if (error) {
            log("Error reading length: " + error.message());
            throw boost::system::system_error(error);
        }

        reply.resize(len);

        boost::asio::read(sock, boost::asio::buffer(reply.data(), len), error);
        if (error) {
            log("Error reading body: " + error.message());
            return 2;
        }
        std::string msg(reply.begin(), reply.end());
        log("\n" + msg);

        while (true) { 
            std::cout << "Enter message: ";
            std::getline(std::cin, input); 

            sock.write_some(buffer(input), error);

            if (input == "exit") {
                break;
            }

            if (error) {
                log("Sending error: " + error.message() + "\n");
                break;
            }

            boost::asio::read(sock, boost::asio::buffer(&len, sizeof(len)), error); 
            if (error) {
                log("Error reading length: " + error.message());
                break;
            }


            reply.resize(len); 
            if (reply.capacity() > len * 4) {
                reply.shrink_to_fit();
            }
            

            boost::asio::read(sock, boost::asio::buffer(reply.data(), len), error);
            if (error) {
                throw boost::system::system_error(error);
            }

            log(reply);
        }
    }
    catch(const boost::system::system_error e) {
        log(std::string("Error: ") + e.what());
    } 
    catch(const boost::system::error_code e) {
        log("Error: " + e.message());
    } 

    sock.shutdown(boost::asio::ip::tcp::socket::shutdown_both, error);
    if (error) {
        log("Shutdown failed: " + error.message());
    }

    sock.close(error);
    if (error) {
        log("Close failed: " + error.message());
    }
}

void log(const std::string& message) {
    std::cout << message << std::endl;
}
void log(const std::vector<char>& data) {
    log(std::string(data.begin(), data.end()));
}

