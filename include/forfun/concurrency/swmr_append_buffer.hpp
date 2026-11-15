// Copyright (c) Omar Boukli-Hacene. All rights reserved.
// Distributed under an MIT-style license that can be
// found in the LICENSE file.

// SPDX-License-Identifier: MIT

#ifndef FORFUN_CONCURRENCY_SWMR_APPEND_BUFFER_HPP_
#define FORFUN_CONCURRENCY_SWMR_APPEND_BUFFER_HPP_

#include <array>
#include <atomic>
#include <bit>
#include <cassert>
#include <concepts>
#include <cstddef>
#include <iterator>
#include <limits>
#include <memory>
#include <new>
#include <span>
#include <type_traits>
#include <utility>

#include <forfun/common/cplusplus.hpp>
#include <forfun/common/type_traits.hpp>

#if FORFUN_CPLUSPLUS < 202302L
#error "variant_2::swmr_append_buffer requires C++23"
#endif

namespace forfun::concurrency::wait_free {

namespace variant_1 {

/// Single-writer multiple non-claiming readers, bounded append-only buffer.
///
/// Features:
/// - Wait-free (lock-free) concurrency model
/// - Fixed-capacity, and non-circular
/// - Multi-pass reads via @c std::span
/// - Inline storage with no dynamic allocation
/// - Append-one by one; Reset all, manually or when buffer is destroyed.
///
/// @warning Experimental implementation. Has not been reviewed for safety or
/// security.
template <typename Type, std::size_t Size, std::size_t CacheLineSeparation>
    requires std::is_object_v<Type>
    and std::same_as<Type, std::remove_cv_t<Type>>
    and (not std::is_array_v<Type>)
    and std::destructible<Type>
    and (Size > 0UZ)
    // NOLINTNEXTLINE(readability-redundant-parentheses)
    and (std::cmp_less_equal(
        Size, std::numeric_limits<std::size_t>::max() / sizeof(Type)
    ))
    // NOLINTNEXTLINE(readability-redundant-parentheses)
    and (std::cmp_less_equal(Size, std::numeric_limits<std::ptrdiff_t>::max()))
    // NOLINTNEXTLINE(readability-redundant-parentheses)
    and (std::has_single_bit(CacheLineSeparation))
    and (CacheLineSeparation >= alignof(std::atomic<std::size_t>))
// NOLINTNEXTLINE(cppcoreguidelines-pro-type-member-init,clang-analyzer-optin.performance.Padding)
class swmr_append_buffer final {
public:
    using size_type = std::size_t;

    using value_type = Type;

    using const_reference
        = std::add_lvalue_reference_t<std::add_const_t<value_type>>;

    using span_type = std::span<std::add_const_t<value_type>>;

    [[nodiscard]] static constexpr auto capacity() noexcept -> size_type
    {
        return Size;
    }

    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-member-init,modernize-use-equals-default)
    swmr_append_buffer() noexcept
    {
        // Avoid zero initialization.
    }

    swmr_append_buffer(swmr_append_buffer const&) = delete;

    swmr_append_buffer(swmr_append_buffer&&) = delete;

    ~swmr_append_buffer()
        requires std::is_trivially_destructible_v<value_type>
    = default;

    ~swmr_append_buffer()
        requires(not std::is_trivially_destructible_v<value_type>)
    {
        reset_storage();
    }

    auto operator=(swmr_append_buffer const&) -> swmr_append_buffer& = delete;

    auto operator=(swmr_append_buffer&&) -> swmr_append_buffer& = delete;

    [[nodiscard]] auto empty() const noexcept -> bool
    {
        using std::atomic_load_explicit;

        return atomic_load_explicit(&write_cursor_, std::memory_order_relaxed)
            == cursor_type{};
    }

    /// Writer-only operation.
    /// Strong exception guarantee.
    /// @note Undefined behavior when pushing to a full container.
    template <typename... Args>
    auto emplace_back(Args&&... args) noexcept -> const_reference
    {
        using std::atomic_load_explicit;
        using std::atomic_store_explicit;

        auto const cursor{
            atomic_load_explicit(&write_cursor_, std::memory_order_relaxed)
        };

        assert(std::cmp_less(cursor, Size));

        auto const* const emplaced{std::construct_at(
            to_pointer(static_cast<std::size_t>(cursor)),
            std::forward<Args>(args)...
        )};

        atomic_store_explicit(
            &write_cursor_, cursor + cursor_type{1}, std::memory_order_release
        );

        return *emplaced;
    }

    auto reset_unsafe() noexcept -> void
    {
        using std::atomic_store_explicit;

        reset_storage();

        atomic_store_explicit(
            &write_cursor_, cursor_type{}, std::memory_order_release
        );
    }

