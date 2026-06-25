#include <iostream>

#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/_endian.h>

#include "socket.hpp"
#include "utils.hpp"

namespace {
    const int kPort = 1234;
    const int kBufferSize = 64;

    Socket createServerSocket() {
        // Initialize a listening socket
        Socket serverSocket{socket(AF_INET, SOCK_STREAM, 0)};
        if (!serverSocket.valid()) throwSystemError("Create Server Socket()");
        
        // Configure the Socket
        int enabled = 1;
        if  (setsockopt(serverSocket.get(),
                SOL_SOCKET,
                SO_REUSEADDR,
                &enabled,
                sizeof(enabled)) < 0
            ) {
                throwSystemError("setsockopt");
            }
        
        // Configure Socket address
        sockaddr_in serverAddress{};
        serverAddress.sin_family = AF_INET;
        serverAddress.sin_port = htons(kPort);
        serverAddress.sin_addr.s_addr = htonl(INADDR_ANY);

        if (bind(
            serverSocket.get(),
            reinterpret_cast<const sockaddr*>(&serverAddress),
            sizeof(serverAddress)
            ) < 0) 
            {
                throwSystemError("bind()");
            }

        if (::listen(serverSocket.get(), SOMAXCONN) < 0) throwSystemError("listen()");
    
        return serverSocket;
    }

    Socket acceptClient(int serverFd) {
        /* 
        - Acept client connection request (pull request out of listening Fd).
        - Assign a Socket to that client connection.
        - Log new connection accepted.
        */
        sockaddr_in clientAddress = {};
        socklen_t clientAddressLength = sizeof(clientAddress); 
        // Accept & Assign
        const int clientFd = accept( 
            serverFd,
            reinterpret_cast<sockaddr*>(&clientAddress),
            &clientAddressLength
        );
        if(clientFd < 0) throwSystemError("accept()");
        char ipAddress[INET_ADDRSTRLEN]{}; // Create a string buffer for IP address. 
        if (::inet_ntop( // Convert from binary to human readable string.
                AF_INET,
                &clientAddress.sin_addr,
                ipAddress,
                sizeof(ipAddress)
            ) != nullptr) {
            std::cout << "New client from "
                    << ipAddress
                    << ':'
                    << ntohs(clientAddress.sin_port)
                    << '\n';
        }
        return Socket{clientFd};
    }

    void handleClient(int clientFd) {
        /* 
        - Read client Message.
        - Perform business logic ...
        - Generate a response.
        - Write response.
        */
        std::array<char, kBufferSize> readBuffer{};
        const ssize_t byteRead = read(
            clientFd,
            readBuffer.data(),
            readBuffer.size() - 1
        );

        if(byteRead < 0) {
            throwSystemError("Read()");
            return;
        }
        readBuffer[static_cast<std::size_t>(byteRead)] = '\0';
        std::cout << "Client:" << readBuffer.data() << std::endl;
        const std::string response = std::string("ACK - ") + readBuffer.data();
        const size_t byteWritten = write(
            clientFd,
            response.data(),
            response.size()
        );
        if(byteWritten < 0) {
            throwSystemError("Write()");
        }
    }
}

int main(int argc, const char** argv) {
    Socket serverSocket = createServerSocket(); 
    std::cout << "Server Listening on port: " << kPort << std::endl;
    while (true)
    {
        Socket clientSocket = acceptClient(serverSocket.get());
        handleClient(clientSocket.get());
    }
    
    return 0;
}