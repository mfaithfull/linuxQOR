// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/flyers/error/fatal.md

#include "src/configuration/configuration.h"
#include "error.h"
#include "handler.h"

namespace qor{

    Fatal::Fatal(const std::string& message) : ErrorBase(message, Severity::Fatal_Error){ }

    Fatal::Fatal(const Fatal& src) : ErrorBase(src) { }

    Fatal::~Fatal() noexcept {}
    
    Fatal& Fatal::operator = (const Fatal& src)
    {
        ErrorBase::operator = (src);
        return *this;
    }
    
    void Fatal::Handle()
    {
        auto fatalHandler = new_ref< IssueHandler<Fatal> >();
        if(fatalHandler.IsNotNull())
        {
            fatalHandler->Handle(*this);                    //Fatal errors are handled but always fail to Resolve
            Resolve(false);
        }
        else
        {
            auto handler = new_ref< IssueHandler<ErrorBase> >();
            if(handler.IsNotNull())
            {
                handler->Handle(*this);
            }
            Resolve(false);
        }
    }
        
    void Fatal::Escalate() const
    {
        //Pause before we quit to allow other threads that may be logging to catch up or clean up
        CurrentThread::GetCurrent().Sleep(2000);    
        std::terminate();
    }
    
    void Fatal::Ignore() const
    {
        Escalate();             //Can't ignore fatal issues.
    }

}//qor
