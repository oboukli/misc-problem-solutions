// Copyright (c) Omar Boukli-Hacene. All rights reserved.
// Distributed under an MIT-style license that can be
// found in the LICENSE file.

// SPDX-License-Identifier: MIT

#ifndef FORFUN_COMMON_CPLUSPLUS_HPP_
#define FORFUN_COMMON_CPLUSPLUS_HPP_

#if defined(_MSVC_LANG) && _MSVC_LANG > __cplusplus
#define FORFUN_CPLUSPLUS _MSVC_LANG
#else
#define FORFUN_CPLUSPLUS __cplusplus
#endif

#endif // FORFUN_COMMON_CPLUSPLUS_HPP_
