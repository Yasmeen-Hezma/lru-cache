//
// Created by Java User on 5/22/2026.
//
#include <iostream>
#include <chrono>
#include <string>
#include "../LRUCache.h"

void benchmarkPut() {
    LRUCache cache(10000);
    for (int i = 0; i < 100000; i++) {
        cache.put(i, i * 10);
    }
}

void benchmarkGet() {
    LRUCache cache(10000);
    for (int i = 0; i < 100000; i++) {
        cache.put(i, i * 10);
    }
    for (int i = 0; i < 100000; i++) {
        cache.get(i);
    }
}

void benchmarkMixed() {
    LRUCache cache(10000);
    for (int i = 0; i < 100000; i++) {
        cache.put(i, i * 10);
    }
    for (int i = 0; i < 100000; i++) {
        if (i % 5 == 0) {
            // 20% - write
            cache.put(i % 10000, i * 10);
        } else {
            // 80% - read
            cache.get(i % 10000);
        }
    }
}

template<typename Func>
void runBenchmark(const std::string &name, Func benchmark) {
    constexpr int runs = 5;
    long long total = 0;
    for (int i = 0; i < runs; i++) {
        auto start = std::chrono::high_resolution_clock::now();
        benchmark();
        auto end = std::chrono::high_resolution_clock::now();
        total += std::chrono::duration_cast<std::chrono::milliseconds>(
            end - start
        ).count();
    }
    std::cout << name << " average: " << total / runs << " ms\n";
}

int main() {
    runBenchmark("PUT", benchmarkPut);
    runBenchmark("GET", benchmarkGet);
    runBenchmark("MIXED", benchmarkMixed);
    return 0;
}
