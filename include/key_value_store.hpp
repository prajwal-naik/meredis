#pragma once
#include <chrono>
#include <string>
#include <optional>
#include <unordered_map>

class KeyValueStore {
private:
    std::unordered_map<std::string, std::string> store_;
    std::unordered_map<std::string, std::chrono::steady_clock::time_point> expiry_;

public:
    void set(const std::string& key, const std::string& value);
    std::optional<std::string> get(const std::string& key);
    bool exists(const std::string& key);
    bool del(const std::string& key);
    size_t size() const;
    bool expire(const std::string& key, const int seconds);
    std::chrono::duration<double> ttl(const std::string& key);
    bool persist(const std::string& key);
    size_t purge_expired();
};