#pragma once

#include "key_value_store.hpp"
#include "command_processor.hpp"
#include <cstdint>
#include <mutex>

class Server {

public:
    Server(CommandProcessor& cp): 
        command_processor_(cp) {};  

    void run(uint16_t port);

private:
    CommandProcessor command_processor_;
    std::mutex kv_store_mutex_;
    void handle_connection(int client_socket);
};