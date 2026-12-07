// Copyright (c) Omar Boukli-Hacene. All rights reserved.
// Distributed under an MIT-style license that can be
// found in the LICENSE file.

// SPDX-License-Identifier: MIT

#include <cstddef>
#include <limits>

#include <catch2/catch_template_test_macros.hpp>
#include <catch2/catch_test_macros.hpp>

#include <forfun/lru_cache.hpp>

TEMPLATE_TEST_CASE(
    "LRU cache",
    "[lru_cache]",
    forfun::lrucache::linear_scan::lru_cache,
    forfun::lrucache::stl::lru_cache
)
{
    using CacheType = TestType;

    int volatile val{};

    SECTION("Test case 1")
    {
        CacheType cache{2};

        // Cache is {{1, 1}}.
        cache.put(1UZ, 1);

        // Cache is {{1, 1}, {2, 2}}.
        cache.put(2UZ, 2);

        val = cache.get(1UZ);
        REQUIRE(val == 1);

        // LRU key was 2. Evicts key 2. Cache is {{1, 1}, {3, 3}}.
        cache.put(3UZ, 3);

        // Returns -1 (key not found).
        val = cache.get(2UZ);
        REQUIRE(val == -1);

        // LRU key was 1; evicts key 1, cache is {{4, 4}, {3, 3}}.
        cache.put(4UZ, 4);

        // Returns -1 (key not found).
        val = cache.get(1UZ);
        REQUIRE(val == -1);

        val = cache.get(3UZ);
        REQUIRE(val == 3);

        val = cache.get(4UZ);
        REQUIRE(val == 4);
    }

    SECTION("Test case 2")
    {
        CacheType cache(2);

        cache.put(1UZ, 1);

        val = cache.get(1UZ);
        REQUIRE(val == 1);

        cache.put(2UZ, 2);

        val = cache.get(2UZ);
        REQUIRE(val == 2);

        // Evicts key 1.
        cache.put(3UZ, 3);

        val = cache.get(1UZ);
        REQUIRE(val == -1);

        cache.put(2UZ, 4);

        val = cache.get(2UZ);
        REQUIRE(val == 4);

        // Evicts key 3.
        cache.put(4UZ, 4);

        val = cache.get(3UZ);
        REQUIRE(val == -1);

        val = cache.get(5UZ);
        REQUIRE(val == -1);
    }

    SECTION("Test case 3")
    {
        CacheType cache(1);

        cache.put(1UZ, 1);

        val = cache.get(1UZ);
        REQUIRE(val == 1);

        // Evicts key 1.
        cache.put(2UZ, 2);

        val = cache.get(1UZ);
        REQUIRE(val == -1);

        val = cache.get(2UZ);
        REQUIRE(val == 2);

        cache.put(2UZ, 3);

        val = cache.get(2UZ);
        REQUIRE(val == 3);
    }

    SECTION("Test case 4")
    {
        CacheType cache(3);

        cache.put(1UZ, 1);
        cache.put(2UZ, 2);
        cache.put(3UZ, 3);

        val = cache.get(1UZ);
        REQUIRE(val == 1);

        val = cache.get(2UZ);
        REQUIRE(val == 2);

        val = cache.get(3UZ);
        REQUIRE(val == 3);

        // Evicts key 1.
        cache.put(4UZ, 4);

        val = cache.get(1UZ);
        REQUIRE(val == -1);

        val = cache.get(4UZ);
        REQUIRE(val == 4);

        val = cache.get(2UZ);
        REQUIRE(val == 2);

        // Evicts key 3, as key 2 was accessed recently.
        cache.put(5UZ, 5);

        val = cache.get(3UZ);
        REQUIRE(val == -1);
    }

    SECTION("Empty cache")
    {
        CacheType cache(2);

        val = cache.get(0UZ);
        REQUIRE(val == -1);

        val = cache.get(1UZ);
        REQUIRE(val == -1);
    }

    SECTION("Boundary keys and values")
    {
        static constexpr auto const max_key{
            std::numeric_limits<std::size_t>::max()
        };
        static constexpr auto const min_value{std::numeric_limits<int>::min()};
        static constexpr auto const max_value{std::numeric_limits<int>::max()};

        CacheType cache(2);

        cache.put(0UZ, min_value);
        cache.put(max_key, max_value);

        val = cache.get(0UZ);
        REQUIRE(val == min_value);

        val = cache.get(max_key);
        REQUIRE(val == max_value);
    }

    SECTION("Updating an existing key in a full cache does not evict")
    {
        CacheType cache(2);

        cache.put(1UZ, 1);
        cache.put(2UZ, 2);
        cache.put(1UZ, 10);
        cache.put(2UZ, 20);

        val = cache.get(1UZ);
        REQUIRE(val == 10);

        val = cache.get(2UZ);
        REQUIRE(val == 20);
    }

    SECTION("Looking up a missing key does not affect eviction order")
    {
        CacheType cache(2);

        cache.put(1UZ, 1);
        cache.put(2UZ, 2);

        val = cache.get(2UZ);
        REQUIRE(val == 2);

        val = cache.get(1UZ);
        REQUIRE(val == 1);

        val = cache.get(3UZ);
        REQUIRE(val == -1);

        // Evicts key 2.
        cache.put(4UZ, 4);

        val = cache.get(2UZ);
        REQUIRE(val == -1);

        val = cache.get(1UZ);
        REQUIRE(val == 1);

        val = cache.get(4UZ);
        REQUIRE(val == 4);
    }

    SECTION("Evicted key can be reinserted")
    {
        CacheType cache(1);

        cache.put(1UZ, 1);

        // Evicts key 1.
        cache.put(2UZ, 2);

        // Evicts key 2.
        cache.put(1UZ, 10);

        val = cache.get(2UZ);
        REQUIRE(val == -1);

        val = cache.get(1UZ);
        REQUIRE(val == 10);
    }

    SECTION("Consecutive evictions without intervening lookups")
    {
        CacheType cache(2);

        cache.put(1UZ, 1);
        cache.put(2UZ, 2);

        // Evicts key 1.
        cache.put(3UZ, 3);

        // Evicts key 2.
        cache.put(4UZ, 4);

        val = cache.get(1UZ);
        REQUIRE(val == -1);

        val = cache.get(2UZ);
        REQUIRE(val == -1);

        val = cache.get(3UZ);
        REQUIRE(val == 3);

        val = cache.get(4UZ);
        REQUIRE(val == 4);
    }

    SECTION("Looking up the newest key does not make it the eviction target")
    {
        CacheType cache(2);

        cache.put(1UZ, 1);
        cache.put(2UZ, 2);

        val = cache.get(2UZ);
        REQUIRE(val == 2);

        // Evicts key 1, which was never accessed after insertion.
        cache.put(3UZ, 3);

        val = cache.get(1UZ);
        REQUIRE(val == -1);

        val = cache.get(2UZ);
        REQUIRE(val == 2);

        val = cache.get(3UZ);
        REQUIRE(val == 3);
    }

    SECTION("Updating an existing key makes it the most recently used")
    {
        CacheType cache(2);

        cache.put(1UZ, 1);
        cache.put(2UZ, 2);
        cache.put(1UZ, 10);

        // Evicts key 2, as key 1 was updated recently.
        cache.put(3UZ, 3);

        val = cache.get(2UZ);
        REQUIRE(val == -1);

        val = cache.get(1UZ);
        REQUIRE(val == 10);

        val = cache.get(3UZ);
        REQUIRE(val == 3);
    }
}
