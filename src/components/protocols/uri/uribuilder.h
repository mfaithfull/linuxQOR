// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/uri/uribuilder.md

#ifndef QOR_PP_H_COMPONENTS_PROTOCOLS_URI_URIBUILDER
#define QOR_PP_H_COMPONENTS_PROTOCOLS_URI_URIBUILDER

#include "src/configuration/configuration.h"

#include <string>
#include <string_view>

#include "urivocabulary.h"
#include "urihost.h"
#include "uri.h"

namespace qor { namespace components { namespace protocols {

    class qor_pp_module_interface(QOR_URI) URIBuilder
    {
    public:
        URIBuilder& SetScheme(std::string_view scheme);
        URIBuilder& SetUserInfo(std::string_view user, std::string_view password = std::string_view());
        URIBuilder& SetHost(std::string_view host);
        URIBuilder& SetPort(int port);
        URIBuilder& SetPath(std::string_view path);
        URIBuilder& SetQuery(std::string_view query);
        URIBuilder& SetFragment(std::string_view fragment);
        URI Build() const;

    private:
        std::string m_scheme;
        std::string m_user;
        std::string m_password;
        std::string m_host;
        int m_port = -1;
        std::string m_path;
        std::string m_query;
        std::string m_fragment;
        bool m_hasAuthority = false;
    };

}}}//qor::components::protocols

#endif//QOR_PP_H_COMPONENTS_PROTOCOLS_URI_URIBUILDER