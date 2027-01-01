// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/test/components/protocols/yaml/yamlreader.md

#ifndef QOR_PP_H_TEST_COMPONENTS_PROTOCOLS_YAML_YAMLREADER
#define QOR_PP_H_TEST_COMPONENTS_PROTOCOLS_YAML_YAMLREADER

#include "src/framework/data/pipeline/pipeline.h"
#include "src/components/data/parser/parser.h"
#include "src/components/data/parser/node.h"
#include "src/components/data/pipeline/sinks/parsersink/parsersink.h"
#include "src/components/data/pipeline/filters/unicodetextfilter/textfilter.h"
#include "src/components/io/pipeline/connectors/fileconnector/fileconnector.h"
#include "src/components/protocols/yaml/parser/states/value.h"
#include "src/components/protocols/yaml/parser/nodes/document.h"
#include "src/components/protocols/yaml/model/document.h"
#include "src/qor/flyers/log/defaultloghandler.h"

#include <algorithm>
#include <vector>
#include <filesystem>
#include <string>

//The fixture runners address test/data by a fixed run of "../" from the test
//exe's build directory. That depth assumed the Windows multi-config layout,
//where the exe lands one directory deeper inside a Release/ (or Debug/) folder;
//the Linux single-config build puts the exe one level shallower, so a fixed
//depth overshoots and no fixture is found. Walk up from the current directory
//to the first ancestor that contains test/data instead: this resolves for any
//build layout and platform, falling back to the supplied path if none is found.
inline qor::io::filesystem::Path ResolveTestDataDir(const std::string& fallback)
{
    std::filesystem::path dir = std::filesystem::current_path();
    while(!dir.empty())
    {
        std::filesystem::path candidate = dir / "test" / "data";
        if(std::filesystem::exists(candidate))
        {
            return qor::io::filesystem::Path(candidate.string());
        }
        dir = dir.parent_path();
    }
    return qor::io::filesystem::Path(fallback);
}

//YAML equivalent of JSONPartReader/JSONReader in test/components/formats/json.
//Pipeline: FileConnector -> UnicodeTextFilter -> ParserSink<qor::protocols::yaml::value>.
//Unlike the JSON readers this one reports failure instead of assuming it: the
//fixture set also carries reject cases (tab indentation, unterminated
//quotes, unknown anchors...), so a failed parse is data, not a crash.
//The parser emits one DocumentNode per completed document; the reader pops
//them all and reports the document models in stream order.
class YAMLDocumentReader
{
public:

    enum class Status
    {
        parsed,     //one or more document nodes were produced
        error,      //the parser latched an error part-way through
        no_node,    //no node at all: the initial state rejected the input
        wrong_node, //a node was produced but not a document node
        no_data     //the file produced no pumpable data
    };

    struct Result
    {
        Status m_status{ Status::no_data };
        //Document models in stream order (the DocumentNode payloads).
        std::vector< qor::ref_of< qor::protocols::model::yaml::Document >::type > m_docs;
    };

    YAMLDocumentReader() : m_filter(), m_sink(m_filter){ }

    Result TryParse(const qor::io::filesystem::Index& inFile)
    {
        Result result;
        try
        {
            m_filter.Reset(128,128);
            m_sink.Reset();
            size_t unitsPumped = 0;
            qor::pipeline::Pipeline(
                qor::io::components::FileConnector(inFile, m_filter, qor::io::OpenFor::ReadOnly, qor::io::WithFlags::None),
                m_sink,
                qor::pipeline::Element::Push
            ).Connect().PumpAll(unitsPumped);

            if(unitsPumped > 0 && !m_sink.Parser().IsInError())
            {
                m_sink.Parser().FinalParse();
            }

            if(m_sink.Parser().IsInError())
            {
                result.m_status = Status::error;
            }
            else
            {
                //The framework node stack is LIFO: popping yields the last
                //document first, so reverse for stream order.
                bool wrongNode = false;
                for(;;)
                {
                    auto node = m_sink.Parser().PopNode();
                    if(node.IsNull())
                    {
                        break;
                    }
                    if(node->GetToken() != static_cast<uint64_t>(qor::protocols::yaml::yamlToken::document))
                    {
                        wrongNode = true;
                        continue;
                    }
                    result.m_docs.push_back(node.AsRef< qor::protocols::yaml::DocumentNode >()->GetObject());
                }
                if(wrongNode)
                {
                    result.m_status = Status::wrong_node;
                }
                else if(result.m_docs.empty())
                {
                    result.m_status = Status::no_node;
                }
                else
                {
                    std::reverse(result.m_docs.begin(), result.m_docs.end());
                    result.m_status = Status::parsed;
                }
            }
        }
        catch(const std::exception& exceptionObject)
        {
            qor::log::Debug(std::string("YAML parse exception: ") + exceptionObject.what());
            result.m_status = Status::error;
        }
        catch(...)
        {
            //Framework flyer types (continuable/serious/fatal) are not all
            //std::exception-derived; a rejected document must report error,
            //not abort the fixture run.
            result.m_status = Status::error;
        }
        return result;
    }

private:

    qor::text::components::UnicodeTextFilter m_filter;
    qor::pipeline::components::ParserSink< qor::protocols::yaml::value > m_sink;
};

#endif//QOR_PP_H_TEST_COMPONENTS_PROTOCOLS_YAML_YAMLREADER
