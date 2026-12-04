// Copyright (c) Omar Boukli-Hacene. All rights reserved.
// Distributed under an MIT-style license that can be
// found in the LICENSE file.

// SPDX-License-Identifier: MIT

#include <string_view>

#include <catch2/catch_test_macros.hpp>

#include <forfun/isomorphic_strings.hpp>

TEST_CASE("Isomorphic strings", "[isomorphic_strings]")
{
    SECTION("Isomorphic")
    {
        static constexpr std::string_view const str_a{"egg"};
        static constexpr std::string_view const str_b{"add"};

        STATIC_REQUIRE(forfun::isomorphic_strings::is_isomorphic(str_a, str_b));
    }

    SECTION("Non-isomorphic")
    {
        static constexpr std::string_view const str_a{"foo"};
        static constexpr std::string_view const str_b{"bar"};

        STATIC_REQUIRE_FALSE(
            forfun::isomorphic_strings::is_isomorphic(str_a, str_b)
        );
    }
}
