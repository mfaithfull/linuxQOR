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
#include "src/components/data/formats/css/parser/componentvalueparser.h"
#include "src/components/data/formats/css/parser/nodes/declaration.h"
#include "src/components/data/formats/css/parser/nodes/stylesheet.h"
#include "src/components/data/formats/css/parser/states/_1/declarationlist.h"
#include "src/components/data/formats/css/parser/states/_1/stylesheet.h"
#include "src/components/data/formats/css/generator/states/_declarationlist.h"
#include "src/components/data/formats/css/generator/states/_componentvalue.h"
#include "src/components/data/formats/css/generator/states/_stylesheet.h"
#include "src/components/data/formats/css/model/declaration.h"
#include "src/components/data/formats/css/model/componentvalue.h"
#include "src/components/data/formats/css/model/stylesheet.h"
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

    std::u32string FromUtf8(const std::string& bytes)
    {
        std::u32string result;
        result.reserve(bytes.size());

        for(size_t index(0); index < bytes.size(); )
        {
            const unsigned char lead(static_cast<unsigned char>(bytes[index]));

            if(lead < 0x80u)
            {
                result.push_back(static_cast<char32_t>(lead));
                ++index;
            }
            else if((lead & 0xE0u) == 0xC0u && (index + 1) < bytes.size())
            {
                const unsigned char next(static_cast<unsigned char>(bytes[index + 1]));
                if((next & 0xC0u) == 0x80u)
                {
                    result.push_back(static_cast<char32_t>(((lead & 0x1Fu) << 6) | (next & 0x3Fu)));
                    index += 2;
                }
                else
                {
                    result.push_back(static_cast<char32_t>(0xFFFDu));
                    ++index;
                }
            }
            else if((lead & 0xF0u) == 0xE0u && (index + 2) < bytes.size())
            {
                const unsigned char next1(static_cast<unsigned char>(bytes[index + 1]));
                const unsigned char next2(static_cast<unsigned char>(bytes[index + 2]));
                if((next1 & 0xC0u) == 0x80u && (next2 & 0xC0u) == 0x80u)
                {
                    result.push_back(static_cast<char32_t>(((lead & 0x0Fu) << 12) | ((next1 & 0x3Fu) << 6) | (next2 & 0x3Fu)));
                    index += 3;
                }
                else
                {
                    result.push_back(static_cast<char32_t>(0xFFFDu));
                    ++index;
                }
            }
            else if((lead & 0xF8u) == 0xF0u && (index + 3) < bytes.size())
            {
                const unsigned char next1(static_cast<unsigned char>(bytes[index + 1]));
                const unsigned char next2(static_cast<unsigned char>(bytes[index + 2]));
                const unsigned char next3(static_cast<unsigned char>(bytes[index + 3]));
                if((next1 & 0xC0u) == 0x80u && (next2 & 0xC0u) == 0x80u && (next3 & 0xC0u) == 0x80u)
                {
                    result.push_back(static_cast<char32_t>(((lead & 0x07u) << 18) | ((next1 & 0x3Fu) << 12) | ((next2 & 0x3Fu) << 6) | (next3 & 0x3Fu)));
                    index += 4;
                }
                else
                {
                    result.push_back(static_cast<char32_t>(0xFFFDu));
                    ++index;
                }
            }
            else
            {
                result.push_back(static_cast<char32_t>(0xFFFDu));
                ++index;
            }
        }

        return result;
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

    return FromUtf8(sink.GetData());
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

std::vector<model::css::ComponentValue> parseComponentValues(const std::u32string& css)
{
    //D128 element chain: StringSource -> UnicodeTextFilter -> CopyFilter ->
    //CssTokenizerFilter -> TokenCollectorSink, the parseSelector wiring (D136)
    //reused for the hand-written ComponentValueParser (D140).
    qor::text::components::UnicodeTextFilter textFilter;
    qor::data::parser::css::CssTokenizerFilter tokenFilter;
    qor::pipeline::CopyFilter copy;
    qor::data::parser::css::TokenCollectorSink sink(tokenFilter);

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

    size_t pumped = 0;
    copy.Pump(pumped, utf8.size());

    //Flush the tokenizer's in-progress token at end of input (same reason as
    //parseDeclarationList), then drain the collected tokens.
    tokenFilter.SetEOS(true);
    sink.Drain();

    qor::data::parser::css::ComponentValueParser parser(sink.Tokens(), tokenFilter.Arena());
    return parser.Parse();
}

std::u32string serializeComponentValues(const std::vector<model::css::ComponentValue>& values)
{
    //D129 element chain: GeneratorSource<_componentvalue> -> StringSink over
    //one shared PODBuffer<byte>, hand-wired in the mime Push shape.
    qor::pipeline::PODBuffer<qor::byte> buffer(1024);

    qor::pipeline::components::GeneratorSource<qor::data::generator::css::_componentvalue> source(buffer, const_cast<std::vector<model::css::ComponentValue>*>(&values));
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

    return FromUtf8(sink.GetData());
}

model::css::Stylesheet parseStylesheet(const std::u32string& css)
{
    //D128 element chain: StringSource -> UnicodeTextFilter -> CopyFilter ->
    //CssTokenizerFilter -> ParserTokenSink<stylesheet>, the cssreader wiring
    //moved into the library (D145) with the SetEOS(true) flush and final
    //drain the hand-wired chain needs.
    qor::text::components::UnicodeTextFilter textFilter;
    qor::data::parser::css::CssTokenizerFilter tokenFilter;
    qor::pipeline::CopyFilter copy;
    qor::data::parser::css::ParserTokenSink<qor::data::parser::css::stylesheet> sink(tokenFilter);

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

    size_t pumped = 0;
    copy.Pump(pumped, utf8.size());

    tokenFilter.SetEOS(true);
    sink.Parser().FinalParse();

    auto sheet = sink.Parser().PopNode().AsRef<qor::data::parser::css::StylesheetNode>()->GetObject();
    return std::move(*sheet);
}

std::u32string serializeStylesheet(const model::css::Stylesheet& sheet)
{
    //D129 element chain: GeneratorSource<_stylesheet> -> StringSink over one
    //shared PODBuffer<byte>, the csswriter drive moved into the library
    //(D145).
    qor::pipeline::PODBuffer<qor::byte> buffer(1024);

    qor::pipeline::components::GeneratorSource<qor::data::generator::css::_stylesheet> source(buffer, const_cast<model::css::Stylesheet*>(&sheet));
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

    return FromUtf8(sink.GetData());
}

}}}
