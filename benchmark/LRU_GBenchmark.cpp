//
// Created by Java User on 6/2/2026.
//
#include <benchmark/benchmark.h>
#include "../LRUCache.h"

static void BM_Put(benchmark::State &state) {
    for (auto _: state) {
        LRUCache cache(10000);
        for (int i = 0; i < 100000; i++) {
            cache.put(i, i);
        }
    }
}

BENCHMARK(BM_Put);

static void BM_Get(benchmark::State &state) {
    LRUCache cache(10000);
    for (int i = 0; i < 100000; i++) {
        cache.put(i, i);
    }
    for (auto _: state) {
        for (int i = 0; i < 100000; i++) {
            cache.get(i);
        }
    }
}

BENCHMARK(BM_Get);

static void BM_Mixed(benchmark::State &state) {
    for (auto _: state) {
        LRUCache cache(10000);
        for (int i = 0; i < 100000; i++) {
            if (i % 5 == 0) {
                cache.put(i % 10000, i);
            } else {
                cache.get(i % 10000);
            }
        }
    }
}

BENCHMARK(BM_Mixed);

BENCHMARK_MAIN();
