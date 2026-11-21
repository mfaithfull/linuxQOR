// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0

#ifndef QOR_PP_H_PROTOCOLS_YAML_PARSER_VALUE
#define QOR_PP_H_PROTOCOLS_YAML_PARSER_VALUE

#include "../../tokens.h"
#include <cstdint>
#include <vector>

namespace qor { namespace protocols { namespace yaml {

    //Document-aware root state. Buffers code points as they arrive, then on the
    //final parse scans the whole buffer as YAML documents (comments, directives,
    //document markers, anchors/aliases/tags, plain/quoted/block scalars, flow
    //and block collections) and emits exactly one value node for the last
    //document. Parsing is deliberately lenient: malformed regions are skipped
    //rather than latching a parser error.
    class qor_pp_module_interface(QOR_YAML) value final : public ParserState
    {
    public:
        value(Parser* parser);
        virtual ~value() noexcept;

        virtual void Prepare();
        virtual void Emit();
        virtual void Fail();

    private:
        void Scan();
        void Finish();

        std::vector<uint32_t> m_codePoints;
        bool m_finished{false};
    };

}}} //qor::protocols::yaml

#endif//QOR_PP_H_PROTOCOLS_YAML_PARSER_VALUE
