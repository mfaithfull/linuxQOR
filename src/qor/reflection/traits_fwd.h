// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

// Copyright (c) 2016-2024 Antony Polukhin
//
// Distributed under the Boost Software License, Version 1.0. (See accompanying
// file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)

// doc: docs/src/qor/reflection/traits_fwd.md

#ifndef QOR_PP_H_REFLECTION_TRAITSFWD
#define QOR_PP_H_REFLECTION_TRAITSFWD

#pragma once

#include "detail/config.h"

namespace qor{ namespace reflection {

    qor_pp_refl_begin_module_export

    template<class T, class WhatFor>
    struct is_reflectable;

    qor_pp_refl_end_module_export

}}//qor::reflection

#endif//QOR_PP_H_REFLECTION_TRAITSFWD
