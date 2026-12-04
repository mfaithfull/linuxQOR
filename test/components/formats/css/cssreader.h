// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/test/components/formats/css/cssreader.md

#ifndef QOR_PP_H_TEST_COMPONENTS_FORMATS_CSS_CSSREADER
#define QOR_PP_H_TEST_COMPONENTS_FORMATS_CSS_CSSREADER

#include <cstdint>
#include <string>

#include "src/framework/data/pipeline/pipeline.h"
#include "src/framework/data/pipeline/copyfilter.h"
#include "src/components/data/pipeline/sources/stringsource/stringsource.h"
#include "src/components/data/pipeline/filters/unicodetextfilter/textfilter.h"
#include "src/components/data/formats/css/parser/tokenizerfilter.h"
#include "src/components/data/formats/css/parser/tokensink.h"
#include "src/components/data/formats/css/parser/states/_1/stylesheet.h"
#include "src/components/data/formats/css/parser/nodes/stylesheet.h"

namespace
{
    //UTF-8 encode (1-4 byte sequences) so the UnicodeTextFilter lead-byte
    //handlers see the same octets a file source would deliver.
    std::string ToUtf8(const std::u32string& text)
    {
        std::string utf8;
        for(char32_t ch : text)
        {
            uint32_t codePoint = static_cast<uint32_t>(ch);
            if(codePoint < 0x80)
            {
                utf8.push_back(static_cast<char>(codePoint));
            }
            else if(codePoint < 0x800)
            {
                utf8.push_back(static_cast<char>(0xC0 | (codePoint >> 6)));
                utf8.push_back(static_cast<char>(0x80 | (codePoint & 0x3F)));
            }
            else if(codePoint < 0x10000)
            {
                utf8.push_back(static_cast<char>(0xE0 | (codePoint >> 12)));
                utf8.push_back(static_cast<char>(0x80 | ((codePoint >> 6) & 0x3F)));
                utf8.push_back(static_cast<char>(0x80 | (codePoint & 0x3F)));
            }
            else
            {
                utf8.push_back(static_cast<char>(0xF0 | (codePoint >> 18)));
                utf8.push_back(static_cast<char>(0x80 | ((codePoint >> 12) & 0x3F)));
                utf8.push_back(static_cast<char>(0x80 | ((codePoint >> 6) & 0x3F)));
                utf8.push_back(static_cast<char>(0x80 | (codePoint & 0x3F)));
            }
        }
        return utf8;
    }
}

//D128 element chain: StringSource -> UnicodeTextFilter -> CopyFilter ->
//CssTokenizerFilter -> ParserTokenSink<stylesheet>, mime step-1 Push wiring.
class CSSReader
{
public:

    CSSReader() : m_textFilter(), m_tokenFilter(), m_copy(), m_sink(m_tokenFilter) { }

    qor::ref_of<qor::data::model::css::Stylesheet>::type operator()(const std::u32string& css)
    {
        m_textFilter.Reset(128,128);
        m_tokenFilter.Reset(128,128);
        m_sink.Reset();

        std::string utf8 = ToUtf8(css);

        qor::pipeline::Pipeline parent;
        parent.SetFlowMode(qor::pipeline::Element::FlowMode::Push);

        qor::pipeline::components::StringSource source;
        source.SetParent(&parent);
        source.SetBuffer(&m_textFilter);
        source.SetData(utf8);

        m_copy.SetParent(&parent);
        m_copy.SetSource(&source);
        m_copy.SetSink(&m_sink);

        //upper bound in the copy filter's input units (code points); the byte
        //count over-pumps harmlessly because EOS propagation ends the flow.
        size_t pumped = 0;
        m_copy.Pump(pumped, utf8.size());

        m_sink.Parser().FinalParse();
        return m_sink.Parser().PopNode().AsRef<qor::data::parser::css::StylesheetNode>()->GetObject();
    }

private:

    qor::text::components::UnicodeTextFilter m_textFilter;
    qor::data::parser::css::CssTokenizerFilter m_tokenFilter;
    qor::pipeline::CopyFilter m_copy;
    qor::data::parser::css::ParserTokenSink<qor::data::parser::css::stylesheet> m_sink;
};

#endif//QOR_PP_H_TEST_COMPONENTS_FORMATS_CSS_CSSREADER
