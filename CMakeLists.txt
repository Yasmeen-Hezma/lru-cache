cmake_minimum_required(VERSION 4.2)
project(LRU_Cache)

set(CMAKE_CXX_STANDARD 20)

# ---------------- CORE LIBRARY ----------------
add_library(LRUCacheLib
        LRUCache.cpp
)

target_include_directories(LRUCacheLib PUBLIC .)

# ---------------- MAIN APP ----------------
add_executable(LRU_Cache
        main.cpp
)

target_link_libraries(LRU_Cache PRIVATE LRUCacheLib)

# ---------------- MANUAL BENCHMARK ----------------
add_executable(LRU_Benchmark
        benchmark/LRU_Benchmark.cpp
)

target_link_libraries(LRU_Benchmark PRIVATE LRUCacheLib)

# ---------------- GOOGLE BENCHMARK ----------------
include(FetchContent)

FetchContent_Declare(
        benchmark
        GIT_REPOSITORY https://github.com/google/benchmark.git
        GIT_TAG v1.8.3
)

set(BENCHMARK_ENABLE_TESTING OFF)
FetchContent_MakeAvailable(benchmark)

add_executable(LRU_GBenchmark
        benchmark/LRU_GBenchmark.cpp
)

target_link_libraries(LRU_GBenchmark
        PRIVATE LRUCacheLib
        benchmark::benchmark
)

# ---------------- GTEST ----------------
include(FetchContent)

FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/heads/main.zip
)

FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(LRUCacheTests
        tests/LRUCacheTest.cpp
)

target_link_libraries(LRUCacheTests
        PRIVATE LRUCacheLib
        GTest::gtest_main
)