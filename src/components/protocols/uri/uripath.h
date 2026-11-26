// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/uri/uripath.md

#ifndef QOR_PP_H_COMPONENTS_PROTOCOLS_URI_URIPATH
#define QOR_PP_H_COMPONENTS_PROTOCOLS_URI_URIPATH

#include "src/configuration/configuration.h"

#include <string>
#include <string_view>

namespace qor { namespace components { namespace protocols {

    class qor_pp_module_interface(QOR_URI) URIPath
    {
    public:
        static std::string RemoveDotSegments(std::string_view path);
        static std::string Merge(std::string_view basePath, std::string_view referencePath, bool baseHasAuthority);
        static bool IsValid(std::string_view path, bool hasAuthority);
        static bool IsAbsolute(std::string_view path);
    };

}}}//qor::components::protocols

#endif//QOR_PP_H_COMPONENTS_PROTOCOLS_URI_URIPATH