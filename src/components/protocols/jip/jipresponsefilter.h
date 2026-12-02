// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/jip/jipresponsefilter.md

#ifndef QOR_PP_H_COMPONENTS_PROTOCOLS_JIP_RESPONSEFILTER
#define QOR_PP_H_COMPONENTS_PROTOCOLS_JIP_RESPONSEFILTER

#include "src/framework/data/pipeline/inlinefilter.h"
#include "src/framework/data/pipeline/podbuffer.h"
#include "src/framework/data/pipeline/buffercontext.h"
#include "src/components/data/parser/parser.h"
#include "jipresponse.h"

namespace qor { namespace components { namespace protocols { namespace jip {

    //Client side protocol filter

    class qor_pp_module_interface_gcc(QOR_JIP) JipResponseFilter : public qor::pipeline::InlineFilter<qor::byte>
    {
    public:

        qor_pp_module_interface(QOR_JIP) JipResponseFilter(size_t itemCount = 16384);
        qor_pp_module_interface(QOR_JIP) virtual ~JipResponseFilter();
        qor_pp_module_interface(QOR_JIP) virtual size_t WriteAcknowledge(size_t& itemCount) override;

        //Test hook and future facade seam: the response object built from the
        //last JSON value parsed off the stream, null until the first one
        //completes.
        qor_pp_module_interface(QOR_JIP) ref_of<JipResponse>::type GetLastResponse() const
        {
            return m_lastResponse;
        }

        //True once at least one complete JSON value has been parsed.
        qor_pp_module_interface(QOR_JIP) bool IsComplete() const
        {
            return m_complete;
        }

    private:

        void FeedParser();

        pipeline::PODBuffer<uint32_t> m_codeBuffer;
        pipeline::BufferContext<uint32_t> m_codeContext;
        data::Parser m_responseParser;
        ref_of<JipResponse>::type m_lastResponse;
        bool m_complete{false};
    };

}}}}//qor::components::protocols::jip

#endif//QOR_PP_H_COMPONENTS_PROTOCOLS_JIP_RESPONSEFILTER
