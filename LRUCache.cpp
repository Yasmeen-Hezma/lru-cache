//
// Created by Java User on 4/8/2026.
//

#include "LRUCache.h"
// Constructor
LRUCache::LRUCache(int capacity, int ttlMs)
    : capacity(capacity), ttl(ttlMs) {
    //this->capacity = capacity;
    head = new Node(0, 0, {});
    tail = new Node(0, 0, {});
    head->next = tail;
    tail->prev = head;
}

// Destructor
LRUCache::~LRUCache() {
    Node *current = head;
    while (current != nullptr) {
        Node *next = current->next;
        delete current;
        current = next;
    }
    cache.clear();
}

bool LRUCache::isExpired(Node *node) const {
    if (ttl.count() == 0) return false; // TTL disabled
    return Clock::now() >= node->expiresAt;
}

// Add node to the front
void LRUCache::addNode(Node *newNode) {
    newNode->next = head->next;
    newNode->prev = head;

    head->next->prev = newNode;
    head->next = newNode;
}

// Remove node from list
void LRUCache::removeNode(Node *node) {
    Node *prevNode = node->prev;
    Node *nextNode = node->next;
    prevNode->next = nextNode;
    nextNode->prev = prevNode;
}

// Move node to front
void LRUCache::moveToFront(Node *node) {
    removeNode(node);
    addNode(node);
}

// Get value
std::optional<int> LRUCache::get(int key) {
    auto it = cache.find(key);
    if (it == cache.end()) {
        return std::nullopt;
    }
    Node *node = it->second;
    if (isExpired(node)) {
        removeNode(node);
        cache.erase(it);
        delete node;
        return std::nullopt;
    }
    moveToFront(node);
    return node->value;
}

// Put key-value
void LRUCache::put(int key, int value) {
    auto expiry = (ttl.count() > 0) ? Clock::now() + ttl : TimePoint{};
    auto it = cache.find(key);
    if (it != cache.end()) {
        Node *node = it->second;
        node->value = value;
        node->expiresAt = expiry; // refresh TTL on update
        moveToFront(node);
    } else {
        Node *newNode = new Node(key, value, expiry);
        addNode(newNode);
        cache[key] = newNode;
        if (cache.size() > capacity) {
            Node *lru = tail->prev;
            removeNode(lru);
            cache.erase(lru->key);
            delete lru;
        }
    }
}

void LRUCache::purgeExpired() {
    Node *current = tail->prev;
    while (current != head) {
        Node *prev = current->prev;
        if (isExpired(current)) {
            removeNode(current);
            cache.erase(current->key);
            delete current;
        }
        current = prev;
    }
}
