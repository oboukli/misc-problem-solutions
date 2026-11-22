// Copyright (c) Omar Boukli-Hacene. All rights reserved.
// Distributed under an MIT-style license that can be
// found in the LICENSE file.

// SPDX-License-Identifier: MIT

#include <string_view>

#include <catch2/catch_test_macros.hpp>

#include <nameof.hpp>

#include <nanobench.h>

#include <forfun/palindrome.hpp>
#include <forfun_c/palindrome.h>

TEST_CASE("Palindrome benchmarking", "[benchmark][palindrome]")
{
    using namespace forfun::palindrome;

    using std::data;
    using std::size;

    std::string_view palindrome{
        "oooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooo"
        "oooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooo"
    };

    ankerl::nanobench::doNotOptimizeAway(palindrome);

    SECTION("Case-sensitive")
    {
        ankerl::nanobench::Bench()

            .title("Palindrome (case-sensitive)")
            .relative(true)

            .run(
                NAMEOF_RAW(::forfun_s1_is_palindrome).c_str(),
                [&palindrome] noexcept -> void {
                    auto const volatile r{::forfun_s1_is_palindrome(
                        data(palindrome), size(palindrome)
                    )};

                    ankerl::nanobench::doNotOptimizeAway(&r);
                }
            )

            .run(
                NAMEOF_RAW(::forfun_s2_is_palindrome).c_str(),
                [&palindrome] noexcept -> void {
                    auto const volatile r{::forfun_s2_is_palindrome(
                        data(palindrome), size(palindrome)
                    )};

                    ankerl::nanobench::doNotOptimizeAway(&r);
                }
            )

            .run(
                NAMEOF_RAW(functional::is_palindrome<char>).c_str(),
                [&palindrome] noexcept -> void {
                    auto const volatile r{
                        functional::is_palindrome(palindrome)
                    };

                    ankerl::nanobench::doNotOptimizeAway(&r);
                }
            )

            .run(
                NAMEOF_RAW(iterator_based::is_palindrome<char>).c_str(),
                [&palindrome] noexcept -> void {
                    auto const volatile r{
                        iterator_based::is_palindrome(palindrome)
                    };

                    ankerl::nanobench::doNotOptimizeAway(&r);
                }
            )

            .run(
                NAMEOF_RAW(offset_based::is_palindrome<char>).c_str(),
                [&palindrome] noexcept -> void {
                    auto const volatile r{offset_based::is_palindrome<char>(
                        data(palindrome), size(palindrome)
                    )};

                    ankerl::nanobench::doNotOptimizeAway(&r);
                }
            )

            .run(
                NAMEOF_RAW(pointer_based_variant_1::is_palindrome<char>)
                    .c_str(),
                [&palindrome] noexcept -> void {
                    auto const volatile r{
                        pointer_based_variant_1::is_palindrome<char>(palindrome)
                    };

                    ankerl::nanobench::doNotOptimizeAway(&r);
                }
            )

            .run(
                NAMEOF_RAW(pointer_based_variant_2::is_palindrome<char>)
                    .c_str(),
                [&palindrome] noexcept -> void {
                    auto const volatile r{
                        pointer_based_variant_2::is_palindrome<char>(palindrome)
                    };

                    ankerl::nanobench::doNotOptimizeAway(&r);
                }
            )

            .run(
                NAMEOF_RAW(reverse_iterator_based::is_palindrome<char>).c_str(),
                [&palindrome] noexcept -> void {
                    auto const volatile r{
                        reverse_iterator_based::is_palindrome<char>(palindrome)
                    };

                    ankerl::nanobench::doNotOptimizeAway(&r);
                }
            )

            ;
    }

    SECTION("Case-insensitive")
    {
        ankerl::nanobench::Bench()

            .title("Palindrome (case-insensitive)")
            .relative(true)

            .run(
                NAMEOF_RAW(::forfun_s1_is_palindrome_ci).c_str(),
                [&palindrome] noexcept -> void {
                    auto const r{::forfun_s1_is_palindrome_ci(
                        data(palindrome), size(palindrome)
                    )};

                    ankerl::nanobench::doNotOptimizeAway(&r);
                }
            )

            .run(
                NAMEOF_RAW(::forfun_s2_is_palindrome_ci).c_str(),
                [&palindrome] noexcept -> void {
                    auto const r{::forfun_s2_is_palindrome_ci(
                        data(palindrome), size(palindrome)
                    )};

                    ankerl::nanobench::doNotOptimizeAway(&r);
                }
            )

            .run(
                NAMEOF_RAW(functional::is_palindrome_ci).c_str(),
                [&palindrome] noexcept -> void {
                    auto const r{functional::is_palindrome_ci(palindrome)};

                    ankerl::nanobench::doNotOptimizeAway(&r);
                }
            )

            .run(
                NAMEOF_RAW(iterator_based::is_palindrome_ci).c_str(),
                [&palindrome] noexcept -> void {
                    auto const r{iterator_based::is_palindrome_ci(palindrome)};

                    ankerl::nanobench::doNotOptimizeAway(&r);
                }
            )

            .run(
                NAMEOF_RAW(offset_based::is_palindrome_ci).c_str(),
                [&palindrome] noexcept -> void {
                    auto const r{offset_based::is_palindrome_ci(palindrome)};

                    ankerl::nanobench::doNotOptimizeAway(&r);
                }
            )

            .run(
                NAMEOF_RAW(pointer_based_variant_1::is_palindrome_ci).c_str(),
                [&palindrome] noexcept -> void {
                    auto const r{
                        pointer_based_variant_1::is_palindrome_ci(palindrome)
                    };

                    ankerl::nanobench::doNotOptimizeAway(&r);
                }
            )

            .run(
                NAMEOF_RAW(pointer_based_variant_2::is_palindrome_ci).c_str(),
                [&palindrome] noexcept -> void {
                    auto const r{
                        pointer_based_variant_2::is_palindrome_ci(palindrome)
                    };

                    ankerl::nanobench::doNotOptimizeAway(&r);
                }
            )

            .run(
                NAMEOF_RAW(reverse_iterator_based::is_palindrome_ci).c_str(),
                [&palindrome] noexcept -> void {
                    auto const r{
                        reverse_iterator_based::is_palindrome_ci(palindrome)
                    };

                    ankerl::nanobench::doNotOptimizeAway(&r);
                }
            )

            ;
    }
}
