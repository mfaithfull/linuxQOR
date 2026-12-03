// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/framework/parallel/taskengine/itaskflow.md

#ifndef QOR_PP_H_TASKFLOW_INTERFACE
#define QOR_PP_H_TASKFLOW_INTERFACE

#include <functional>

namespace qor{ namespace taskengine{

    //Base abstract interface for all workflows
    class ITaskFlow
    {
    public:

        ITaskFlow() = default;
        virtual ~ITaskFlow() = default;

        virtual std::function<bool(void)> NextTask() = 0;
    };

}}//qor::taskengine

#endif//QOR_PP_H_TASKFLOW_INTERFACE
