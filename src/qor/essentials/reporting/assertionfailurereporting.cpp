// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/reporting/assertionfailurereporting.md

#include "src/configuration/configuration.h"
#include <iostream>
#include "iassertionfailurereporting.h"

namespace qor
{
    qor_pp_module_interface(QOR_REPORTING) IAssertionFailureReporting*& AssertionFailureImpl()
    {
        static IAssertionFailureReporting* s_defaultimpl{nullptr};
        return s_defaultimpl;
    }

    void IAssertionFailureReporting::AssertionFailure(const std::string& message)
    {
        if(AssertionFailureImpl())
        {
            AssertionFailureImpl()->AssertionFailure(message);
        }
        else
        {
            std::cout << "Assertion failure: " << message << std::endl;
        }
    }
}//qor
