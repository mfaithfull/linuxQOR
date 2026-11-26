// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/uri/uriescape.md

#ifndef QOR_PP_H_COMPONENTS_PROTOCOLS_URI_URIESCAPE
#define QOR_PP_H_COMPONENTS_PROTOCOLS_URI_URIESCAPE

#include "src/configuration/configuration.h"

#include <string>
#include <string_view>

#include "urivocabulary.h"

namespace qor { namespace components { namespace protocols {

    class qor_pp_module_interface(QOR_URI) URIEscaper
    {
    public:
        static std::string Escape(std::string_view text, URIFormat format = URIFormat::UriEscaped);
        static std::string EscapeComponent(std::string_view text, URIFormat format, URIComponentRole role);
        static std::string Unescape(std::string_view text);
        static bool IsHexEncoding(std::string_view text, std::size_t index);
        static std::string HexEscape(char c);
        static bool HexUnescape(std::string_view text, std::size_t index, char& unescaped);
        static bool IsReserved(char c);
    };

}}}//qor::components::protocols

#endif//QOR_PP_H_COMPONENTS_PROTOCOLS_URI_URIESCAPE