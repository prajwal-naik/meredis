#pragma once

#include "key_value_store.hpp"
#include <string>

class CommandProcessor {
public:
    explicit CommandProcessor(KeyValueStore& store);
    std::string process(const std::string& command);

private:
    KeyValueStore& store_;
};