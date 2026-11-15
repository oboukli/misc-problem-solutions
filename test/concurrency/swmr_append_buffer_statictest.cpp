// Copyright (c) Omar Boukli-Hacene. All rights reserved.
// Distributed under an MIT-style license that can be
// found in the LICENSE file.

// SPDX-License-Identifier: MIT

#include <atomic>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <exception>
#include <functional>
#include <limits>
#include <new>
#include <span>
#include <string>
#include <utility>

#include <catch2/catch_template_test_macros.hpp>
#include <catch2/catch_test_macros.hpp>

#include <forfun/common/type_traits.hpp>

#include <forfun/concurrency/swmr_append_buffer.hpp>

namespace {

template <
    template <typename, std::size_t, std::size_t> typename ContainerTemplate,
    typename Type,
    std::size_t Size = 8UZ,
    std::size_t Separation = std::hardware_destructive_interference_size>
using swmr_append_buffer_t = ContainerTemplate<Type, Size, Separation>;

template <
    template <typename, std::size_t, std::size_t> typename ContainerTemplate,
    typename Type,
    std::size_t Size,
    std::size_t Separation>
concept instantiable_swmr_append_buffer
    = requires { typename ContainerTemplate<Type, Size, Separation>; };

// NOLINTNEXTLINE(cppcoreguidelines-special-member-functions)
struct dummy_type_with_throwing_destructor_for_static_test final {
    // NOLINTNEXTLINE(bugprone-unsafe-to-allow-exceptions)
    [[noreturn]] ~dummy_type_with_throwing_destructor_for_static_test() noexcept(
        false
    )
    {
        throw std::exception();
    }
};

struct dummy_type_for_static_test final {
    int dummy_;
};

#ifdef _MSC_VER
#pragma warning(push)
// Warning C4324: 'type': structure was padded due to alignment specifier.
#pragma warning(disable : 4324)
#endif // _MSC_VER

struct alignas(128) over_aligned_dummy_type_for_static_test {
    int dummy_;
};

#ifdef _MSC_VER
#pragma warning(pop) // C4324
#endif // _MSC_VER

template <
    template <typename, std::size_t, std::size_t> typename ContainerTemplate,
    typename Type>
struct swmr_append_buffer_static_test final {
    static auto run() -> void
    {
        using UnwrappedType = forfun::common::type_traits::unwrap_type_t<Type>;
        using SwmrBuffer
            = swmr_append_buffer_t<ContainerTemplate, UnwrappedType>;

        SECTION("Construction and initialization")
        {
            STATIC_REQUIRE_FALSE(std::copyable<SwmrBuffer>);

            STATIC_REQUIRE_FALSE(std::movable<SwmrBuffer>);
        }

        SECTION("Comparison")
        {
            STATIC_REQUIRE_FALSE(std::equality_comparable<SwmrBuffer>);
        }

        SECTION("Capacity is as requested")
        {
            STATIC_REQUIRE(SwmrBuffer::capacity() == 8UZ);
        }

        SECTION("Capacity can be odd")
        {
            STATIC_REQUIRE(
                swmr_append_buffer_t<ContainerTemplate, UnwrappedType, 3UZ>::
                    capacity()
                == 3UZ
            );
        }

        SECTION("Type aliases")
        {
            STATIC_REQUIRE(
                std::same_as<typename SwmrBuffer::size_type, std::size_t>
            );

            STATIC_REQUIRE(
                std::same_as<typename SwmrBuffer::value_type, UnwrappedType>
            );

            STATIC_REQUIRE(
                std::same_as<
                    typename SwmrBuffer::const_reference,
                    UnwrappedType const&>
            );
        }

        SECTION("To span")
        {
            STATIC_REQUIRE(
                std::same_as<
                    decltype(std::declval<SwmrBuffer>().to_span()),
                    std::span<UnwrappedType const>>
            );
        }

        SECTION("Return type of emplace_back is const_reference")
        {
            STATIC_REQUIRE(
                // clang-format off
                std::same_as<
                    typename SwmrBuffer::const_reference,
                    decltype(std::declval<SwmrBuffer>()
                        .emplace_back(UnwrappedType{}))>
                // clang-format on
            );
        }
    }
};

} // namespace

TEMPLATE_TEST_CASE(
    "Wait-free SWMR append buffer",
    "[swmr_append_buffer]",
    char,
    int,
    float,
    int*,
    std::string,
    std::reference_wrapper<int>,
    (std::pair<int, bool>),
    dummy_type_for_static_test
)
{
    SECTION("variant_1")
    {
        swmr_append_buffer_static_test<
            forfun::concurrency::wait_free::variant_1::swmr_append_buffer,
            TestType>::run();
    }

    SECTION("variant_2")
    {
        swmr_append_buffer_static_test<
            forfun::concurrency::wait_free::variant_2::swmr_append_buffer,
            TestType>::run();
    }

    SECTION("variant_3")
    {
        swmr_append_buffer_static_test<
            forfun::concurrency::wait_free::variant_3::swmr_append_buffer,
            TestType>::run();
    }
}

#ifdef __clang__
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wdisabled-macro-expansion"
#endif // __clang__

