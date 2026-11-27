// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/http/client/responseparser/reason_phrasetoken.md

#ifndef QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_RESPONSEPARSER_REASON_PHRASETOKEN
#define QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_RESPONSEPARSER_REASON_PHRASETOKEN

#include "src/components/data/parser/state.h"
#include "src/components/data/parser/states/rfc5234.h"
#include "src/components/data/parser/states/oneormore.h"
#include "src/components/data/parser/states/anyoneof.h"
#include "src/components/data/parser/nodes/char.h"
#include "tokendefs.h"
#include "nodes/reason_phrasenode.h"

namespace qor { namespace components { namespace protocols { namespace http {

    //FOBST = %x20-7E / obs-text
    class qor_pp_module_interface(QOR_HTTP) fobst : public data::parser::AnyOneOf
    {
    public: fobst(data::Parser* parser) :
                data::parser::AnyOneOf(parser,
                    new_ref< data::parser::OneOfARange_t<uint32_t>>(parser, 0x20, 0x7E),
                    new_ref< data::parser::OneOfARange_t<uint32_t>>(parser, 0x80, 0xFF),
                    static_cast<uint64_t>(httpResponseToken::fobst)
                )
        {}

        virtual ~fobst() = default;
        virtual void Emit();

    };

    //reason-phrase = *FOBST
    class qor_pp_module_interface(QOR_HTTP) reason_phrase : public data::parser::ZeroOrMore
    {
    public: reason_phrase(data::Parser* parser) :
                data::parser::ZeroOrMore(parser,
                    new_ref<fobst>(parser),
                    static_cast<uint64_t>(httpResponseToken::reason_phrase)
                )
        {}

        virtual ~reason_phrase() = default;
        virtual void Prepare();
        virtual void Emit();
        virtual void Fail();

    };

}}}}//qor::components::protocols::http

#endif//QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_RESPONSEPARSER_REASON_PHRASETOKEN
