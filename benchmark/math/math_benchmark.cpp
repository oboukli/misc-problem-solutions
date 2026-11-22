// Copyright (c) Omar Boukli-Hacene. All rights reserved.
// Distributed under an MIT-style license that can be
// found in the LICENSE file.

// SPDX-License-Identifier: MIT

#include <limits>

#include <catch2/catch_test_macros.hpp>

#include <nameof.hpp>

#include <nanobench.h>

#include <forfun/math/math.hpp>

TEST_CASE("Integer division ceiling benchmarking", "[benchmark][math]")
{
    using namespace forfun::math;

    ankerl::nanobench::Bench()

        .title("Integer division ceiling")
        .relative(true)

        .run(
            NAMEOF_RAW(alternative::div_ceil).c_str(),
            [] noexcept -> void {
                int const volatile a{std::numeric_limits<int>::max()};
                int const volatile b{std::numeric_limits<int>::max() - 1};
                auto const volatile r{alternative::div_ceil(a, b)};
                ankerl::nanobench::doNotOptimizeAway(&r);
            }
        )

        .run(
            NAMEOF_RAW(core::div_ceil).c_str(),
            [] noexcept -> void {
                int const volatile a{std::numeric_limits<int>::max()};
                int const volatile b{std::numeric_limits<int>::max() - 1};
                auto const volatile r{core::div_ceil(a, b)};
                ankerl::nanobench::doNotOptimizeAway(&r);
            }
        )

        ;
}
