#include "key_value_store.hpp"
#include <vector>

void KeyValueStore::set(const std::string& key, const std::string& value) {
    store_[key] = value;
}

std::optional<std::string> KeyValueStore::get(const std::string& key) {
    auto exp_it = expiry_.find(key);
    if (exp_it != expiry_.end() && std::chrono::steady_clock::now() > exp_it->second) {
        store_.erase(key);
        expiry_.erase(key);
        return std::nullopt;
    }

    auto it = store_.find(key);
    if (it != store_.end()) {
        return it -> second;
    }
    return std::nullopt;
}

bool KeyValueStore::exists(const std::string& key) {
    auto exp_it = expiry_.find(key);
    if (exp_it != expiry_.end() && std::chrono::steady_clock::now() > exp_it->second) {
        store_.erase(key);
        expiry_.erase(key);
        return false;
    }
    return (store_.find(key) != store_.end());
}

bool KeyValueStore::del(const std::string& key) {
    expiry_.erase(key);
    return store_.erase(key) > 0;
}

size_t KeyValueStore::size() const {
    return store_.size();
}

bool KeyValueStore::expire(const std::string& key, const int seconds) {
    if (!exists(key) || seconds < 0) return false;

    const std::chrono::steady_clock::time_point expiry = std::chrono::steady_clock::now() + std::chrono::seconds(seconds);
    expiry_[key] = expiry;
    return true;
}

TtlResult KeyValueStore::ttl(const std::string& key) {
    if (!exists(key)) {
        return TtlResult(TtlResult::Status::NO_KEY, std::chrono::duration<double>(-1));
    }
    if(expiry_.find(key) == expiry_.end()) {
        return TtlResult(TtlResult::Status::NO_EXPIRY, std::chrono::duration<double>(-1));
    }
    const auto now = std::chrono::steady_clock::now();
    const auto remaining = std::chrono::duration<double>(expiry_[key] - now);

    if (remaining.count() <= 0) {
        store_.erase(key);
        expiry_.erase(key);
        return TtlResult(
            TtlResult::Status::NO_KEY, 
            std::chrono::duration<double>(-1)
    );
    }

    return TtlResult(TtlResult::Status::HAS_EXPIRY, remaining);
}

bool KeyValueStore::persist(const std::string& key) {
    if (!exists(key)) return false;

    expiry_.erase(key);
    return true;
}

size_t KeyValueStore::purge_expired() {
    double purged_count = 0;
    std::vector<std::string> purge;

    for (auto&[key, expiry_time] : expiry_) {
        const auto now = std::chrono::steady_clock::now();
        if (now > expiry_time) {
            purge.push_back(key);
            purged_count++ ;
        }
    }

    for (auto& key : purge) {
        store_.erase(key);
        expiry_.erase(key);
    }
    return purged_count;
}

