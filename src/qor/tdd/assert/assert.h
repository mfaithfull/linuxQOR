// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/tdd/assert/assert.md

//Derived from assertcc
//Copyright 2021 Sean Nash
//under BSD 3 clause license

#ifndef QOR_PP_H_ASSERT
#define QOR_PP_H_ASSERT

#include <array>
#include <deque>
#include <forward_list>
#include <initializer_list>
#include <list>
#include <sstream>
#include <stack>
#include <string>
#include <type_traits>
#include <utility>
#include <complex>
#include <vector>
#include <optional>
#include <map>
#include <unordered_map>
#include <set>
#include <unordered_set>
#include <queue>

#include "adl.h"
#include "subject/boolsubject.h"
#include "subject/complexsubject.h"
#include "subject/floatingsubject.h"
#include "subject/genericsubject.h"
#include "subject/integralsubject.h"
#include "subject/iteratorssubject.h"
#include "subject/mapsubject.h"
#include "subject/multimapsubject.h"
#include "subject/optionalsubject.h"
#include "subject/pointersubject.h"
#include "subject/priorityqueuesubject.h"
#include "subject/setsubject.h"
#include "subject/sharedptrsubject.h"
#include "subject/spansubject.h"
#include "subject/stacksubject.h"
#include "subject/stringsubject.h"
#include "subject/stringviewsubject.h"
#include "subject/uniqueptrsubject.h"
#include "subject/weakptrsubject.h"
#include "../test/test.h"

#define qor_pp_assert_that(x) qor::assert::assert_that_internal(qor::assert::Adl(), true, __FILE__, __LINE__, x)
#define qor_pp_expect_that(x) qor::assert::assert_that_internal(qor::assert::Adl(), false, __FILE__, __LINE__, x)

namespace qor{ namespace assert{

    template <typename T, typename ::std::enable_if<::std::is_same<T, bool>::value>::type* = nullptr>
    auto assert_that_internal([[maybe_unused]]Adl dummy, bool failOnError, const char* file, int line, T v) 
    {
        return subject::BoolSubject(failOnError, file, line, v);
    }

    template <typename T,
            typename std::enable_if<!std::is_same<T, bool>::value>::type* = nullptr,
            typename std::enable_if<std::is_integral<T>::value>::type* = nullptr>
    auto assert_that_internal([[maybe_unused]]Adl dummy, bool failOnError, const char* file, int line, T v) 
    {
        return subject::IntegralSubject<T>(failOnError, file, line, v);
    }

    template <typename T>
    auto assert_that_internal([[maybe_unused]]Adl dummy, bool failOnError, const char* file, int line, std::complex<T> v) 
    {
        return subject::ComplexSubject(failOnError, file, line, v);
    }

    template <typename T, typename std::enable_if<std::is_floating_point<T>::value, T>::type* = nullptr>
    auto assert_that_internal([[maybe_unused]]Adl dummy, bool failOnError, const char* file, int line, T v) 
    {
        return subject::FloatingSubject<T>(failOnError, file, line, v);
    }

    template <typename T, size_t N>
    auto assert_that_internal([[maybe_unused]]Adl dummy, bool failOnError, const char* file, int line, std::array<T, N>& v) 
    {
        return subject::IteratorsSubject(failOnError, file, line, v.cbegin(), v.cend());
    }

    template <typename T, typename A>
    auto assert_that_internal([[maybe_unused]]Adl dummy, bool failOnError, const char* file, int line, std::vector<T, A>& v) 
    {
        return subject::IteratorsSubject(failOnError, file, line, v.cbegin(), v.cend());
    }

    template <typename T, typename A>
    auto assert_that_internal([[maybe_unused]]Adl dummy, bool failOnError, const char* file, int line, std::list<T, A>& v) 
    {
        return subject::IteratorsSubject(failOnError, file, line, v.cbegin(), v.cend());
    }

    template <typename T, typename A>
    auto assert_that_internal([[maybe_unused]]Adl dummy, bool failOnError, const char* file, int line, std::deque<T, A>& v) 
    {
        return subject::IteratorsSubject(failOnError, file, line, v.cbegin(), v.cend());
    }

    template <typename T, typename A>
    auto assert_that_internal([[maybe_unused]]Adl dummy, bool failOnError, const char* file, int line, std::forward_list<T, A>& v) 
    {
        return subject::IteratorsSubject(failOnError, file, line, v.cbegin(), v.cend());
    }

    template <typename T>
    auto assert_that_internal([[maybe_unused]]Adl dummy, bool failOnError, const char* file, int line, std::optional<T> v) 
    {
        return subject::OptionalSubject(failOnError, file, line, v);
    }

