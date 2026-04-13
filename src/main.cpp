#include <iostream>
#include "key_value_store.hpp"
#include "command_processor.hpp"

int main() {
    KeyValueStore store;
    CommandProcessor processor(store);

    std::string input;

    std::cout << "Mini Redis (Phase 1)\n";
    std::cout << "Type EXIT to quit\n";

    while (true) {
        std::cout << ">> ";
        std::getline(std::cin, input);

        if (input == "EXIT" || input == "exit") break;

        std::string response = processor.process(input);
        std::cout << response << std::endl;
    }

    return 0;
}
