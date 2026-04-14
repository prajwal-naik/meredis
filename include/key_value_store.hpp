#pragma once
#include <chrono>
#include <string>
#include <optional>
#include <unordered_map>

class TtlResult {
public:
    enum class Status {
        NO_KEY,
        NO_EXPIRY,
        HAS_EXPIRY
    };

    TtlResult(Status status, std::chrono::duration<double> remaining)
        : status_(status), remaining_(remaining) {}

    Status status() const {
        return status_;
    }

    double remaining_seconds() const {
        return remaining_.count();
    }

private:
    Status status_;
    std::chrono::duration<double> remaining_;
};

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
    TtlResult ttl(const std::string& key);
    bool persist(const std::string& key);
    size_t purge_expired();
};