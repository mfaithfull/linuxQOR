// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/flyers/interception/parameters/checkedparam.md

#ifndef QOR_PP_H_INTERCEPTION_CHECKED_PARAMETER
#define QOR_PP_H_INTERCEPTION_CHECKED_PARAMETER

#include <type_traits>

#include "paramregister.h"
#include "checks/nocheck.h"

namespace qor {

    template< int Index, class T, class Check = NoCheck >
    class CheckedParam : public ParamRegister
    {
    public:

        typedef CheckedParam< Index, T, Check > type;

        CheckedParam(T param) : ParamRegister(Index, &m_Param), m_Param(param)
        {
            if constexpr ( !std::is_same_v< Check, NoCheck > )
            {
                FunctionContextLock fcl;
                dynamic_cast<CallContext*>(fcl.CallContextPtr())->QueueCheck(this, &RunCheck);
            }
        }

        operator T()
        {
            return m_Param;
        }

        T& operator &()
        {
            return m_Param;
        }

        T* operator ->()
        {
            return &m_Param;
        }

    private:

        static void RunCheck(void* pCheckable)
        {
            CheckedParam< Index, T, Check >* pChecked = static_cast< CheckedParam< Index, T, Check >* >(pCheckable);
            Check::Check(pChecked->m_Param);
        }

    protected:

        T m_Param;
    };

}//qor

#endif//QOR_PP_H_INTERCEPTION_CHECKED_PARAMETER