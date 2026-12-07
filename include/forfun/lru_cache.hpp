// Copyright (c) Omar Boukli-Hacene. All rights reserved.
// Distributed under an MIT-style license that can be
// found in the LICENSE file.

// SPDX-License-Identifier: MIT

/// Problem sources:
/// - https://simontoth.substack.com/p/daily-bite-of-c-lru-cache
/// - https://leetcode.com/problems/lru-cache/

#ifndef FORFUN_LRU_CACHE_HPP_
#define FORFUN_LRU_CACHE_HPP_

#include <concepts>
#include <cstddef>
#include <cstdint>
#include <list>
#include <memory>
#include <unordered_map>
#include <utility>

namespace forfun::lrucache {

namespace concepts {

template <typename T>
concept lru_cache = requires(T cache, std::size_t key, int val) {
    { T(key) } -> std::same_as<T>;
    { cache.put(key, val) } -> std::same_as<void>;
    { cache.get(key) } -> std::same_as<int>;
};

} // namespace concepts

namespace linear_scan {

struct cache_item final {
    std::uint64_t ticks_{};

    std::size_t key_{};

    int value_{};
};

/// Least recently used (LRU) cache.
class lru_cache final {
public:
    /// @pre @p capacity must be greater than zero.
    explicit lru_cache(std::size_t capacity) noexcept;

    lru_cache(lru_cache const&) noexcept = delete;

    lru_cache(lru_cache&&) noexcept = delete;

    ~lru_cache() noexcept = default;

    auto operator=(lru_cache const&) noexcept -> lru_cache& = delete;

    auto operator=(lru_cache&&) noexcept -> lru_cache& = delete;

    /// Updates access state and gets.
    /// @note Has side effect(s).
    [[nodiscard]] auto get(std::size_t key) noexcept -> int;

    /// Inserts or updates, making the key the most recently used.
    auto put(std::size_t key, int value) noexcept -> void;

private:
    // NOLINTNEXTLINE(cppcoreguidelines-avoid-c-arrays,modernize-avoid-c-arrays)
    std::unique_ptr<cache_item[]> cache_;

    std::size_t capacity_{};

    std::size_t size_{};

    std::uint64_t ticks_{};
};

} // namespace linear_scan

namespace stl {

/// @remark Based on a solution by Simon Toth
/// https://compiler-explorer.com/z/8PWETEYT8.
class lru_cache final {
public:
    /// @pre @p capacity must be greater than zero.
    explicit lru_cache(std::size_t capacity);

    lru_cache(lru_cache const&) = delete;

    lru_cache(lru_cache&&) noexcept = delete;

    ~lru_cache() noexcept = default;

    auto operator=(lru_cache const&) noexcept -> lru_cache& = delete;

    auto operator=(lru_cache&&) noexcept -> lru_cache& = delete;

    /// Updates access state and gets.
    /// @note Has side effect(s).
    [[nodiscard]] auto get(std::size_t key) noexcept -> int;

    /// Inserts or updates, making the key the most recently used.
    auto put(std::size_t key, int value) -> void;

private:
    using cache_item_t = std::pair<std::size_t, int>;

    std::list<cache_item_t> cache_;

    std::unordered_map<std::size_t, std::list<cache_item_t>::iterator> lookup_;

    std::size_t capacity_{};

    std::size_t size_{};
};

} // namespace stl

} // namespace forfun::lrucache

#endif // FORFUN_LRU_CACHE_HPP_
