// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/http/filter.md

#ifndef QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_SERVICEFILTER
#define QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_SERVICEFILTER

#include "src/framework/data/pipeline/inlinefilter.h"
#include "src/framework/data/pipeline/podbuffer.h"
#include "src/framework/data/pipeline/buffercontext.h"
#include "server/requestparser/nodes/requestnode.h"
#include "server/requestparser/requesttoken.h"
#include "request/request.h"
#include "server/responsegenerator/responsegenerator.h"

namespace qor { namespace components { namespace protocols { namespace http {

    //Server side protocol filter

    class qor_pp_module_interface_gcc(QOR_HTTP) HTTPFilter : public qor::pipeline::InlineFilter<qor::byte>
    {
    public:

        qor_pp_module_interface(QOR_HTTP) HTTPFilter(size_t itemCount = 16384);
        qor_pp_module_interface(QOR_HTTP) virtual ~HTTPFilter();
        qor_pp_module_interface(QOR_HTTP) virtual size_t WriteAcknowledge(size_t& itemCount) override;

    private:

        void HandleRequest(ref_of<HTTPRequest>::type Request);
        void FeedParser();

        pipeline::PODBuffer<uint32_t> m_codeBuffer;
        pipeline::BufferContext<uint32_t> m_codeContext;
        data::Parser m_requestParser;
    };

}}}}//qor::components::protocols::http

#endif//QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_SERVICEFILTER
