// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/http/server/httpservicefilter.md

#ifndef QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_SERVICEFILTER
#define QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_SERVICEFILTER

#include "src/framework/data/pipeline/inlinefilter.h"
#include "src/framework/data/pipeline/podbuffer.h"
#include "src/framework/data/pipeline/buffercontext.h"
#include "../scheme.h"
#include "requestparser/nodes/requestnode.h"
#include "requestparser/requesttoken.h"
#include "../request/request.h"
#include "handler/handlerregistry.h"
#include "responsegenerator/responsegenerator.h"

namespace qor { namespace components { namespace protocols { namespace http {

    //Server side protocol filter

    class qor_pp_module_interface_gcc(QOR_HTTP) HTTPFilter : public qor::pipeline::InlineFilter<qor::byte>
    {
    public:

        //The null registry default keeps today's hardcoded dispatch for
        //constructions that register nothing (tests, other protocols).
        qor_pp_module_interface(QOR_HTTP) HTTPFilter(HttpScheme scheme = HttpScheme::Http, size_t itemCount = 16384, ref_of<HTTPHandlerRegistry>::type handlers = ref_of<HTTPHandlerRegistry>::type());
        qor_pp_module_interface(QOR_HTTP) virtual ~HTTPFilter();
        qor_pp_module_interface(QOR_HTTP) virtual size_t WriteAcknowledge(size_t& itemCount) override;

        //Whether the connection should stay open after the last handled
        //request, per RFC 9112 section 9.6.1.1. True until a request asks
        //to close.
        qor_pp_module_interface(QOR_HTTP) virtual bool KeepAlive() const override
        {
            return m_keepAlive;
        }

        //True while a response generator is mid-stream: its body is larger
        //than the sink buffer and more bytes remain to be produced (D76/D77).
        qor_pp_module_interface(QOR_HTTP) virtual bool HasPendingOutput() const override;

        //Run the persisted generator into the next sink buffer window.
        //Returns the bytes placed; clears the generator when complete.
        qor_pp_module_interface(QOR_HTTP) virtual size_t ProducePendingOutput() override;

    private:

        void HandleRequest(ref_of<HTTPRequest>::type Request);
        void GenerateResponse(ref_of<HTTPResponse>::type response);
        void FeedParser();

        pipeline::PODBuffer<uint32_t> m_codeBuffer;
        pipeline::BufferContext<uint32_t> m_codeContext;
        data::Parser m_requestParser;
        bool m_keepAlive{true};
        HttpScheme m_scheme;
        ref_of<HTTPHandlerRegistry>::type m_handlers;
        ref_of<responsegenerator::HTTPResponseGenerator>::type m_generator;
        ref_of<responsegenerator::Context>::type m_genContext;
    };

}}}}//qor::components::protocols::http

#endif//QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_SERVICEFILTER
