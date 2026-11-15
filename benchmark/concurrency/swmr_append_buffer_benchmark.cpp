// Copyright (c) Omar Boukli-Hacene. All rights reserved.
// Distributed under an MIT-style license that can be
// found in the LICENSE file.

// SPDX-License-Identifier: MIT

#include <cstddef>
#include <new>

#include <catch2/catch_test_macros.hpp>

#include <nameof.hpp>

#include <nanobench.h>

#include <forfun/concurrency/swmr_append_buffer.hpp>

TEST_CASE("SWMR append buffer benchmarking", "[benchmark][swmr_append_buffer]")
{
    using namespace forfun::concurrency::wait_free;

    static constexpr std::size_t const capacity{16};

    ankerl::nanobench::Bench()

        .title("SWMR append buffer")
        .relative(true)

        .run(
            NAMEOF_RAW(
                variant_1::swmr_append_buffer<
                    int,
                    capacity,
                    std::hardware_destructive_interference_size>{}
            )
                .c_str(),
            [] noexcept -> void {
                int const volatile input_value{502807};

                // NOLINTNEXTLINE(cppcoreguidelines-init-variables)
                int volatile val /*[[indeterminate]]*/;

                variant_1::swmr_append_buffer<
                    int,
                    capacity,
                    std::hardware_destructive_interference_size>
                    buffer{};

                buffer.emplace_back(input_value);
                val = buffer.to_span().back();

                buffer.emplace_back(input_value);
                val = buffer.to_span().back();

                buffer.emplace_back(input_value);
                val = buffer.to_span().back();

                buffer.emplace_back(input_value);
                val = buffer.to_span().back();

                buffer.emplace_back(input_value);
                val = buffer.to_span().back();

                buffer.emplace_back(input_value);
                val = buffer.to_span().back();

                buffer.emplace_back(input_value);
                val = buffer.to_span().back();

                buffer.emplace_back(input_value);
                val = buffer.to_span().back();

                buffer.emplace_back(input_value);
                val = buffer.to_span().back();

                buffer.emplace_back(input_value);
                val = buffer.to_span().back();

                buffer.emplace_back(input_value);
                val = buffer.to_span().back();

                buffer.emplace_back(input_value);
                val = buffer.to_span().back();

                buffer.emplace_back(input_value);
                val = buffer.to_span().back();

                buffer.emplace_back(input_value);
                val = buffer.to_span().back();

                buffer.emplace_back(input_value);
                val = buffer.to_span().back();

                buffer.emplace_back(input_value);
                val = buffer.to_span().back();

                ankerl::nanobench::doNotOptimizeAway(&val);
            }
        )

        .run(
            NAMEOF_RAW(
                variant_2::swmr_append_buffer<
                    int,
                    capacity,
                    std::hardware_destructive_interference_size>{}
            )
                .c_str(),
            [] noexcept -> void {
                int const volatile input_value{502807};

                // NOLINTNEXTLINE(cppcoreguidelines-init-variables)
                int volatile val /*[[indeterminate]]*/;

                variant_2::swmr_append_buffer<
                    int,
                    capacity,
                    std::hardware_destructive_interference_size>
                    buffer{};

                buffer.emplace_back(input_value);
                val = buffer.to_span().back();

                buffer.emplace_back(input_value);
                val = buffer.to_span().back();

                buffer.emplace_back(input_value);
                val = buffer.to_span().back();

                buffer.emplace_back(input_value);
                val = buffer.to_span().back();

                buffer.emplace_back(input_value);
                val = buffer.to_span().back();

                buffer.emplace_back(input_value);
                val = buffer.to_span().back();

                buffer.emplace_back(input_value);
                val = buffer.to_span().back();

                buffer.emplace_back(input_value);
                val = buffer.to_span().back();

                buffer.emplace_back(input_value);
                val = buffer.to_span().back();

                buffer.emplace_back(input_value);
                val = buffer.to_span().back();

                buffer.emplace_back(input_value);
                val = buffer.to_span().back();

                buffer.emplace_back(input_value);
                val = buffer.to_span().back();

                buffer.emplace_back(input_value);
                val = buffer.to_span().back();

                buffer.emplace_back(input_value);
                val = buffer.to_span().back();

                buffer.emplace_back(input_value);
                val = buffer.to_span().back();

                buffer.emplace_back(input_value);
                val = buffer.to_span().back();

                ankerl::nanobench::doNotOptimizeAway(&val);
            }
        )

        .run(
            NAMEOF_RAW(
                variant_3::swmr_append_buffer<
                    int,
                    capacity,
                    std::hardware_destructive_interference_size>{}
            )
                .c_str(),
            [] noexcept -> void {
                int const volatile input_value{502807};

                // NOLINTNEXTLINE(cppcoreguidelines-init-variables)
                int volatile val /*[[indeterminate]]*/;

                variant_3::swmr_append_buffer<
                    int,
                    capacity,
                    std::hardware_destructive_interference_size>
                    buffer{};

                buffer.emplace_back(input_value);
                val = buffer.to_span().back();

                buffer.emplace_back(input_value);
                val = buffer.to_span().back();

                buffer.emplace_back(input_value);
                val = buffer.to_span().back();

                buffer.emplace_back(input_value);
                val = buffer.to_span().back();

                buffer.emplace_back(input_value);
                val = buffer.to_span().back();

                buffer.emplace_back(input_value);
                val = buffer.to_span().back();

                buffer.emplace_back(input_value);
                val = buffer.to_span().back();

                buffer.emplace_back(input_value);
                val = buffer.to_span().back();

                buffer.emplace_back(input_value);
                val = buffer.to_span().back();

                buffer.emplace_back(input_value);
                val = buffer.to_span().back();

                buffer.emplace_back(input_value);
                val = buffer.to_span().back();

                buffer.emplace_back(input_value);
                val = buffer.to_span().back();

                buffer.emplace_back(input_value);
                val = buffer.to_span().back();

                buffer.emplace_back(input_value);
                val = buffer.to_span().back();

                buffer.emplace_back(input_value);
                val = buffer.to_span().back();

                buffer.emplace_back(input_value);
                val = buffer.to_span().back();

                ankerl::nanobench::doNotOptimizeAway(&val);
            }
        )

        ;
}
