// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/http/client/responseparser/status_linetoken.md

#ifndef QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_RESPONSEPARSER_STATUS_LINETOKEN
#define QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_RESPONSEPARSER_STATUS_LINETOKEN

#include "src/components/data/parser/state.h"
#include "src/components/data/parser/states/rfc5234.h"
#include "src/components/data/parser/states/oneormore.h"
#include "src/components/data/parser/nodes/char.h"
#include "tokendefs.h"
#include "nodes/status_linenode.h"
#include "versiontoken.h"
#include "status_codetoken.h"
#include "reason_phrasetoken.h"

namespace qor { namespace components { namespace protocols { namespace http {

    //status-line = HTTP-version SP status-code SP [ reason-phrase ] CRLF
    class qor_pp_module_interface(QOR_HTTP) status_line : public data::parser::Sequence
    {
    public:
        status_line(data::Parser* parser);
        virtual ~status_line();
        virtual void Prepare();
        virtual void Emit();
        virtual void Fail();

    };

}}}}//qor::components::protocols::http

#endif//QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_RESPONSEPARSER_STATUS_LINETOKEN