TEMPLATE_TEST_CASE_SIG(
    "Wait-free SWMR append buffer alignment",
    "[swmr_append_buffer]",
    // clang-format off
    ((template <typename, std::size_t, std::size_t> typename ContainerTemplate),
        ContainerTemplate),
    // clang-format on
    forfun::concurrency::wait_free::variant_1::swmr_append_buffer,
    forfun::concurrency::wait_free::variant_2::swmr_append_buffer,
    forfun::concurrency::wait_free::variant_3::swmr_append_buffer
)
{
    SECTION("Custom cache-line separation")
    {
        using SwmrBuffer = ContainerTemplate<char, 4UZ, 32UZ>;
        STATIC_REQUIRE(alignof(SwmrBuffer) == 32UZ);
    }

    SECTION("Alignment is std::hardware_destructive_interference_size")
    {
        using SwmrBuffer = ContainerTemplate<
            int,
            8UZ,
            std::hardware_destructive_interference_size>;

        STATIC_REQUIRE(
            alignof(SwmrBuffer) == std::hardware_destructive_interference_size
        );
    }

    SECTION("Over-aligned element type")
    {
        using SwmrBuffer = ContainerTemplate<
            over_aligned_dummy_type_for_static_test,
            4UZ,
            64UZ>;

        STATIC_REQUIRE(
            alignof(SwmrBuffer)
            >= alignof(over_aligned_dummy_type_for_static_test)
        );
    }
}

TEMPLATE_TEST_CASE_SIG(
    "Wait-free SWMR append buffer constraints",
    "[swmr_append_buffer]",
    // clang-format off
    ((template <typename, std::size_t, std::size_t> typename ContainerTemplate),
        ContainerTemplate),
    // clang-format on
    forfun::concurrency::wait_free::variant_1::swmr_append_buffer,
    forfun::concurrency::wait_free::variant_2::swmr_append_buffer,
    forfun::concurrency::wait_free::variant_3::swmr_append_buffer
)
{
    constexpr auto max_object_size{
        static_cast<std::size_t>(std::numeric_limits<std::ptrdiff_t>::max())
    };

    SECTION("Positive")
    {
        STATIC_REQUIRE(
            instantiable_swmr_append_buffer<
                ContainerTemplate,
                char,
                max_object_size,
                64UZ>
        );

        STATIC_REQUIRE(
            instantiable_swmr_append_buffer<ContainerTemplate, int, 4UZ, 64UZ>
        );

        STATIC_REQUIRE(
            instantiable_swmr_append_buffer<ContainerTemplate, int, 4UZ, 128UZ>
        );

        STATIC_REQUIRE(
            instantiable_swmr_append_buffer<
                ContainerTemplate,
                std::size_t,
                1UZ,
                alignof(std::atomic<std::size_t>)>
        );

        STATIC_REQUIRE(
            instantiable_swmr_append_buffer<
                ContainerTemplate,
                over_aligned_dummy_type_for_static_test,
                3UZ,
                64UZ>
        );
    }

    SECTION("Negative")
    {
        STATIC_REQUIRE_FALSE(
            instantiable_swmr_append_buffer<ContainerTemplate, void, 4UZ, 64UZ>
        );

        STATIC_REQUIRE_FALSE(
            instantiable_swmr_append_buffer<ContainerTemplate, int&, 4UZ, 64UZ>
        );

        STATIC_REQUIRE_FALSE(
            instantiable_swmr_append_buffer<ContainerTemplate, int(), 4UZ, 64UZ>
        );

        STATIC_REQUIRE_FALSE(
            instantiable_swmr_append_buffer<
                ContainerTemplate,
                int const,
                4UZ,
                64UZ>
        );

        STATIC_REQUIRE_FALSE(
            instantiable_swmr_append_buffer<
                ContainerTemplate,
                int volatile,
                4UZ,
                64UZ>
        );

        // NOLINTNEXTLINE(cppcoreguidelines-avoid-c-arrays,modernize-avoid-c-arrays)
        STATIC_REQUIRE_FALSE(
            instantiable_swmr_append_buffer<
                ContainerTemplate,
                int[3],
                4UZ,
                64UZ>
        );

        STATIC_REQUIRE_FALSE(
            instantiable_swmr_append_buffer<
                ContainerTemplate,
                dummy_type_with_throwing_destructor_for_static_test,
                4UZ,
                64UZ>
        );

        STATIC_REQUIRE_FALSE(
            instantiable_swmr_append_buffer<ContainerTemplate, int, 0UZ, 64UZ>
        );

        STATIC_REQUIRE_FALSE(
            instantiable_swmr_append_buffer<
                ContainerTemplate,
                char,
                max_object_size + 1UZ,
                64UZ>
        );

        STATIC_REQUIRE_FALSE(
            instantiable_swmr_append_buffer<
                ContainerTemplate,
                std::uint32_t,
                max_object_size + 1UZ,
                64UZ>
        );

        STATIC_REQUIRE_FALSE(
            instantiable_swmr_append_buffer<
                ContainerTemplate,
                std::uint32_t,
                // clang-format off
                (std::numeric_limits<std::size_t>::max()
                    / sizeof(std::uint32_t)) + 1UZ,
                // clang-format on
                64UZ>
        );

        STATIC_REQUIRE_FALSE(
            instantiable_swmr_append_buffer<ContainerTemplate, int, 4UZ, 48UZ>
        );

        STATIC_REQUIRE_FALSE(
            instantiable_swmr_append_buffer<
                ContainerTemplate,
                int,
                4UZ,
                alignof(std::atomic<std::size_t>) / 2UZ>
        );
    }
}

#ifdef __clang__
#pragma clang diagnostic pop
#endif // __clang__
