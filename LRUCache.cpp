//
// Created by Java User on 4/8/2026.
//

#include "LRUCache.h"
// Constructor
LRUCache::LRUCache(int capacity) {
    this->capacity = capacity;
    head = new Node(0, 0);
    tail = new Node(0, 0);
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
int LRUCache::get(int key) {
    auto it = cache.find(key);
    if (it == cache.end()) {
        return -1;
    }
    Node *node = it->second;
    moveToFront(node);
    return node->value;
}

// Put key-value
void LRUCache::put(int key, int value) {
    auto it = cache.find(key);
    if (it != cache.end()) {
        Node *node = it->second;
        node->value = value;
        moveToFront(node);
    } else {
        Node *newNode = new Node(key, value);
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
