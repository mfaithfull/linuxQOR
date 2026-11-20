// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_COMPONENTS_PIPELINE_SINKS_DESERIALIZER
#define QOR_PP_H_COMPONENTS_PIPELINE_SINKS_DESERIALIZER

#include <string>
#include "src/framework/data/pipeline/sink.h"
#include "src/components/io/deserializer/deserializer.h"
#include "src/components/io/deserializer/context.h"

namespace qor{ namespace pipeline{ namespace components{

    class qor_pp_module_interface(QOR_DESERIALSINK) BaseDeserializerSink : public pipeline::Sink
    {
    public:

        BaseDeserializerSink();
        virtual ~BaseDeserializerSink() = default;

        virtual pipeline::FlowState Write(size_t& unitsWritten, size_t unitsToWrite = 1 );

        qor::components::serial::Deserializer& Deserializer()
        {
            return m_deserializer;
        }

    protected:

        pipeline::FlowState Pull(size_t& unitsWritten, size_t unitsToWrite);
        pipeline::FlowState Push(size_t& unitsWritten, size_t unitsToWrite);
        virtual size_t Read(byte* data, size_t bytesToParse) = 0;

        ref_of<qor::components::serial::Context>::type m_context;
        qor::components::serial::Deserializer m_deserializer;
    };

    template<class TObjectState>
    class DeserializerSink : public BaseDeserializerSink
    {
    public:

        DeserializerSink() : BaseDeserializerSink(), m_objectState(new_ref<TObjectState>(&m_deserializer))
        {
            m_deserializer.SetInitialState(m_objectState);
        }

        DeserializerSink(const pipeline::Buffer& buffer) : DeserializerSink()
        {
            SetBuffer(buffer);
        }

        virtual ~DeserializerSink() = default;

        ref_of<TObjectState>::type GetObject()
        {
            return m_objectState;
        }

    protected:

        ref_of<TObjectState>::type m_objectState;

        virtual size_t Read(byte* data, size_t bytesToParse)
        {
            m_context->SetData(data, bytesToParse);
            m_deserializer.Read();
            return m_context->GetPosition();
        }
    };

}}}//qor::pipeline::components

#endif//QOR_PP_H_COMPONENTS_PIPELINE_SINKS_DESERIALIZER
