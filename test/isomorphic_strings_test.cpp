// Copyright (c) Omar Boukli-Hacene. All rights reserved.
// Distributed under an MIT-style license that can be
// found in the LICENSE file.

// SPDX-License-Identifier: MIT

#include <string_view>

#include <catch2/catch_message.hpp>
#include <catch2/catch_test_macros.hpp>
#include <catch2/generators/catch_generators.hpp>

#include <forfun/isomorphic_strings.hpp>

namespace {

using std::string_view_literals::operator""sv;

} // namespace

TEST_CASE("Isomorphic strings", "[isomorphic_strings]")
{
    SECTION("Isomorphic strings")
    {
        auto const [str_a, str_b]{GENERATE(
            table<std::string_view, std::string_view>({
                {"a"sv, "b"sv},
                {"egg"sv, "add"sv},
                {"abcd"sv, "wxyz"sv},
                {"paper"sv, "title"sv},
                {"abcde"sv, "wxyza"sv},
            })
        )};

        CAPTURE(str_a);
        CAPTURE(str_b);

        REQUIRE(forfun::isomorphic_strings::is_isomorphic(str_a, str_b));
    }

    SECTION("Non-isomorphic strings")
    {
        auto const [str_a, str_b]{GENERATE(
            table<std::string_view, std::string_view>({
                {"ab"sv, "aa"sv},
                {"foo"sv, "bar"sv},
                {"badc"sv, "baba"sv},
                {"abcde"sv, "wxyzw"sv},
            })
        )};

        CAPTURE(str_a);
        CAPTURE(str_b);

        REQUIRE_FALSE(forfun::isomorphic_strings::is_isomorphic(str_a, str_b));
    }
}
