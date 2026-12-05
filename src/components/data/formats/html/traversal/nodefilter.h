// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/data/formats/html/traversal/nodefilter.md

#ifndef QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_TRAVERSAL_NODEFILTER
#define QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_TRAVERSAL_NODEFILTER

#include "src/configuration/configuration.h"

#include <cstdint>

#include "src/components/data/formats/html/model/node.h"

namespace qor { namespace data { namespace html {

    class qor_pp_module_interface(QOR_HTML) NodeFilter
    {
    public:
        enum class FilterResult
        {
            Accept,
            Reject,
            Skip
        };

        virtual ~NodeFilter() = default;
        virtual FilterResult accept(Node* node) = 0;
    };

    inline std::uint32_t nodeFilterShow(NodeType type)
    {
        return 1u << static_cast<std::uint32_t>(type);
    }

    inline constexpr std::uint32_t nodeFilterShowAll()
    {
        return 0xFFFFFFFFu;
    }

}}} //qor::data::html

#endif//QOR_PP_H_COMPONENTS_DATA_FORMATS_HTML_TRAVERSAL_NODEFILTER
