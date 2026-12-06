// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/css/parser/helpers.md

#ifndef QOR_PP_H_DATA_CSS_PARSER_HELPERS
#define QOR_PP_H_DATA_CSS_PARSER_HELPERS

#include <cstddef>
#include <string>

#include "src/qor/flyers/error/error.h"
#include "src/qor/flyers/log/debug.h"
#include "src/components/data/parser/parser.h"
#include "src/components/data/parser/state.h"
#include "tokens.h"

namespace qor { namespace data { namespace parser { namespace css {

    //CSS whitespace per the spec grammar (B4): space, tab, newline, carriage
    //return and form feed.
    inline bool IsCssWhitespace(char32_t codePoint)
    {
        return codePoint == U' ' || codePoint == U'\t' || codePoint == U'\n' || codePoint == U'\r' || codePoint == U'\f';
    }

    //Trims leading and trailing CSS whitespace in place; only re-allocates when
    //something was actually removed.
    inline void TrimText(std::u32string& text)
    {
        size_t start = 0;
        while(start < text.size() && IsCssWhitespace(text[start]))
        {
            ++start;
        }

        size_t end = text.size();
        while(end > start && IsCssWhitespace(text[end - 1]))
        {
            --end;
        }

        if(start != 0 || end != text.size())
        {
            text = text.substr(start, end - start);
        }
    }

    inline std::string GetTokenName(uint64_t token)
    {
        auto f = cssTokenNames.find((cssToken)token);
        std::string tokenName;
        if(f != cssTokenNames.end())
        {
            tokenName = f->second;
            return tokenName;
        }
        else
        {
            auto g = tokenNames.find((eToken)token);
            if( g != tokenNames.end())
            {
                tokenName = g->second;
            }
            else
            {
                continuable("Unrecognized token {0}", token);
            }
        }
        return tokenName;
    }

    template<class NodeT>
    void StandardPrepare(ParserState& state)
    {
        #ifndef NDEBUG
        std::string tokenName = GetTokenName(state.GetToken());
        log::debug("Looking for a {0}...", tokenName);
        #endif
        state.GetParser()->PushNode(new_ref<NodeT>().template AsRef<Node>());
    }

    inline void StandardFail(ParserState& state)
    {
        #ifndef NDEBUG
        std::string tokenName = GetTokenName(state.GetToken());
        log::debug("...Didn't find a {0}.", tokenName);
        #endif
        ref_of<Node>::type node = state.GetParser()->PopNode();
        if(node.IsNotNull() && node->GetToken() != state.GetToken())
        {
            state.GetParser()->PushNode(node);
        }
    }

    template<class NodeT>
    void TrivialEmit(ParserState& state)
    {
        #ifndef NDEBUG
        std::string tokenName = GetTokenName(state.GetToken());
        log::debug("Emitting a {0}.", tokenName);
        #endif
        state.GetParser()->PushNode(new_ref<NodeT>());
    }

    template<class NodeT>
    void SimpleEmit(ParserState& state)
    {
        #ifndef NDEBUG
        std::string thisTokenName = GetTokenName(state.GetToken());
        log::debug("Building {0}", thisTokenName);
        #endif

        auto node = state.GetParser()->PopNode();
        while(node.IsNotNull() && node->GetToken() != state.GetToken())
        {
            uint64_t token = node->GetToken();
            #ifndef NDEBUG
            std::string tokenName = GetTokenName(token);
            log::debug("Consuming {0}", tokenName);
            #endif
            node = state.GetParser()->PopNode();
        };

        if(node.IsNotNull())
        {
            state.GetParser()->PushNode(new_ref<NodeT>());
            #ifndef NDEBUG
            log::debug("Emitted {0}", GetTokenName(state.GetToken()));
            #endif
        }
    }

}}}}//qor::data::parser::css

#endif//QOR_PP_H_DATA_CSS_PARSER_HELPERS
