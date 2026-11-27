// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/http/client/responseparser/versiontoken.md

#ifndef QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_RESPONSEPARSER_VERSIONTOKEN
#define QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_RESPONSEPARSER_VERSIONTOKEN

#include "src/components/data/parser/state.h"
#include "src/components/data/parser/states/rfc5234.h"
#include "src/components/data/parser/states/oneormore.h"
#include "src/components/data/parser/nodes/char.h"
#include "tokendefs.h"
#include "nodes/versionnode.h"

namespace qor { namespace components { namespace protocols { namespace http {

    //HTTP-version = "HTTP" "/" DIGIT "." DIGIT
    class qor_pp_module_interface(QOR_HTTP) version : public data::parser::Sequence
    {
    public:
        version(data::Parser* parser);
        virtual ~version();
        virtual void Prepare();
        virtual void Emit();
        virtual void Fail();

    };

}}}}//qor::components::protocols::http

#endif//QOR_PP_H_COMPONENTS_PROTOCOLS_HTTP_RESPONSEPARSER_VERSIONTOKEN
