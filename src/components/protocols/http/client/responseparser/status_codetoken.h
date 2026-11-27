// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/http/client/responseparser/status_codetoken.md

#ifndef QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_RESPONSEPARSER_STATUS_CODETOKEN
#define QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_RESPONSEPARSER_STATUS_CODETOKEN

#include "src/components/data/parser/state.h"
#include "src/components/data/parser/states/rfc5234.h"
#include "src/components/data/parser/states/oneormore.h"
#include "src/components/data/parser/nodes/char.h"
#include "tokendefs.h"
#include "nodes/status_codenode.h"

namespace qor { namespace components { namespace protocols { namespace http {

    //status-code = 3DIGIT
    class qor_pp_module_interface(QOR_HTTP) status_code : public data::parser::Sequence
    {
    public:
        status_code(data::Parser* parser);
        virtual ~status_code();
        virtual void Prepare();
        virtual void Emit();
        virtual void Fail();

    };

}}}}//qor::components::protocols::http

#endif//QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_RESPONSEPARSER_STATUS_CODETOKEN
