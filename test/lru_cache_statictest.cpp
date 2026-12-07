// Copyright (c) Omar Boukli-Hacene. All rights reserved.
// Distributed under an MIT-style license that can be
// found in the LICENSE file.

// SPDX-License-Identifier: MIT

#include <concepts>
#include <cstddef>
#include <type_traits>

#include <catch2/catch_template_test_macros.hpp>
#include <catch2/catch_test_macros.hpp>

#include <forfun/lru_cache.hpp>

namespace {

struct dummy_empty {};

struct dummy_with_capacity : dummy_empty {
    explicit dummy_with_capacity(std::size_t /*unused*/) noexcept
    {
    }
};

struct dummy_with_put : dummy_with_capacity {
    explicit dummy_with_put(std::size_t const capacity) noexcept :
        dummy_with_capacity{capacity}
    {
    }

    [[maybe_unused]] auto put(std::size_t /*unused*/, int /*unused*/) noexcept
        -> void
    {
    }
};

class dummy_with_put_and_get : public dummy_with_put {
public:
    explicit dummy_with_put_and_get(std::size_t const capacity) noexcept :
        dummy_with_put{capacity}
    {
    }

    [[maybe_unused]] [[nodiscard]] auto
    get(std::size_t /*unused*/) const noexcept -> int
    {
        return value_;
    }

private:
    int value_{};
};

struct dummy_derived_cache final : dummy_with_put_and_get {
    [[maybe_unused]] explicit dummy_derived_cache(
        std::size_t const capacity
    ) noexcept :
        dummy_with_put_and_get{capacity}
    {
    }
};

} // namespace

TEST_CASE("LRU cache concepts", "[lru_cache]")
{
    SECTION("Positive")
    {
        STATIC_REQUIRE(
            forfun::lrucache::concepts::lru_cache<dummy_with_put_and_get>
        );

        STATIC_REQUIRE(
            forfun::lrucache::concepts::lru_cache<dummy_derived_cache>
        );
    }

    SECTION("Negative")
    {
        STATIC_REQUIRE_FALSE(forfun::lrucache::concepts::lru_cache<int>);

        STATIC_REQUIRE_FALSE(
            forfun::lrucache::concepts::lru_cache<dummy_empty>
        );

        STATIC_REQUIRE_FALSE(
            forfun::lrucache::concepts::lru_cache<dummy_with_capacity>
        );

        STATIC_REQUIRE_FALSE(
            forfun::lrucache::concepts::lru_cache<dummy_with_put>
        );
    }
}

TEMPLATE_TEST_CASE(
    "LRU cache",
    "[lru_cache]",
    forfun::lrucache::linear_scan::lru_cache,
    forfun::lrucache::stl::lru_cache
)
{
    using CacheType = TestType;

    STATIC_REQUIRE(forfun::lrucache::concepts::lru_cache<CacheType>);

    STATIC_REQUIRE(std::constructible_from<CacheType, std::size_t>);
    STATIC_REQUIRE_FALSE(std::convertible_to<std::size_t, CacheType>);
    STATIC_REQUIRE_FALSE(std::default_initializable<CacheType>);

    STATIC_REQUIRE_FALSE(std::is_copy_constructible_v<CacheType>);
    STATIC_REQUIRE_FALSE(std::is_copy_assignable_v<CacheType>);
    STATIC_REQUIRE_FALSE(std::is_move_constructible_v<CacheType>);
    STATIC_REQUIRE_FALSE(std::is_move_assignable_v<CacheType>);
}