    [[nodiscard]] auto to_span() const noexcept -> span_type
    {
        using std::atomic_load_explicit;

        auto const last{
            atomic_load_explicit(&write_cursor_, std::memory_order_acquire)
        };

        return span_type(to_pointer(0UZ), static_cast<size_type>(last));
    }

private:
    using const_pointer = std::add_pointer_t<std::add_const_t<value_type>>;

    using pointer = std::add_pointer_t<value_type>;

    /// Raw cursor type, without atomic wrapper.
    using cursor_type = std::size_t;

    static_assert(std::atomic<cursor_type>::is_always_lock_free);

    // NOLINTNEXTLINE(cppcoreguidelines-avoid-c-arrays,modernize-avoid-c-arrays)
    using storage_type = std::byte[Size * sizeof(Type)];

    alignas(Type) storage_type storage_;

    static_assert(std::same_as<typename span_type::size_type, size_type>);

#ifdef _MSC_VER
#pragma warning(push)
// Warning C4324: 'type': structure was padded due to alignment specifier.
#pragma warning(disable : 4324)
#endif // _MSC_VER

    alignas(CacheLineSeparation) std::atomic<cursor_type> write_cursor_{0};

#ifdef _MSC_VER
#pragma warning(pop) // C4324
#endif // _MSC_VER

    [[nodiscard]] auto
    to_pointer(this auto& self, std::size_t const offset) noexcept -> forfun::
        common::type_traits::if_const_t<decltype(self), const_pointer, pointer>
    {
        using IntermediatePointer = forfun::common::type_traits::
            if_const_t<decltype(self), void const*, void*>;

        using Pointer = forfun::common::type_traits::
            if_const_t<decltype(self), const_pointer, pointer>;

        return static_cast<Pointer>(static_cast<IntermediatePointer>(
            // NOLINTNEXTLINE(bugprone-casting-through-void,cppcoreguidelines-pro-bounds-pointer-arithmetic)
            std::data(self.storage_) + (offset * sizeof(value_type))
        ));
    }

    auto reset_storage() noexcept -> void
    {
        using std::atomic_load_explicit;

        static constexpr size_type const one{1};

        auto const cursor{
            atomic_load_explicit(&write_cursor_, std::memory_order_relaxed)
        };

        assert(std::cmp_less_equal(cursor, Size));

        if constexpr (not std::is_trivially_destructible_v<value_type>)
        {
            auto const size{static_cast<size_type>(cursor)};
            auto const* const reversed_first{
                to_pointer(static_cast<size_type>(cursor))
            };
            for (auto i{size}; i != size_type{}; --i)
            {
                // NOLINTNEXTLINE(cppcoreguidelines-pro-bounds-pointer-arithmetic)
                std::destroy_at(reversed_first + (i - one));
            }
        }
    }
};

} // namespace variant_1

namespace variant_2 {

/// Single-writer multiple non-claiming readers, bounded append-only buffer.
///
/// Features:
/// - Wait-free (lock-free) concurrency model
/// - Fixed-capacity, and non-circular
/// - Multi-pass reads via @c std::span
/// - Inline storage with no dynamic allocation
/// - Append-one by one; Reset all, manually or when buffer is destroyed.
///
/// @warning Experimental implementation. Has not been reviewed for safety or
/// security.
template <typename Type, std::size_t Size, std::size_t CacheLineSeparation>
    requires std::is_object_v<Type>
    and std::same_as<Type, std::remove_cv_t<Type>>
    and (not std::is_array_v<Type>)
    and std::destructible<Type>
    and (Size > 0UZ)
    // NOLINTNEXTLINE(readability-redundant-parentheses)
    and (std::cmp_less_equal(
        Size, std::numeric_limits<std::size_t>::max() / sizeof(Type)
    ))
    // NOLINTNEXTLINE(readability-redundant-parentheses)
    and (std::cmp_less_equal(Size, std::numeric_limits<std::ptrdiff_t>::max()))
    // NOLINTNEXTLINE(readability-redundant-parentheses)
    and (std::has_single_bit(CacheLineSeparation))
    and (CacheLineSeparation >= alignof(std::atomic<std::size_t>))
//  NOLINTNEXTLINE(cppcoreguidelines-pro-type-member-init,clang-analyzer-optin.performance.Padding)
class swmr_append_buffer final {
private:
    using pointer = std::add_pointer_t<Type>;

    // NOLINTNEXTLINE(cppcoreguidelines-avoid-c-arrays,modernize-avoid-c-arrays)
    using storage_type = std::byte[Size * sizeof(Type)];

