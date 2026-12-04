// Copyright (c) Omar Boukli-Hacene. All rights reserved.
// Distributed under an MIT-style license that can be
// found in the LICENSE file.

// SPDX-License-Identifier: MIT

#include <string_view>

#include <catch2/catch_test_macros.hpp>

#include <nameof.hpp>

#include <nanobench.h>

#include <forfun/isomorphic_strings.hpp>

TEST_CASE("Isomorphic strings benchmarking", "[benchmark][isomorphic_strings]")
{
    using namespace forfun::isomorphic_strings;

    std::string_view const str_a{"abcdefghijklmnopqrstuvwxyz"};
    std::string_view const str_b{"bcdefghijklmnopqrstuvwxyza"};

    ankerl::nanobench::Bench()

        .title("Isomorphic strings")
        .relative(true)

        .run(
            NAMEOF_RAW(is_isomorphic).c_str(),
            [&str_a, &str_b] noexcept -> void {
                bool const volatile r{is_isomorphic(str_a, str_b)};
                ankerl::nanobench::doNotOptimizeAway(&r);
            }
        )

        ;
}
