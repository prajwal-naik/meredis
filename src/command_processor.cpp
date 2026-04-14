#include "command_processor.hpp"
#include <sstream>
#include <iostream>
#include <algorithm>
#include <vector>
#include <stdexcept>

CommandProcessor::CommandProcessor(KeyValueStore& store) : store_(store) {}

std::string CommandProcessor::process(const std::string& input) {
    std::stringstream ss(input);
    std::vector<std::string> tokens;
    std::string token;
    while (ss >> token) {
        tokens.push_back(token);
    }

    if (tokens.empty()) return "ERROR: Empty command";

    std::string command = tokens[0];
    std::transform(
        command.begin(), 
        command.end(), 
        command.begin(),
        [](unsigned char c){ 
            return std::toupper(c); 
        }
    );

    std::cout << "Command received: " << command << std::endl;

    if (command == "SET") {
        if (tokens.size() != 3) return "ERROR: Usage: SET <key> <value>";

        const std::string& key = tokens[1];
        std::string value;
        for(size_t i = 2; i < tokens.size(); i++) {
            if (i > 2) {
                value += ' '; 
            }
            value += tokens.at(i);
        }
        store_.set(key, value);
        return "OK";
    }

    if(command == "GET") {
        if (tokens.size() != 2) return "ERROR: USAGE: GET <key>";
        const std::string& key = tokens[1];
        auto result = store_.get(key);
        if (result) return *result;
        return "(nil)";
    }

    if(command == "EXISTS") {
        if (tokens.size() != 2) return "ERROR: USAGE: EXISTS <key>";
        const std::string& key = tokens[1];
        if (store_.exists(key)) {
            return "true";
        } else {
            return "false";
        }
    }

    if (command == "SIZE") {
        return std::to_string(store_.size());
    }

    if (command == "DEL") {
        if (tokens.size() != 2) return "ERROR: Usage: DEL <key>";
        return store_.del(tokens[1]) ? "1" : "0";
    }

    if(command == "EXPIRE") {
        if (tokens.size() != 3) return "ERROR: Usage: EXPIRE <key> <seconds>";

        try {
            const int seconds = std::stoi(tokens.at(2));
            return store_.expire(tokens[1], seconds) ? "1" : "0";
        } catch (const std::invalid_argument&) {
            return "ERROR: The time must be a number\nUSAGE: EXPIRE <key> <seconds>";
        } catch (const std::out_of_range&) {
            return "ERROR: The time is out of range\nUSAGE: EXPIRE <key> <seconds>";
        }
    }

    if (command == "TTL") {
        if (tokens.size() != 2) return "ERROR: Incorrect number of parameters.\nUsage: TTL <key>";
        const std::string& key = tokens.at(1);
        const TtlResult ttl = store_.ttl(key);

        if (ttl.status() == TtlResult::Status::NO_KEY) {
            return "(nil)";
        }
        if (ttl.status() == TtlResult::Status::NO_EXPIRY) {
            return "-1";
        }
        return std::to_string(ttl.remaining_seconds());
    }

    if (command == "PERSIST") {
        if (tokens.size() != 2) return "ERROR: Usage: PERSIST <key>";
        const std::string& key = tokens.at(1);

        const bool res = store_.persist(key);

        if (res) {
            return "1";
        } else {
            return "ERROR: Could not persist.";
        }
    }

    return "ERROR: Unknown command.";
}