    /// Raw cursor type, without atomic wrapper.
    using cursor_type = std::size_t;

    static_assert(std::atomic<cursor_type>::is_always_lock_free);

public:
    using size_type = std::size_t;

    using value_type = Type;

    using const_pointer = std::add_pointer_t<std::add_const_t<value_type>>;

    using const_reference
        = std::add_lvalue_reference_t<std::add_const_t<value_type>>;

    using const_span_type = std::span<std::add_const_t<value_type>>;

    using span_type = std::span<value_type>;

    [[nodiscard]] static constexpr auto capacity() noexcept -> size_type
    {
        return Size;
    }

    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-member-init,modernize-use-equals-default)
    swmr_append_buffer() noexcept
    {
        // Avoid zero initialization.
    }

    swmr_append_buffer(swmr_append_buffer const&) = delete;

    swmr_append_buffer(swmr_append_buffer&&) = delete;

    ~swmr_append_buffer()
        requires std::is_trivially_destructible_v<value_type>
    = default;

    ~swmr_append_buffer()
        requires(not std::is_trivially_destructible_v<value_type>)
    {
        reset_storage();
    }

    auto operator=(swmr_append_buffer const&) -> swmr_append_buffer& = delete;

    auto operator=(swmr_append_buffer&&) -> swmr_append_buffer& = delete;

    [[nodiscard]] auto empty() const noexcept -> bool
    {
        using std::atomic_load_explicit;

        return atomic_load_explicit(&write_cursor_, std::memory_order_acquire)
            == cursor_type{};
    }

    /// Writer-only operation.
    /// Strong exception guarantee.
    /// @note Undefined behavior when pushing to a full container.
    template <typename... Args>
        requires std::constructible_from<value_type, Args...>
    auto emplace_back(Args&&... args) noexcept(
        std::is_nothrow_constructible_v<value_type, Args...>
    ) -> const_reference
    {
        using std::atomic_load_explicit;

        auto const cursor{
            atomic_load_explicit(&write_cursor_, std::memory_order_relaxed)
        };

        assert(std::cmp_less(cursor, Size));

        return *emplace_at(cursor, std::forward<Args>(args)...);
    }

    /// Destroys all elements and empties the buffer.
    /// Invalidates all references to the elements.
    ///
    /// @pre The system must be in quiescent state.
    auto reset_unsafe() noexcept -> void
    {
        using std::atomic_store_explicit;

        reset_storage();

        atomic_store_explicit(
            &write_cursor_, cursor_type{}, std::memory_order_release
        );
    }

    /// Multi-reader-safe operation.
    [[nodiscard]] auto to_span() const noexcept -> const_span_type
    {
        using std::atomic_load_explicit;

        auto const last{
            atomic_load_explicit(&write_cursor_, std::memory_order_acquire)
        };

        return const_span_type(elements(), static_cast<size_type>(last));
    }

private:
    static_assert(std::same_as<typename const_span_type::size_type, size_type>);

    static_assert(std::same_as<typename span_type::size_type, size_type>);

    alignas(Type) storage_type storage_;

#ifdef _MSC_VER
#pragma warning(push)
// Warning C4324: 'type': structure was padded due to alignment specifier.
#pragma warning(disable : 4324)
#endif // _MSC_VER

    alignas(CacheLineSeparation) std::atomic<cursor_type> write_cursor_{0};

#ifdef _MSC_VER
#pragma warning(pop) // C4324
#endif // _MSC_VER

    [[nodiscard]] auto elements(this auto& self) noexcept -> forfun::common::
        type_traits::if_const_t<decltype(self), const_pointer, pointer>
    {
        using element_type = forfun::common::type_traits::
            conditional_const_t<decltype(self), value_type>;

#if defined(__GNUC__) && !defined(__clang__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wcast-align"
#endif // defined(__GNUC__) && !defined(__clang__)

        return std::data(*std::launder(
            // NOLINTNEXTLINE(cppcoreguidelines-pro-type-reinterpret-cast)
            reinterpret_cast<
                // NOLINTNEXTLINE(cppcoreguidelines-avoid-c-arrays,modernize-avoid-c-arrays)
                element_type(*)[Size]>(std::data(self.storage_))
        ));

#if defined(__GNUC__) && !defined(__clang__)
#pragma GCC diagnostic pop
#endif // defined(__GNUC__) && !defined(__clang__)
    }

    /// Writer-only operation.
    /// Strong exception guarantee.
    /// @note Undefined behavior when pushing to a full container.
    template <typename... Args>
    auto emplace_at(cursor_type const cursor, Args&&... args) noexcept(
        std::is_nothrow_constructible_v<value_type, Args...>
    ) -> const_pointer

