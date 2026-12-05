// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/css/parser/states/_1/declarationlist.md

#include "src/configuration/configuration.h"

#include "declarationlist.h"

namespace qor { namespace data { namespace parser { namespace css {

    declarationlistStart::declarationlistStart(Parser* parser)
        : ParserState(parser, static_cast<uint64_t>(cssToken::declaration_list)),
          m_head(new_ref<declarationlist>(parser))
    {
        Enter = [this]()
        {
            Prepare();
            Workflow()->PushStep(m_head);
        };

        Resume = [this]()
        {
            m_result = m_head->m_result;
            m_result.token = m_token;
            Workflow()->PopStep();
        };

        //Overrides the default Leave so the completion does not Emit a
        //declaration_list leaf node over the harvested DeclarationNodes.
        Leave = [this]()
        {
            m_result.code = Result::SUCCESS;
            m_result.token = m_token;
        };
    }

    declarationlistStart::~declarationlistStart() noexcept = default;

    void declarationlistStart::Reset()
    {
        ParserState::Reset();
        m_head->Reset();
    }

}}}}//qor::data::parser::css
