// Copyright (c) Omar Boukli-Hacene. All rights reserved.
// Distributed under an MIT-style license that can be
// found in the LICENSE file.

// SPDX-License-Identifier: MIT

#include <cstdint>
#include <limits>

#include <catch2/catch_template_test_macros.hpp>
#include <catch2/catch_test_macros.hpp>

#include <forfun/range_bitwise_and.hpp>

TEMPLATE_TEST_CASE_SIG(
    "Bitwise AND of numbers range",
    "[range_bitwise_and]",
    (auto range_bitwise_and, range_bitwise_and),
    forfun::range_bitwise_and::variant_1::range_bitwise_and<std::uint64_t>,
    forfun::range_bitwise_and::variant_2::range_bitwise_and<std::uint64_t>,
    forfun::range_bitwise_and::variant_3::range_bitwise_and<std::uint64_t>
)
{
    REQUIRE(range_bitwise_and(0UZ, 0UZ) == 0UZ);

    REQUIRE(range_bitwise_and(0UZ, 1UZ) == 0UZ);

    REQUIRE(range_bitwise_and(1UZ, 1UZ) == 1UZ);

    REQUIRE(range_bitwise_and(1UZ, 4UZ) == 0UZ);

    REQUIRE(range_bitwise_and(5UZ, 7UZ) == 4UZ);

    REQUIRE(range_bitwise_and(7UZ, 8UZ) == 0UZ);

    REQUIRE(range_bitwise_and(10UZ, 12UZ) == 8UZ);

    REQUIRE(range_bitwise_and(10UZ, 14UZ) == 8UZ);

    REQUIRE(range_bitwise_and(10UZ, 15UZ) == 8UZ);

    REQUIRE(range_bitwise_and(11UZ, 15UZ) == 8UZ);

    REQUIRE(range_bitwise_and(15UZ, 255UZ) == 0UZ);

    REQUIRE(range_bitwise_and(17UZ, 17UZ) == 17UZ);

    REQUIRE(range_bitwise_and(1UZ, 2147483647UZ) == 0UZ);

    REQUIRE(range_bitwise_and(15UZ, 2147483647UZ) == 0UZ);

    REQUIRE(
        range_bitwise_and(
            std::numeric_limits<std::uint64_t>::max(),
            std::numeric_limits<std::uint64_t>::max()
        )
        == std::numeric_limits<std::uint64_t>::max()
    );

    // Benchmark case"
    REQUIRE(
        range_bitwise_and(0xccaaff0000aa0000, 0xee6b280000aa0000)
        == 0xc000000000000000
    );
}
