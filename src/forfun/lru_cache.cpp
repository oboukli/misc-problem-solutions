// Copyright (c) Omar Boukli-Hacene. All rights reserved.
// Distributed under an MIT-style license that can be
// found in the LICENSE file.

// SPDX-License-Identifier: MIT

#include "forfun/lru_cache.hpp"

#include <cassert>
#include <cstddef>
#include <iterator>
#include <memory>

namespace forfun::lrucache {

namespace linear_scan {

lru_cache::lru_cache(std::size_t const capacity) noexcept :
    // NOLINTNEXTLINE(cppcoreguidelines-avoid-c-arrays,modernize-avoid-c-arrays)
    cache_{std::make_unique<cache_item[]>(capacity)}, capacity_{capacity}
{
    assert(capacity > 0UZ);
}

#ifdef __clang__
#pragma clang diagnostic push
#pragma clang diagnostic ignored \
    "-Wunsafe-buffer-usage-in-unique-ptr-array-access"
#endif // __clang__

[[nodiscard]] auto lru_cache::get(std::size_t const key) noexcept -> int
{
    ++ticks_;

    // NOLINTBEGIN(cppcoreguidelines-pro-bounds-avoid-unchecked-container-access)

    for (std::size_t i{}; i < size_; ++i)
    {
        if (cache_[i].key_ == key)
        {
            cache_[i].ticks_ = ticks_;

            return cache_[i].value_;
        }
    }

    // NOLINTEND(cppcoreguidelines-pro-bounds-avoid-unchecked-container-access)

    return -1;
}

// NOLINTNEXTLINE(bugprone-easily-swappable-parameters)
auto lru_cache::put(std::size_t const key, int const value) noexcept -> void
{
    assert(size_ <= capacity_);

    ++ticks_;

    // NOLINTBEGIN(cppcoreguidelines-pro-bounds-avoid-unchecked-container-access)

    std::size_t least_recent_idx{};
    for (std::size_t i{}; i < size_; ++i)
    {
        if (cache_[i].key_ == key)
        {
            cache_[i].value_ = value;
            cache_[i].ticks_ = ticks_;

            return;
        }

        if (cache_[i].ticks_ < cache_[least_recent_idx].ticks_)
        {
            least_recent_idx = i;
        }
    }

    if (size_ < capacity_)
    {
        cache_[size_].key_ = key;
        cache_[size_].value_ = value;
        cache_[size_].ticks_ = ticks_;

        ++size_;

        return;
    }

    cache_[least_recent_idx].key_ = key;
    cache_[least_recent_idx].value_ = value;
    cache_[least_recent_idx].ticks_ = ticks_;

    // NOLINTEND(cppcoreguidelines-pro-bounds-avoid-unchecked-container-access)
}

#ifdef __clang__
#pragma clang diagnostic pop
#endif // __clang__

} // namespace linear_scan

namespace stl {

lru_cache::lru_cache(std::size_t const capacity) : capacity_{capacity}
{
    assert(capacity > 0UZ);

    lookup_.reserve(capacity);
}

[[nodiscard]] auto lru_cache::get(std::size_t const key) noexcept -> int
{
    auto const existing_key_iter{lookup_.find(key)};
    if (existing_key_iter == lookup_.end())
    {
        return -1;
    }

    cache_.splice(cache_.end(), cache_, existing_key_iter->second);

    return existing_key_iter->second->second;
}

auto lru_cache::put(std::size_t const key, int const value) -> void
{
    using std::prev;

    assert(size_ <= capacity_);
    assert(size_ == lookup_.size());
    assert(size_ == cache_.size());

    // Update if key exists.
    if (auto const iter_existing_key{lookup_.find(key)};
        iter_existing_key != lookup_.end())
    {
        iter_existing_key->second->second = value;
        cache_.splice(cache_.end(), cache_, iter_existing_key->second);

        return;
    }

    // Add new if cache is not full.
    if (size_ < capacity_)
    {
        auto const emplaced_key_iter{cache_.emplace(cache_.end(), key, value)};
        [[maybe_unused]] auto const new_key_insert_result{
            lookup_.insert({key, emplaced_key_iter})
        };
        assert(new_key_insert_result.second);
        ++size_;

        return;
    }

    // Replace oldest key if cache is full.
    [[maybe_unused]] auto const num_elements_removed{
        lookup_.erase(cache_.begin()->first)
    };
    assert(num_elements_removed == 1UZ);
    cache_.splice(cache_.end(), cache_, cache_.begin());
    [[maybe_unused]] auto const replacement_key_insert_result{
        lookup_.insert({key, prev(cache_.end())})
    };
    assert(replacement_key_insert_result.second);
    cache_.back().first = key;
    cache_.back().second = value;
}

} // namespace stl

} // namespace forfun::lrucache
