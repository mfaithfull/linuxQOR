// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/flyers/interception/callcontext.md

#ifndef QOR_PP_H_CALLCONTEXT
#define QOR_PP_H_CALLCONTEXT

#include <map>
#include <vector>

#include "icallcontext.h"

namespace qor {

    class ParameterBase
	{
	public:

		inline void Clear(void)
		{
			m_p = nullptr;
		}

		void* m_p{nullptr};
	};

    struct QueuedCheck
    {
        void* m_pCheckable{nullptr};
        void (*m_pRun)(void*){nullptr};
    };

    class qor_pp_module_interface_gcc(QOR_INTERCEPTION) CallContext : public ICallContext
    {
    public:

        template< class T >
        class ParameterPass : public ParameterBase
        {
        public:

            ParameterPass(T& t) : ParameterBase()
			{
				m_p = &t;//Capture the parameter address on construction
			}

			ParameterPass(const ParameterBase& src) : ParameterBase(src){}

			ParameterPass(const ParameterPass& src) : ParameterBase(src){}

			ParameterPass& operator = (const ParameterPass& src)
			{
				ParameterBase::operator=(src);
				return *this;
			}

			virtual ~ParameterPass() = default;

			T& ParamterRef() 	//Access to the parameter reference
			{
				return *(reinterpret_cast<T*>(m_p));
			}
        };

        template< typename T > qor_pp_forceinline void Register(int index, T& t)
        {
            ParameterPass< T > paramt( t );
            OutOfLineRegistration( index, paramt );
        }

        template< typename T > qor_pp_forceinline void RegisterReturn(T& t)
        {
            ParameterPass< T > ReturnValue( t );
            m_ReturnValue = ReturnValue;
        }

        qor_pp_module_interface(QOR_INTERCEPTION) virtual void CallMade(IFunctionContext*) override;
        qor_pp_module_interface(QOR_INTERCEPTION) virtual void CallCompleted() override;
        qor_pp_module_interface(QOR_INTERCEPTION) virtual void OnReturnAssignment() override;
        qor_pp_module_interface(QOR_INTERCEPTION) virtual void OnReturn() override;

		qor_pp_module_interface(QOR_INTERCEPTION) const std::map<int, ParameterBase>& Parameters();		//Access to the registered parameters by declared index
		qor_pp_module_interface(QOR_INTERCEPTION) ParameterBase* ReturnValue();							//Access to the return value

		qor_pp_module_interface(QOR_INTERCEPTION) void QueueCheck(void* pCheckable, void (*pRun)(void*));
		qor_pp_module_interface(QOR_INTERCEPTION) void RunQueuedChecks();

		qor_pp_module_interface(QOR_INTERCEPTION) void qor_pp_noinline OutOfLineRegistration(int index, ParameterBase& Param);

		std::map<int, ParameterBase> m_parameters;
		std::vector< QueuedCheck > m_queuedChecks;
		ParameterBase m_ReturnValue;							//Return value

    };
}//qor

#endif//QOR_PP_H_CALLCONTEXT
