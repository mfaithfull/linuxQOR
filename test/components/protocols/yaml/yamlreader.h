// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_TEST_COMPONENTS_PROTOCOLS_YAML_YAMLREADER
#define QOR_PP_H_TEST_COMPONENTS_PROTOCOLS_YAML_YAMLREADER

#include "src/framework/data/pipeline/pipeline.h"
#include "src/components/data/parser/parser.h"
#include "src/components/data/parser/node.h"
#include "src/components/data/pipeline/sinks/parsersink/parsersink.h"
#include "src/components/data/pipeline/filters/unicodetextfilter/textfilter.h"
#include "src/components/io/pipeline/connectors/fileconnector/fileconnector.h"
#include "src/components/protocols/yaml/parser/states/_4/value.h"
#include "src/components/protocols/yaml/parser/nodes/value.h"
#include "src/components/protocols/yaml/model/value.h"
#include "src/qor/flyers/log/defaultloghandler.h"

//YAML equivalent of JSONPartReader/JSONReader in test/components/formats/json.
//Pipeline: FileConnector -> UnicodeTextFilter -> ParserSink<qor::protocols::yaml::value>.
//Unlike the JSON readers this one reports failure instead of assuming it: the
//yaml_gap_*.yaml fixtures deliberately exercise grammar the parser does not
//implement yet, so a failed parse is data, not a crash. The parser's internal
//error latch (Parser::IsInError) is never cleared by ParserSink::Reset, so a
//reader instance must be used for exactly one document.
class YAMLDocumentReader
{
public:

    enum class Status
    {
        parsed,     //a complete document node was produced
        error,      //the parser latched an error part-way through
        no_node,    //no node at all: the initial state rejected the input
        wrong_node, //a node was produced but not a document value node
        no_data     //the file produced no pumpable data
    };

    struct Result
    {
        Status m_status{ Status::no_data };
        qor::ref_of< qor::protocols::model::yaml::Value >::type m_model;
    };

    YAMLDocumentReader() : m_filter(), m_sink(m_filter){ }

    Result TryParse(const qor::io::filesystem::Index& inFile)
    {
        Result result;
        try
        {
            m_filter.Reset(128,128);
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
                auto finalNode = m_sink.Parser().PopNode();
                if(finalNode.IsNull())
                {
                    result.m_status = Status::no_node;
                }
                else if(finalNode->GetToken() != static_cast<uint64_t>(qor::protocols::yaml::yamlToken::value))
                {
                    result.m_status = Status::wrong_node;
                }
                else
                {
                    result.m_model = finalNode.AsRef< qor::protocols::yaml::ValueNode >()->GetObject();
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