    {
        using std::atomic_store_explicit;

        auto const* const emplaced{std::construct_at(
            // NOLINTNEXTLINE(cppcoreguidelines-pro-bounds-pointer-arithmetic)
            elements() + cursor,
            std::forward<Args>(args)...
        )};

        atomic_store_explicit(
            &write_cursor_, cursor + cursor_type{1}, std::memory_order_release
        );

        return emplaced;
    }

    auto reset_storage() noexcept -> void
    {
        using std::atomic_load_explicit;

        assert(
            std::cmp_less_equal(
                atomic_load_explicit(&write_cursor_, std::memory_order_relaxed),
                Size
            )
        );

        if constexpr (not std::is_trivially_destructible_v<value_type>)
        {
#if defined(__GNUC__) && !defined(__clang__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wuseless-cast"
#endif // defined(__GNUC__) && !defined(__clang__)

            auto const size{static_cast<size_type>(
                atomic_load_explicit(&write_cursor_, std::memory_order_relaxed)
            )};

#if defined(__GNUC__) && !defined(__clang__)
#pragma GCC diagnostic pop
#endif // defined(__GNUC__) && !defined(__clang__)

            auto* const first{elements()};
            for (auto i{size}; i != size_type{0}; --i)
            {
                // NOLINTNEXTLINE(cppcoreguidelines-pro-bounds-pointer-arithmetic)
                std::destroy_at(first + (i - size_type{1}));
            }
        }
    }
};

} // namespace variant_2

namespace variant_3 {

/// Single-writer multiple non-claiming readers, bounded append-only buffer.
///
/// Features:
/// - Wait-free (lock-free) concurrency model
/// - Fixed-capacity, and non-circular
/// - Multi-pass reads via @c std::span
/// - Inline storage with no dynamic allocation
/// - Append-one by one; Reset all, manually or when buffer is destroyed.
///
/// @warning Experimental implementation. Has not been reviewed for safety or
/// security.
template <typename Type, std::size_t Size, std::size_t CacheLineSeparation>
    requires std::is_object_v<Type>
    and std::same_as<Type, std::remove_cv_t<Type>>
    and (not std::is_array_v<Type>)
    and std::destructible<Type>
    and (Size > 0UZ)
    // NOLINTNEXTLINE(readability-redundant-parentheses)
    and (std::cmp_less_equal(
        Size, std::numeric_limits<std::size_t>::max() / sizeof(Type)
    ))
    // NOLINTNEXTLINE(readability-redundant-parentheses)
    and (std::cmp_less_equal(Size, std::numeric_limits<std::ptrdiff_t>::max()))
    // NOLINTNEXTLINE(readability-redundant-parentheses)
    and (std::has_single_bit(CacheLineSeparation))
    and (CacheLineSeparation >= alignof(std::atomic<std::size_t>))
// NOLINTNEXTLINE(cppcoreguidelines-pro-type-member-init,clang-analyzer-optin.performance.Padding)
class swmr_append_buffer final {
private:
    using pointer = std::add_pointer_t<Type>;

    // NOLINTNEXTLINE(cppcoreguidelines-special-member-functions)
    union internal_buffer_type {
        internal_buffer_type() noexcept
        {
        }

        ~internal_buffer_type()
        {
        }

        // NOLINTNEXTLINE(cppcoreguidelines-avoid-c-arrays,modernize-avoid-c-arrays)
        Type elements_[Size];
    } storage_;

public:
    using size_type = std::size_t;

    using value_type = Type;

    using const_reference
        = std::add_lvalue_reference_t<std::add_const_t<value_type>>;

    using span_type = std::span<std::add_const_t<value_type>>;

    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-member-init,modernize-use-equals-default)
    swmr_append_buffer() noexcept
    {
        // Avoid zero initialization.
    }

    swmr_append_buffer(swmr_append_buffer const&) = delete;

    swmr_append_buffer(swmr_append_buffer&&) = delete;

    ~swmr_append_buffer() noexcept
        requires std::is_trivially_destructible_v<Type>
    = default;

    ~swmr_append_buffer() noexcept
        requires(not std::is_trivially_destructible_v<Type>)
    {
        reset_storage();
    }

    auto operator=(swmr_append_buffer const&) -> swmr_append_buffer& = delete;

    auto operator=(swmr_append_buffer&&) -> swmr_append_buffer& = delete;

    [[nodiscard]] auto empty() const noexcept -> bool
    {
        using std::atomic_load_explicit;

        return atomic_load_explicit(&write_cursor_, std::memory_order_relaxed)
            == cursor_type{};
    }

