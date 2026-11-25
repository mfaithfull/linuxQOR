// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/yaml/yamlwriter.md

#ifndef QOR_PP_H_TEST_YAML_YAMLWRITER
#define QOR_PP_H_TEST_YAML_YAMLWRITER

//The write half of the YAML pipeline. This mirrors the read half in yamlreader.h
//and the JSON writer in jsonwriter.h: a generator state at the source end feeds
//a FileConnector at the sink end through one shared pipeline buffer.
//
//The source end is a GeneratorSource. It owns a Generator, the output Context
//that the generator writes into, and the initial generator state built from the
//model. On each pipeline pull it reserves space in the shared pipeline buffer
//and generates into it, so a model whose text is larger than the buffer is
//still written out completely.
//
//The sink end is a FileConnector, a pipeline::Plug that opens a file and writes
//whatever the buffer holds. Both ends are given the same pipeline::PODBuffer,
//which is what makes the generated text land in the file.

#include "src/framework/data/pipeline/pipeline.h"
#include "src/framework/data/pipeline/podbuffer.h"
#include "src/components/io/pipeline/connectors/fileconnector/fileconnector.h"
#include "src/components/data/pipeline/sources/generatorsource/generatorsource.h"
#include "src/components/protocols/yaml/generator/states/_value.h"
#include "src/components/protocols/yaml/generator/states/_stream.h"
#include "src/components/protocols/yaml/model/value.h"
#include "src/components/protocols/yaml/model/stream.h"

namespace qor {

    //Writes the YAML text form of one model element to a file and returns the
    //number of bytes the pipeline moved. bufferSize is the capacity of the
    //pipeline buffer the source generates into and the sink writes out of.
    //The model pointer is only used to build the initial generator state; the
    //source owns that state and drives it to completion.
    template< class YAMLPartStateT, class YAMLModelTypeT >
    class YAMLPartWriter
    {
    public:

        YAMLPartWriter(size_t bufferSize) : m_buffer(bufferSize){ }

        size_t operator()(const qor::io::filesystem::Index& outFile, YAMLModelTypeT* model)
        {
            //WriteOnly with no mode flags leaves the platform to open the file
            //with CREATE_ALWAYS, so a missing file is created and an existing
            //one is truncated before anything is written to it.
            qor::io::components::FileConnector sinkConnector(outFile, m_buffer, qor::io::OpenFor::WriteOnly, qor::io::WithFlags::None);
            qor::pipeline::components::GeneratorSource<YAMLPartStateT> source(m_buffer, model);
            size_t dataSize = 0;
            qor::pipeline::Pipeline(source, sinkConnector, qor::pipeline::Element::FlowMode::Push).Connect().PumpAll(dataSize);
            return dataSize;
        }

        //The buffer both ends of the pipeline share.
        const qor::pipeline::Buffer& Buffer()
        {
            return m_buffer;
        }

    private:

        qor::pipeline::PODBuffer<byte> m_buffer;
    };

    //The writer for a standalone value model, which routes to whichever state
    //writes the value it holds.
    typedef YAMLPartWriter<qor::protocols::generator::yaml::_value, qor::protocols::model::yaml::Value> YAMLValueWriter;

    //The top level writer. It writes the YAML text for a value model to a file.
    class YAMLWriter
    {
    public:

        size_t operator()(const qor::io::filesystem::Index& outFile, qor::protocols::model::yaml::Value* value)
        {
            YAMLValueWriter writer(1024);
            return writer(outFile, value);
        }
    };

    //The writer for a whole stream model, which drives each document through
    //the document state.
    class YAMLStreamWriter
    {
    public:

        size_t operator()(const qor::io::filesystem::Index& outFile, qor::protocols::model::yaml::Stream* stream)
        {
            YAMLPartWriter<qor::protocols::generator::yaml::_stream, qor::protocols::model::yaml::Stream> writer(1024);
            return writer(outFile, stream);
        }
    };

}//qor

#endif//QOR_PP_H_TEST_YAML_YAMLWRITER
