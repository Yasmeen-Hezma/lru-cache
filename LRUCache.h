//
// Created by Java User on 4/8/2026.
//

#ifndef LRU_CACHE_LRUCACHE_H
#define LRU_CACHE_LRUCACHE_H
#include <unordered_map>

class LRUCache {
    struct Node {
        int key, value;
        Node *prev, *next;

        Node(int k, int v) : key(k), value(v), prev(nullptr), next(nullptr) {
        }
    };

    int capacity;
    std::unordered_map<int, Node *> cache;
    Node *head;
    Node *tail;

    void addNode(Node *node);

    void removeNode(Node *node);

    void moveToFront(Node *node);

public:
    explicit LRUCache(int capacity);

    ~LRUCache();

    int get(int key);

    void put(int key, int value);
};


#endif //LRU_CACHE_LRUCACHE_H