    template <typename T, typename std::enable_if<std::is_pointer<T>::value, T>::type* = nullptr>
    auto assert_that_internal([[maybe_unused]]Adl dummy, bool failOnError, const char* file, int line, T v) 
    {
        return subject::PointerSubject<T>(failOnError, file, line, v);
    }

    template <typename T>
    auto assert_that_internal([[maybe_unused]]Adl dummy, bool failOnError, const char* file, int line, std::shared_ptr<T> v) 
    {
        return subject::SharedPtrSubject(failOnError, file, line, v);
    }

    template <typename T, typename Deleter>
    auto assert_that_internal([[maybe_unused]]Adl dummy, bool failOnError, const char* file, int line, std::unique_ptr<T, Deleter>& v) 
    {
        return subject::UniquePtrSubject(failOnError, file, line, v);
    }

    template <typename T>
    auto assert_that_internal([[maybe_unused]]Adl dummy, bool failOnError, const char* file, int line, std::weak_ptr<T>& v) 
    {
        return subject::WeakPtrSubject(failOnError, file, line, v);
    }

    template <typename Key, typename T, typename Compare, typename Allocator>
    auto assert_that_internal([[maybe_unused]]Adl dummy,
                            bool failOnError,
                            const char* file,
                            int line,
                            std::map<Key, T, Compare, Allocator>& v) 
    {
        return subject::MapSubject(failOnError, file, line, v);
    }

    template <typename Key, typename T, typename Hash, typename KeyEqual, typename Allocator>
    auto assert_that_internal([[maybe_unused]]Adl dummy,
                            bool failOnError,
                            const char* file,
                            int line,
                            std::unordered_map<Key, T, Hash, KeyEqual, Allocator>& v) 
    {
        return subject::MapSubject(failOnError, file, line, v);
    }

    template <typename Key, typename T, typename Compare, typename Allocator>
    auto assert_that_internal([[maybe_unused]]Adl dummy,
                            bool failOnError,
                            const char* file,
                            int line,
                            std::multimap<Key, T, Compare, Allocator>& v) 
    {
        return subject::MultiMapSubject(failOnError, file, line, v);
    }

    template <typename Key, typename T, typename Hash, typename KeyEqual, typename Allocator>
    auto assert_that_internal([[maybe_unused]]Adl dummy,
                            bool failOnError,
                            const char* file,
                            int line,
                            std::unordered_multimap<Key, T, Hash, KeyEqual, Allocator>& v) 
    {
        return subject::MultiMapSubject(failOnError, file, line, v);
    }

    template <typename Key, typename Compare, typename Allocator>
    auto assert_that_internal([[maybe_unused]]Adl dummy, bool failOnError, const char* file, int line, std::set<Key, Compare, Allocator>& v) 
    {
        return subject::SetSubject(failOnError, file, line, v);
    }

    template <typename Key, typename Hash, typename KeyEqual, typename Allocator>
    auto assert_that_internal([[maybe_unused]]Adl dummy,
                            bool failOnError,
                            const char* file,
                            int line,
                            std::unordered_set<Key, Hash, KeyEqual, Allocator>& v) 
    {
        return subject::SetSubject(failOnError, file, line, v);
    }

    template <typename CharT, typename Traits>
    auto assert_that_internal([[maybe_unused]]Adl dummy,
                            bool failOnError,
                            const char* file,
                            int line,
                            const std::basic_string<CharT, Traits>& v) 
    {
        return subject::StringSubject(failOnError, file, line, v);
    }

    template <typename CharT, typename Traits>
    auto assert_that_internal([[maybe_unused]]Adl dummy,
                            bool failOnError,
                            const char* file,
                            int line,
                            const std::basic_string_view<CharT, Traits>& v) 
    {
        return subject::StringViewSubject(failOnError, file, line, v);
    }

    template <typename E, typename C>
    auto assert_that_internal([[maybe_unused]]Adl dummy, bool failOnError, const char* file, int line, std::stack<E, C>& v) 
    {
        return subject::StackSubject(failOnError, file, line, v);
    }

    template <typename Type, typename Container, typename Compare>
    auto assert_that_internal([[maybe_unused]]Adl dummy,
                            bool failOnError,
                            const char* file,
                            int line,
                            std::priority_queue<Type, Container, Compare>& v) 
    {
        return subject::PriorityQueueSubject(failOnError, file, line, v);
    }

#if __cpp_lib_span >= 202002L

    template <typename T, std::size_t Extent>
    auto assert_that_internal([[maybe_unused]]Adl dummy, bool failOnError, const char* file, int line, std::span<T, Extent>& v) 
    {
        return subject::SpanSubject(failOnError, file, line, v);
    }

#endif

}}//qor::assert

#endif//QOR_PP_H_ASSERT
