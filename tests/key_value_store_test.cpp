#include <gtest/gtest.h>
#include "key_value_store.hpp"

class KeyValueStoreTest : public ::testing::Test {
    protected:
        KeyValueStore store;
};

TEST_F(KeyValueStoreTest, SetAndGet) {
    KeyValueStore store;
    store.set("foo", "bar");
    EXPECT_EQ(store.get("foo"), "bar");
}

TEST_F(KeyValueStoreTest, SetAndGetForAbsentKey) {
    KeyValueStore store;
    EXPECT_EQ(store.get("foo"), std::nullopt);
}

TEST_F(KeyValueStoreTest, DeleteKey) {
    KeyValueStore store;
    EXPECT_FALSE(store.del("foo"));
    store.set("foo", "bar");
    EXPECT_TRUE(store.del("foo"));
    EXPECT_FALSE(store.exists("foo"));
}

TEST_F(KeyValueStoreTest, KeyExists) {
    KeyValueStore store;
    EXPECT_FALSE(store.exists("foo"));
    store.set("foo", "bar");
    EXPECT_TRUE(store.exists("foo"));
}

TEST_F(KeyValueStoreTest, SizeAfterSetAndDelete) {
    KeyValueStore store;
    EXPECT_EQ(store.size(), 0);
    store.set("foo", "bar");
    EXPECT_EQ(store.size(), 1);
    store.del("foo");
    EXPECT_EQ(store.size(), 0);
}