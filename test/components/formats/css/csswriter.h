// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/test/components/formats/css/csswriter.md

#ifndef QOR_PP_H_TEST_COMPONENTS_FORMATS_CSS_CSSWRITER
#define QOR_PP_H_TEST_COMPONENTS_FORMATS_CSS_CSSWRITER

#include <cstddef>
#include <string>

#include "src/configuration/configuration.h"

#include "src/framework/data/pipeline/pipeline.h"
#include "src/framework/data/pipeline/podbuffer.h"
#include "src/components/data/pipeline/sources/generatorsource/generatorsource.h"
#include "src/components/data/pipeline/sinks/stringsink/stringsink.h"
#include "src/components/data/formats/css/cssgenerator.h"
#include "src/components/data/formats/css/model/stylesheet.h"

//D129 element chain: GeneratorSource<_stylesheet> -> StringSink over one shared
//PODBuffer<byte>, hand-wired in the mime Push shape because Pipeline has no
//Source/Sink ctor for this pair.
class CSSWriter
{
public:

    explicit CSSWriter(size_t bufferSize = 1024) : m_buffer(bufferSize) { }

    std::u32string operator()(qor::data::model::css::Stylesheet* model)
    {
        qor::pipeline::components::GeneratorSource<qor::data::generator::css::_stylesheet> source(m_buffer, model);
        qor::pipeline::components::StringSink sink;

        qor::pipeline::Pipeline parent;
        parent.SetFlowMode(qor::pipeline::Element::FlowMode::Push);

        source.SetParent(&parent);
        sink.SetParent(&parent);

        sink.SetBuffer(&m_buffer);

        source.SetSink(&sink);
        sink.SetSource(&source);

        parent.SetSource(&source);
        parent.SetSink(&sink);

        size_t pumped = 0;
        parent.PumpAll(pumped);

        std::string ascii = sink.GetData();
        std::u32string result;
        result.reserve(ascii.size());
        for(unsigned char ch : ascii)
        {
            result.push_back(static_cast<char32_t>(ch));
        }
        return result;
    }

private:

    qor::pipeline::PODBuffer<qor::byte> m_buffer;
};

#endif//QOR_PP_H_TEST_COMPONENTS_FORMATS_CSS_CSSWRITER
