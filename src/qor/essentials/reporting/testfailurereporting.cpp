// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/reporting/testfailurereporting.md

#include "src/configuration/configuration.h"
#include <iostream>
#include "itestfailurereporting.h"

namespace qor
{
    qor_pp_module_interface(QOR_REPORTING) ITestFailureReporting*& TestFailureImpl()
    {
        static ITestFailureReporting* s_defaultimpl{nullptr};
        return s_defaultimpl;
    }

    void ITestFailureReporting::TestFailure(const std::string& message)
    {
        if(TestFailureImpl())
        {
            TestFailureImpl()->TestFailure(message);
        }
        else
        {
            std::cout << "Test failure: " << message << std::endl;
        }
    }
}//qor
