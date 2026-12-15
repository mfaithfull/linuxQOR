// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/essentials/reporting/errorreporting.md

#include "src/configuration/configuration.h"
#include <iostream>
#include "ierrorreporting.h"

namespace qor
{
    qor_pp_module_interface(QOR_REPORTING) IErrorReporting*& ErrorImpl()
    {
        static IErrorReporting* s_defaultimpl{nullptr};
        return s_defaultimpl;
    }


    IErrorReporting::IErrorReporting() {}

    IErrorReporting::IErrorReporting(const IErrorReporting&) {}

    IErrorReporting& IErrorReporting::operator = (const IErrorReporting&)
    {
        return *this;
    }

    IErrorReporting::~IErrorReporting() noexcept {}

    void IErrorReporting::note(const std::string& message)
    {
        if(ErrorImpl())
        {
            ErrorImpl()->note(message);
        }
        else
        {
            std::cout << message << std::endl;
        }
    }

    void IErrorReporting::warning(const std::string& message)
    {
        if(ErrorImpl())
        {
            ErrorImpl()->warning(message);
        }
        else
        {
            std::cout << message << std::endl;
        }
    }

    void IErrorReporting::continuable(const std::string& message)
    {
        if(ErrorImpl())
        {
            ErrorImpl()->continuable(message);
        }
        else
        {
            std::cout << message << std::endl;
            throw(std::logic_error(message));
        }
    }

    void IErrorReporting::serious(const std::string& message)
    {
        if(ErrorImpl())
        {
            ErrorImpl()->serious(message);
        }
        else
        {
            std::cout << message << std::endl;
            throw(std::logic_error(message));
        }
    }

    void IErrorReporting::fatal(const std::string& message)
    {
        if(ErrorImpl())
        {
            ErrorImpl()->fatal(message);
        }
        else
        {
            std::cout << message << std::endl;
            std::flush(std::cout);
            std::terminate();
        }
    }
}//qor
