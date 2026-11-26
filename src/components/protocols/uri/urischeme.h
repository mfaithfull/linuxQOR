// Copyright Querysoft Limited 2008 - Present
// SPDX-License-Identifier: BSL-1.0
// doc: docs/src/components/protocols/uri/urischeme.md

#ifndef QOR_PP_H_COMPONENTS_PROTOCOLS_URI_URISCHEME
#define QOR_PP_H_COMPONENTS_PROTOCOLS_URI_URISCHEME

#include "src/configuration/configuration.h"

#include <string>
#include <string_view>

#include "urivocabulary.h"

namespace qor { namespace components { namespace protocols {

    class qor_pp_module_interface(QOR_URI) URIScheme
    {
    public:
        static bool IsValid(std::string_view scheme);
        static bool Equals(std::string_view left, std::string_view right);
        static std::string Normalize(std::string_view scheme);
        static int DefaultPort(std::string_view scheme);
        static bool IsKnown(std::string_view scheme);
    };

}}}//qor::components::protocols

#endif//QOR_PP_H_COMPONENTS_PROTOCOLS_URI_URISCHEME