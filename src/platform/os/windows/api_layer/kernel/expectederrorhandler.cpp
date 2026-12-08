// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/platform/os/windows/api_layer/kernel/expectederrorhandler.md

#include "src/configuration/configuration.h"

#include <string>
#include <format>

#include "expectederrorhandler.h"
#include "src/qor/flyers/error/error.h"
//Windows specific headers must be last to prevent contaminating generic headers with Windows specific types and definitions
#include "kernel32.h" //kernel32.h must be the first windows header as it's the primary inclusion point for windows.h
#include "../returncheck.h"
#include "../library.h"

namespace qor { namespace win { namespace api {

    bool Win32ExpectedErrorHandler::Handle(const qor::ErrorBase& /*error*/)
    {
        DWORD winError = ::GetLastError();

        if(winError == m_ExpectedError)
        {
            return true;
        }
        return false;
    }

}}}//qor::win::api