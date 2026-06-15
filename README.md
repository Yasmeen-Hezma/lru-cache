# LRU Cache with TTL (C++)

A lightweight LRU (Least Recently Used) cache implementation in C++ with optional per-entry time-to-live (TTL) support.

## Features

- O(1) `get` and `put` operations using a hash map + doubly linked list
- Optional TTL — entries expire lazily on access, with manual cleanup support
- Automatic eviction of least recently used entry when capacity is exceeded
- `purgeExpired()` for manual cleanup of stale entries
- Unit tests using Google Test
- Benchmarks using manual timing and Google Benchmark

## Usage

```cpp
#include "LRUCache.h"

LRUCache cache(2); // capacity 2, TTL disabled

cache.put(1, 10);
cache.put(2, 20);

if (auto val = cache.get(1)) {
    std::cout << *val << std::endl;
}
```

With TTL (in milliseconds):

```cpp
LRUCache cache(2, 5000); // capacity 2, entries expire after 5 seconds
```

## API

| Method | Description |
|---|---|
| `LRUCache(int capacity, int ttlMs = 0)` | Creates a cache with the given capacity and optional TTL (0 = disabled) |
| `std::optional<int> get(int key)` | Returns the value if present and not expired, otherwise `std::nullopt` |
| `void put(int key, int value)` | Inserts or updates a value, evicting the least recently used entry if full |
| `void purgeExpired()` | Removes all currently expired entries |

## Project Structure

```
.
├── LRUCache.h        # Class declaration
├── LRUCache.cpp      # Implementation
├── main.cpp          # Basic usage example
├── tests/            # Google Test unit tests
└── benchmark/        # Performance benchmarks
```

## Tests & Benchmarks

This project includes unit tests and performance benchmarks.

- Unit tests: Google Test (`tests/`)
- Benchmarks: manual + Google Benchmark (`benchmark/`)

You can run them directly from CLion using the built-in CMake run configurations after opening the project.

## Notes

- TTL is checked lazily (on `get`) and can also be cleared in bulk with `purgeExpired()`.
- Cache keys and values are currently `int`; adapt the types in `LRUCache.h` if you need other types.
