// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/css/parser/states/_3/declaration.md

#include "src/configuration/configuration.h"
#include "declaration.h"
#include "../../helpers.h"
#include "../../nodes/declaration.h"

namespace qor { namespace data { namespace parser { namespace css {

    valueRun::valueRun(Parser* parser) : ParserState(parser)
    {
        Enter = [this]()
        {
            Prepare();
            m_tokens.clear();
            m_valueText.clear();
            m_important = false;
            m_nesting = 0;
            CssTokenContext* context = static_cast<CssTokenContext*>(GetContext());
            cssTokenValue* data = nullptr;
            bool ended = false;

            while(context->GetItem(data))
            {
                uint32_t kind = data->m_kind;

                if(m_nesting == 0 && (kind == static_cast<uint32_t>(cssToken::semicolon) || kind == static_cast<uint32_t>(cssToken::brace_close)))
                {
                    context->RejectItem();
                    ended = true;
                    break;
                }

                if(kind == static_cast<uint32_t>(cssToken::bracket_open) || kind == static_cast<uint32_t>(cssToken::paren_open))
                {
                    ++m_nesting;
                }
                else if(kind == static_cast<uint32_t>(cssToken::bracket_close) || kind == static_cast<uint32_t>(cssToken::paren_close))
                {
                    if(m_nesting > 0)
                    {
                        --m_nesting;
                    }
                }

                m_tokens.push_back(*data);
                context->ConsumeItem();
            }

            if(!ended)
            {
                if(!context->HasData())
                {
                    if(GetParser()->IsFinal())
                    {
                        ended = true;
                    }
                    else
                    {
                        m_result.code = Result::MORE_DATA;
                        return;
                    }
                }
                else
                {
                    m_result.code = Result::MORE_DATA;
                    return;
                }
            }

            FinalizeValue(context);
            m_result.code = Result::SUCCESS;
            m_result.length = m_tokens.size();
            m_result.token = m_token;
            m_result.m_position = context->GetPosition();
            Workflow()->PopStep();
        };
    }

    void valueRun::Reset()
    {
        ParserState::Reset();
        m_tokens.clear();
        m_valueText.clear();
        m_important = false;
        m_nesting = 0;
    }

    void valueRun::Emit()
    {
    }

    const std::u32string& valueRun::ValueText() const
    {
        return m_valueText;
    }

    bool valueRun::Important() const
    {
        return m_important;
    }

    bool valueRun::IsWhitespaceCodePoint(char32_t codePoint)
    {
        return codePoint == U' ' || codePoint == U'\t' || codePoint == U'\n' || codePoint == U'\r' || codePoint == U'\f';
    }

    bool valueRun::IsImportantText(const std::u32string& text)
    {
        if(text.size() != 9)
        {
            return false;
        }

        const char32_t expected[9] = {U'i', U'm', U'p', U'o', U'r', U't', U'a', U'n', U't'};
        for(size_t index = 0; index < 9; ++index)
        {
            char32_t codePoint = text[index];
            if(codePoint >= U'A' && codePoint <= U'Z')
            {
                codePoint += 32;
            }
            if(codePoint != expected[index])
            {
                return false;
            }
        }
        return true;
    }

    void valueRun::TrimText(std::u32string& text)
    {
        size_t start = 0;
        while(start < text.size() && IsWhitespaceCodePoint(text[start]))
        {
            ++start;
        }

        size_t end = text.size();
        while(end > start && IsWhitespaceCodePoint(text[end - 1]))
        {
            --end;
        }

        if(start != 0 || end != text.size())
        {
            text = text.substr(start, end - start);
        }
    }

    bool valueRun::DetectImportant(CssTokenContext* context, size_t& cut)
    {
        size_t end = m_tokens.size();
        while(end > 0 && m_tokens[end - 1].m_kind == static_cast<uint32_t>(cssToken::whitespace))
        {
            --end;
        }

        if(end == 0)
        {
            return false;
        }

        size_t identIndex = end - 1;
        if(m_tokens[identIndex].m_kind != static_cast<uint32_t>(cssToken::ident))
        {
            return false;
        }

        if(!IsImportantText(context->Text(m_tokens[identIndex])))
        {
            return false;
        }

        size_t beforeIdent = identIndex;
        while(beforeIdent > 0 && m_tokens[beforeIdent - 1].m_kind == static_cast<uint32_t>(cssToken::whitespace))
        {
            --beforeIdent;
        }

        if(beforeIdent == 0)
        {
            return false;
        }

        size_t bangIndex = beforeIdent - 1;
        if(m_tokens[bangIndex].m_kind != static_cast<uint32_t>(cssToken::delim))
        {
            return false;
        }

        std::u32string bangText = context->Text(m_tokens[bangIndex]);
        if(bangText.size() != 1 || bangText[0] != U'!')
        {
            return false;
        }

        cut = bangIndex;
        return true;
    }

    void valueRun::FinalizeValue(CssTokenContext* context)
    {
        size_t cut = m_tokens.size();
        m_important = DetectImportant(context, cut);

        std::u32string text;
        for(size_t index = 0; index < cut; ++index)
        {
            text += context->Text(m_tokens[index]);
        }

        TrimText(text);
        m_valueText = std::move(text);
    }

    declaration::declaration(Parser* parser)
        : declaration(parser,
            new_ref<TokenIs>(parser, cssToken::ident),
            new_ref<TokenIs>(parser, cssToken::colon),
            new_ref<valueRun>(parser))
    {
    }

    declaration::declaration(Parser* parser, ref_of<TokenIs>::type ident, ref_of<TokenIs>::type colon, ref_of<valueRun>::type value)
        : Sequence(parser,
            new_ref<Sequence>(parser, ident, colon),
            value,
            static_cast<uint64_t>(cssToken::declaration)),
          m_parser(parser),
          m_ident(ident),
          m_colon(colon),
          m_valueRun(value)
    {
    }

    declaration::~declaration() noexcept = default;

    void declaration::Reset()
    {
        Sequence::Reset();
        m_ident->Reset();
        m_colon->Reset();
        m_valueRun->Reset();
    }

    void declaration::Prepare()
    {
        #ifndef NDEBUG
        std::string tokenName = GetTokenName(GetToken());
        log::debug("Looking for a {0}...", tokenName);
        #endif
        m_node = new_ref<DeclarationNode>().AsRef<Node>();
        m_parser->PushNode(m_node);
    }

    void declaration::Emit()
    {
        if(!m_parser->HasNodes())
        {
            return;
        }

        auto node = m_parser->PopNode();
        while(node.IsNotNull() && node != m_node)
        {
            node = m_parser->PopNode();
        }

        if(node.IsNotNull())
        {
            auto declarationNode = node.AsRef<DeclarationNode>();
            CssTokenContext* context = static_cast<CssTokenContext*>(m_parser->GetContext());

            declarationNode->GetObject()->m_name = context->Text(m_ident->LastToken());
            declarationNode->GetObject()->m_value = m_valueRun->ValueText();
            declarationNode->GetObject()->m_important = m_valueRun->Important();

            m_parser->PushNode(node);
        }
    }

    void declaration::Fail()
    {
        #ifndef NDEBUG
        std::string tokenName = GetTokenName(GetToken());
        log::debug("...Didn't find a {0}.", tokenName);
        #endif
        if(m_parser->HasNodes() && m_parser->TopNode() == m_node)
        {
            m_parser->PopNode();
        }
        m_node = ref_of<Node>::type();
    }

}}}}//qor::data::parser::css
