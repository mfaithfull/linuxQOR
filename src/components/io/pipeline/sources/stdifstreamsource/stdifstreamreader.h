// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_COMPONENTS_PIPELINE_SOURCES_STDIFSTREAMREADER
#define QOR_PP_H_COMPONENTS_PIPELINE_SOURCES_STDIFSTREAMREADER

#include <functional>
#include "src/framework/data/pipeline/pipeline.h"
#include "src/framework/data/pipeline/podbuffer.h"
#include "src/framework/data/pipeline/sink.h"
#include "src/components/io/pipeline/connectors/stdfstreamconnector/stdifstreamconnector.h"
#include "stdifstreamsource.h"

namespace qor{ namespace io{ namespace components{

    class qor_pp_module_interface(QOR_STDIFSTREAMSOURCE) stdifstreamReader : public pipeline::Pipeline
    {
    public:

        typedef size_t(*process_data_func)(byte*, size_t);
        using ProcessDataFn = std::function<size_t(byte*, size_t)>;

        stdifstreamReader();
        stdifstreamReader(const std::string& fileName, size_t bufferByteCapacity = 4096);
        stdifstreamReader(io::filesystem::Index& fileIndex, size_t bufferByteCapacity = 4096);
        virtual ~stdifstreamReader() = default;

        void SetFile(io::filesystem::Index& fileIndex);
        void SetBufferCapacity(size_t itemCount);

        virtual pipeline::FlowState Read(size_t& unitsRead, size_t unitsToRead);
        virtual void ReadAll(size_t& unitsRead, ProcessDataFn&& f);
        std::string Read();

    protected:

        virtual pipeline::FlowState Write(size_t& /*unitsWritten*/, size_t /*unitstoWrite*/ = 1) { return pipeline::FlowState::Error; }
        void Setup();
        bool m_Setup;
        pipeline::ByteBuffer m_buffer;
        stdifstreamConnector m_connector;
        stdifstreamSource source;
        pipeline::NullSink m_sink;
    };

}}}//qor::io::components

#endif//QOR_PP_H_COMPONENTS_PIPELINE_SOURCES_STDIFSTREAMREADER
