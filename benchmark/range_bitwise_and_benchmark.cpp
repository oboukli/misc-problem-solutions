// Copyright (c) Omar Boukli-Hacene. All rights reserved.
// Distributed under an MIT-style license that can be
// found in the LICENSE file.

// SPDX-License-Identifier: MIT

#include <cstdint>

#include <catch2/catch_test_macros.hpp>

#include <nameof.hpp>

#include <nanobench.h>

#include <forfun/range_bitwise_and.hpp>

TEST_CASE(
    "Bitwise AND of numbers range benchmarking",
    "[benchmark][range_bitwise_and]"
)
{
    using namespace forfun::range_bitwise_and;

    std::uint64_t const volatile lower{0xccaaff0000aa0000};
    std::uint64_t const volatile higher{0xee6b280000aa0000};

    ankerl::nanobench::Bench()

        .title("Bitwise AND of numbers range")

        .run(
            NAMEOF_RAW(variant_1::range_bitwise_and<std::uint64_t>).c_str(),
            [&lower, &higher] noexcept -> void {
                auto const volatile result{
                    variant_1::range_bitwise_and(lower, higher)
                };
                ankerl::nanobench::doNotOptimizeAway(&result);
            }
        )

        .run(
            NAMEOF_RAW(variant_2::range_bitwise_and<std::uint64_t>).c_str(),
            [&lower, &higher] noexcept -> void {
                auto const volatile result{
                    variant_2::range_bitwise_and(lower, higher)
                };
                ankerl::nanobench::doNotOptimizeAway(&result);
            }
        )

        .run(
            NAMEOF_RAW(variant_3::range_bitwise_and<std::uint64_t>).c_str(),
            [&lower, &higher] noexcept -> void {
                auto const volatile result{
                    variant_3::range_bitwise_and(lower, higher)
                };
                ankerl::nanobench::doNotOptimizeAway(&result);
            }
        )

        ;
}
