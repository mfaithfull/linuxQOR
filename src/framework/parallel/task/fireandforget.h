// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/framework/parallel/task/fireandforget.md

#ifndef QOR_PP_H_FRAMEWORK_TASK_FIRE_AND_FORGET
#define QOR_PP_H_FRAMEWORK_TASK_FIRE_AND_FORGET

#include <type_traits>
#include <coroutine>

namespace qor
{
    template<typename T = void>
    class fire_and_forget
    {
    public:
        struct promise_type
        {
            fire_and_forget get_return_object() noexcept { return {}; }
            std::suspend_never initial_suspend() noexcept { return {}; }  // eager start
            std::suspend_never final_suspend() noexcept { return {}; }    // self-destroy
            void return_void() noexcept {}
            void unhandled_exception()
            {
                std::terminate();
            }
        };
    };
}

#endif//QOR_PP_H_FRAMEWORK_TASK_FIRE_AND_FORGET