// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/css/cssparse.md

#include "src/configuration/configuration.h"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <string>
#include <utility>
#include <vector>

#include "src/framework/data/pipeline/pipeline.h"
#include "src/framework/data/pipeline/copyfilter.h"
#include "src/framework/data/pipeline/podbuffer.h"
#include "src/components/data/pipeline/sources/stringsource/stringsource.h"
#include "src/components/data/pipeline/sources/generatorsource/generatorsource.h"
#include "src/components/data/pipeline/sinks/stringsink/stringsink.h"
#include "src/components/data/pipeline/filters/unicodetextfilter/textfilter.h"
#include "src/components/data/formats/css/parser/tokenizerfilter.h"
#include "src/components/data/formats/css/parser/tokens.h"
#include "src/components/data/formats/css/parser/tokensink.h"
#include "src/components/data/formats/css/parser/selectorparser.h"
#include "src/components/data/formats/css/parser/nodes/declaration.h"
#include "src/components/data/formats/css/parser/states/_1/declarationlist.h"
#include "src/components/data/formats/css/generator/states/_declarationlist.h"
#include "src/components/data/formats/css/model/declaration.h"
#include "cssparse.h"

namespace qor { namespace data { namespace css {

namespace {

    //UTF-8 encode (1-4 byte sequences) so the UnicodeTextFilter lead-byte
    //handlers see the same octets a file source would deliver (D128 chain).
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

}//anonymous namespace

std::vector<model::css::Declaration> parseDeclarationList(const std::u32string& css)
{
    //D128 element chain: StringSource -> UnicodeTextFilter -> CopyFilter ->
    //CssTokenizerFilter -> ParserTokenSink<declarationlistStart>, mime step-1
    //Push wiring, encapsulated from the library per D137.
    qor::text::components::UnicodeTextFilter textFilter;
    qor::data::parser::css::CssTokenizerFilter tokenFilter;
    qor::pipeline::CopyFilter copy;
    qor::data::parser::css::ParserTokenSink<qor::data::parser::css::declarationlistStart> sink(tokenFilter);

    textFilter.Reset(128, 128);
    tokenFilter.Reset(128, 128);

    std::string utf8 = ToUtf8(css);

    qor::pipeline::Pipeline parent;
    parent.SetFlowMode(qor::pipeline::Element::FlowMode::Push);

    qor::pipeline::components::StringSource source;
    source.SetParent(&parent);
    source.SetBuffer(&textFilter);
    source.SetData(utf8);

    copy.SetParent(&parent);
    copy.SetSource(&source);
    copy.SetSink(&sink);

    //upper bound in the copy filter's input units (code points); the byte
    //count over-pumps harmlessly because EOS propagation ends the flow.
    size_t pumped = 0;
    copy.Pump(pumped, utf8.size());

    //The pipeline EOS propagation does not reach the tokenizer's flush in this
    //hand-wired chain, so a token in progress at end of input (the trailing
    //value of the last declaration) is never emitted. Flush it explicitly
    //before the parser's final drain.
    tokenFilter.SetEOS(true);

    sink.Parser().FinalParse();

    //Harvest the DeclarationNodes the grammar left on the node stack. PopNode
    //returns them newest first, so reverse into model order; the leaf node the
    //declaration-list ZeroOrMore emits is skipped by the token filter.
    std::vector<model::css::Declaration> reversed;
    auto& parser = sink.Parser();
    while(parser.HasNodes())
    {
        auto node = parser.PopNode();
        if(node.IsNotNull() && node->GetToken() == static_cast<uint64_t>(qor::data::parser::css::cssToken::declaration))
        {
            auto declarationNode = node.AsRef<qor::data::parser::css::DeclarationNode>();
            reversed.push_back(std::move(*declarationNode->GetObject()));
        }
    }

    std::vector<model::css::Declaration> declarations;
    declarations.assign(reversed.rbegin(), reversed.rend());
    return declarations;
}

std::u32string serializeDeclarationList(const std::vector<model::css::Declaration>& declarations)
{
    //D129 element chain: GeneratorSource<_declarationlist> -> StringSink over
    //one shared PODBuffer<byte>, hand-wired in the mime Push shape.
    qor::pipeline::PODBuffer<qor::byte> buffer(1024);

    qor::pipeline::components::GeneratorSource<qor::data::generator::css::_declarationlist> source(buffer, const_cast<std::vector<model::css::Declaration>*>(&declarations));
    qor::pipeline::components::StringSink sink;

    qor::pipeline::Pipeline parent;
    parent.SetFlowMode(qor::pipeline::Element::FlowMode::Push);

    source.SetParent(&parent);
    sink.SetParent(&parent);

    sink.SetBuffer(&buffer);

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

model::css::SelectorList parseSelector(const std::u32string& selector)
{
    //D128 element chain: StringSource -> UnicodeTextFilter -> CopyFilter ->
    //CssTokenizerFilter -> TokenCollectorSink, the same tokenizer wiring the
    //rule grammar uses but collecting the finished token vector for the
    //hand-written SelectorParser (D136).
    qor::text::components::UnicodeTextFilter textFilter;
    qor::data::parser::css::CssTokenizerFilter tokenFilter;
    qor::pipeline::CopyFilter copy;
    qor::data::parser::css::TokenCollectorSink sink(tokenFilter);

    textFilter.Reset(128, 128);
    tokenFilter.Reset(128, 128);

    std::string utf8 = ToUtf8(selector);

    qor::pipeline::Pipeline parent;
    parent.SetFlowMode(qor::pipeline::Element::FlowMode::Push);

    qor::pipeline::components::StringSource source;
    source.SetParent(&parent);
    source.SetBuffer(&textFilter);
    source.SetData(utf8);

    copy.SetParent(&parent);
    copy.SetSource(&source);
    copy.SetSink(&sink);

    size_t pumped = 0;
    copy.Pump(pumped, utf8.size());

    //Flush the tokenizer's in-progress token at end of input (same reason as
    //parseDeclarationList), then drain the collected tokens.
    tokenFilter.SetEOS(true);
    sink.Drain();

    qor::data::parser::css::SelectorParser parser(sink.Tokens(), tokenFilter.Arena());
    return parser.Parse();
}

}}}
