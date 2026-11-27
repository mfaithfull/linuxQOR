// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/http/client/responseparser/responsetoken.md

#ifndef QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_RESPONSETOKEN
#define QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_RESPONSETOKEN

#include "src/components/data/parser/state.h"
#include "src/components/data/parser/states/rfc5234.h"
#include "src/components/data/parser/states/oneormore.h"
#include "src/components/data/parser/nodes/char.h"
#include "tokendefs.h"
#include "status_linetoken.h"
#include "bodytoken.h"
#include "../../server/requestparser/field/field_linetoken.h"

namespace qor { namespace components { namespace protocols { namespace http {

    //response = status-line *( field-line CRLF ) CRLF [ message-body ]
    class qor_pp_module_interface(QOR_HTTP) response : public data::parser::Sequence
    {
    public:
        response(data::Parser* parser);
        virtual ~response();
        virtual void Prepare();
        virtual void Emit();
        virtual void Fail();

    };

}}}}//qor::components::protocols::http

#endif//QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_RESPONSETOKEN
