// Copyright (c) Omar Boukli-Hacene. All rights reserved.
// Distributed under an MIT-style license that can be
// found in the LICENSE file.

// SPDX-License-Identifier: MIT

/// Problem source:
/// https://leetcode.com/problems/isomorphic-strings/

#ifndef FORFUN_ISOMORPHIC_STRINGS_HPP_
#define FORFUN_ISOMORPHIC_STRINGS_HPP_

#include <array>
#include <cstddef>
#include <string_view>

namespace forfun::isomorphic_strings {

/// @pre @p str_a and @p str_a are non-empty and are equal in length and contain
/// only ASCII chars.
// NOLINTNEXTLINE(bugprone-easily-swappable-parameters)
constexpr auto is_isomorphic(
    std::string_view const str_a, std::string_view const str_b
) noexcept -> bool
{
    using ValueType = std::string_view::value_type;

    static constexpr std::size_t const dict_size{128};

    constexpr auto to_index{
        [] [[nodiscard]] (
            std::string_view::value_type const chr
        ) constexpr noexcept -> std::size_t {
            return static_cast<std::size_t>(static_cast<unsigned char>(chr));
        }
    };

    std::array<ValueType, dict_size> dict_a{};
    std::array<ValueType, dict_size> dict_b{};

    // NOLINTBEGIN(cppcoreguidelines-pro-bounds-avoid-unchecked-container-access,cppcoreguidelines-pro-bounds-constant-array-index)

    dict_a[to_index(str_a.front())] = str_a.front();
    dict_b[to_index(str_b.front())] = str_a.front();

    for (std::size_t i{1}; i < str_a.size(); ++i)
    {
        if (dict_a[to_index(str_a[i])] != dict_b[to_index(str_b[i])])
        {
            return false;
        }

        dict_a[to_index(str_a[i])] = str_a[i];
        dict_b[to_index(str_b[i])] = str_a[i];
    }

    // NOLINTEND(cppcoreguidelines-pro-bounds-avoid-unchecked-container-access,cppcoreguidelines-pro-bounds-constant-array-index)

    return true;
}

} // namespace forfun::isomorphic_strings

#endif // FORFUN_ISOMORPHIC_STRINGS_HPP_
