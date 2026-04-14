#include <iostream>
#include "key_value_store.hpp"
#include "command_processor.hpp"
#include "server.hpp"

int main(int argc, char* argv[]) {
    KeyValueStore store;
    CommandProcessor processor(store);
    if (argc > 1 && std::string(argv[1]) == "--repl") {
        std::string input;
        std::cout << "Mini Redis REPL\n";
        while (true) {
            std::cout << ">> ";
            std::getline(std::cin, input);
            if (input == "exit") break;
            std::cout << processor.process(input) << "\n";
        }
    } else {
        // TCP server mode
        Server server(processor);
        server.run(6379);
    }


    return 0;
}
