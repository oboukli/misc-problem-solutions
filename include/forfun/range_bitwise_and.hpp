// Copyright (c) Omar Boukli-Hacene. All rights reserved.
// Distributed under an MIT-style license that can be
// found in the LICENSE file.

// SPDX-License-Identifier: MIT

// Problem sources:
// https://leetcode.com/problems/bitwise-and-of-numbers-range/

#ifndef FORFUN_RANGE_BITWISE_AND_HPP_
#define FORFUN_RANGE_BITWISE_AND_HPP_

#include <bit>
#include <concepts>
#include <cstdint>

namespace forfun::range_bitwise_and {

namespace variant_1 {

template <typename UnsignedIntegral = unsigned int>
    requires std::unsigned_integral<UnsignedIntegral>
[[nodiscard]] constexpr auto
range_bitwise_and(UnsignedIntegral lower, UnsignedIntegral higher) noexcept
    -> UnsignedIntegral
{
    std::uint_fast8_t shifts{};

    while (lower != higher)
    {
        higher >>= 1U;
        lower >>= 1U;
        ++shifts;
    }

    return lower << shifts;
}

} // namespace variant_1

namespace variant_2 {

template <typename UnsignedIntegral = unsigned int>
    requires std::unsigned_integral<UnsignedIntegral>
[[nodiscard]] constexpr auto
range_bitwise_and(UnsignedIntegral lower, UnsignedIntegral higher) noexcept
    -> UnsignedIntegral
{
    while (lower < higher)
    {
        higher &= (higher - UnsignedIntegral{1});
    }

    return higher;
}

} // namespace variant_2

namespace variant_3 {

template <typename UnsignedIntegral = unsigned int>
    requires std::unsigned_integral<UnsignedIntegral>
[[nodiscard]] constexpr auto
range_bitwise_and(UnsignedIntegral lower, UnsignedIntegral higher) noexcept
    -> UnsignedIntegral
{
    unsigned int shifts_sum{};

    while (lower != UnsignedIntegral{0} && lower != higher)
    {
        if (lower % UnsignedIntegral{2} == UnsignedIntegral{0})
        {
            auto const shifts{
                static_cast<unsigned int>(std::countr_zero(lower))
            };
            lower >>= shifts;
            higher >>= shifts;
            shifts_sum += shifts;
        }
        else
        {
            lower >>= 1U;
            higher >>= 1U;
            ++shifts_sum;
        }
    }

    return lower << shifts_sum;
}

} // namespace variant_3

} // namespace forfun::range_bitwise_and

#endif // FORFUN_RANGE_BITWISE_AND_HPP_
