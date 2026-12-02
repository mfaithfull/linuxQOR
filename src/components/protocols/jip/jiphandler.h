// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/jip/jiphandler.md

#ifndef QOR_PP_H_COMPONENTS_PROTOCOLS_JIP_HANDLER
#define QOR_PP_H_COMPONENTS_PROTOCOLS_JIP_HANDLER

#include "src/configuration/configuration.h"
#include "src/qor/memory/reference/reference.h"
#include "src/qor/flyers/error/errorbase.h"
#include "jiprequest.h"
#include "jipresponse.h"

namespace qor { namespace components { namespace protocols { namespace jip {

    //Method-name registered request handler. Concrete handlers are built with
    //new_ref and held in ref_of<IJipHandler>. Handle fills the response model
    //the filter created; framing, validation, dispatch and response
    //generation stay in the filter (D73).

    class qor_pp_module_interface_gcc(QOR_JIP) IJipHandler
    {
    public:

        virtual ~IJipHandler() = default;

        virtual void Handle(ref_of<JipRequest>::type Request, ref_of<JipResponse>::type Response) = 0;
    };

    //D92 signal type: a handler throws this to answer with a specific JSON-RPC
    //error object. Any other exception becomes -32603.

    class qor_pp_module_interface_gcc(QOR_JIP) JipRpcError : public qor::ErrorBase
    {
    public:

        JipRpcError(int code, const char* message)
            : qor::ErrorBase(message, qor::Severity::Continuable_Error),
              m_code(code),
              m_message(message)
        {
        }

        int GetCode() const { return m_code; }
        const char* GetMessage() const { return m_message; }

    private:

        int m_code;
        const char* m_message;
    };

}}}}//qor::components::protocols::jip

#endif//QOR_PP_H_COMPONENTS_PROTOCOLS_JIP_HANDLER