    /// @note Undefined behavior when pushing to a full container.
    template <typename... Args>
    auto emplace_back(Args&&... args) noexcept -> const_reference
    {
        using std::atomic_load_explicit;
        using std::atomic_store_explicit;

        static_assert(Size != 0UZ);

        auto cursor{
            atomic_load_explicit(&write_cursor_, std::memory_order_relaxed)
        };

#if !defined(NDEBUG) && defined(__GNUC__) && !defined(__clang__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wuseless-cast"
#endif // !defined(NDEBUG) && defined(__GNUC__) && !defined(__clang__)

        assert(cursor < static_cast<cursor_type>(Size));

#if defined(__GNUC__) && !defined(__clang__)
#pragma GCC diagnostic pop
#endif // !defined(NDEBUG) && defined(__GNUC__) && !defined(__clang__)

        auto const* const emplaced{std::construct_at(
            // NOLINTNEXTLINE(cppcoreguidelines-pro-bounds-pointer-arithmetic,cppcoreguidelines-pro-type-union-access)
            std::data(storage_.elements_) + cursor,
            std::forward<Args>(args)...
        )};

        ++cursor;
        atomic_store_explicit(
            &write_cursor_, cursor, std::memory_order_release
        );

        return *emplaced;
    }

    auto reset_unsafe() noexcept(noexcept(reset_storage())) -> void
    {
        using std::atomic_store_explicit;

        reset_storage();

        atomic_store_explicit(
            &write_cursor_, cursor_type{}, std::memory_order_release
        );
    }

    /// Safe to call from producer and consumer threads.
    //     It returns the prefix published at the time of the call.
    // The span and its elements stay valid until reset_unsafe() or destruction.
    [[nodiscard]] auto to_span() const noexcept -> span_type
    {
        using std::atomic_load_explicit;

#if defined(__GNUC__) && !defined(__clang__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wuseless-cast"
#endif // defined(__GNUC__) && !defined(__clang__)

        return span_type(
            // NOLINTNEXTLINE(cppcoreguidelines-pro-type-union-access)
            std::data(storage_.elements_),
            static_cast<size_type>(
                atomic_load_explicit(&write_cursor_, std::memory_order_acquire)
            )
        );

#if defined(__GNUC__) && !defined(__clang__)
#pragma GCC diagnostic pop
#endif // defined(__GNUC__) && !defined(__clang__)
    }

    [[nodiscard]] auto to_span_unsafe() noexcept -> std::span<value_type>
    {
        using std::atomic_load_explicit;

        auto const cursor_snapshot{
            atomic_load_explicit(&write_cursor_, std::memory_order_relaxed)
        };

        return span_type(
            storage_.elements_, static_cast<size_type>(cursor_snapshot)
        );
    }

    [[nodiscard]] static constexpr auto capacity() noexcept -> size_type
    {
        return Size;
    }

private:
    /// Raw cursor type, without atomic wrapper.
    using cursor_type = std::size_t;

    static_assert(std::atomic<cursor_type>::is_always_lock_free);

    static_assert(std::same_as<typename span_type::size_type, size_type>);

#ifdef _MSC_VER
#pragma warning(push)
// Warning C4324: 'type': structure was padded due to alignment specifier.
#pragma warning(disable : 4324)
#endif // _MSC_VER

    alignas(CacheLineSeparation) std::atomic<cursor_type> write_cursor_{0};

#ifdef _MSC_VER
#pragma warning(pop) // C4324
#endif // _MSC_VER

    std::array<std::byte, CacheLineSeparation - sizeof(cursor_type)>
        end_of_object_padding_;

    auto reset_storage() noexcept -> void
    {
        using std::atomic_load_explicit;

        static constexpr size_type const one{1};

        auto const cursor{
            atomic_load_explicit(&write_cursor_, std::memory_order_relaxed)
        };

        assert(std::cmp_less_equal(cursor, Size));

        if constexpr (not std::is_trivially_destructible_v<value_type>)
        {
            auto const size{static_cast<size_type>(cursor)};
            for (auto i{size}; i != size_type{}; --i)
            {
                // NOLINTNEXTLINE(cppcoreguidelines-pro-bounds-pointer-arithmetic,cppcoreguidelines-pro-type-union-access)
                std::destroy_at(std::data(storage_.elements_) + (i - one));
            }
        }
    }
};

} // namespace variant_3

} // namespace forfun::concurrency::wait_free

#endif // FORFUN_CONCURRENCY_SWMR_APPEND_BUFFER_HPP_
