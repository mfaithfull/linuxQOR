// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/api_layer/kernel/expectederrorhandler.md

#ifndef QOR_PP_H_OS_WINDOWS_API_KERNEL_EXPECTEDERRORHANDLER
#define QOR_PP_H_OS_WINDOWS_API_KERNEL_EXPECTEDERRORHANDLER

#include "src/qor/flyers/error/defaulterrorhandler.h"

namespace qor { namespace win { namespace api {

    class qor_pp_module_interface(QOR_WINAPI) Win32ExpectedErrorHandler : public qor::IssueHandler<qor::ErrorBase>
    {
    public:

        Win32ExpectedErrorHandler(unsigned long expectedError) : m_ExpectedError(expectedError) {}

        virtual bool Handle(const qor::ErrorBase& error);

    private:
        unsigned long m_ExpectedError;
    };

}}}//qor::win::api

#endif//QOR_PP_H_OS_WINDOWS_API_KERNEL_EXPECTEDERRORHANDLER