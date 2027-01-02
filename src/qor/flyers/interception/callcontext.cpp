// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/flyers/interception/callcontext.md

#include "src/configuration/configuration.h"
#include <stdexcept>
#include "callcontext.h"
#include "callinterceptor.h"
#include "src/qor/memory/reference/newref.h"

namespace qor{

	void CallContext::CallMade(IFunctionContext* pCalledContext)
	{
		RunQueuedChecks();

		//Execution has reached the context of the callee
		typename ref_of< CallInterceptor >::type ptrInterceptor = new_ref< CallInterceptor >();
		if (!ptrInterceptor.IsNull())
		{
			ptrInterceptor->CallMade(this, pCalledContext);
		}
	}

	void CallContext::OnReturnAssignment()
	{
		typename ref_of< CallInterceptor >::type ptrInterceptor = new_ref< CallInterceptor >();
		if (!ptrInterceptor.IsNull())
		{
			ptrInterceptor->OnReturnAssignment(this);
		}
	}

	void CallContext::OnReturn()
	{
		typename ref_of< CallInterceptor >::type ptrInterceptor = new_ref< CallInterceptor >();
		if (!ptrInterceptor.IsNull())
		{
			ptrInterceptor->OnReturn(this);
		}
	}

	void CallContext::CallCompleted()
	{
		//Execution of the callee is winding up in preparation for returning
		typename ref_of< CallInterceptor >::type ptrInterceptor = new_ref< CallInterceptor >();
		if (!ptrInterceptor.IsNull())
		{
			ptrInterceptor->CallCompleted(this);
		}
	}

	const std::map<int, ParameterBase>& CallContext::Parameters(void)
	{
		return m_parameters;
	}

	ParameterBase* CallContext::ReturnValue(void)
	{
		return &m_ReturnValue;
	}

	void CallContext::QueueCheck(void* pCheckable, void (*pRun)(void*))
	{
		m_queuedChecks.push_back( QueuedCheck{ pCheckable, pRun } );
	}

	void CallContext::RunQueuedChecks()
	{
		std::vector< QueuedCheck > checks;
		checks.swap( m_queuedChecks );

		for ( const QueuedCheck& check : checks )
		{
			check.m_pRun( check.m_pCheckable );
		}
	}

	void CallContext::OutOfLineRegistration(int index, ParameterBase& Param)
	{
		if ( index < 0 )
		{
			throw std::logic_error("CallContext: parameter index must not be negative");
		}

		if ( !m_parameters.emplace( index, Param ).second )
		{
			throw std::logic_error("CallContext: parameter index is already registered");
		}
	}

}//qor