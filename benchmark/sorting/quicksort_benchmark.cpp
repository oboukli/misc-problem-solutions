// Copyright (c) Omar Boukli-Hacene. All rights reserved.
// Distributed under an MIT-style license that can be
// found in the LICENSE file.

// SPDX-License-Identifier: MIT

#include <array>
#include <tuple>

#include <catch2/catch_test_macros.hpp>

#include <nameof.hpp>

#include <nanobench.h>

#include <forfun/sorting/quicksort.hpp>

TEST_CASE("Quicksort benchmarking", "[benchmark][sorting][quicksort]")
{
    using namespace forfun::sorting;

    using ContainerType = std::array<int, 16>;
    using Iter = ContainerType::iterator;

    ankerl::nanobench::Bench()

        .title("Quicksort")
        .relative(true)

        .run(
            NAMEOF_RAW(quicksort<Iter, Iter>).c_str(),
            [] noexcept -> void {
                ContainerType nums{
                    9, 8, 7, 6, 5, 4, 3, 2, 1, 0, 1, 2, 3, 4, 5, 6
                };
                static_assert(nums.size() == std::tuple_size_v<ContainerType>);

                ankerl::nanobench::doNotOptimizeAway(nums);

                quicksort(nums.begin(), nums.end());

                ankerl::nanobench::doNotOptimizeAway(nums);
            }
        )

        ;
}
