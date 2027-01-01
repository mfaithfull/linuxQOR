// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

// Copyright (c) 2016-2024 Antony Polukhin
//
// Distributed under the Boost Software License, Version 1.0. (See accompanying
// file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)

// doc: docs/src/qor/reflection/detail/for_each_field_impl.md

#ifndef QOR_PP_H_REFLECTION_DETAIL_FOREACHFIELDIMPL
#define QOR_PP_H_REFLECTION_DETAIL_FOREACHFIELDIMPL

#pragma once

#include "config.h"

#ifdef qor_pp_refl_has_std_module
import std;
#else
#include <utility>      // metaprogramming stuff
#endif

#include "sequence_tuple.h"
#include "rvalue_t.h"

namespace qor{ namespace reflection { namespace detail {

    template <std::size_t Index>
    using size_t_ = std::integral_constant<std::size_t, Index >;

    template <class T, class F, class I, class = decltype(std::declval<F>()(std::declval<T>(), I{}))>
    constexpr void for_each_field_impl_apply(T&& v, F&& f, I i, long) 
    {
        std::forward<F>(f)(std::forward<T>(v), i);
    }

    template <class T, class F, class I>
    constexpr void for_each_field_impl_apply(T&& v, F&& f, I /*i*/, int) 
    {
        std::forward<F>(f)(std::forward<T>(v));
    }

#if !defined(__cpp_fold_expressions) || __cpp_fold_expressions < 201603
        template <class T, class F, std::size_t... I>
        constexpr void for_each_field_impl(T& t, F&& f, std::index_sequence<I...>, std::false_type /*move_values*/) 
        {
            const int v[] = {0, (
                detail::for_each_field_impl_apply(sequence_tuple::get<I>(t), std::forward<F>(f), size_t_<I>{}, 1L),
                0
            )...};
            (void)v;
        }


        template <class T, class F, std::size_t... I>
        constexpr void for_each_field_impl(T& t, F&& f, std::index_sequence<I...>, std::true_type /*move_values*/) 
        {
            const int v[] = {0, (
                detail::for_each_field_impl_apply(sequence_tuple::get<I>(std::move(t)), std::forward<F>(f), size_t_<I>{}, 1L),
                0
            )...};
            (void)v;
        }
#else
        template <class T, class F, std::size_t... I>
        constexpr void for_each_field_impl(T& t, F&& f, std::index_sequence<I...>, std::false_type /*move_values*/) 
        {
            (detail::for_each_field_impl_apply(sequence_tuple::get<I>(t), std::forward<F>(f), size_t_<I>{}, 1L), ...);
        }

        template <class T, class F, std::size_t... I>
        constexpr void for_each_field_impl(T& t, F&& f, std::index_sequence<I...>, std::true_type /*move_values*/) 
        {
            (detail::for_each_field_impl_apply(sequence_tuple::get<I>(std::move(t)), std::forward<F>(f), size_t_<I>{}, 1L), ...);
        }
#endif

}}}//qor::reflection::detail

#endif//QOR_PP_H_REFLECTION_DETAIL_FOREACHFIELDIMPL
