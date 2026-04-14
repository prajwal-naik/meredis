#include <iostream>
#include <cstring>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>
#include <thread>
#include "server.hpp"
#include "fd.hpp"

void Server::handle_connection(int file_desc) {
    char buffer[1024];

    Fd client_fd(file_desc);
    while(true) {
        ssize_t bytes_read = read(client_fd.fd, buffer, sizeof(buffer) - 1);
        if (bytes_read <= 0) {
            break;
        }
        buffer[bytes_read] = '\0';
        std::string command(buffer);
        std::string response;
        {
            std::lock_guard<std::mutex> lock(kv_store_mutex_);
            response = command_processor_.process(command);
        }
        response += "\n";
        write(client_fd.fd, response.c_str(), response.size());
    }
}

void Server::run(uint16_t port) {

    int server_socket = socket(AF_INET, SOCK_STREAM, 0);

    if (server_socket == -1) {
        std::cout << "Failed to create socket\n" << std::endl;
        return;
    }

    int opt = 1;
    setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    sockaddr_in server_address{};
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(port);
    server_address.sin_addr.s_addr = INADDR_ANY;

    if (bind(server_socket, (struct sockaddr*)&server_address, sizeof(server_address)) < 0) {
        std::cerr << "Failed to bind socket\n" << std::endl;
        close(server_socket);
        return;
    };

    std::cout << "Server is running on port " << port << std::endl;
    listen(server_socket, 5);


    while (true) {
        int client_socket = accept(server_socket, nullptr, nullptr);
        if (client_socket == -1) {
            std::cout << "Failed to accept connection\n" << std::endl;
            continue;
        }

        std::thread t(&Server::handle_connection, this, client_socket);
        t.detach();
    }
}
