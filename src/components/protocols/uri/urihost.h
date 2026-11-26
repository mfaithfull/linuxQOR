// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/uri/urihost.md

#ifndef QOR_PP_H_COMPONENTS_PROTOCOLS_URI_URIHOST
#define QOR_PP_H_COMPONENTS_PROTOCOLS_URI_URIHOST

#include "src/configuration/configuration.h"

#include <string>
#include <string_view>

#include "urivocabulary.h"

namespace qor { namespace components { namespace protocols {

    class qor_pp_module_interface(QOR_URI) URIHost
    {
    public:
        void Set(std::string_view host);
        std::string_view GetText() const;
        std::string ToString() const;
        URIHostNameType GetType() const;
        bool IsEmpty() const;
        bool IsLoopback() const;
        static URIHostNameType CheckHostName(std::string_view host);

    private:
        std::string m_text;
        URIHostNameType m_type = URIHostNameType::Unknown;
    };

}}}//qor::components::protocols

#endif//QOR_PP_H_COMPONENTS_PROTOCOLS_URI_URIHOST