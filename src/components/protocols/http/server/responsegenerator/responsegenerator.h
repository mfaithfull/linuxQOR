// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/http/server/responsegenerator/responsegenerator.md

#ifndef QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_RESPONSEGENERATOR
#define QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_RESPONSEGENERATOR

#include <string>
#include "src/qor/essentials/current/currentthread.h"
#include "src/qor/memory/reference/newref.h"
#include "src/framework/app/workflow/workflow.h"
#include "../../response/response.h"
#include "context.h"

namespace qor { namespace components { namespace protocols { namespace http { namespace responsegenerator {

    class qor_pp_module_interface(QOR_HTTP) HTTPResponseGenerator : public Workflow
    {

    public:

        HTTPResponseGenerator(ref_of<Context>::type context);
        virtual ~HTTPResponseGenerator() = default;
        virtual int Run();

        inline Context* GetContext()
        {
            return m_context;
        }

        inline void SetContext(ref_of<Context>::type context)
        {
            m_context = context;
        }

        inline ref_of<HTTPResponse>::type GetResponse()
        {
            return m_response;
        }

        inline void SetResponse(ref_of<HTTPResponse>::type response)
        {
            m_response = response;
        }

    private:

        ref_of<Context>::type m_context;
        ref_of<HTTPResponse>::type m_response;
    };

}}}}}//qor::components::protocols::http::responsegenerator

#endif//QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_RESPONSEGENERATOR
