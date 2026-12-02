// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/jip/jipservicefilter.md

#ifndef QOR_PP_H_COMPONENTS_PROTOCOLS_JIP_SERVICEFILTER
#define QOR_PP_H_COMPONENTS_PROTOCOLS_JIP_SERVICEFILTER

#include "src/framework/data/pipeline/inlinefilter.h"
#include "src/framework/data/pipeline/podbuffer.h"
#include "src/framework/data/pipeline/buffercontext.h"
#include "src/components/io/generator/generator.h"
#include "src/components/io/generator/context.h"
#include "src/components/data/formats/json/model/array.h"
#include "src/components/data/formats/json/model/object.h"
#include "jiprequest.h"
#include "jiprequestnode.h"
#include "jipresponse.h"
#include "jipmethodregistry.h"

namespace qor { namespace components { namespace protocols { namespace jip {

    //Server side protocol filter

    class qor_pp_module_interface_gcc(QOR_JIP) JipServiceFilter : public qor::pipeline::InlineFilter<qor::byte>
    {
    public:

        //The null registry default keeps dispatch answering -32601 for
        //constructions that register nothing.
        qor_pp_module_interface(QOR_JIP) JipServiceFilter(size_t itemCount = 16384, ref_of<JipMethodRegistry>::type handlers = ref_of<JipMethodRegistry>::type());
        qor_pp_module_interface(QOR_JIP) virtual ~JipServiceFilter();
        qor_pp_module_interface(QOR_JIP) virtual size_t WriteAcknowledge(size_t& itemCount) override;

        //False once a parse error has been answered with -32700: the stream
        //has no discoverable boundary past the error (D91), so the session
        //closes the connection once the response drains.
        qor_pp_module_interface(QOR_JIP) virtual bool KeepAlive() const override
        {
            return m_keepAlive;
        }

        //D76/D77: a response larger than the sink buffer streams across pumps.
        qor_pp_module_interface(QOR_JIP) virtual bool HasPendingOutput() const override
        {
            return m_generator.IsNotNull();
        }
        qor_pp_module_interface(QOR_JIP) virtual size_t ProducePendingOutput() override;

        //Test hook: the request object built from the last JSON value parsed
        //off the stream.
        qor_pp_module_interface(QOR_JIP) ref_of<JipRequest>::type GetLastRequest() const
        {
            return m_lastRequest;
        }

    private:

        void HandleRequest(ref_of<JipRequest>::type Request);
        ref_of<JipResponse>::type DispatchRequest(ref_of<JipRequest>::type Request, qor::data::model::json::Object& RequestObject);
        void HandleBatch(qor::data::model::json::Array& BatchArray);
        void SetError(ref_of<JipResponse>::type Response, int Code, const char* Message, qor::data::model::json::Value* IdValue);
        void EmitParseError();
        void GenerateResponse(ref_of<JipResponse>::type Response);
        void FeedParser();

        pipeline::PODBuffer<uint32_t> m_codeBuffer;
        pipeline::BufferContext<uint32_t> m_codeContext;
        data::Parser m_requestParser;
        bool m_keepAlive{true};
        ref_of<JipMethodRegistry>::type m_handlers;
        ref_of<JipRequest>::type m_lastRequest;
        ref_of<qor::components::generator::Generator>::type m_generator;
        ref_of<qor::components::generator::Context>::type m_genContext;
    };

}}}}//qor::components::protocols::jip

#endif//QOR_PP_H_COMPONENTS_PROTOCOLS_JIP_SERVICEFILTER
