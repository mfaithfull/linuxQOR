// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/text/shaping/mutex.md

#ifndef QOR_PP_H_TEXT_SHAPING_MUTEX
#define QOR_PP_H_TEXT_SHAPING_MUTEX

#include <mutex>

namespace qor{ namespace qb{

    using mutex_t = std::recursive_mutex;

}}

#endif//QOR_PP_H_TEXT_SHAPING_MUTEX