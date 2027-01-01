// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/qor/flyers/error/defaulterrorhandler.md

#ifndef QOR_PP_H_ERROR_DEFAULTHANDLER
#define QOR_PP_H_ERROR_DEFAULTHANDLER

#include "src/platform/compiler/compiler.h"
#include "src/qor/flyers/error/error.h"
#include "src/qor/flyers/error/handler.h"

namespace qor{ 

    class qor_pp_module_interface_gcc(QOR_ERROR) DefaultErrorHandler : public qor::IssueHandler<qor::ErrorBase>
    {
    public:
        
        qor_pp_module_interface(QOR_ERROR) virtual bool Handle(const qor::ErrorBase& error);
    };

}//qor

#endif//QOR_PP_H_ERROR_DEFAULTHANDLER