// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/http/client/responsesink/sink.md

#ifndef QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_RESPONSESINK
#define QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_RESPONSESINK

#include <string>
#include "src/qor/essentials/current/currentthread.h"
#include "src/qor/memory/reference/newref.h"
#include "src/framework/data/pipeline/sink.h"
#include "src/framework/data/pipeline/podbuffer.h"
#include "src/components/data/parser/parser.h"
#include "src/components/data/parser/context.h"
#include "../../response/response.h"
#include "../responseparser/responseparser.h"

namespace qor { namespace components { namespace protocols { namespace http {

    class qor_pp_module_interface(QOR_HTTP) HTTPSink : public pipeline::Sink
    {
    public:

        HTTPSink();
        virtual ~HTTPSink() = default;

        virtual pipeline::FlowState Write(size_t& unitsWritten, size_t unitsToWrite = 1) override;
        ref_of<HTTPResponse>::type GetResponse();
        bool IsComplete() const;
        bool IsInError();
        //Re-arm for the next response on a kept-alive connection (D65).
        void Reset();

    protected:

        virtual size_t WriteBytes(byte* data, size_t bytesToWrite) override;

    private:

        void ExtractResponse();
        //Derive the response's persistence from the parsed version and
        //Connection header so the facade can act on response->KeepAlive().
        void ApplyKeepAlive();

        pipeline::PODBuffer<uint32_t> m_codeBuffer;
        data::parser::CodePointContext m_context;
        data::Parser m_parser;
        ref_of<HTTPResponse>::type m_response;
        bool m_parseDone{false};
        bool m_haveResponse{false};
    };

}}}}//qor::components::protocols::http

#endif//QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_RESPONSESINK
