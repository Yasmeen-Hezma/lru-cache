//
// Created by Java User on 5/10/2026.
//

#include <gtest/gtest.h>
#include "../LRUCache.h"
#include <thread>

TEST(LRUCacheTest, BasicPutGet) {
    LRUCache cache(2);
    cache.put(1, 10);
    EXPECT_EQ(cache.get(1), std::optional(10));
}

TEST(LRUCacheTest, EvictionTest) {
    LRUCache cache(2);
    cache.put(1, 10);
    cache.put(2, 20);
    cache.get(1);
    cache.put(3, 30);
    EXPECT_EQ(cache.get(2), std::nullopt);
    EXPECT_EQ(cache.get(3), std::optional(30));
    EXPECT_EQ(cache.get(1), std::optional(10));
}

TEST(LRUCacheTest, UpdatedExisitingKey) {
    LRUCache cache(2);
    cache.put(1, 10);
    cache.put(1, 20);
    cache.get(1);
    EXPECT_EQ(cache.get(1), std::optional(20));
}

TEST(LRUCacheTest, CapacityOne) {
    LRUCache cache(1);
    cache.put(1, 10);
    cache.put(2, 20);
    EXPECT_EQ(cache.get(1), std::nullopt);
    EXPECT_EQ(cache.get(2), std::optional(20));
}

TEST(LRUCacheTest, MissingKey) {
    LRUCache cache(1);
    cache.put(1, 10);
    EXPECT_EQ(cache.get(1), std::optional(10));
    EXPECT_EQ(cache.get(2), std::nullopt);
}

TEST(LRUCacheTest, TTLExpiry) {
    LRUCache cache(2, 50);
    cache.put(1, 10);
    EXPECT_EQ(cache.get(1), std::optional(10)); // alive
    std::this_thread::sleep_for(std::chrono::milliseconds(60));
    EXPECT_EQ(cache.get(1), std::nullopt); // expired
}

TEST(LRUCacheTest, TTLRefreshedPut) {
    LRUCache cache(2, 200);
    cache.put(1, 10);
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    cache.put(1, 20); // reset TTL
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    EXPECT_EQ(cache.get(1), std::optional(20)); // still alive !
}
