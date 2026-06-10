//
// Created by Java User on 4/8/2026.
//

#ifndef LRU_CACHE_LRUCACHE_H
#define LRU_CACHE_LRUCACHE_H
#include <unordered_map>
#include <chrono>
#include <optional>

class LRUCache {
    using Clock = std::chrono::steady_clock;
    using TimePoint = std::chrono::time_point<Clock>;

    struct Node {
        int key, value;
        Node *prev, *next;
        TimePoint expiresAt;

        Node(int k, int v, TimePoint exp) : key(k), value(v), prev(nullptr), next(nullptr), expiresAt(exp) {
        }
    };

    int capacity;
    std::chrono::milliseconds ttl;
    std::unordered_map<int, Node *> cache;
    Node *head;
    Node *tail;

    void addNode(Node *node);

    void removeNode(Node *node);

    void moveToFront(Node *node);

    bool isExpired(Node *node) const;

public:
    explicit LRUCache(int capacity, int ttlMs = 0);

    ~LRUCache();

    std::optional<int> get(int key);

    void put(int key, int value);

    void purgeExpired();
};


#endif //LRU_CACHE_LRUCACHE_H
