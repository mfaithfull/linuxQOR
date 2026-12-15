// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/current/detail/threadcontext.md

#ifndef QOR_PP_H_FRAMEWORK_THREADCONTEXT
#define QOR_PP_H_FRAMEWORK_THREADCONTEXT

#include <thread>
#include <vector>

#include "src/platform/compiler/compiler.h"
#include "src/qor/flyers/interception/ifunctioncontext.h"
#include "src/qor/essentials/current/detail/flyermap.h"

namespace qor{ namespace detail{

	//Additional state for QOR threads beyond what std library threads provide
	//Per thread state is only created if it's used via the CurrentThread thread-singleton
    class qor_pp_module_interface(QOR_CURRENT) ThreadContext final
    {
    public:

        ThreadContext();
		~ThreadContext();

		IFunctionContext* RegisterFunctionContext(IFunctionContext* fContext);
		void UnregisterFunctionContext(IFunctionContext* fContext, IFunctionContext* parent);
		FlyerMap& GetFlyerMap(void);
		IFunctionContext* FunctionContext();

    private:

        IFunctionContext* m_RootContext{nullptr};
        IFunctionContext* m_CurrentContext{nullptr};
        FlyerMap m_FlyerMap;

		ThreadContext(const ThreadContext & src) = delete;
		ThreadContext& operator=(ThreadContext const& src) = delete;
    };

}}//qor::detail

#endif//QOR_PP_H_FRAMEWORK_THREADCONTEXT
