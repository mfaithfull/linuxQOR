// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/css/parser/states/_2/declarationlist.md

#include "src/configuration/configuration.h"
#include "declarationlist.h"
#include "../recovery.h"
#include "../tokenmatch.h"
#include "../../tokens.h"
#include "src/components/data/parser/states/anyoneof.h"
#include "src/components/data/parser/states/optional.h"
#include "src/components/data/parser/states/sequence.h"
#include "../_3/declaration.h"

namespace qor { namespace data { namespace parser { namespace css {

    declarationlist::declarationlist(Parser* parser)
        : declarationlist(parser,
            new_ref<AnyOneOf>(parser,
                new_ref<Sequence>(parser,
                    new_ref<declaration>(parser),
                    new_ref<Optional>(parser,
                        new_ref<TokenIs>(parser, cssToken::semicolon)
                    )
                ),
                new_ref<recovery>(parser)
            ))
    {
    }

    declarationlist::declarationlist(Parser* parser, ref_of<ParserState>::type head)
        : ZeroOrMore(parser, head, static_cast<uint64_t>(cssToken::declaration_list)),
          m_head(head)
    {
    }

    declarationlist::~declarationlist() noexcept = default;

    void declarationlist::Reset()
    {
        ZeroOrMore::Reset();
        m_head->Reset();
    }

}}}}//qor::data::parser::css
