#include <gtest/gtest.h>
#include "key_value_store.hpp"
#include <thread>

class KeyValueStoreExpiryTest : public ::testing::Test {
protected:
    KeyValueStore store;
};

TEST_F(KeyValueStoreExpiryTest, TestSetExpiryOnNonExisitingKey) {
    EXPECT_FALSE(store.expire("foo", 60));
}

TEST_F(KeyValueStoreExpiryTest, TestSetExpiryOnExisitingKey) {
    store.set("foo", "bar");
    EXPECT_TRUE(store.expire("foo", 60));
}

TEST_F(KeyValueStoreExpiryTest, TestTtl) {
    store.set("foo", "bar");
    store.expire("foo", 60);
    auto ttl_result = store.ttl("foo");
    EXPECT_EQ(ttl_result.status(), TtlResult::Status::HAS_EXPIRY);
    double remaining = ttl_result.remaining_seconds();
    EXPECT_GT(remaining, 59.0);
    EXPECT_LE(remaining, 60.0);
}

TEST_F(KeyValueStoreExpiryTest, TestTtlWithNoExpiry) {
    store.set("foo", "bar");
    auto ttl_result = store.ttl("foo");
    EXPECT_EQ(ttl_result.status(), TtlResult::Status::NO_EXPIRY);
    EXPECT_LE(ttl_result.remaining_seconds(), -1.0);
}

TEST_F(KeyValueStoreExpiryTest, TestTtlForNonExistantKey) {
    auto ttl_result = store.ttl("foo");
    EXPECT_EQ(ttl_result.status(), TtlResult::Status::NO_KEY);
    EXPECT_LE(ttl_result.remaining_seconds(), -1.0);
}

TEST_F(KeyValueStoreExpiryTest, TestKeyExpiry) {
    store.set("foo", "bar");
    store.expire("foo", 1);
    std::this_thread::sleep_for(std::chrono::seconds(2));
    EXPECT_FALSE(store.exists("foo"));
}

TEST_F(KeyValueStoreExpiryTest, TestPurgeExpired) {
    store.set("foo", "bar");
    store.set("baz", "qux");
    store.expire("foo", 1);
    std::this_thread::sleep_for(std::chrono::seconds(2));
    size_t purged = store.purge_expired();
    EXPECT_EQ(purged, 1);
    EXPECT_FALSE(store.exists("foo"));
    EXPECT_TRUE(store.exists("baz"));
}

TEST_F(KeyValueStoreExpiryTest, TestPersist) {
    store.set("foo", "bar");
    store.expire("foo", 60);
    EXPECT_TRUE(store.persist("foo"));
    auto ttl_result = store.ttl("foo");
    EXPECT_EQ(ttl_result.status(), TtlResult::Status::NO_EXPIRY);
    EXPECT_LE(ttl_result.remaining_seconds(), -1.0);
}

TEST_F(KeyValueStoreExpiryTest, TestExistOnExpiredKey) {
    store.set("foo", "bar");
    store.expire("foo", 1);
    std::this_thread::sleep_for(std::chrono::seconds(2));
    EXPECT_FALSE(store.exists("foo"));
}
